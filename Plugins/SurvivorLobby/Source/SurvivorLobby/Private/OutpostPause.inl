// Mission menus change only local input and capture. The world keeps ticking.
void FOutpostAudio::ShowPause(bool Confirm)
{
    if(!Local.IsValid() || Lobby() || !App.IsValid()) return;
    auto* View=Local->GetWorld()->GetGameViewport();
    if(!View) return;
    Stop();
    Local->FlushPressedKeys();
    if(Panel)
    {
        if(MenuPage==EPage::Settings) Save();
        RemovePanel(View);
    }
    MenuPage=Confirm?EPage::Confirm:EPage::Pause;
    using namespace Outpost;
    using C=FLinearColor;
    const C Paper(.94f,.87f,.78f),Muted(.59f,.56f,.53f),Red(.89f,.038f,.017f),Amber(1,.54f,.26f);
    const auto* White=FCoreStyle::Get().GetBrush("WhiteBrush");
    auto Canvas=SNew(SConstraintCanvas);
    auto At=[Canvas](float X,float Y,float W,float H,TSharedRef<SWidget> Item)
    {
        Canvas->AddSlot().Offset(FMargin(X,Y,W,H)).Alignment(FVector2D::ZeroVector)[Item];
    };
    auto Block=[White](C Tint)
    {
        return SNew(SBorder).BorderImage(White).BorderBackgroundColor(Tint).Padding(0);
    };
    auto Text=[](FString Value,int Size,C Tint,bool Bold=true)
    {
        return SNew(STextBlock).Text(FText::FromString(Value)).ColorAndOpacity(Tint)
            .Font(Bold?Heading(Size):FCoreStyle::GetDefaultFontStyle("Regular",Size));
    };
    auto Action=[&](const TCHAR* Caption,bool Primary,TFunction<void()> Click)
    {
        return SNew(SEmber,Primary,EFace::Action)
            .ButtonStyle(&FCoreStyle::Get().GetWidgetStyle<FButtonStyle>("NoBorder"))
            .HAlign(HAlign_Center).VAlign(VAlign_Center)
            .OnClicked_Lambda([Click=MoveTemp(Click)](){Click();return FReply::Handled();})
            [Text(Caption,18,Paper)];
    };
    const bool Host=Local->GetNetMode()==NM_ListenServer;
    const float X=Confirm?310.f:56.f, Span=Confirm?660.f:1168.f;
    if(Confirm)
    {
        At(274,104,732,512,Block(C(.18f,.115f,.092f)));
        At(275,105,730,510,Block(C(.005f,.005f,.007f)));
        At(275,105,730,5,Block(Red));
        At(X,136,Span,32,Text(TEXT("L A Z A R U S    /    PARISH OUTPOST"),14,Muted));
        At(X,171,Span,62,Text(TEXT("LEAVE GAME?"),32,Paper));
        At(X,239,Span,1,Block(C(.24f,.085f,.067f)));
        At(X,257,Span-172,38,Text(App->MissionLabel(),18,Paper));
        At(X+Span-12,181,7,25,Block(Red));
        At(X+Span-12,211,7,7,Block(Red));
    }
    else
    {
        At(X,28,260,60,Text(TEXT("L A Z A R U S"),28,Paper));
        At(X+216,36,300,36,Text(TEXT("/   PARISH OUTPOST"),16,Muted));
        At(X+Span-540,36,330,36,SNew(STextBlock).Justification(ETextJustify::Right)
            .Font(Heading(16)).ColorAndOpacity(Amber).Text(FText::FromString(App->MissionLabel())));
        At(X,177,5,50,Block(Red));
        At(X+22,166,430,80,Text(TEXT("MISSION MENU"),40,Paper));
    }
    At(X+Span-190,Confirm?259:36,190,32,SNew(STextBlock).Justification(ETextJustify::Right)
        .Font(Heading(15)).ColorAndOpacity(Amber).Text_Lambda([this](){
            if(!Local.IsValid()) return FText::GetEmpty();
            const int32 T=FMath::Max(0,FMath::FloorToInt(Local->GetWorld()->GetTimeSeconds()));
            return FText::FromString(FString::Printf(TEXT("IN LEVEL    %02d:%02d"),T/60,T%60));
        }));
    TSharedPtr<SWidget> Safe;
    if(Confirm)
    {
        At(X,308,Span,38,Text(Host?TEXT("You are hosting. Leaving ends this mission for the whole squad."):
            TEXT("You will leave the squad. The host and other players can continue."),14,Amber,false));
        At(X,362,Span,26,Text(TEXT("THIS RUN"),13,Muted));
        At(X,390,Span,34,Text(TEXT("Leaving does not extract loot or save mission progress."),14,Paper,false));
        At(X,429,Span,32,Text(TEXT("Your saved settings are kept."),14,Muted,false));
        Safe=Action(TEXT("CANCEL"),false,[this](){ShowPause();});
        At(X,487,Span*.48f,60,Safe.ToSharedRef());
        At(X+Span*.52f,487,Span*.48f,60,Action(Host?TEXT("LEAVE AND END MISSION"):TEXT("LEAVE MISSION"),true,[this](){
            if(MenuPage!=EPage::Confirm || !Panel || !App.IsValid() || !Local.IsValid()) return;
            Save();
            App->LeaveMission(Local.Get());
        }));
    }
    else
    {
        At(X,244,450,38,Text(TEXT("The mission is still running."),15,Paper,false));
        Safe=Action(TEXT("RESUME"),true,[this](){Close();});
        At(X,309,380,62,Safe.ToSharedRef());
        At(X,381,380,62,Action(TEXT("SETTINGS"),false,[this](){
            if(!Local.IsValid()) return;
            RemovePanel(Local->GetWorld()->GetGameViewport());
            Open();
        }));
        At(X,453,380,62,Action(TEXT("LEAVE GAME"),false,[this](){ShowPause(true);}));
    }
    const float Footer=Confirm?562.f:655.f;
    At(X,Footer,60,34,SNew(SKeycap,FString(TEXT("Esc"))));
    At(X+72,Footer+6,Span-80,30,Text(Confirm?TEXT("Return to menu"):TEXT("Return to mission"),12,Muted,false));
    At(X+Span-119,Footer-4,36,41,SNew(SKeycap,FString(TEXT("LMB"))));
    At(X+Span-72,Footer+6,72,30,Text(TEXT("Select"),12,Muted,false));

    auto Screen=SNew(SOverlay);
    Screen->AddSlot()[Block(C(.002f,.003f,.005f,Confirm?.73f:.33f))];
    if(!Confirm)
    {
        // Full-bleed rails and a shaded action area leave the live view visible.
        auto Rails=SNew(SConstraintCanvas);
        auto Shade=[Rails,Block](float L,float T,float R,float B,C Tint)
        {
            Rails->AddSlot().Anchors(FAnchors(L,T,R,B)).Offset(FMargin(0)).Alignment(FVector2D::ZeroVector)[Block(Tint)];
        };
        Shade(0,0,.37f,1,C(.003f,.004f,.006f,.63f));
        Shade(0,0,1,.14f,C(.003f,.003f,.005f,.89f));
        Shade(0,.14f,1,.143f,C(.48f,.021f,.012f));
        Shade(0,.87f,1,1,C(.003f,.003f,.005f,.88f));
        Shade(0,.868f,1,.87f,C(.18f,.09f,.075f));
        Screen->AddSlot()[Rails];
    }
    Screen->AddSlot()[SNew(SScaleBox).Stretch(EStretch::ScaleToFit)
        [SNew(SBox).WidthOverride(1280).HeightOverride(720)[Canvas]]];
    Panel=Screen;
    if(Indicator) Indicator->SetVisibility(EVisibility::Collapsed);
    View->AddViewportWidgetContent(Panel.ToSharedRef(),500);
    Local->SetShowMouseCursor(true);
    Local->SetInputMode(FInputModeUIOnly().SetWidgetToFocus(Safe));
}
