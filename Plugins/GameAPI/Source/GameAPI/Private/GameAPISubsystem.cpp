#include "GameAPISubsystem.h"
#include "Engine/World.h"
#include "HttpModule.h"
#include "Interfaces/IHttpResponse.h"
#include "Serialization/JsonSerializer.h"
#include "Widgets/SWidget.h"

IMPLEMENT_MODULE(FDefaultModuleImpl, GameAPI)

void UGameAPISubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    BaseUrl.RemoveFromEnd(TEXT("/"));
#if !UE_BUILD_SHIPPING && !UE_BUILD_TEST
    FWorldDelegates::OnWorldTickStart.AddUObject(this, &ThisClass::TickPanel);
#endif
}

void UGameAPISubsystem::Deinitialize()
{
    FWorldDelegates::OnWorldTickStart.RemoveAll(this);
    ClosePanel();
    if (Pending)
    {
        Pending->OnProcessRequestComplete().Unbind();
        Pending->CancelRequest();
        Pending.Reset();
    }
    Token.Empty();
    Super::Deinitialize();
}

bool UGameAPISubsystem::IsAuthenticated() const
{
    return !Token.IsEmpty() && FDateTime::UtcNow() < Expiry;
}

void UGameAPISubsystem::DevLogin(const FString& Account)
{
#if UE_BUILD_SHIPPING || UE_BUILD_TEST
    Finish(false, TEXT("Development login disabled"));
#else
    Send(EOp::Login, Account);
#endif
}
void UGameAPISubsystem::CheckConnection() { Send(EOp::Check); }
void UGameAPISubsystem::RefreshProfile() { Send(EOp::Read); }
void UGameAPISubsystem::UpdateDisplayName(const FString& Name) { Send(EOp::Update, Name); }
void UGameAPISubsystem::Logout() { Send(EOp::Logout); }

void UGameAPISubsystem::ClearSession()
{
    Token.Empty();
    Profile = {};
    OnProfileChanged.Broadcast(Profile);
}

void UGameAPISubsystem::Finish(bool Success, const FString& Message)
{
    LastMessage = Message;
    OnRequestFinished.Broadcast(Success, LastMessage);
}

void UGameAPISubsystem::Send(EOp Op, const FString& Value)
{
    if (Pending) return Finish(false, TEXT("Request already in progress"));
    if (!Token.IsEmpty() && !IsAuthenticated()) ClearSession();
    if (Op == EOp::Login && IsAuthenticated()) return Finish(false, TEXT("Log out first"));
    const bool Private = Op != EOp::Check && Op != EOp::Login;
    if (Private && !IsAuthenticated()) return Finish(false, TEXT("Please sign in"));
    if (!BaseUrl.StartsWith(TEXT("https://")) && BaseUrl != TEXT("http://localhost:5080") &&
        BaseUrl != TEXT("http://127.0.0.1:5080"))
        return Finish(false, TEXT("Use HTTPS or local development port 5080"));

    FString Path = TEXT("/api/v1/me");
    FString Verb = TEXT("GET");
    switch (Op)
    {
        case EOp::Check: Path = TEXT("/health/ready"); break;
        case EOp::Login: Path = TEXT("/api/v1/auth/dev-login"); Verb = TEXT("POST"); break;
        case EOp::Update: Verb = TEXT("PATCH"); break;
        case EOp::Logout: Path = TEXT("/api/v1/auth/logout"); Verb = TEXT("POST"); break;
        default: break;
    }
    Pending = FHttpModule::Get().CreateRequest();
    Pending->SetURL(BaseUrl + Path);
    Pending->SetVerb(Verb);
    Pending->SetTimeout(FMath::Clamp(TimeoutSeconds, 1.f, 30.f));
    if (Private) Pending->SetHeader(TEXT("Authorization"), TEXT("Bearer ") + Token);
    if (Op == EOp::Login || Op == EOp::Update)
    {
        auto Body = MakeShared<FJsonObject>();
        Body->SetStringField(Op == EOp::Login ? TEXT("account") : TEXT("displayName"), Value);
        FString Json;
        FJsonSerializer::Serialize(Body, TJsonWriterFactory<>::Create(&Json));
        Pending->SetHeader(TEXT("Content-Type"), TEXT("application/json"));
        Pending->SetContentAsString(Json);
    }
    Pending->OnProcessRequestComplete().BindUObject(this, &ThisClass::Complete, Op);
    const auto Request = Pending;
    if (!Request->ProcessRequest() && Request == Pending) Complete(Request, nullptr, false, Op);
}

void UGameAPISubsystem::Complete(FHttpRequestPtr Request, FHttpResponsePtr Response, bool Connected, EOp Op)
{
    if (Request != Pending) return;
    Pending.Reset();
    const int32 Code = Connected && Response ? Response->GetResponseCode() : 0;
    Status = Code > 0 && Code < 500 ? EGameAPIStatus::Online : EGameAPIStatus::Offline;
    if (Op == EOp::Logout || Code == 401) ClearSession();
    if (Code == 0) return Finish(false, TEXT("Backend unavailable or timed out"));
    if (Op == EOp::Logout && Code == 204) return Finish(true, TEXT("Signed out"));

    TSharedPtr<FJsonObject> Body;
    const bool Parsed = FJsonSerializer::Deserialize(TJsonReaderFactory<>::Create(Response->GetContentAsString()), Body) && Body;
    if (Code != 200)
    {
        FString Title;
        if (Parsed) Body->TryGetStringField(TEXT("title"), Title);
        return Finish(false, FString::Printf(TEXT("HTTP %d  %s"), Code, *Title.Left(128)));
    }
    const FString Invalid = TEXT("Invalid backend response");
    if (!Parsed) return Finish(false, Invalid);
    if (Op == EOp::Check)
    {
        FString State;
        const bool Ready = Body->TryGetStringField(TEXT("status"), State) && State == TEXT("ready");
        return Finish(Ready, Ready ? TEXT("Backend ready") : Invalid);
    }
    const TSharedPtr<FJsonObject>* Data = &Body;
    FString NewToken, Until, Id, Created, Login;
    FDateTime Expires;
    if (Op == EOp::Login && (!Body->TryGetObjectField(TEXT("profile"), Data) ||
        !Body->TryGetStringField(TEXT("token"), NewToken) || NewToken.Len() != 64 ||
        !Body->TryGetStringField(TEXT("expiresAt"), Until) || !FDateTime::ParseIso8601(*Until, Expires)))
        return Finish(false, Invalid);
    FGamePlayerProfile Next;
    if (!Data || !Data->IsValid() || !(*Data)->TryGetStringField(TEXT("id"), Id) ||
        !FGuid::Parse(Id, Next.Id) || !(*Data)->TryGetStringField(TEXT("displayName"), Next.DisplayName) ||
        !(*Data)->TryGetStringField(TEXT("createdAt"), Created) || !FDateTime::ParseIso8601(*Created, Next.CreatedAt) ||
        !(*Data)->TryGetStringField(TEXT("lastLoginAt"), Login) || !FDateTime::ParseIso8601(*Login, Next.LastLoginAt))
        return Finish(false, Invalid);
    if (Op == EOp::Login)
    {
        Token = MoveTemp(NewToken);
        Expiry = Expires;
    }
    Profile = Next;
    OnProfileChanged.Broadcast(Profile);
    Finish(true, TEXT("Profile synced"));
}
