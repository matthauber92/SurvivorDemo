#include "SquadVoice.h"
#include "SurvivorLobby.h"
#include "Widgets/Layout/SScaleBox.h"
#include "OutpostSignals.h"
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
    TSharedPtr<SWidget> Panel, Indicator, Signals;
    TMap<TWeakObjectPtr<APlayerState>,FStream> Streams;
    EMic Mode = EMic::Hold;
    bool Armed=false, Held=false, Recording=false, Draining=false, Fault=false;
    bool Overlay=false;
    float Master=1, Volume=.8f, InitialMaster=1, InitialFPS=0;
    int32 Cap=0;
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
        }
        int32 Saved=1;
        GConfig->GetInt(*Section,TEXT("Mic"),Saved,GGameUserSettingsIni);
        Mode=EMic(FMath::Clamp(Saved,0,2));
        GConfig->GetFloat(*Section,TEXT("Voice"),Volume,GGameUserSettingsIni);
        Volume=FMath::Clamp(Volume,0.f,1.f);
        InitialMaster=FApp::GetVolumeMultiplier();
        InitialFPS=GEngine->GetMaxFPS();
        Master=InitialMaster;
        GConfig->GetFloat(*Section,TEXT("Master"),Master,GGameUserSettingsIni);
        Master=FMath::Clamp(Master,0.f,1.f);
        FApp::SetVolumeMultiplier(Master);
        GConfig->GetInt(*Section,TEXT("FrameLimit"),Cap,GGameUserSettingsIni);
        if (Cap==60 || Cap==90 || Cap==120) GEngine->SetMaxFPS(Cap);
        else Cap=0;
        FSlateApplication::Get().RegisterInputPreProcessor(AsShared(),0);
    }
    void Save()
    {
        GConfig->SetInt(*Section,TEXT("Mic"),int32(Mode),GGameUserSettingsIni);
        GConfig->SetFloat(*Section,TEXT("Voice"),Volume,GGameUserSettingsIni);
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
    void Detach()
    {
        Stop();
        ClearStreams();
        if (auto* View=App.IsValid()?App->GetGameInstance()->GetGameViewportClient():nullptr)
        {
            if (Panel) View->RemoveViewportWidgetContent(Panel.ToSharedRef());
            if (Signals) View->RemoveViewportWidgetContent(Signals.ToSharedRef());
            if (Indicator) View->RemoveViewportWidgetContent(Indicator.ToSharedRef());
        }
        Panel.Reset();
        Signals.Reset();
        Indicator.Reset();
        Link.Reset();
        Local.Reset();
    }
    void Shutdown()
    {
        Detach();
        OverlayEvent.Unregister();
        if (FSlateApplication::IsInitialized()) FSlateApplication::Get().UnregisterInputPreProcessor(AsShared());
        FApp::SetVolumeMultiplier(InitialMaster);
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
            Mode==EMic::Off || Volume<=0 || Data.IsEmpty() || Data.Num()>MaxFrame || Gain<=0) return;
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
        S.Player->SetVolumeMultiplier(Gain*Volume);
        if (!S.Player->IsPlaying()) S.Player->Play();
        if (!Panel && !Overlay && Audible(PCM,Size,Gain*Volume*Master)) S.Voiced=S.Last;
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
            !Speaker->IsInactive() && S->Gain*Volume*Master>0 && Now-S->Voiced<SpeechTail &&
            (Lobby() || VoiceGain(false,Local->GetPawn()->GetDistanceTo(Speaker->GetPawn()))>0);
    }

    void Tick(float, FSlateApplication&, TSharedRef<ICursor>) override
    {
        const double Now=FPlatformTime::Seconds();
        if (!Local.IsValid() && Indicator) Detach();
        Capture(Now);
        for (auto It=Streams.CreateIterator();It;++It)
        {
            auto& S=It.Value();
            auto* Speaker=It.Key().Get();
            if (Panel || Overlay || Volume<=0 || Master<=0 || (!Lobby() && Local.IsValid() && Local->bShowMouseCursor))
                S.Voiced=-1;
            if (!Speaker || !S.Player.IsValid() || Now-S.Last>.45 || !Local.IsValid() ||
                !Local->GetPawn() || !Speaker->GetPawn() || !Link.IsValid() ||
                (!Lobby() && Local->GetPawn()->GetDistanceTo(Speaker->GetPawn())>=2500))
            {
                S.Stop();
                It.RemoveCurrent();
            }
            else S.Player->SetVolumeMultiplier(S.Gain*Volume);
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

    void Bind(APlayerController* PC, ASquadVoice* Endpoint)
    {
        if (Local.Get()!=PC)
        {
            Detach();
            if (!PC || !PC->GetWorld()->GetGameViewport()) return;
            Local=PC;
            Signals=SNew(SScaleBox).Stretch(EStretch::ScaleToFit).Visibility(EVisibility::HitTestInvisible)
                [ SNew(SOutpostSignals,PC) ];
            PC->GetWorld()->GetGameViewport()->AddViewportWidgetContent(Signals.ToSharedRef(),202);
            Indicator=SNew(SScaleBox).Stretch(EStretch::ScaleToFit).Visibility(EVisibility::HitTestInvisible)
                [ SNew(SBox).WidthOverride(1280).HeightOverride(720).Visibility(EVisibility::HitTestInvisible).HAlign(HAlign_Center)
                .VAlign(Lobby()?VAlign_Bottom:VAlign_Top)
                .Padding(Lobby()?FMargin(0,0,220,38):FMargin(0,12,0,0))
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
        if (Panel) { Close(); return true; }
        // Inventory, loot and other cursor owners get first use of Escape.
        if (Lobby() || Local->bShowMouseCursor || Local->IsPaused() || !Local->GetPawn()) return false;
        Open();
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
        Local->GetWorld()->GetGameViewport()->RemoveViewportWidgetContent(Panel.ToSharedRef());
        Panel.Reset();
        Local->SetShowMouseCursor(Lobby());
        if (Lobby()) Local->SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
        else Local->SetInputMode(FInputModeGameOnly().SetConsumeCaptureMouseDown(false));
        FSlateApplication::Get().SetAllUserFocusToGameViewport();
    }
    void Open()
    {
        if (Panel || !Local.IsValid()) return;
        Stop();
        Local->FlushPressedKeys();
        const auto* White=FCoreStyle::Get().GetBrush("WhiteBrush");
        const FLinearColor Gold(.95f,.64f,.34f);
        auto Body=SNew(SVerticalBox);
        auto Row=[Body](TSharedRef<SWidget> Item,float Pad=9)
        {
            Body->AddSlot().AutoHeight().Padding(0,Pad,0,0)[Item];
        };
        auto Label=[](const TCHAR* Text,int Size,FLinearColor Color)
        {
            return SNew(STextBlock).Text(FText::FromString(Text)).Font(FCoreStyle::GetDefaultFontStyle("Bold",Size)).ColorAndOpacity(Color);
        };
        Row(Label(TEXT("L A Z A R U S     /     SETTINGS"),18,Gold),0);
        Row(Label(Lobby()?TEXT("SQUAD VOICE    /    Whole lobby"):TEXT("PROXIMITY VOICE    /    Up to 25 m"),11,FLinearColor::White),16);
        auto Modes=SNew(SHorizontalBox);
        for (int32 I=0;I<3;++I)
        {
            EMic M=EMic(I);
            Modes->AddSlot().Padding(1,0)[
                SNew(SButton).HAlign(HAlign_Center).ContentPadding(FMargin(5,9))
                .IsEnabled_Lambda([this,I](){return !I || Steam();})
                .ButtonColorAndOpacity_Lambda([this,M](){return Mode==M ? FLinearColor(.68f,.046f,.03f) : FLinearColor(.095f,.081f,.08f);})
                .OnClicked_Lambda([this,M](){
                    Stop();
                    Fault=false;
                    Mode=M;
                    Armed=M==EMic::Open;
                    if (Mode==EMic::Off) ClearStreams();
                    Save();
                    return FReply::Handled();
                })
                [ Label(I==0?TEXT("OFF"):I==1?TEXT("HOLD  F6"):TEXT("OPEN MIC"),11,FLinearColor::White) ]
            ];
        }
        Row(Modes);
        Row(SNew(STextBlock).ColorAndOpacity(Gold).AutoWrapText(true).Text_Lambda([this](){
            return FText::FromString(!Steam()?TEXT("Voice needs Steam. Launch Steam Host or Guest."):
                Mode==EMic::Off?TEXT("Voice input and playback are off."):
                Mode==EMic::Hold?TEXT("Hold F6 to transmit. Release to mute."):
                Armed?TEXT("Microphone goes live on resume. Menus mute it."):
                TEXT("Select Open Mic again to enable it for this session."));
        }));
        auto Level=[this,&Row](const TCHAR* Title,float* Value,bool Voice)
        {
            Row(SNew(STextBlock).Text_Lambda([Title,Value](){return FText::FromString(FString::Printf(TEXT("%s     %d%%"),Title,FMath::RoundToInt(*Value*100)));}),13);
            Row(SNew(SSlider).IsEnabled_Lambda([this,Voice](){return !Voice || (Steam() && Mode!=EMic::Off);})
                .Value_Lambda([Value](){return *Value;})
                .SliderBarColor(FLinearColor(.51f,.16f,.10f))
                .OnValueChanged_Lambda([this,Value,Voice](float V){
                    *Value=V;
                    if(!Voice) FApp::SetVolumeMultiplier(V);
                }),3);
        };
        Level(TEXT("VOICE VOLUME"),&Volume,true);
        Level(TEXT("MASTER VOLUME"),&Master,false);
        Row(SNew(SButton).ContentPadding(FMargin(10,7)).ButtonColorAndOpacity(FLinearColor(.09f,.078f,.075f))
            .OnClicked_Lambda([this](){
                Cap=Cap==0?60:Cap==60?90:Cap==90?120:0;
                GEngine->SetMaxFPS(Cap?float(Cap):InitialFPS);
                Save();
                return FReply::Handled();
            })[SNew(STextBlock).Text_Lambda([this](){return FText::FromString(Cap?FString::Printf(TEXT("FRAME LIMIT     %d FPS     >"),Cap):FString(TEXT("FRAME LIMIT     DEFAULT     >")));})]);
        Row(SNew(SButton).HAlign(HAlign_Center).ContentPadding(FMargin(8,10)).ButtonColorAndOpacity(FLinearColor(.68f,.046f,.03f))
            .OnClicked_Lambda([this](){Close();return FReply::Handled();})
            [Label(Lobby()?TEXT("BACK TO LOBBY    [ESC]"):TEXT("RESUME    [ESC]"),12,FLinearColor::White)],16);
        Panel=SNew(SBorder).BorderImage(White).BorderBackgroundColor(FLinearColor(0,0,0,.69f))
            .HAlign(HAlign_Center).VAlign(VAlign_Center)
            [
                SNew(SBox).WidthOverride(460)
                [SNew(SBorder).BorderImage(White).BorderBackgroundColor(FLinearColor(.019f,.016f,.017f)).Padding(24)[Body]]
            ];
        Local->GetWorld()->GetGameViewport()->AddViewportWidgetContent(Panel.ToSharedRef(),500);
        Local->SetShowMouseCursor(true);
        Local->SetInputMode(FInputModeUIOnly());
    }
};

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
void USurvivorLobby::OpenSettings() { if(Audio) Audio->Open(); }

void USurvivorLobby::VoiceTick(UWorld* W,ELevelTick,float)
{
    if (!Audio || !W || W!=GetWorld()) return;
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
