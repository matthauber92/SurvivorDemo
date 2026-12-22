#include "Widgets/Layout/SBackgroundBlur.h"
#include "Brushes/SlateRoundedBoxBrush.h"
#include "GameFramework/GameStateBase.h"

namespace Outpost
{
    class SMenuShade : public SLeafWidget
    {
    public:
        SLATE_BEGIN_ARGS(SMenuShade) {} SLATE_END_ARGS()
        void Construct(const FArguments&) { SetVisibility(EVisibility::HitTestInvisible); }
        FVector2D ComputeDesiredSize(float) const override { return FVector2D::ZeroVector; }
        int32 OnPaint(const FPaintArgs&,const FGeometry& G,const FSlateRect&,FSlateWindowElementList& List,
            int32 Z,const FWidgetStyle&,bool) const override
        {
            TArray<FSlateGradientStop> Stops;
            const float W=G.GetLocalSize().X;
            auto Stop=[&](float X,float Alpha)
            {
                Stops.Emplace(FVector2f(W*X,0),FLinearColor(.001f,.002f,.003f,Alpha));
            };
            Stop(0,.97f); Stop(.12f,.92f); Stop(.24f,.78f);
            Stop(.43f,.39f); Stop(.67f,.16f); Stop(1,.14f);
            FSlateDrawElement::MakeGradient(List,Z,G.ToPaintGeometry(),MoveTemp(Stops),Orient_Vertical,ESlateDrawEffect::None);
            return Z;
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
    TSharedPtr<SWidget> Safe;
    if(Confirm)
    {
        const bool Host=Local->GetNetMode()==NM_ListenServer;
        constexpr float X=310.f, Span=660.f;
        At(274,104,732,512,Block(C(.18f,.115f,.092f)));
        At(275,105,730,510,Block(C(.005f,.005f,.007f)));
        At(275,105,730,5,Block(Red));
        At(X,136,Span,32,Text(TEXT("L A Z A R U S    /    PARISH OUTPOST"),14,Muted));
        At(X,171,Span,62,Text(TEXT("LEAVE GAME?"),32,Paper));
        At(X,239,Span,1,Block(C(.24f,.085f,.067f)));
        At(X,257,Span-172,38,Text(App->MissionLabel(),18,Paper));
        At(X+Span-12,181,7,25,Block(Red));
        At(X+Span-12,211,7,7,Block(Red));
        At(X+Span-190,259,190,32,SNew(STextBlock).Justification(ETextJustify::Right)
            .Font(Heading(16)).ColorAndOpacity(Amber).Text_Lambda([this](){
                if(!Local.IsValid()) return FText::GetEmpty();
                const int32 T=FMath::Max(0,FMath::FloorToInt(Local->GetWorld()->GetTimeSeconds()));
                return FText::FromString(FString::Printf(TEXT("IN LEVEL   %02d:%02d:%02d"),T/3600,T/60%60,T%60));
            }));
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
        At(X,562,60,34,SNew(SKeycap,FString(TEXT("Esc"))));
        At(X+72,567,150,30,Text(TEXT("Return to menu"),14,Paper,false));
        At(X+Span-119,558,36,41,SNew(SKeycap,FString(TEXT("LMB"))));
        At(X+Span-72,567,72,30,Text(TEXT("Select"),14,Paper,false));
    }
    else
    {
        At(66,124,44,55,Text(TEXT("//"),31,C(.43f,.026f,.019f)));
        auto Title=Heading(40);
        Title.LetterSpacing=108;
        At(110,113,460,75,SNew(STextBlock).Font(Title).ColorAndOpacity(Paper).Text(FText::FromString(TEXT("GAME MENU"))));
        auto Row=[&](int Index,const TCHAR* Label,TFunction<void()> Click)
        {
            auto Button=SNew(SEmber,false,EFace::Menu)
                .ButtonStyle(&FCoreStyle::Get().GetWidgetStyle<FButtonStyle>("NoBorder"))
                .HAlign(HAlign_Left).VAlign(VAlign_Center).ContentPadding(FMargin(25,0))
                .OnClicked_Lambda([Click=MoveTemp(Click)](){Click();return FReply::Handled();});
            Button->SetContent(SNew(STextBlock).Text(FText::FromString(Label)).Font(Heading(23))
                .ColorAndOpacity_Lambda([Weak=TWeakPtr<SEmber>(Button)]()->FSlateColor{
                    auto B=Weak.Pin();
                    return B && (B->HasKeyboardFocus() || B->IsHovered()) ?
                        FLinearColor(.96f,.94f,.92f) : FLinearColor(.49f,.48f,.47f);
                }));
            At(62,221+49*Index,285,40,Button);
            if(!Index) Safe=Button;
        };
        Row(0,TEXT("Resume"),[this](){Close();});
        Row(1,TEXT("Settings"),[this](){
            if(!Local.IsValid()) return;
            RemovePanel(Local->GetWorld()->GetGameViewport());
            Open();
        });
        Row(2,TEXT("Leave Game"),[this](){ShowPause(true);});

        FString Place=App->MissionLabel().ToLower();
        for(int32 I=0;I<Place.Len();++I)
            if(!I || Place[I-1]==' ') Place[I]=FChar::ToUpper(Place[I]);
        At(66,399,215,1,Block(C(.46f,.46f,.46f,.4f)));
        At(66,419,490,34,SNew(STextBlock).Font(Heading(15)).ColorAndOpacity(Muted)
            .Text_Lambda([this,Place](){
                if(!Local.IsValid()) return FText::GetEmpty();
                const UWorld* World=Local->GetWorld();
                const auto* State=World->GetGameState();
                if(!State) return FText::FromString(Place);
                int32 Count=0;
                for(APlayerState* PS:State->PlayerArray)
                    if(IsValid(PS) && !PS->IsOnlyASpectator() && !PS->IsABot()) ++Count;
                const int32 Time=FMath::Max(0,FMath::FloorToInt(World->GetTimeSeconds()));
                return FText::FromString(FString::Printf(TEXT("%s  \u00b7  %d/3 players  \u00b7  %02d:%02d"),
                    *Place,Count,Time/60,Time%60));
            }));
        static const FSlateRoundedBoxBrush Key(C(.001f,.001f,.001f,.48f),2.f,C(.61f,.61f,.61f),1.f);
        At(66,630,35,23,SNew(SBorder).BorderImage(&Key).Padding(0)
            .HAlign(HAlign_Center).VAlign(VAlign_Center)[Text(TEXT("Esc"),12,Paper)]);
        At(112,629,160,30,Text(TEXT("Resume"),15,Muted));
    }

    auto Screen=SNew(SOverlay);
    Screen->AddSlot()[SNew(SBackgroundBlur).BlurStrength(3.f)];
    if(Confirm) Screen->AddSlot()[Block(C(.002f,.003f,.005f,.73f))];
    else Screen->AddSlot()[SNew(SMenuShade)];
    Screen->AddSlot()[SNew(SScaleBox).HAlign(Confirm?HAlign_Center:HAlign_Left).Stretch(EStretch::ScaleToFit)
        [SNew(SBox).WidthOverride(1280).HeightOverride(720)[Canvas]]];
    Panel=Screen;
    if(Indicator) Indicator->SetVisibility(EVisibility::Collapsed);
    View->AddViewportWidgetContent(Panel.ToSharedRef(),500);
    Local->SetShowMouseCursor(true);
    Local->SetInputMode(FInputModeUIOnly().SetWidgetToFocus(Safe));
}
