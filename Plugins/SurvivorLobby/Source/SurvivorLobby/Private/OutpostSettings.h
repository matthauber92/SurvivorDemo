#pragma once

#include "OutpostChrome.h"
#include "Engine/Texture2D.h"
#include "Scalability.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Layout/SConstraintCanvas.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/Layout/SWidgetSwitcher.h"

// Shared by the listen lobby and each local expedition viewport.
namespace Outpost
{
    using QualityField=int32 Scalability::FQualityLevels::*;
    struct FOption
    {
        const TCHAR* Key;
        const TCHAR* Label;
        const TCHAR* Hint;
        QualityField Field;
    };
    constexpr FOption Options[]={
        {TEXT("ViewDistance"),TEXT("VIEW DISTANCE"),TEXT("How far scenery remains visible"),&Scalability::FQualityLevels::ViewDistanceQuality},
        {TEXT("Shadows"),TEXT("SHADOWS"),TEXT("Detail and range of cast shadows"),&Scalability::FQualityLevels::ShadowQuality},
        {TEXT("Effects"),TEXT("EFFECTS"),TEXT("Particles and environmental effects"),&Scalability::FQualityLevels::EffectsQuality},
        {TEXT("Foliage"),TEXT("FOLIAGE"),TEXT("Density of grass and vegetation"),&Scalability::FQualityLevels::FoliageQuality},
        {TEXT("Textures"),TEXT("TEXTURES"),TEXT("Surface detail and video memory use"),&Scalability::FQualityLevels::TextureQuality}
    };

    // Only restore explicit overrides. Never replace a user's entire display configuration.
    inline void LoadQuality(const FString& Section)
    {
        auto Levels=Scalability::GetQualityLevels();
        bool Changed=false;
        for(const auto& Option:Options)
        {
            int32 Value;
            if(GConfig->GetInt(*Section,Option.Key,Value,GGameUserSettingsIni) && Value>=0 && Value<=3)
            {
                Levels.*Option.Field=Value;
                Changed=true;
            }
        }
        if(Changed) Scalability::SetQualityLevels(Levels);
    }

    // The widget owns both the brush and a GC reference until its Slate tree is released.
    class SKeycap final : public SCompoundWidget
    {
        TStrongObjectPtr<UTexture2D> Texture;
        FSlateBrush Brush;
    public:
        SLATE_BEGIN_ARGS(SKeycap) {} SLATE_END_ARGS()
        void Construct(const FArguments&,FString Code)
        {
            const bool Mouse=Code==TEXT("LMB") || Code==TEXT("RMB");
            const FString Stem=Mouse?(Code==TEXT("LMB")?FString(TEXT("MouseLeftClick")):FString(TEXT("MouseRightClick"))):
                FString(TEXT("Keyboard"))+Code;
            const FString Path=TEXT("/Game/Fab/PCKeyboardMouseIconPack/Textures/T_")+Stem+TEXT(".T_")+Stem;
            if(Code!=TEXT("Esc"))
                Texture.Reset(Cast<UTexture2D>(FSoftObjectPath(Path).TryLoad()));
            if(Texture.IsValid() && Texture->GetSizeY()>0)
            {
                Brush.SetResourceObject(Texture.Get());
                Brush.DrawAs=ESlateBrushDrawType::Image;
                Brush.ImageSize=FVector2D(43.f*Texture->GetSizeX()/Texture->GetSizeY(),43);
                ChildSlot[SNew(SBox).MaxDesiredWidth(80).HeightOverride(43)
                    [SNew(SBorder).BorderImage(FCoreStyle::Get().GetBrush("WhiteBrush")).BorderBackgroundColor(FLinearColor(.074f,.071f,.068f)).Padding(0)
                        [SNew(SScaleBox).Stretch(EStretch::ScaleToFit)[SNew(SImage).Image(&Brush)]]]];
            }
            else
            {
                ChildSlot[SNew(SBorder).Padding(7,3)[SNew(STextBlock).Font(Heading(13)).Text(FText::FromString(Code.ToUpper()))]];
            }
        }
    };
}
