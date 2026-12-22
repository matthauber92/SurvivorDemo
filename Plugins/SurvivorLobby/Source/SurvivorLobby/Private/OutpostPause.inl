#include "GameFramework/GameStateBase.h"
#include "ImageUtils.h"

namespace Outpost
{
    enum class EMark { Resume, Settings, Objectives, Squad, Leave };

    class SMenuMark : public SLeafWidget
    {
        EMark Mark;
    public:
        SLATE_BEGIN_ARGS(SMenuMark) {} SLATE_END_ARGS()
        void Construct(const FArguments&, EMark Value) { Mark=Value; }
        FVector2D ComputeDesiredSize(float) const override { return FVector2D(32,32); }
        int32 OnPaint(const FPaintArgs&,const FGeometry& G,const FSlateRect&,FSlateWindowElementList& List,
            int32 Z,const FWidgetStyle&,bool Enabled) const override
        {
            using V=FVector2f;
            const FLinearColor Ink=Enabled?FLinearColor(.87f,.83f,.8f):FLinearColor(.22f,.22f,.23f);
            auto Stroke=[&](TArray<V> P,float Width=2.6f)
            {
                FSlateDrawElement::MakeLines(List,Z,G.ToPaintGeometry(),MoveTemp(P),ESlateDrawEffect::None,Ink,true,Width);
            };
            auto Circle=[&](float X,float Y,float R,float Width)
            {
                TArray<V> P;
                for(int I=0;I<=24;++I)
                {
                    const float A=I*UE_PI/12;
                    P.Emplace(X+R*FMath::Cos(A),Y+R*FMath::Sin(A));
                }
                Stroke(MoveTemp(P),Width);
            };
            switch(Mark)
            {
            case EMark::Resume: Stroke({{7,4},{27,16},{7,28},{7,4}},3); break;
            case EMark::Settings:
                Circle(16,16,8.f,4.5f);
                for(int I=0;I<8;++I)
                {
                    const V D(FMath::Cos(I*UE_PI/4),FMath::Sin(I*UE_PI/4));
                    Stroke({V(16,16)+D*9.f,V(16,16)+D*14.5f},4);
                }
                break;
            case EMark::Objectives:
                Circle(16,16,11,2.5f);
                for(V D:{V(1,0),V(-1,0),V(0,-1),V(0,1)})
                    Stroke({V(16,16)+D*8.f,V(16,16)+D*16.f});
                Circle(16,16,1,2);
                break;
            case EMark::Squad:
                for(float X:{6.f,26.f})
                {
                    Circle(X,12,1.9f,3.6f);
                    Stroke({{X-4,24},{X-4,21},{X,19},{X+4,21},{X+4,24}},3);
                }
                Circle(16,9,2.5f,5);
                Stroke({{10,27},{10,22},{16,19},{22,22},{22,27}},5);
                break;
            case EMark::Leave:
                Stroke({{19,10},{19,4},{5,4},{5,28},{19,28},{19,22}});
                Stroke({{12,16},{29,16}});
                Stroke({{23,10},{29,16},{23,22}});
                break;
            }
            return Z;
        }
    };

    // Keep the image and its resource alive exactly as long as the open page.
    class SMissionArt : public SCompoundWidget
    {
        TStrongObjectPtr<UTexture2D> Texture;
        FSlateBrush Art;
    public:
        SLATE_BEGIN_ARGS(SMissionArt) {} SLATE_END_ARGS()
        void Construct(const FArguments&,const FString& Package)
        {
            const FString Path=FPaths::ProjectPluginsDir()/TEXT("SurvivorLobby/Resources")/
                (FPaths::GetCleanFilename(Package)+TEXT(".png"));
            if(!FPaths::FileExists(Path)) return;
            Texture.Reset(FImageUtils::ImportFileAsTexture2D(Path));
            if(!Texture.IsValid()) return;
            Art.SetResourceObject(Texture.Get());
            Art.DrawAs=ESlateBrushDrawType::Image;
            Art.ImageSize=FVector2f(Texture->GetSizeX(),Texture->GetSizeY());
            ChildSlot[SNew(SScaleBox).Stretch(EStretch::ScaleToFill).Clipping(EWidgetClipping::ClipToBounds)
                [SNew(SImage).Image(&Art)]];
        }
    };
}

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
        auto MissionSection=[&](float Left,float Top,const TCHAR* Title)
        {
            At(Left,Top+4,5,20,Block(Red));
            At(Left+16,Top,270,32,Text(Title,17,Paper));
        };
        const C Line(.105f,.097f,.094f), PanelInk(.006f,.008f,.011f,.86f);
        At(X+5,77,56,66,Text(TEXT("//"),38,Red));
        At(X+50,77,320,66,Text(TEXT("P A U S E D"),38,Paper));

        At(394,110,828,476,Block(C(.18f,.16f,.15f,.45f)));
        At(395,111,826,474,Block(PanelInk));
        MissionSection(428,138,TEXT("CURRENT MISSION"));
        At(428,173,430,62,Text(App->MissionLabel(),31,Paper));
        At(428,225,440,40,Text(TEXT("The mission is still running."),15,Muted,false));
        At(861,130,334,119,SNew(SMissionArt,Local->GetWorld()->GetOutermost()->GetName()));
        At(428,265,766,1,Block(Line));
        MissionSection(428,285,TEXT("SQUAD"));
        MissionSection(897,285,TEXT("SESSION"));
        At(872,286,1,163,Block(Line));

        auto Squad=[this]()
        {
            TArray<APlayerState*,TInlineAllocator<3>> Members;
            if(Local.IsValid())
                if(const auto* State=Local->GetWorld()->GetGameState())
                    for(APlayerState* PS:State->PlayerArray)
                        if(IsValid(PS) && !PS->IsOnlyASpectator() && !PS->IsABot()) Members.Add(PS);
            return Members;
        };
        for(int I=0;I<3;++I)
        {
            const float Y=322+44*I;
            At(428,Y,414,41,Block(C(.002f,.003f,.004f,.46f)));
            At(442,Y+8,45,29,Text(FString::Printf(TEXT("0%d"),I+1),15,Muted));
            At(484,Y+7,334,32,SNew(STextBlock).Font(FCoreStyle::GetDefaultFontStyle("Regular",15))
                .OverflowPolicy(ETextOverflowPolicy::Ellipsis).Clipping(EWidgetClipping::ClipToBounds)
                .ColorAndOpacity_Lambda([Squad,I,Paper]()->FSlateColor{
                    return Squad().IsValidIndex(I)?Paper:C(.31f,.305f,.30f);
                })
                .Text_Lambda([Squad,I](){
                    auto Members=Squad();
                    return FText::FromString(Members.IsValidIndex(I)?Members[I]->GetPlayerName():FString(TEXT("Unoccupied")));
                }));
        }
        const bool Loopback=FParse::Param(FCommandLine::Get(),TEXT("SquadLoopback"));
        At(897,330,135,30,Text(TEXT("Access"),14,Muted,false));
        At(897,372,135,30,Text(TEXT("Role"),14,Muted,false));
        At(897,414,135,30,Text(TEXT("Elapsed"),14,Muted,false));
        At(1034,329,165,30,Text(Loopback?TEXT("LOCAL TEST"):TEXT("PRIVATE"),16,Paper));
        At(1034,371,165,30,Text(Host?TEXT("HOST"):TEXT("GUEST"),16,Paper));
        At(428,471,766,1,Block(Line));
        At(428,496,766,64,Block(C(.002f,.002f,.003f,.7f)));
        At(449,512,40,36,SNew(SMenuMark,EMark::Squad));
        At(504,515,248,36,SNew(STextBlock).Font(Heading(17)).ColorAndOpacity(Paper)
            .Text_Lambda([Squad](){return FText::FromString(FString::Printf(TEXT("%d / 3   PLAYERS"),Squad().Num()));}));
        At(783,508,1,40,Block(Line));
        At(810,515,365,40,Text(TEXT("MISSION IN PROGRESS"),17,Paper));
    }
    At(Confirm?X+Span-190:1034,Confirm?259:413,Confirm?190:162,32,SNew(STextBlock)
        .Justification(Confirm?ETextJustify::Right:ETextJustify::Left)
        .Font(Heading(16)).ColorAndOpacity(Confirm?Amber:Paper).Text_Lambda([this,Confirm](){
            if(!Local.IsValid()) return FText::GetEmpty();
            const int32 T=FMath::Max(0,FMath::FloorToInt(Local->GetWorld()->GetTimeSeconds()));
            return FText::FromString(FString::Printf(TEXT("%s%02d:%02d:%02d"),Confirm?TEXT("IN LEVEL   "):TEXT(""),T/3600,T/60%60,T%60));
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
        auto Row=[&](int Index,EMark Icon,const TCHAR* Label,TFunction<void()> Click)
        {
            const bool Enabled=!!Click;
            auto Button=SNew(SEmber,false,EFace::Menu)
                .ButtonStyle(&FCoreStyle::Get().GetWidgetStyle<FButtonStyle>("NoBorder"))
                .IsEnabled(Enabled).IsFocusable(Enabled)
                .HAlign(HAlign_Left).VAlign(VAlign_Center).ContentPadding(FMargin(24,0))
                .OnClicked_Lambda([Click=MoveTemp(Click)](){
                    if(Click) Click();
                    return FReply::Handled();
                })
                [SNew(SHorizontalBox)
                    +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(SMenuMark,Icon)]
                    +SHorizontalBox::Slot().AutoWidth().Padding(25,0).VAlign(VAlign_Center)
                        [Text(Label,21,Enabled?Paper:Muted)]];
            At(X,168+65*Index,300,57,Button);
            if(Index==0) Safe=Button;
        };
        Row(0,EMark::Resume,TEXT("RESUME"),[this](){Close();});
        Row(1,EMark::Settings,TEXT("SETTINGS"),[this](){
            if(!Local.IsValid()) return;
            RemovePanel(Local->GetWorld()->GetGameViewport());
            Open();
        });
        Row(2,EMark::Objectives,TEXT("OBJECTIVES"),{});
        Row(3,EMark::Squad,TEXT("SQUAD"),{});
        Row(4,EMark::Leave,TEXT("LEAVE GAME"),[this](){ShowPause(true);});
    }
    const float Footer=Confirm?562.f:655.f;
    if(!Confirm) At(X-18,Footer-14,358,62,Block(C(.003f,.003f,.005f,.96f)));
    At(X,Footer,60,34,SNew(SKeycap,FString(TEXT("Esc"))));
    At(X+72,Footer+5,150,30,Text(Confirm?TEXT("Return to menu"):TEXT("Back"),14,Paper,false));
    if(Confirm) At(X+Span-119,Footer-4,36,41,SNew(SKeycap,FString(TEXT("LMB"))));
    else At(X+146,Footer,76,34,SNew(SBorder).Padding(7,3)[Text(TEXT("ENTER"),13,Paper)]);
    At(Confirm?X+Span-72:X+239,Footer+5,72,30,Text(TEXT("Select"),14,Paper,false));

    auto Screen=SNew(SOverlay);
    Screen->AddSlot()[Block(C(.002f,.003f,.005f,Confirm?.73f:.63f))];

    Screen->AddSlot()[SNew(SScaleBox).Stretch(EStretch::ScaleToFit)
        [SNew(SBox).WidthOverride(1280).HeightOverride(720)[Canvas]]];
    Panel=Screen;
    if(Indicator) Indicator->SetVisibility(EVisibility::Collapsed);
    View->AddViewportWidgetContent(Panel.ToSharedRef(),500);
    Local->SetShowMouseCursor(true);
    Local->SetInputMode(FInputModeUIOnly().SetWidgetToFocus(Safe));
}
