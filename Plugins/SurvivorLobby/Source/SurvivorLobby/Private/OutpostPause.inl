#include "Widgets/Layout/SBackgroundBlur.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "GameFramework/GameStateBase.h"
#include "ImageUtils.h"

namespace Outpost
{
    enum class EMark { Resume, Settings, Objectives, Squad, Leave, Signal, Clock, Shield, Pin };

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
            case EMark::Signal:
                for(int I=0;I<4;++I)
                    Stroke({{5.f+I*7,27},{5.f+I*7,21.f-I*6}},4);
                break;
            case EMark::Clock:
                Circle(16,16,13,3);
                Stroke({{16,7},{16,16},{23,20}},3);
                break;
            case EMark::Shield:
                Stroke({{16,3},{28,7},{26,20},{22,26},{16,30},{10,26},{6,20},{4,7},{16,3}},3);
                Stroke({{16,5},{16,28}},3);
                Stroke({{17,14},{26,14}},3);
                break;
            case EMark::Pin:
                Circle(16,12,8,6);
                Stroke({{8,17},{16,28},{24,17},{8,17}},4);
                Stroke({{16,19},{16,26}},6);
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
    const float X=Confirm?310.f:67.f, Span=Confirm?660.f:1168.f;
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
        const C Line(.18f,.18f,.19f,.8f);
        At(X+9,80,56,66,Text(TEXT("//"),35,Red));
        At(X+50,80,320,66,Text(TEXT("P A U S E D"),33,Paper));
        auto Frame=[&](float L,float T,float W,float H,const FSlateBrush* Style)
        {
            At(L,T,W,H,SNew(SBorder).BorderImage(Style).Padding(0));
        };
        static const FSlateRoundedBoxBrush Shell(C(.003f,.005f,.008f,.72f),6.f,C(.24f,.25f,.26f,.85f),1.2f);
        static const FSlateRoundedBoxBrush Tile(C(.002f,.003f,.004f,.52f),4.f,C(.17f,.18f,.19f,.84f),1.2f);
        Frame(390,109,836,478,&Shell);
        MissionSection(422,133,TEXT("CURRENT MISSION"));
        At(428,156,430,54,Text(App->MissionLabel(),30,Paper));
        At(428,205,425,45,Text(TEXT("The mission continues while this menu is open."),14,Muted,false));
        At(867,130,334,119,SNew(SMissionArt,Local->GetWorld()->GetOutermost()->GetName()));
        At(429,263,772,1,Block(Line));
        MissionSection(429,279,TEXT("OBJECTIVE"));
        MissionSection(960,279,TEXT("SESSION"));
        At(931,283,1,165,Block(Line));
        At(429,312,470,35,Block(C(.32f,.33f,.35f,.2f)));
        At(444,318,23,23,SNew(SScaleBox)[SNew(SMenuMark,EMark::Objectives)]);
        At(481,317,395,30,Text(TEXT("Objective tracking unavailable"),16,Muted));

        auto Count=[this](){
            if(!Local.IsValid()) return FText::GetEmpty();
            const auto* State=Local->GetWorld()->GetGameState();
            if(!State) return FText::GetEmpty();
            int32 N=0;
            for(APlayerState* PS:State->PlayerArray)
                if(IsValid(PS) && !PS->IsOnlyASpectator() && !PS->IsABot()) ++N;
            return FText::FromString(FString::Printf(TEXT("%d / 3"),N));
        };
        auto Detail=[&](int I,EMark Icon,const TCHAR* Label)
        {
            At(966,315+35*I,24,24,SNew(SScaleBox)[SNew(SMenuMark,Icon)]);
            At(1008,316+35*I,115,30,Text(Label,14,Muted,false));
        };
        const bool Loopback=FParse::Param(FCommandLine::Get(),TEXT("SquadLoopback"));
        Detail(0,EMark::Squad,TEXT("Squad"));
        Detail(1,EMark::Signal,TEXT("Role"));
        Detail(2,EMark::Shield,TEXT("Session"));
        Detail(3,EMark::Clock,TEXT("Elapsed"));
        At(1103,315,100,31,SNew(STextBlock).Font(Heading(15)).ColorAndOpacity(Paper).Text_Lambda(Count));
        At(1103,350,100,31,Text(Host?TEXT("Host"):TEXT("Guest"),15,Paper));
        At(1103,385,100,31,Text(Loopback?TEXT("Local test"):TEXT("Private"),15,Paper));
        At(429,470,772,1,Block(Line));

        auto Summary=[&](int I,EMark Icon,const TCHAR* Label,TSharedRef<SWidget> Value)
        {
            const float L=420+267*I;
            Frame(L,494,252,65,&Tile);
            At(L+21,510,32,32,SNew(SMenuMark,Icon));
            At(L+75,503,175,29,Value);
            At(L+75,530,174,24,Text(Label,13,Muted,false));
        };
        Summary(0,EMark::Pin,TEXT("Location"),Text(App->MissionLabel(),16,Paper));
        Summary(1,EMark::Squad,TEXT("Squad members"),SNew(STextBlock).Font(Heading(17)).ColorAndOpacity(Paper).Text_Lambda(Count));
        Summary(2,EMark::Shield,TEXT("Mission status"),Text(TEXT("In progress"),17,Paper));
    }
    At(Confirm?X+Span-190:1103,Confirm?259:420,Confirm?190:110,32,SNew(STextBlock)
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
                .HAlign(HAlign_Left).VAlign(VAlign_Center).ContentPadding(FMargin(27,0))
                .OnClicked_Lambda([Click=MoveTemp(Click)](){
                    if(Click) Click();
                    return FReply::Handled();
                })
                [SNew(SHorizontalBox)
                    +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(SMenuMark,Icon)]
                    +SHorizontalBox::Slot().AutoWidth().Padding(28,0).VAlign(VAlign_Center)
                        [Text(Label,20,Enabled?Paper:Muted)]];
            At(X,168+65*Index,297,57,Button);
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
    if(Confirm)
    {
        At(X,Footer,60,34,SNew(SKeycap,FString(TEXT("Esc"))));
        At(X+72,Footer+5,150,30,Text(TEXT("Return to menu"),14,Paper,false));
        At(X+Span-119,Footer-4,36,41,SNew(SKeycap,FString(TEXT("LMB"))));
        At(X+Span-72,Footer+5,72,30,Text(TEXT("Select"),14,Paper,false));
    }
    else
    {
        static const FSlateRoundedBoxBrush Key(C(.001f,.001f,.001f,.67f),3.f,C(.48f,.48f,.48f),1.f);
        auto Hint=[&](float L,float Width,const TCHAR* Code,const TCHAR* Label)
        {
            At(L,Footer,Width,28,SNew(SBorder).BorderImage(&Key).Padding(0)
                .HAlign(HAlign_Center).VAlign(VAlign_Center)[Text(Code,13,Paper)]);
            At(L+Width+12,Footer+3,96,31,Text(Label,14,Paper));
        };
        Hint(54,44,TEXT("ESC"),TEXT("Back"));
        Hint(173,60,TEXT("ENTER"),TEXT("Select"));
    }

    auto Screen=SNew(SOverlay);
    Screen->AddSlot()[SNew(SBackgroundBlur).BlurStrength(5.f)];
    Screen->AddSlot()[Block(C(.002f,.003f,.005f,Confirm?.73f:.56f))];

    Screen->AddSlot()[SNew(SScaleBox).Stretch(EStretch::ScaleToFit)
        [SNew(SBox).WidthOverride(1280).HeightOverride(720)[Canvas]]];
    Panel=Screen;
    if(Indicator) Indicator->SetVisibility(EVisibility::Collapsed);
    View->AddViewportWidgetContent(Panel.ToSharedRef(),500);
    Local->SetShowMouseCursor(true);
    Local->SetInputMode(FInputModeUIOnly().SetWidgetToFocus(Safe));
}
