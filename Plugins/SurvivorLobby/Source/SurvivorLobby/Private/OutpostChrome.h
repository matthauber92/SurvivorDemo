#pragma once

#include "Widgets/Input/SButton.h"
#include "Rendering/DrawElements.h"
#include "Rendering/SlateRenderer.h"
#include "Widgets/SLeafWidget.h"

class SInboxGlyph final : public SLeafWidget
{
public:
    SLATE_BEGIN_ARGS(SInboxGlyph) {} SLATE_END_ARGS()
    void Construct(const FArguments&,bool Envelope) { Mail=Envelope; }
    FVector2D ComputeDesiredSize(float) const override { return FVector2D(24,24); }
    int32 OnPaint(const FPaintArgs&,const FGeometry& G,const FSlateRect&,FSlateWindowElementList& List,
        int32 Z,const FWidgetStyle&,bool) const override
    {
        auto Line=[&](TArray<FVector2f> Points){
            FSlateDrawElement::MakeLines(List,Z,G.ToPaintGeometry(),MoveTemp(Points),ESlateDrawEffect::None,FLinearColor::White,true,1.8f);
        };
        if(Mail)
        {
            Line({{2,5},{22,5},{22,19},{2,19},{2,5}});
            Line({{2,6},{12,13},{22,6}});
        }
        else
        {
            Line({{3,18},{6,13},{6,8},{8,5},{12,4},{16,5},{18,8},{18,13},{21,18},{3,18}});
            Line({{10,20},{12,22},{14,20}});
            Line({{12,2},{12,4}});
        }
        return Z;
    }
private:
    bool Mail=false;
};

namespace Outpost
{
    inline FSlateFontInfo Heading(int32 Size)
    {
        static const auto Font=MakeShared<FCompositeFont>(FName("BoldCondensed"),
            FPaths::EngineContentDir()/TEXT("Slate/Fonts/Roboto-BoldCondensed.ttf"),
            EFontHinting::Default,EFontLoadingPolicy::LazyLoad);
        return FSlateFontInfo(Font,Size,FName("BoldCondensed"));
    }

    enum class EFace { Tab, Action, Launch, Menu };

    // The regular Slate button owns focus, accessibility, activation and input capture.
    class SEmber : public SButton
    {
        TAttribute<bool> Selected;
        EFace Face;
    public:
        void Construct(const SButton::FArguments& Args,TAttribute<bool> Active,EFace InStyle)
        {
            Selected=Active;
            Face=InStyle;
            SButton::Construct(Args);
            ForceVolatile(true);
        }

        int32 OnPaint(const FPaintArgs& Args,const FGeometry& G,const FSlateRect& Clip,FSlateWindowElementList& List,
            int32 Z,const FWidgetStyle& InStyle,bool Parent) const override
        {
            using V=FVector2f;
            using C=FLinearColor;
            const V Size(G.GetLocalSize());
            const float W=Size.X,H=Size.Y;
            if(W<2 || H<2) return Z;
            const bool Enabled=ShouldBeEnabled(Parent);
            const bool Lit=Enabled && Selected.Get(false);
            const bool Hot=Enabled && IsHovered();
            const bool Focus=Enabled && HasKeyboardFocus();
            const float Cut=Face==EFace::Launch?H*.44f:Face==EFace::Action?5.f:1.f;
            const auto Fx=ESlateDrawEffect::None;
            const auto Brush=FCoreStyle::Get().GetBrush("WhiteBrush");
            const auto Resource=FSlateApplication::Get().GetRenderer()->GetResourceHandle(*Brush);
            TArray<FSlateVertex> P;
            TArray<SlateIndex> Indices;
            auto Vertex=[&](float X,float Y,C Color)
            {
                P.Add(FSlateVertex::Make<ESlateVertexRounding::Disabled>(
                    G.GetAccumulatedRenderTransform(),V(X,Y),V(.5f,.5f),Color.ToFColorSRGB()));
            };
            if(Face==EFace::Menu)
            {
                if(Focus || Hot)
                {
                    const C Wash(.085f,.089f,.096f,IsPressed()?.50f:.29f);
                    const C Clear(.085f,.089f,.096f,0);
                    Vertex(0,0,Wash); Vertex(0,H,Wash); Vertex(W,0,Clear); Vertex(W,H,Clear);
                    Indices={0,1,2,2,1,3};
                    FSlateDrawElement::MakeCustomVerts(List,Z,Resource,P,Indices,nullptr,0,0);
                    FSlateDrawElement::MakeLines(List,Z+1,G.ToPaintGeometry(),TArray<V>{{2,0},{2,H}},
                        Fx,Focus?C(.54f,.041f,.027f):C(.24f,.056f,.04f),false,3.5f);
                }
                return SButton::OnPaint(Args,G,Clip,List,Z+2,InStyle,Parent);
            }
            // Short horizontal strips taper into the corners and the bloom fades out at both ends.
            auto Row=[&](float Y,C Edge,C Center)
            {
                const float Inset=FMath::Max(0.f,Cut-FMath::Min(Y,H-Y));
                const int32 N=P.Num();
                Vertex(Inset,Y,Edge); Vertex(W*.5f,Y,Center); Vertex(W-Inset,Y,Edge);
                if(N) for(int I:{N-3,N-2})
                    for(int J:{I,I+1,I+3,I+1,I+4,I+3}) Indices.Add(J);
            };
            const float Glow=Lit?(IsPressed()?.45f:Hot?1.35f:1.f):Hot?.23f:0.f;
            const C Base(.004f,.004f,.005f,.97f);
            const C Red(.36f*Glow,.009f*Glow,.006f*Glow,0);
            Row(0,Base,Base+Red*.01f);
            Row(Cut,Base+Red*.045f,Base+Red*.09f);
            Row(FMath::Min(H-Cut,H-2.1f),Base+Red*.12f,Base+Red*.39f);
            Row(H-2,Base+Red*.2f,Base+Red);
            Row(H-1.9f,Base+Red*.06f,Base+Red*4.f);
            Row(H,Base+Red*.26f,Base+Red*4.f);
            FSlateDrawElement::MakeCustomVerts(List,Z,Resource,P,Indices,nullptr,0,0);
            if(Face!=EFace::Tab || Focus || Hot)
            {
                const C Edge=Focus?C(1,.73f,.45f):Hot?C(.73f,.13f,.06f):Lit?C(.45f,.013f,.009f):
                    Enabled?C(.16f,.14f,.13f):C(.048f,.044f,.043f);
                TArray<V> Line={{Cut,0},{W-Cut,0},{W, Cut},{W,H-Cut},{W-Cut,H},{Cut,H},{0,H-Cut},{0,Cut},{Cut,0}};
                if(Face==EFace::Launch) Line={{Cut,0},{W-Cut,0},{W,H*.5f},{W-Cut,H},{Cut,H},{0,H*.5f},{Cut,0}};
                FSlateDrawElement::MakeLines(List,Z+1,G.ToPaintGeometry(),MoveTemp(Line),Fx,Edge,true,Focus?2:1);
            }
            return SButton::OnPaint(Args,G,Clip,List,Z+2,InStyle,Parent);
        }
    };

    class SAvatar : public SLeafWidget
    {
        FLinearColor Presence;
    public:
        SLATE_BEGIN_ARGS(SAvatar) {} SLATE_END_ARGS()
        void Construct(const FArguments&,FLinearColor Color){ Presence=Color; }
        FVector2D ComputeDesiredSize(float) const override {return FVector2D(40,40);}
        int32 OnPaint(const FPaintArgs&,const FGeometry& G,const FSlateRect&,FSlateWindowElementList& List,
            int32 Z,const FWidgetStyle&,bool) const override
        {
            using V=FVector2f;
            auto Disk=[&](V Center,V Radius,FLinearColor Color)
            {
                TArray<FSlateVertex> P;
                TArray<SlateIndex> Indices;
                for(int I=0;I<=24;++I)
                {
                    const float T=I*PI/12;
                    P.Add(FSlateVertex::Make<ESlateVertexRounding::Disabled>(G.GetAccumulatedRenderTransform(),
                        Center+V(FMath::Cos(T),FMath::Sin(T))*Radius,V(.5f,.5f),Color.ToFColorSRGB()));
                    if(I>=2){Indices.Add(0);Indices.Add(I-1);Indices.Add(I);}
                }
                const auto R=FSlateApplication::Get().GetRenderer()->GetResourceHandle(*FCoreStyle::Get().GetBrush("WhiteBrush"));
                FSlateDrawElement::MakeCustomVerts(List,++Z,R,P,Indices,nullptr,0,0);
            };
            Disk({18,20},{18,18},{.12f,.11f,.10f});
            Disk({18,20},{17,17},{.016f,.014f,.014f});
            Disk({18,15},{5,6},{.43f,.39f,.35f});
            Disk({18,27},{10,5},{.43f,.39f,.35f});
            Disk({32,32},{6,6},FLinearColor::Black);
            Disk({32,32},{4,4},Presence);
            return Z;
        }
    };
}
