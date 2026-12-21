#include "GameAPISubsystem.h"
#include "Engine/GameInstance.h"
#include "Engine/GameViewportClient.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Text/STextBlock.h"

void UGameAPISubsystem::ClosePanel()
{
    if (!Panel) return;
    if (auto* View = GetGameInstance()->GetGameViewportClient())
        View->RemoveViewportWidgetContent(Panel.ToSharedRef());
    Panel.Reset();
    if (auto* PC = PanelOwner.Get())
    {
        PC->SetShowMouseCursor(PreviousCursor);
        PC->SetInputMode(FInputModeGameOnly());
    }
    PanelOwner.Reset();
}

void UGameAPISubsystem::TickPanel(UWorld* World, ELevelTick, float)
{
    if (World != GetWorld()) return;
    auto* PC = GetGameInstance()->GetFirstLocalPlayerController();
    auto* View = GetGameInstance()->GetGameViewportClient();
    if (!PC || !View || !World->GetMapName().EndsWith(TEXT("Lvl_Armory")))
    {
        ClosePanel();
        return;
    }
    if (!PC->WasInputKeyJustPressed(EKeys::F7)) return;
    if (Panel) return ClosePanel();
    if (PC->ShouldShowMouseCursor()) return;

    PanelOwner = PC;
    PreviousCursor = PC->ShouldShowMouseCursor();
    TWeakObjectPtr<UGameAPISubsystem> Weak(this);
    auto Button = [Weak](const TCHAR* Label, TFunction<void(UGameAPISubsystem&)> Action)
    {
        return SNew(SButton).Text(FText::FromString(Label)).HAlign(HAlign_Center)
            .OnClicked_Lambda([Weak, Action]()
            {
                if (Weak.IsValid()) Action(*Weak.Get());
                return FReply::Handled();
            });
    };
    auto Name = SNew(SEditableTextBox).HintText(FText::FromString(TEXT("New display name")));
    Panel = SNew(SBox).HAlign(HAlign_Center).VAlign(VAlign_Center)
    [
        SNew(SBox).WidthOverride(430)
        [
            SNew(SBorder).Padding(18).BorderBackgroundColor(FLinearColor(.025f,.05f,.06f,1))
            [
                SNew(SVerticalBox)
                + SVerticalBox::Slot().AutoHeight().Padding(4)
                [ SNew(STextBlock).Text(FText::FromString(TEXT("GAME API    /    DEVELOPMENT"))) ]
                + SVerticalBox::Slot().AutoHeight().Padding(4)
                [ SNew(STextBlock).AutoWrapText(true).Text_Lambda([Weak]()
                    {
                        auto* Api = Weak.Get();
                        if (!Api) return FText::GetEmpty();
                        FString Info = Api->IsAuthenticated()
                            ? Api->Profile.DisplayName + TEXT("\n") + Api->Profile.Id.ToString(EGuidFormats::DigitsWithHyphens)
                            : TEXT("Signed out");
                        return FText::FromString(Info + TEXT("\n") + (Api->IsBusy() ? FString(TEXT("Connecting...")) : Api->LastMessage));
                    }) ]
                + SVerticalBox::Slot().AutoHeight().Padding(4)
                [ SNew(SHorizontalBox)
                    + SHorizontalBox::Slot()[ Button(TEXT("Login Matt"), [](auto& A){ A.DevLogin(TEXT("Matt")); }) ]
                    + SHorizontalBox::Slot()[ Button(TEXT("Login Nick"), [](auto& A){ A.DevLogin(TEXT("Nick")); }) ]
                    + SHorizontalBox::Slot()[ Button(TEXT("Refresh"), [](auto& A){ A.RefreshProfile(); }) ]
                ]
                + SVerticalBox::Slot().AutoHeight().Padding(4)
                [ SNew(SHorizontalBox)
                    + SHorizontalBox::Slot()[ Name ]
                    + SHorizontalBox::Slot().AutoWidth()[ Button(TEXT("Save name"), [Name](auto& A){ A.UpdateDisplayName(Name->GetText().ToString()); }) ]
                ]
                + SVerticalBox::Slot().AutoHeight().Padding(4)
                [ SNew(SHorizontalBox)
                    + SHorizontalBox::Slot()[ Button(TEXT("Check API"), [](auto& A){ A.CheckConnection(); }) ]
                    + SHorizontalBox::Slot()[ Button(TEXT("Logout"), [](auto& A){ A.Logout(); }) ]
                    + SHorizontalBox::Slot()[ Button(TEXT("Close"), [](auto& A){ A.ClosePanel(); }) ]
                ]
            ]
        ]
    ];
    View->AddViewportWidgetContent(Panel.ToSharedRef(), 500);
    PC->SetShowMouseCursor(true);
    PC->SetInputMode(FInputModeGameAndUI().SetHideCursorDuringCapture(false));
    if (!IsBusy()) CheckConnection();
}
