// Shared lobby and mission inbox. Only the explicit modal takes input.
bool USurvivorLobby::InboxVisible() const
{
    return SettingsVisible() && Audio->MenuPage==FOutpostAudio::EPage::Inbox;
}

void USurvivorLobby::OpenInbox()
{
    if(Audio && !Audio->Panel) Audio->ShowInbox();
}

void FOutpostAudio::ShowInbox(int32 ConfirmKey)
{
    if(!Local.IsValid() || !App.IsValid()) return;
    auto* View=Local->GetWorld()->GetGameViewport();
    if(!View) return;
    Stop();
    Local->FlushPressedKeys();
    RemovePanel(View);
    MenuPage=EPage::Inbox;
    InboxRevision=App->Revision;
    using C=FLinearColor;
    const C Paper(.94f,.92f,.88f),Muted(.58f,.57f,.55f);
    auto Text=[](const FString& S,int Size,C Color)
    {
        return SNew(STextBlock).Font(Outpost::Heading(Size)).Text(FText::FromString(S))
            .ColorAndOpacity(Color).AutoWrapText(true);
    };
    auto Button=[&](const FString& Label,bool Lit,TFunction<void()> Action)
    {
        return SNew(Outpost::SEmber,Lit,Outpost::EFace::Action)
            .ButtonStyle(&FCoreStyle::Get().GetWidgetStyle<FButtonStyle>("NoBorder"))
            .ContentPadding(FMargin(15,10)).HAlign(HAlign_Center).VAlign(VAlign_Center)
            .OnClicked_Lambda([Action=MoveTemp(Action)](){Action();return FReply::Handled();})
            [SNew(STextBlock).Font(Outpost::Heading(14)).ColorAndOpacity(Paper).Text(FText::FromString(Label))];
    };
    auto* White=FCoreStyle::Get().GetBrush("WhiteBrush");
    auto Rows=SNew(SScrollBox);
    TSharedPtr<SWidget> Safe;
    auto List=SNew(SVerticalBox);
    List->AddSlot().AutoHeight().Padding(0,0,0,12)[Text(ConfirmKey?TEXT("JOIN SQUAD?"):TEXT("NOTIFICATIONS"),27,Paper)];
    if(ConfirmKey)
    {
        Safe=Button(TEXT("Cancel"),false,[this](){ShowInbox();});
        List->AddSlot().AutoHeight().Padding(0,8,0,28)
            [Text(TEXT("Joining will close your hosted lobby and disconnect its players. Continue?"),17,Paper)];
        List->AddSlot().AutoHeight()[SNew(SHorizontalBox)
            +SHorizontalBox::Slot()[Safe.ToSharedRef()]
            +SHorizontalBox::Slot().Padding(10,0,0,0)[Button(TEXT("Leave and join"),true,[this,ConfirmKey](){
                if(App.IsValid()) App->AcceptInvite(ConfirmKey,true);
                ShowInbox();
            })]];
    }
    else
    {
        Safe=Button(TEXT("Back"),false,[this](){Back();});
        const FString Hint=!App->SteamAvailable()?TEXT("Steam unavailable. Invitations require a Steam session."):
            !Lobby()?TEXT("Return to the lobby to accept an invitation."):
            Local->GetNetMode()==NM_Client?TEXT("Already in a squad. Invitations remain here for five minutes."):
            TEXT("Steam invitations expire here after five minutes.");
        List->AddSlot().AutoHeight().Padding(0,0,0,14)[Text(Hint,14,Muted)];
        if(App->Notes.IsEmpty()) Rows->AddSlot().Padding(0,32)[Text(TEXT("No notifications yet."),17,Muted)];
        for(const FOutpostNote& N:App->Notes)
        {
            const int32 Key=N.Key;
            auto Item=SNew(SHorizontalBox);
            Item->AddSlot().FillWidth(1).VAlign(VAlign_Center).Padding(0,0,10,0)[SNew(SVerticalBox)
                +SVerticalBox::Slot().AutoHeight()[Text(N.Title,17,Paper)]
                +SVerticalBox::Slot().AutoHeight().Padding(0,4,0,0)[Text(N.Detail,14,Muted)]];
            if(!N.Read)
                Item->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(4,0)[Button(TEXT("Mark read"),false,[this,Key](){
                    if(App.IsValid()) for(auto& Entry:App->Notes) if(Entry.Key==Key) Entry.Read=true;
                    ShowInbox();
                })];
            if(N.Pending())
            {
                auto Accept=Button(TEXT("Accept"),true,[this,Key](){
                    if(!App.IsValid() || !Local.IsValid() || !App->AcceptAllowed()) return;
                    if(Local->GetNetMode()==NM_ListenServer) ShowInbox(Key);
                    else { App->AcceptInvite(Key); ShowInbox(); }
                });
                Accept->SetEnabled(TAttribute<bool>::CreateLambda([this](){return App.IsValid() && App->AcceptAllowed();}));
                Item->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(4,0)[Accept];
            }
            Item->AddSlot().AutoWidth().VAlign(VAlign_Center)[Button(TEXT("Dismiss"),false,[this,Key](){
                if(App.IsValid()) App->Notes.RemoveAll([Key](const FOutpostNote& Entry){return Entry.Key==Key;});
                ShowInbox();
            })];
            Rows->AddSlot().Padding(0,3)[SNew(SBorder).BorderImage(White)
                .BorderBackgroundColor(N.Read?C(.012f,.013f,.015f):C(.077f,.018f,.014f)).Padding(14)[Item]];
        }
        List->AddSlot().FillHeight(1)[Rows];
        List->AddSlot().AutoHeight().Padding(0,14,0,0)[SNew(SHorizontalBox)
            +SHorizontalBox::Slot().AutoWidth()[Safe.ToSharedRef()]
            +SHorizontalBox::Slot().AutoWidth().Padding(10,0,0,0)
                [Button(TEXT("Mark all read"),false,[this](){
                    if(App.IsValid()) for(auto& Entry:App->Notes) Entry.Read=true;
                    ShowInbox();
                })]];
    }
    Panel=SNew(SBorder).BorderImage(White).BorderBackgroundColor(C(0,0,0,.69f))
        [SNew(SScaleBox).Stretch(EStretch::ScaleToFit)
            [SNew(SBox).WidthOverride(1280).HeightOverride(720).HAlign(HAlign_Center).VAlign(VAlign_Center)
                [SNew(SBox).WidthOverride(750).HeightOverride(ConfirmKey?228:514)
                    [SNew(SBorder).BorderImage(White).BorderBackgroundColor(C(.005f,.006f,.008f,.99f)).Padding(25)[List]]]]];
    if(Indicator) Indicator->SetVisibility(EVisibility::Collapsed);
    View->AddViewportWidgetContent(Panel.ToSharedRef(),500);
    Local->SetShowMouseCursor(true);
    Local->SetInputMode(FInputModeUIOnly().SetWidgetToFocus(Safe));
}
