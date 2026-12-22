#include "SquadVoice.h"
#include "SurvivorLobby.h"
#include "Widgets/Layout/SScaleBox.h"
#include "OutpostSignals.h"
#include "OutpostSettings.h"
#include "AudioDevice.h"
#include "Engine/World.h"
#include "Engine/Engine.h"
#include "Engine/GameViewportClient.h"
#include "Engine/GameInstance.h"
#include "EngineUtils.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundWaveProcedural.h"
#include "GameFramework/PlayerState.h"
#include "Framework/Application/IInputProcessor.h"
#include "Framework/Application/SlateApplication.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SSlider.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Text/STextBlock.h"
#include "Styling/CoreStyle.h"
#include "Misc/ConfigCacheIni.h"
#include "Misc/App.h"
#include "UnrealClient.h"
THIRD_PARTY_INCLUDES_START
#pragma push_macro("ARRAY_COUNT")
#undef ARRAY_COUNT
#include "steam/steam_api.h"
#pragma pop_macro("ARRAY_COUNT")
THIRD_PARTY_INCLUDES_END

namespace
{
    constexpr int32 MaxFrame = 900;
    constexpr int32 SampleRate = 24000;
    enum class EMic : int32 { Off, Hold, Open };

    // Gain is measured from the two authoritative pawns, never the camera.
    float VoiceGain(bool Lobby, float Distance)
    {
        if (Lobby) return 1.f;
        return 1.f - FMath::SmoothStep(300.f, 2500.f, Distance);
    }

    APlayerController* OwnerPC(const ASquadVoice* Link)
    {
        auto* PC = Cast<APlayerController>(Link->GetOwner());
        return IsValid(PC) && PC->PlayerState && IsValid(PC->GetPawn()) &&
            PC->GetPawn()->GetController() == PC && PC->GetWorld()==Link->GetWorld() ? PC : nullptr;
    }

    // A Steam frame can contain only silence. Measure signed 16-bit PCM
    // after decode and allow a short gap between voiced syllables.
    constexpr double SpeechTail = .23;
    bool Audible(const TArray<uint8>& PCM,uint32 Bytes,float Level)
    {
        const uint32 Count = Bytes/sizeof(int16);
        if (!Count || Level<=0 || Bytes>uint32(PCM.Num())) return false;
        double Sum=0;
        const int16* Data=reinterpret_cast<const int16*>(PCM.GetData());
        for (uint32 I=0;I<Count;++I) Sum+=double(Data[I])*Data[I];
        return Sum*Level*Level > 96.*96.*Count;
    }

    struct FStream
    {
        TWeakObjectPtr<USoundWaveProcedural> Wave;
        TWeakObjectPtr<UAudioComponent> Player;
        double Last = 0;
        double Voiced = -1;
        float Gain = 0;
        void Stop()
        {
            if (Player.IsValid()) Player->DestroyComponent();
            Voiced=-1;
            Player.Reset();
            Wave.Reset();
        }
    };
}

ASquadVoice::ASquadVoice()
{
    bReplicates = true;
    bOnlyRelevantToOwner = true;
    SetReplicateMovement(false);
}

void ASquadVoice::SendFrame_Implementation(const TArray<uint8>& Bytes)
{
    auto* Sender = OwnerPC(this);
    if (!Sender || Bytes.IsEmpty() || Bytes.Num()>MaxFrame) return;
    const double Now = FPlatformTime::Seconds();
    if (Now - BudgetTime >= 1) { BudgetTime = Now; Packets = 0; }
    if (++Packets > 60) return;
    const bool Lobby = Sender->IsA<ASquadController>();
    for (TActorIterator<ASquadVoice> It(GetWorld()); It; ++It)
    {
        auto* Other = OwnerPC(*It);
        if (!Other || Other == Sender || Lobby != Other->IsA<ASquadController>()) continue;
        const float Gain = VoiceGain(Lobby, Sender->GetPawn()->GetDistanceTo(Other->GetPawn()));
        if (Gain > 0) It->HearFrame(Sender->PlayerState,Bytes,Gain);
    }
}

class FOutpostAudio final : public IInputProcessor, public TSharedFromThis<FOutpostAudio>
{
public:
    TWeakObjectPtr<USurvivorLobby> App;
    TWeakObjectPtr<APlayerController> Local;
    TWeakObjectPtr<ASquadVoice> Link;
    TSharedPtr<SWidget> Panel, Indicator, Signals, Toast;
    bool InviteView=false;
    int32 InboxRevision=0;
    TWeakPtr<SBox> EmbeddedBody;
    enum class EPage { Pause, Settings, Confirm, Inbox };
    EPage MenuPage=EPage::Pause;
    TMap<TWeakObjectPtr<APlayerState>,FStream> Streams;
    EMic Mode = EMic::Hold;
    bool Armed=false, Held=false, Recording=false, Draining=false, Fault=false;
    bool Overlay=false, OverlayRegistered=false;
    float Master=1, Volume=.8f, InitialFPS=0;
    int32 Cap=0,Tab=0;
    float LobbyVolume=.8f;
    float Incoming() const {return Lobby()?LobbyVolume:Volume;}
    FString Section, Status;
    double SpokeAt=-1;
    double PollAt=0, SentAt=-1;
    CCallbackManual<FOutpostAudio,GameOverlayActivated_t> OverlayEvent;

    bool Steam() const { return App.IsValid() && App->SteamAvailable() && SteamUser() && SteamUser()->BLoggedOn(); }
    bool Lobby() const { return Local.IsValid() && Local->IsA<ASquadController>(); }
    void OverlayChanged(GameOverlayActivated_t* Event)
    {
        Overlay = Event->m_bActive != 0;
        if (Overlay) Stop();
    }
    void Init(USurvivorLobby* In)
    {
        App=In;
        Section=TEXT("Lazarus.Local");
        if (Steam())
        {
            Section=FString::Printf(TEXT("Lazarus.%08x"),GetTypeHash(SteamUser()->GetSteamID().ConvertToUint64()));
            OverlayEvent.Register(this,&FOutpostAudio::OverlayChanged);
            OverlayRegistered=true;
        }
        int32 Saved=1;
        GConfig->GetInt(*Section,TEXT("Mic"),Saved,GGameUserSettingsIni);
        Mode=EMic(FMath::Clamp(Saved,0,2));
        GConfig->GetFloat(*Section,TEXT("Voice"),Volume,GGameUserSettingsIni);
        Volume=FMath::Clamp(Volume,0.f,1.f);
        LobbyVolume=Volume;
        GConfig->GetFloat(*Section,TEXT("LobbyVoice"),LobbyVolume,GGameUserSettingsIni);
        LobbyVolume=FMath::Clamp(LobbyVolume,0.f,1.f);
        Outpost::LoadQuality(Section);
        InitialFPS=GEngine->GetMaxFPS();
        GConfig->GetFloat(*Section,TEXT("Master"),Master,GGameUserSettingsIni);
        Master=FMath::Clamp(Master,0.f,1.f);
        GConfig->GetInt(*Section,TEXT("FrameLimit"),Cap,GGameUserSettingsIni);
        if (Cap==60 || Cap==90 || Cap==120) GEngine->SetMaxFPS(Cap);
        else Cap=0;
        FSlateApplication::Get().RegisterInputPreProcessor(AsShared(),0);
    }
    void Save()
    {
        GConfig->SetInt(*Section,TEXT("Mic"),int32(Mode),GGameUserSettingsIni);
        GConfig->SetFloat(*Section,TEXT("Voice"),Volume,GGameUserSettingsIni);
        GConfig->SetFloat(*Section,TEXT("LobbyVoice"),LobbyVolume,GGameUserSettingsIni);
        GConfig->SetFloat(*Section,TEXT("Master"),Master,GGameUserSettingsIni);
        GConfig->SetInt(*Section,TEXT("FrameLimit"),Cap,GGameUserSettingsIni);
        GConfig->Flush(false,GGameUserSettingsIni);
    }
    void Stop()
    {
        Held=false;
        if (Recording && SteamUser()) { SteamUser()->StopVoiceRecording(); Draining=true; }
        Recording=false;
        SentAt=-1;
        SpokeAt=-1;
    }
    void ClearStreams()
    {
        for (auto& Pair : Streams) Pair.Value.Stop();
        Streams.Empty();
    }
    void RemovePanel(UGameViewportClient* View)
    {
        if(auto Body=EmbeddedBody.Pin()) Body->SetContent(SNullWidget::NullWidget);
        else if(View && Panel) View->RemoveViewportWidgetContent(Panel.ToSharedRef());
        EmbeddedBody.Reset();
        Panel.Reset();
        if(Indicator) Indicator->SetVisibility(EVisibility::HitTestInvisible);
    }
    void Detach()
    {
        Stop();
        ClearStreams();
        auto* View=App.IsValid()?App->GetGameInstance()->GetGameViewportClient():nullptr;
        RemovePanel(View);
        if (View)
        {
            if (Toast) View->RemoveViewportWidgetContent(Toast.ToSharedRef());
            if (Signals) View->RemoveViewportWidgetContent(Signals.ToSharedRef());
            if (Indicator) View->RemoveViewportWidgetContent(Indicator.ToSharedRef());
        }
        Toast.Reset();
        Signals.Reset();
        Indicator.Reset();
        Link.Reset();
        Local.Reset();
    }
    void Shutdown()
    {
        Detach();
        // No Steam DLL is loaded for local play. Unregister calls into it unconditionally.
        if(OverlayRegistered) { OverlayEvent.Unregister(); OverlayRegistered=false; }
        if (FSlateApplication::IsInitialized()) FSlateApplication::Get().UnregisterInputPreProcessor(AsShared());
        if (GEngine && Cap) GEngine->SetMaxFPS(InitialFPS);
    }
    bool CanSpeak() const
    {
        if (!Local.IsValid() || !Link.IsValid() || !Steam() || Panel || Overlay ||
            !FApp::HasFocus() || !FSlateApplication::Get().IsActive() || Fault) return false;
        if (!App->SquadConnected() || !OwnerPC(Link.Get()) || Local->GetWorld()->IsInSeamlessTravel()) return false;
        if (Lobby())
        {
            auto* HUD=Cast<ASquadHUD>(Local->GetHUD());
            return HUD && !HUD->IsEditing() && !App->Locked;
        }
        return !Local->bShowMouseCursor && !Local->IsPaused();
    }
    void Capture(double Now)
    {
        const bool Want = CanSpeak() && ((Mode==EMic::Open && Armed) || (Mode==EMic::Hold && Held));
        if (!Want && (Recording || Held)) Stop();
        if ((!Want && !Draining) || Now<PollAt) return;
        PollAt=Now+.022;
        if (!SteamUser()) return;
        if (Want && !Recording && !Draining)
        {
            SteamUser()->StartVoiceRecording();
            Recording=true;
        }
        // Steam may buffer a final packet after Stop. Discard it, even on a fast re-press.
        uint32 Size=0;
        auto Result=SteamUser()->GetAvailableVoice(&Size);
        if (Result==k_EVoiceResultNotRecording && Draining) { Draining=false; return; }
        if (Result==k_EVoiceResultNoData) return;
        if (Result!=k_EVoiceResultOK || Size>65536)
        {
            Stop();
            Draining=false;
            Fault=true;
            return;
        }
        if (!Size) return;
        TArray<uint8> Data;
        Data.SetNumUninitialized(Size);
        uint32 Used=0;
        Result=SteamUser()->GetVoice(true,Data.GetData(),Size,&Used);
        if (Draining || !Want || Result!=k_EVoiceResultOK || !Used || Used>MaxFrame) return;
        Data.SetNum(Used);
        Link->SendFrame(Data);
        SentAt=Now;
        if (Lobby())
        {
            TArray<uint8> PCM;
            PCM.SetNumUninitialized(32768);
            uint32 Decoded=0;
            if (SteamUser()->DecompressVoice(Data.GetData(),Used,PCM.GetData(),PCM.Num(),&Decoded,SampleRate)==k_EVoiceResultOK
                && Audible(PCM,Decoded,1.f)) SpokeAt=Now;
        }
    }
    void Receive(APlayerState* Speaker,const TArray<uint8>& Data,float Gain)
    {
        if (!IsValid(Speaker) || !Steam() || !Local.IsValid() || !Link.IsValid() ||
            Mode==EMic::Off || Incoming()<=0 || Data.IsEmpty() || Data.Num()>MaxFrame || Gain<=0) return;
        auto* Pawn=Speaker->GetPawn();
        if (!Pawn || !Local->GetPawn() || Speaker==Local->PlayerState) return;
        TArray<uint8> PCM;
        PCM.SetNumUninitialized(32768);
        uint32 Size=0;
        if (SteamUser()->DecompressVoice(Data.GetData(),Data.Num(),PCM.GetData(),PCM.Num(),&Size,SampleRate)!=k_EVoiceResultOK || !Size) return;
        PlayFrame(Speaker,PCM,Size,Gain);
    }
    void PlayFrame(APlayerState* Speaker,const TArray<uint8>& PCM,uint32 Size,float Gain)
    {
        auto* Pawn=Speaker->GetPawn();
        if (!Pawn || Size>uint32(PCM.Num())) return;
        auto& S=Streams.FindOrAdd(Speaker);
        if (!S.Player.IsValid() || !S.Wave.IsValid() || S.Player->GetOwner()!=Pawn)
        {
            S.Stop();
            auto* Audio=NewObject<UAudioComponent>(Pawn);
            auto* Wave=NewObject<USoundWaveProcedural>(Audio);
            Wave->SetSampleRate(SampleRate);
            Wave->NumChannels=1;
            Wave->Duration=INDEFINITELY_LOOPING_DURATION;
            Audio->bAutoActivate=false;
            Audio->bAllowSpatialization=!Lobby();
            Audio->bOverrideAttenuation=!Lobby();
            Audio->AttenuationOverrides.bAttenuate=false;
            Audio->AttenuationOverrides.bSpatialize=true;
            Audio->SetupAttachment(Pawn->GetRootComponent());
            Audio->RegisterComponent();
            Audio->SetSound(Wave);
            S.Player=Audio;
            S.Wave=Wave;
        }
        S.Gain=Gain;
        S.Last=FPlatformTime::Seconds();
        if (S.Wave->GetAvailableAudioByteCount()>12000) S.Wave->ResetAudio();
        S.Wave->QueueAudio(PCM.GetData(),Size);
        S.Player->SetVolumeMultiplier(Gain*Incoming());
        if (!S.Player->IsPlaying()) S.Player->Play();
        if (!Panel && !Overlay && Audible(PCM,Size,Gain*Incoming()*Master)) S.Voiced=S.Last;
    }
    bool Speaking(APlayerState* Speaker) const
    {
        if (!IsValid(Speaker) || !Local.IsValid() || Panel || Overlay || Mode==EMic::Off ||
            !Link.IsValid() || !App.IsValid() || !App->SquadConnected() || !Steam() ||
            Local->GetWorld()->IsInSeamlessTravel() || !Local->GetPawn() || !Speaker->GetPawn()) return false;
        const double Now=FPlatformTime::Seconds();
        if (Speaker==Local->PlayerState) return Lobby() && Recording && Now-SpokeAt<SpeechTail;
        const auto* S=Streams.Find(Speaker);
        return S && S->Player.IsValid() && S->Player->IsPlaying() && S->Player->GetOwner()==Speaker->GetPawn() &&
            !Speaker->IsInactive() && S->Gain*Incoming()*Master>0 && Now-S->Voiced<SpeechTail &&
            (Lobby() || VoiceGain(false,Local->GetPawn()->GetDistanceTo(Speaker->GetPawn()))>0);
    }

    void Tick(float, FSlateApplication&, TSharedRef<ICursor>) override
    {
        const double Now=FPlatformTime::Seconds();
        if (!Local.IsValid() && Indicator) Detach();
        Capture(Now);
        if(Local.IsValid() && App.IsValid())
        {
            App->UpdateInbox(Local.Get());
            if(Panel && MenuPage==EPage::Inbox && InboxRevision!=App->Revision) ShowInbox();
        }
        for (auto It=Streams.CreateIterator();It;++It)
        {
            auto& S=It.Value();
            auto* Speaker=It.Key().Get();
            if (Panel || Overlay || Incoming()<=0 || Master<=0 || (!Lobby() && Local.IsValid() && Local->bShowMouseCursor))
                S.Voiced=-1;
            if (!Speaker || !S.Player.IsValid() || Now-S.Last>.45 || !Local.IsValid() ||
                !Local->GetPawn() || !Speaker->GetPawn() || !Link.IsValid() ||
                (!Lobby() && Local->GetPawn()->GetDistanceTo(Speaker->GetPawn())>=2500))
            {
                S.Stop();
                It.RemoveCurrent();
            }
            else S.Player->SetVolumeMultiplier(S.Gain*Incoming());
        }
        if (!Local.IsValid()) return;
        const TCHAR* Text = Mode==EMic::Off ? TEXT("VOICE OFF") :
            !Steam() ? TEXT("VOICE  /  STEAM OFF") :
            !Link.IsValid() ? TEXT("VOICE  /  WAITING") :
            Fault ? TEXT("MIC UNAVAILABLE") :
            Recording ? (Now-SentAt<.25 ? TEXT("TRANSMITTING") : TEXT("MIC LIVE")) :
            Mode==EMic::Open ? (Armed ? TEXT("MIC PAUSED") : TEXT("OPEN MIC  /  CONFIRM")) :
            TEXT("HOLD F6 TO TALK");
        Status = Text;
    }

    // FApp controls foreground/background muting independently. Reapply on world change.
    void ApplyMaster()
    {
        if(Local.IsValid())
            if(auto Device=Local->GetWorld()->GetAudioDevice()) Device->SetTransientPrimaryVolume(Master);
    }
    void Bind(APlayerController* PC, ASquadVoice* Endpoint)
    {
        if (Local.Get()!=PC)
        {
            Detach();
            if (!PC || !PC->GetWorld()->GetGameViewport()) return;
            Local=PC;
            ApplyMaster();
            // Keep collecting session history during missions without creating any notification UI.
            if (Lobby())
            {
                Toast=SNew(SScaleBox).Stretch(EStretch::ScaleToFit).Visibility(EVisibility::HitTestInvisible)
                    [SNew(SBox).WidthOverride(1280).HeightOverride(720).HAlign(HAlign_Center).VAlign(VAlign_Bottom)
                        .Padding(FMargin(0,0,0,104))
                        [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
                            .BorderBackgroundColor(FLinearColor(.007f,.008f,.01f,.94f)).Padding(FMargin(18,10))
                            .Visibility_Lambda([this](){
                                if(Panel || !App.IsValid() || App->Notes.IsEmpty())return EVisibility::Collapsed;
                                const auto& N=App->Notes[0];
                                return !N.Read && FPlatformTime::Seconds()-N.Created<5?EVisibility::HitTestInvisible:EVisibility::Collapsed;
                            })
                            [SNew(STextBlock).Font(Outpost::Heading(14)).Text_Lambda([this](){
                                if(!App.IsValid() || App->Notes.IsEmpty()) return FText::GetEmpty();
                                const auto& N=App->Notes[0];
                                return FText::FromString(N.Title+TEXT("   /   ")+(N.Pending()?TEXT("View invites"):N.Detail));
                            })]]];
                PC->GetWorld()->GetGameViewport()->AddViewportWidgetContent(Toast.ToSharedRef(),204);
            }
            Signals=SNew(SScaleBox).Stretch(EStretch::ScaleToFit).Visibility(EVisibility::HitTestInvisible)
                [ SNew(SOutpostSignals,PC) ];
            PC->GetWorld()->GetGameViewport()->AddViewportWidgetContent(Signals.ToSharedRef(),202);
            Indicator=SNew(SScaleBox).Stretch(EStretch::ScaleToFit).Visibility(EVisibility::HitTestInvisible)
                [ SNew(SBox).WidthOverride(1280).HeightOverride(720).Visibility(EVisibility::HitTestInvisible).HAlign(HAlign_Center)
                .VAlign(Lobby()?VAlign_Bottom:VAlign_Top)
                .Padding(Lobby()?FMargin(0,0,0,80):FMargin(0,12,0,0))
                [
                    SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
                    .BorderBackgroundColor(FLinearColor(.012f,.009f,.009f,.8f)).Padding(FMargin(9,4))
                    [
                        SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Bold",10))
                        .Text_Lambda([this](){ return FText::FromString(Status); })
                        .ColorAndOpacity_Lambda([this](){return FSlateColor(Recording ? FLinearColor(1,.34f,.12f) : FLinearColor(.86f,.75f,.57f));})
                    ]
                ] ];
            PC->GetWorld()->GetGameViewport()->AddViewportWidgetContent(Indicator.ToSharedRef(),201);
        }
        if (Link.Get()!=Endpoint) { Stop(); ClearStreams(); Link=Endpoint; }
    }
    bool HandleKeyDownEvent(FSlateApplication&,const FKeyEvent& Key) override
    {
        if (!Local.IsValid()) return false;
        if (Key.GetKey()==EKeys::F6 && Mode==EMic::Hold && CanSpeak())
        {
            if (!Key.IsRepeat()) Held=true;
            return true;
        }
        if (Key.GetKey()!=EKeys::Escape || Key.IsRepeat() || Overlay) return false;
        if (Panel) { Back(); return true; }
        // Inventory, loot and other cursor owners get first use of Escape.
        if (Lobby() || Local->bShowMouseCursor || Local->IsPaused() || !Local->GetPawn()) return false;
        ShowPause();
        return true;
    }
    bool HandleKeyUpEvent(FSlateApplication&,const FKeyEvent& Key) override
    {
        if (Key.GetKey()!=EKeys::F6 || !Held) return false;
        Stop();
        return true;
    }
    void Close()
    {
        if (!Panel || !Local.IsValid()) return;
        Save();
        RemovePanel(Local->GetWorld()->GetGameViewport());
        Local->SetShowMouseCursor(Lobby());
        if (Lobby()) Local->SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
        else Local->SetInputMode(FInputModeGameOnly().SetConsumeCaptureMouseDown(false));
        FSlateApplication::Get().SetAllUserFocusToGameViewport();
    }
    void ShowInbox(int32 ConfirmKey=0);
    void ShowPause(bool Confirm=false);
    void Back()
    {
        if(Lobby() || MenuPage==EPage::Pause) Close();
        else ShowPause();
    }
    void Open(TSharedPtr<SBox> BodyHost=nullptr);
};

#include "OutpostSettings.inl"
#include "OutpostPause.inl"
#include "OutpostInbox.inl"

void ASquadVoice::HearFrame_Implementation(APlayerState* Speaker,const TArray<uint8>& Bytes,float Gain)
{
    auto* App=GetGameInstance()->GetSubsystem<USurvivorLobby>();
    if (App && App->Audio && App->Audio->Link.Get()==this) App->Audio->Receive(Speaker,Bytes,Gain);
}

void USurvivorLobby::InitAudio()
{
    Audio=MakeShared<FOutpostAudio>();
    Audio->Init(this);
    FWorldDelegates::OnWorldTickStart.AddUObject(this,&USurvivorLobby::VoiceTick);
}
void USurvivorLobby::StopAudio()
{
    if (Audio) Audio->Shutdown();
    Audio.Reset();
}
void USurvivorLobby::DisconnectAudio()
{
    if (Audio) { Audio->Armed=false; Audio->Detach(); }
}
bool USurvivorLobby::Speaking(APlayerState* Player) const { return Audio && Audio->Speaking(Player); }
bool USurvivorLobby::SettingsVisible() const { return Audio && Audio->Panel.IsValid(); }
void USurvivorLobby::OpenSettings(TSharedRef<SBox> Body) { if(Audio) Audio->Open(Body); }
void USurvivorLobby::CloseSettings() { if(Audio) Audio->Close(); }

void USurvivorLobby::VoiceTick(UWorld* W,ELevelTick,float)
{
    if (!Audio || !W || W!=GetWorld() || W==DepartingWorld.Get()) return;
    auto* PC=GetGameInstance()->GetFirstLocalPlayerController();
    if (!W->HasBegunPlay() || W->IsInSeamlessTravel() || !PC || PC->GetWorld()!=W ||
        (!PC->IsA<ASquadController>() && !PC->GetPawn()))
    {
        Audio->Detach();
        return;
    }
    ASquadVoice* Mine=nullptr;
    const bool Server=W->GetNetMode()==NM_ListenServer;
    if (Server && SteamAvailable())
    {
        for(auto It=W->GetPlayerControllerIterator();It;++It)
        {
            auto* Member=It->Get();
            if (!Member || !Member->PlayerState || !Member->GetPawn() ||
                Member->IsA<ASquadController>()!=PC->IsA<ASquadController>()) continue;
            if (!Member->IsLocalController() && !Admits(Member->PlayerState->GetUniqueId())) continue;
            if (!Endpoints.FindRef(Member).IsValid())
            {
                FActorSpawnParameters Params;
                Params.Owner=Member;
                Endpoints.Add(Member,W->SpawnActor<ASquadVoice>(Params));
            }
        }
        for (auto It=Endpoints.CreateIterator();It;++It)
        {
            auto* Owner=It.Key().Get();
            if (Owner && Owner->PlayerState && It.Value().IsValid() && Owner->GetWorld()==W &&
                (Owner->IsLocalController() || Admits(Owner->PlayerState->GetUniqueId()))) continue;
            if (It.Value().IsValid()) It.Value()->Destroy();
            It.RemoveCurrent();
        }
    }
    for(TActorIterator<ASquadVoice> It(W);It;++It)
        if(It->GetOwner()==PC) { Mine=*It;break; }
    Audio->Bind(PC,Mine);
}
