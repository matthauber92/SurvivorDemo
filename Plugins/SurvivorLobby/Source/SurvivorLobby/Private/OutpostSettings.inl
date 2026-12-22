// Implementation of the shared local audio/input processor's full-screen menu.
void FOutpostAudio::Open(TSharedPtr<SBox> BodyHost)
{
    if(Panel || !Local.IsValid() || Lobby()!=BodyHost.IsValid()) return;
    MenuPage=EPage::Settings;
    const bool Embedded=BodyHost.IsValid();
    Stop();
    Local->FlushPressedKeys();
    Tab=0;
    using namespace Outpost;
    using C=FLinearColor;
    const C Ivory(.94f,.88f,.79f),Muted(.56f,.52f,.48f),Warm(.95f,.49f,.29f);
    auto Root=SNew(SConstraintCanvas);
    auto Place=[Root](float X,float Y,float W,float H,TSharedRef<SWidget> Item)
    {
        Root->AddSlot().Offset(FMargin(X,Y,W,H)).Alignment(FVector2D::ZeroVector)[Item];
    };
    auto Fill=[](C Color)
    {
        return SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(Color).Padding(0);
    };
    auto Title=[Ivory](const TCHAR* Text,int Size)
    {
        return SNew(STextBlock).Font(Heading(Size)).Text(FText::FromString(Text)).ColorAndOpacity(Ivory);
    };
    auto Note=[Muted](const TCHAR* Text)
    {
        return SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Regular",12)).Text(FText::FromString(Text)).ColorAndOpacity(Muted);
    };
    const float NavigationHeight=Embedded?55.f:78.f;
    Place(0,0,1280,NavigationHeight,Fill(C(.002f,.002f,.003f)));
    Place(0,NavigationHeight-1,1280,1,Fill(C(.19f,.045f,.029f)));
    if(!Embedded) Place(47,16,479,48,Title(TEXT("L A Z A R U S    /    SETTINGS"),23));
    const TCHAR* Tabs[]={TEXT("GRAPHICS"),TEXT("AUDIO"),TEXT("CONTROLS")};
    for(int I=0;I<3;++I)
    {
        auto Active=TAttribute<bool>::CreateLambda([this,I](){return Tab==I;});
        Place((Embedded?48:557)+I*227,4,221,NavigationHeight-5,SNew(SEmber,Active,EFace::Tab)
            .ButtonStyle(&FCoreStyle::Get().GetWidgetStyle<FButtonStyle>("NoBorder")).HAlign(HAlign_Center).VAlign(VAlign_Center)
            .OnClicked_Lambda([this,I](){Tab=I;return FReply::Handled();})[Title(Tabs[I],17)]);
    }
    auto Pages=SNew(SWidgetSwitcher).WidgetIndex_Lambda([this](){return Tab;});
    Place(48,Embedded?68:106,1184,Embedded?500:515,Pages);
    auto Page=[&](const TCHAR* HeadingText,const TCHAR* Description)
    {
        auto Body=SNew(SVerticalBox);
        Pages->AddSlot()[SNew(SScrollBox)+SScrollBox::Slot()[Body]];
        Body->AddSlot().AutoHeight().Padding(0,0,0,19)
        [SNew(SHorizontalBox)
            +SHorizontalBox::Slot().AutoWidth().Padding(0,0,22,0)[Title(HeadingText,23)]
            +SHorizontalBox::Slot().VAlign(VAlign_Center)[Note(Description)]];
        return Body;
    };
    auto Row=[&](TSharedRef<SVerticalBox> Body,const TCHAR* Text,const TCHAR* Hint,TSharedRef<SWidget> Control)
    {
        Body->AddSlot().AutoHeight().Padding(0,0,0,6)
        [SNew(SBox).HeightOverride(64)[SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(C(.012f,.011f,.012f)).Padding(0)
            [SNew(SHorizontalBox)
                +SHorizontalBox::Slot().AutoWidth()[SNew(SBox).WidthOverride(3)[Fill(C(.35f,.032f,.019f))]]
                +SHorizontalBox::Slot().AutoWidth().Padding(18,0,0,0).VAlign(VAlign_Center)
                [SNew(SBox).WidthOverride(394)[SNew(SVerticalBox)
                    +SVerticalBox::Slot().AutoHeight()[Title(Text,16)]
                    +SVerticalBox::Slot().AutoHeight()[Note(Hint)]]]
                +SHorizontalBox::Slot().Padding(0,10,13,10)[Control]]]];
    };
    auto Choice=[&](TSharedRef<SHorizontalBox> Group,const TCHAR* Name,TFunction<bool()> IsCurrent,
                    TFunction<void()> Select,TAttribute<bool> Enabled=true)
    {
        auto Active=TAttribute<bool>::CreateLambda(MoveTemp(IsCurrent));
        Group->AddSlot().Padding(3,0)[SNew(SEmber,Active,EFace::Action)
            .ButtonStyle(&FCoreStyle::Get().GetWidgetStyle<FButtonStyle>("NoBorder")).HAlign(HAlign_Center).VAlign(VAlign_Center)
            .IsEnabled(Enabled).OnClicked_Lambda([Select=MoveTemp(Select)](){Select();return FReply::Handled();})
            [Title(Name,14)]];
    };
    auto Graphics=Page(TEXT("GRAPHICS"),TEXT("Local quality settings   /   Changes take effect immediately"));
    auto Rates=SNew(SHorizontalBox);
    for(int FPS:{0,60,90,120})
    {
        const FString Name=FPS?FString::Printf(TEXT("%d FPS"),FPS):FString(TEXT("DEFAULT"));
        Choice(Rates,*Name,[this,FPS](){return Cap==FPS;},[this,FPS](){
            Cap=FPS;
            GEngine->SetMaxFPS(Cap?float(Cap):InitialFPS);
            Save();
        });
    }
    Row(Graphics,TEXT("FRAME LIMIT"),TEXT("Maximum frames per second"),Rates);
    for(const auto Option:Options)
    {
        auto Levels=SNew(SHorizontalBox);
        const TCHAR* Names[]={TEXT("LOW"),TEXT("MEDIUM"),TEXT("HIGH"),TEXT("EPIC")};
        for(int I=0;I<4;++I)
            Choice(Levels,Names[I],[Option,I](){return Scalability::GetQualityLevels().*Option.Field==I;},[this,Option,I](){
                auto Current=Scalability::GetQualityLevels();
                Current.*Option.Field=I;
                Scalability::SetQualityLevels(Current);
                GConfig->SetInt(*Section,Option.Key,I,GGameUserSettingsIni);
                Save();
            });
        Row(Graphics,Option.Label,Option.Hint,Levels);
    }
    auto AudioPage=Page(TEXT("AUDIO"),TEXT("Squad radio in the lobby   /   Proximity voice in missions up to 25 m"));
    auto Slider=[&](const TCHAR* Name,const TCHAR* Hint,float* Value)
    {
        Row(AudioPage,Name,Hint,SNew(SHorizontalBox)
            +SHorizontalBox::Slot().Padding(12,0,20,0).VAlign(VAlign_Center)
            [ SNew(SSlider).StepSize(.01f).Value_Lambda([Value](){return *Value;})
                .SliderBarColor(C(.49f,.036f,.023f)).SliderHandleColor(Ivory)
                .OnValueChanged_Lambda([this,Value](float V){*Value=V;if(Value==&Master) FApp::SetVolumeMultiplier(V);})
                .OnMouseCaptureEnd_Lambda([this](){Save();}) ]
            +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
            [SNew(SBox).WidthOverride(80)[SNew(STextBlock).Font(Heading(16)).Text_Lambda([Value](){
                return FText::FromString(FString::Printf(TEXT("%d%%"),FMath::RoundToInt(*Value*100)));})]]);
    };
    Slider(TEXT("MASTER VOLUME"),TEXT("All game sound and incoming voice"),&Master);
    Slider(TEXT("LOBBY VOICE"),TEXT("Incoming squad voice before deployment"),&LobbyVolume);
    Slider(TEXT("PROXIMITY VOICE"),TEXT("Incoming nearby players during a mission"),&Volume);
    auto Modes=SNew(SHorizontalBox);
    for(int I=0;I<3;++I)
    {
        const EMic M=EMic(I);
        Choice(Modes,I==0?TEXT("OFF"):I==1?TEXT("PUSH TO TALK  /  F6"):TEXT("OPEN MIC"),
            [this,M](){return Mode==M;},[this,M](){
                Stop();
                Fault=false;
                Mode=M;
                Armed=M==EMic::Open;
                if(Mode==EMic::Off) ClearStreams();
                Save();
            },TAttribute<bool>::CreateLambda([this,I](){return !I || Steam();}));
    }
    Row(AudioPage,TEXT("VOICE CHAT"),TEXT("Microphone muted while settings are open"),Modes);
    AudioPage->AddSlot().AutoHeight().Padding(20,14)
    [SNew(STextBlock).ColorAndOpacity(Warm).Font(FCoreStyle::GetDefaultFontStyle("Regular",13)).Text_Lambda([this](){
        return FText::FromString(!Steam()?TEXT("Steam unavailable. Launch Steam Host or Guest to use voice chat."):
            Mode==EMic::Off?TEXT("Voice input and playback are off."):
            Mode==EMic::Hold?TEXT("Hold F6 to talk. Release to mute."):
            Armed?TEXT("Microphone goes live after leaving menus."):
            TEXT("Select Open Mic again to enable it for this session."));
    })];
    auto Controls=Page(TEXT("CONTROLS"),TEXT("Default keyboard and mouse bindings   /   Read only"));
    auto Columns=SNew(SHorizontalBox);
    Controls->AddSlot().AutoHeight()[Columns];
    auto Column=[&](const TCHAR* Text)
    {
        auto Body=SNew(SVerticalBox);
        Columns->AddSlot().Padding(0,0,16,0)[Body];
        Body->AddSlot().AutoHeight().Padding(0,0,0,4)[SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(C(.075f,.012f,.009f)).Padding(0)
            [SNew(SBox).Padding(14,7)[Title(Text,15)]]];
        return Body;
    };
    auto Binding=[&](TSharedRef<SVerticalBox> Body,const TCHAR* Text,std::initializer_list<const TCHAR*> Codes)
    {
        auto Keys=SNew(SHorizontalBox);
        for(const TCHAR* Code:Codes)
            Keys->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(3,0)[SNew(SKeycap,FString(Code))];
        Body->AddSlot().AutoHeight().Padding(0,0,0,3)[SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(C(.013f,.013f,.014f)).Padding(0)
            [SNew(SBox).HeightOverride(51).Padding(14,0)[SNew(SHorizontalBox)
                +SHorizontalBox::Slot().VAlign(VAlign_Center)[Note(Text)]
                +SHorizontalBox::Slot().AutoWidth()[Keys]]]];
    };
    auto Play=Column(TEXT("SURVIVOR"));
    Binding(Play,TEXT("Move"),{TEXT("W"),TEXT("A"),TEXT("S"),TEXT("D")});
    Binding(Play,TEXT("Interact / search"),{TEXT("E")});
    Binding(Play,TEXT("Revive / equip pack  (hold)"),{TEXT("E")});
    Binding(Play,TEXT("Inventory"),{TEXT("I")});
    Binding(Play,TEXT("Loot  /  tap or hold RMB"),{TEXT("RMB")});
    auto Combat=Column(TEXT("EQUIPMENT"));
    Binding(Combat,TEXT("Primary"),{TEXT("1")});
    Binding(Combat,TEXT("Secondary"),{TEXT("2")});
    Binding(Combat,TEXT("Sidearm"),{TEXT("3")});
    Binding(Combat,TEXT("Equip Melee"),{TEXT("4")});
    Binding(Combat,TEXT("Aim  /  RMB"),{TEXT("RMB")});
    Binding(Combat,TEXT("Fire  /  LMB"),{TEXT("LMB")});
    Binding(Combat,TEXT("Reload"),{TEXT("R")});
    auto Squad=Column(TEXT("SQUAD  /  MENUS"));
    Binding(Squad,TEXT("Push to talk  (hold)"),{TEXT("F6")});
    Binding(Squad,TEXT("Friends in lobby"),{TEXT("F9")});
    Binding(Squad,TEXT("Toggle ready in squad"),{TEXT("R")});
    Binding(Squad,TEXT("Start  /  Enter  (host)"),{TEXT("Enter")});
    Binding(Squad,TEXT("Pause menu / back"),{TEXT("Esc")});
    const float Footer=Embedded?576.f:639.f;
    Place(0,Footer,1280,81,Fill(C(.002f,.002f,.003f)));
    Place(0,Footer,1280,1,Fill(C(.21f,.055f,.03f)));
    Place(48,Footer+17,256,48,SNew(SEmber,true,EFace::Action)
        .ButtonStyle(&FCoreStyle::Get().GetWidgetStyle<FButtonStyle>("NoBorder")).HAlign(HAlign_Center).VAlign(VAlign_Center)
        .OnClicked_Lambda([this](){Back();return FReply::Handled();})
        [Title(Lobby()?TEXT("ESC    /    BACK TO LOBBY"):TEXT("ESC    /    BACK TO PAUSE"),15)]);
    Place(344,Footer+31,800,24,Note(Lobby()?TEXT("Preferences save locally."):TEXT("The mission continues while settings are open.")));
    if(Embedded)
    {
        EmbeddedBody=BodyHost;
        Panel=SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush"))
            .BorderBackgroundColor(C(.005f,.005f,.006f)).Padding(0)[Root];
        BodyHost->SetContent(Panel.ToSharedRef());
    }
    else
    {
        Panel=SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(C(.005f,.005f,.006f)).Padding(0)
            [SNew(SScaleBox).Stretch(EStretch::ScaleToFit)
                [SNew(SBox).WidthOverride(1280).HeightOverride(720)[Root]]];
        Local->GetWorld()->GetGameViewport()->AddViewportWidgetContent(Panel.ToSharedRef(),500);
    }
    if(Indicator) Indicator->SetVisibility(EVisibility::Collapsed);
    Local->SetShowMouseCursor(true);
    Local->SetInputMode(FInputModeUIOnly());
}
