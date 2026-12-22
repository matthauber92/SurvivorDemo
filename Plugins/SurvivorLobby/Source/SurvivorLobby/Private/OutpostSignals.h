#pragma once

#include "SurvivorLobby.h"
#include "Components/SkeletalMeshComponent.h"
#include "Fonts/FontMeasure.h"
#include "Framework/Application/SlateApplication.h"
#include "Rendering/DrawElements.h"
#include "Rendering/SlateRenderer.h"
#include "Widgets/SLeafWidget.h"

// A non-interactive overlay in the same 1280 x 720 design space as the lobby.
class SOutpostSignals final : public SLeafWidget
{
    TWeakObjectPtr<APlayerController> PC;
public:
    SLATE_BEGIN_ARGS(SOutpostSignals) {}
    SLATE_END_ARGS()
    void Construct(const FArguments&, APlayerController* In)
    {
        PC=In;
        SetVisibility(EVisibility::HitTestInvisible);
        ForceVolatile(true);
    }
    FVector2D ComputeDesiredSize(float) const override { return FVector2D(1280,720); }

    int32 OnPaint(const FPaintArgs&,const FGeometry& G,const FSlateRect&,FSlateWindowElementList& List,
        int32 Layer,const FWidgetStyle&,bool) const override
    {
        if (!PC.IsValid() || !PC->GetWorld()) return Layer;
        auto* App=PC->GetGameInstance()->GetSubsystem<USurvivorLobby>();
        auto* State=PC->GetWorld()->GetGameState();
        if (!App || !State || App->SettingsVisible()) return Layer;
        using V=FVector2f;
        using C=FLinearColor;
        const C Ink(.003f,.004f,.006f,.94f), White(.96f,.92f,.85f), Red(.87f,.025f,.015f);
        const C Line(.32f,.30f,.27f,.68f), Gold(1,.62f,.26f), Green(.48f,1,.36f);
        const auto& Renderer=FSlateApplication::Get().GetRenderer();
        const auto Measure=Renderer->GetFontMeasureService();
        const auto Resource=Renderer->GetResourceHandle(*FCoreStyle::Get().GetBrush("WhiteBrush"));
        const auto FX=ESlateDrawEffect::None;
        auto Stroke=[&](TArray<V> Points,C Color,float Width=1.f)
        {
            FSlateDrawElement::MakeLines(List,Layer+2,G.ToPaintGeometry(),MoveTemp(Points),FX,Color,true,Width);
        };
        // Left/right pairs, ordered from top to bottom.
        auto Strip=[&](const TArray<V>& P,C Color)
        {
            TArray<FSlateVertex> Vertices;
            TArray<SlateIndex> Indices;
            for(int I=0;I<P.Num();++I)
            {
                Vertices.Add(FSlateVertex::Make<ESlateVertexRounding::Disabled>(
                    G.GetAccumulatedRenderTransform(),P[I],V(.5f,.5f),Color.ToFColorSRGB()));
                if (I>=2) { Indices.Add(I-2); Indices.Add(I-1); Indices.Add(I); }
            }
            FSlateDrawElement::MakeCustomVerts(List,Layer,Resource,Vertices,Indices,nullptr,0,0);
        };
        auto Frame=[&](float X,float Y,float W,float H,C Color,float Cut)
        {
            Stroke({{X+Cut,Y},{X+W-Cut,Y},{X+W,Y+Cut},{X+W,Y+H-Cut},{X+W-Cut,Y+H},
                {X+Cut,Y+H},{X,Y+H-Cut},{X,Y+Cut},{X+Cut,Y}},Color,1.35f);
        };
        auto Write=[&](FString Name,float X,float Y,float Width,int Size,C Color)
        {
            const auto Font=FCoreStyle::GetDefaultFontStyle("Bold",Size);
            Name=Name.Replace(TEXT("\n"),TEXT(" ")).Replace(TEXT("\r"),TEXT(" ")).Left(36);
            const FString Full=Name;
            while(Name.Len()>1 && Measure->Measure(Name,Font).X>Width-14) Name.LeftChopInline(1);
            if(Full!=Name) Name+=TEXT("…");
            const auto Extent=Measure->Measure(Name,Font);
            FSlateDrawElement::MakeText(List,Layer+3,G.ToPaintGeometry(V(Extent),FSlateLayoutTransform(
                V(X-Extent.X*.5f,Y-Extent.Y*.5f))),Name,Font,FX,Color);
        };
        auto Speaker=[&](float X,float Y)
        {
            const C Sound(.65f,1,.47f);
            Stroke({{X-9,Y-2},{X-5,Y-2},{X-1,Y-6},{X-1,Y+6},{X-5,Y+2},{X-9,Y+2},{X-9,Y-2}},Sound,2);
            for(float R:{5.f,9.f})
            {
                TArray<V> Arc;
                for(int I=-4;I<=4;++I) Arc.Add({X+R*FMath::Cos(I*.2f),Y+R*FMath::Sin(I*.2f)});
                Stroke(MoveTemp(Arc),Sound,2);
            }
        };

        if (!PC->IsA<ASquadController>())
        {
            if (PC->bShowMouseCursor) return Layer;
            TArray<APlayerState*,TInlineAllocator<2>> Talking;
            for (APlayerState* Player : State->PlayerArray)
                if (Player && Player!=PC->PlayerState && App->Speaking(Player)) Talking.Add(Player);
            float Y=360.f-20.f*Talking.Num();
            for (auto* Player:Talking)
            {
                Strip({{20,Y},{228,Y},{20,Y+34},{218,Y+34}},Ink);
                Stroke({{20,Y},{20,Y+34}},Green,3);
                Speaker(41,Y+17);
                Write(App->DisplayName(Player),136,Y+17,163,13,White);
                Y+=40;
            }
            return Layer+3;
        }

        Stroke({{264,0},{232,60}},Red,3);
        Frame(18,161,258,369,Line,9);
        Stroke({{42,178},{49,185},{42,192},{35,185},{42,178}},Red,2);
        if (auto* HUD=Cast<ASquadHUD>(PC->GetHUD()); HUD && HUD->IsBrowsing())
        {
            Frame(1004,123,258,442,Line,9);
            Stroke({{1017,170},{1249,170}},Red,1.5f);
        }
        Frame(24,643,290,54,Line,7);
        const bool Start=App->CanDeploy(PC.Get());
        const auto Edge=Start?Red:Line;
        for(float D:{-1.f,1.f,0.f})
        {
            const float X=54+12*D,Y=668+FMath::Abs(D)*4;
            const C Tone=D==0?White:Line;
            Strip({{X-3,Y-10},{X+3,Y-10},{X-5,Y-7},{X+5,Y-7},{X-4,Y-2},{X+4,Y-2},{X-2,Y},{X+2,Y}},Tone);
            Strip({{X-4,Y+2},{X+4,Y+2},{X-9,Y+6},{X+9,Y+6},{X-10,Y+11},{X+10,Y+11}},Tone);
        }
        if(auto* Me=PC->GetPlayerState<ASquadPlayer>(); Me && State->PlayerArray.Num()>1 && Me->Ready)
            Stroke({{847,670},{853,676},{865,663}},White,3);
        for(float X:{1203.f,1213.f}) Stroke({{X,662},{X+6,670},{X,678}},Edge,3);
        int W=0,H=0;
        PC->GetViewportSize(W,H);
        if (!W || !H) return Layer+3;
        const float Scale=FMath::Min(W/1280.f,H/720.f);
        for(int I=0;I<3;++I)
        {
            ASquadPlayer* Member=nullptr;
            for(APlayerState* P:State->PlayerArray)
                if(auto* M=Cast<ASquadPlayer>(P);M && M->Seat==I) Member=M;
            auto* Pawn=Member?Member->GetPawn():nullptr;
            FVector Point=Pawn?Pawn->GetActorLocation():FVector(0,OutpostSeatY(I),0);
            Point.Z+=180;
            if (Pawn)
                if(auto* Mesh=Cast<USkeletalMeshComponent>(Pawn->GetRootComponent()); Mesh && Mesh->DoesSocketExist(TEXT("head")))
                    Point=Mesh->GetSocketLocation(TEXT("head"))+FVector(0,0,24);
            FVector2D Screen;
            if(!PC->ProjectWorldLocationToScreen(Point,Screen,true)) continue;
            const float Center=640.f+(Screen.X-W*.5f)/Scale;
            const float X=FMath::Clamp(Center, I==0?620.f:I==1?369.f:830.f, I==0?660.f:I==1?450.f:911.f);
            const float Y=FMath::Clamp(360.f+(Screen.Y-H*.5f)/Scale-65.f,114.f,242.f);
            if(!Member)
            {
                const float Top=Y+90;
                const C Outline(.45f,.54f,.59f,.48f);
                auto Shape=[&](TArray<V> P)
                {
                    TArray<V> A,B;
                    for (int J=0;J<P.Num();J++)
                    {
                        P[J]+=V(X,Top);
                        (J%2?B:A).Add(P[J]);
                    }
                    Strip(P,C(.003f,.006f,.01f,.78f));
                    Stroke(A,Outline); Stroke(B,Outline);
                };
                Shape({{-6,0},{6,0},{-14,6},{14,6},{-15,21},{15,21},{-11,35},{11,35},
                    {-13,41},{13,41},{-36,51},{36,51},{-43,70},{43,70},{-44,112},{44,112},
                    {-47,142},{47,142},{-40,155},{40,155},{-33,153},{33,153},{-30,137},{30,137},
                    {-30,161},{30,161}});
                for(float D:{-1.f,1.f})
                {
                    Shape({{D*2,161},{D*30,161},{D*8,207},{D*32,207},{D*13,235},{D*31,235},
                        {D*16,262},{D*30,262},{D*13,274},{D*38,274},{D*14,279},{D*38,279}});
                    Stroke({{X+D*30,Top+86},{X+D*29,Top+128},{X+D*34,Top+147}},Outline);
                }
                Frame(X-13,Top+77,26,26,Outline,7);
                Stroke({{X-7,Top+90},{X+7,Top+90}},White,2);
                Stroke({{X,Top+83},{X,Top+97}},White,2);
                Write(TEXT("OPEN SEAT"),X,Top+119,98,10,White);
                continue;
            }
            const bool Active=App->Speaking(Member);
            const C Accent=Member->Ready?Green:Gold;
            Strip({{X-76,Y},{X+84,Y},{X-84,Y+9},{X+84,Y+9},{X-84,Y+30},{X+84,Y+30}},Ink);
            Strip({{X-76,Y+30},{X+76,Y+30},{X-69,Y+52},{X+69,Y+52}},
                Member->Ready?C(.032f,.14f,.025f,.96f):C(.17f,.032f,.013f,.96f));
            Stroke({{X-76,Y},{X-84,Y+9},{X-84,Y+30}},I==0?Red:Line,2);
            Write(App->DisplayName(Member),X+(Active?10:0),Y+15,Active?137:156,14,White);
            if(Active) Speaker(X-69,Y+15);
            const FString Role=I==0?TEXT("HOST / "):TEXT("");
            Write(Role+(Member->Ready?TEXT("READY"):TEXT("NOT READY")),X,Y+41,145,10,Accent);
        }
        return Layer+3;
    }
};
