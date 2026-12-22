// Notifications are only accessible from the outpost.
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

// Shared lobby and mission inbox. Only the explicit modal takes input.
bool USurvivorLobby::InboxVisible() const
{
    return SettingsVisible() && Audio->MenuPage==FOutpostAudio::EPage::Inbox;
}

void USurvivorLobby::OpenInbox(bool Invites)
{
    if(Audio && Audio->Lobby() && !Audio->Panel)
    {
        Audio->InviteView=Invites;
        Audio->ShowInbox();
    }
}

void FOutpostAudio::ShowInbox(int32 ConfirmKey)
{
    if(!Lobby() || !App.IsValid()) return;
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
    auto* White=FCoreStyle::Get().GetBrush("WhiteBrush");
    auto Style=[White](C Base,C Hover)
    {
        auto Brush=[White](C Tint){FSlateBrush B=*White; B.TintColor=Tint; return B;};
        FButtonStyle Result;
        Result.SetNormal(Brush(Base)).SetHovered(Brush(Hover)).SetPressed(Brush(Hover*.72f))
            .SetNormalPadding(FMargin(0)).SetPressedPadding(FMargin(0));
        return Result;
    };
    static const auto Matte=Style(C(.04f,.044f,.048f,.76f),C(.11f,.12f,.13f));
    static const auto Primary=Style(C(.49f,.032f,.015f),C(.68f,.056f,.029f));
    auto Button=[&](const FString& Label,bool Lit,TFunction<void()> Action)
    {
        return SNew(SButton).ButtonStyle(Lit?&Primary:&Matte)
            .ContentPadding(FMargin(15,8)).HAlign(HAlign_Center).VAlign(VAlign_Center)
            .OnClicked_Lambda([Action=MoveTemp(Action)](){Action();return FReply::Handled();})
            [SNew(STextBlock).Font(Outpost::Heading(13)).ColorAndOpacity(Paper).Text(FText::FromString(Label))];
    };
    auto Rows=SNew(SScrollBox);
    TSharedPtr<SWidget> Safe;
    auto List=SNew(SVerticalBox);
    auto Rule=[White](){
        return SNew(SBox).HeightOverride(1)[SNew(SBorder).Padding(0).BorderImage(White)
            .BorderBackgroundColor(C(1,1,1,.17f))];
    };
    const int32 Count=InviteView?App->PendingInvites():App->Unread();
    const bool Empty=InviteView?Count==0:App->Notes.Num()==App->PendingInvites();
    List->AddSlot().AutoHeight()[SNew(SHorizontalBox)
        +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)[SNew(SInboxGlyph,InviteView)]
        +SHorizontalBox::Slot().Padding(12,0).VAlign(VAlign_Center)
            [Text(ConfirmKey?TEXT("JOIN SQUAD?"):InviteView?TEXT("INVITES"):TEXT("NOTIFICATIONS"),21,Paper)]
        +SHorizontalBox::Slot().AutoWidth().VAlign(VAlign_Center)
            [Text(ConfirmKey?FString():(InviteView?FString::Printf(TEXT("%d PENDING"),Count):FString::Printf(TEXT("%d UNREAD"),Count)),12,Muted)]];
    List->AddSlot().AutoHeight().Padding(0,13)[Rule()];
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
        if(Empty)
            List->AddSlot().FillHeight(1).VAlign(VAlign_Center).HAlign(HAlign_Center)
                [Text(InviteView?TEXT("No pending invites"):TEXT("No notifications yet"),17,Muted)];
        for(const FOutpostNote& N:App->Notes)
        {
            if(N.Pending()!=InviteView) continue;
            const int32 Key=N.Key;
            auto Item=SNew(SHorizontalBox);
            Item->AddSlot().AutoWidth().VAlign(VAlign_Top).Padding(0,2,12,0)[SNew(SInboxGlyph,N.Pending())];
            Item->AddSlot().FillWidth(1)[SNew(SVerticalBox)
                +SVerticalBox::Slot().AutoHeight()[Text(N.Pending()?FString(TEXT("GAME INVITE")):N.Title,16,Paper)]
                +SVerticalBox::Slot().AutoHeight().Padding(0,3,0,0)[Text(N.Detail,14,Muted)]];
            auto Actions=SNew(SHorizontalBox);
            if(!InviteView && !N.Read)
                Actions->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(4,0)[Button(TEXT("Mark read"),false,[this,Key](){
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
                Actions->AddSlot().AutoWidth().VAlign(VAlign_Center).Padding(4,0)[Accept];
            }
            Actions->AddSlot().AutoWidth().VAlign(VAlign_Center)[Button(TEXT("Dismiss"),false,[this,Key](){
                if(App.IsValid()) App->Notes.RemoveAll([Key](const FOutpostNote& Entry){return Entry.Key==Key;});
                ShowInbox();
            })];
            Rows->AddSlot().Padding(0,0,0,7)[SNew(SHorizontalBox)
                +SHorizontalBox::Slot().AutoWidth()[SNew(SBox).WidthOverride(3)
                    [SNew(SBorder).Padding(0).BorderImage(White)
                        .BorderBackgroundColor(N.Read?C::Transparent:C(.59f,.045f,.02f))]]
                +SHorizontalBox::Slot()[SNew(SBorder).BorderImage(White)
                    .BorderBackgroundColor(N.Read?C(.04f,.045f,.05f,.28f):C(.065f,.07f,.075f,.46f)).Padding(14)
                    [SNew(SVerticalBox)
                        +SVerticalBox::Slot().AutoHeight()[Item]
                        +SVerticalBox::Slot().AutoHeight().HAlign(HAlign_Right).Padding(0,12,0,0)[Actions]]]];
        }
        if(!Empty) List->AddSlot().FillHeight(1)[Rows];
        const FString Hint=!App->SteamAvailable()?TEXT("Steam offline  /  Invites unavailable"):
            Local->GetNetMode()==NM_Client?TEXT("Leave your current squad to accept an invite."):
            TEXT("Steam invites expire after 5 minutes.");
        if(InviteView) List->AddSlot().AutoHeight().Padding(0,12)[Text(Hint,13,Muted)];
        List->AddSlot().AutoHeight().Padding(0,0,0,14)[Rule()];
        auto Footer=SNew(SHorizontalBox);
        Footer->AddSlot().HAlign(HAlign_Left)[Safe.ToSharedRef()];
        Footer->AddSlot().AutoWidth().Padding(0,0,6,0)[Button(InviteView?TEXT("Notifications"):TEXT("Invites"),false,[this](){
            InviteView=!InviteView;
            ShowInbox();
        })];
        if(!InviteView && Count) Footer->AddSlot().AutoWidth()[Button(TEXT("Mark all read"),false,[this](){
            if(App.IsValid()) for(auto& Entry:App->Notes) if(!Entry.Pending()) Entry.Read=true;
            ShowInbox();
        })];
        List->AddSlot().AutoHeight()[Footer];
    }
    Panel=SNew(SBorder).Padding(0).BorderImage(White).BorderBackgroundColor(C(0,0,0,.30f))
        [SNew(SScaleBox).Stretch(EStretch::ScaleToFit)
            [SNew(SBox).WidthOverride(1280).HeightOverride(720).HAlign(HAlign_Right).VAlign(VAlign_Center)
                .Padding(FMargin(0,0,20,0))
                [SNew(SBox).WidthOverride(474).HeightOverride(ConfirmKey?234:564)
                    [SNew(SBackgroundBlur).BlurStrength(9.f).Padding(0)
                        [SNew(SBorder).BorderImage(White).BorderBackgroundColor(C(.002f,.003f,.004f,.83f)).Padding(22)[List]]]]]];
    if(Indicator) Indicator->SetVisibility(EVisibility::Collapsed);
    View->AddViewportWidgetContent(Panel.ToSharedRef(),500);
    Local->SetShowMouseCursor(true);
    Local->SetInputMode(FInputModeUIOnly().SetWidgetToFocus(Safe));
}
