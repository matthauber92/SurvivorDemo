// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "SurvivorLobby.h"
#include "Engine/GameInstance.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeSurvivorLobby() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_UGameInstanceSubsystem(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_AGameModeBase(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_AGameStateBase(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_AHUD(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_APawn(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_APlayerController(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_APlayerState(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_SurvivorLobby(ETypeConstructPhase);
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadController(ETypeConstructPhase);
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadHUD(ETypeConstructPhase);
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadMode(ETypeConstructPhase);
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadPlayer(ETypeConstructPhase);
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadStandIn(ETypeConstructPhase);
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadState(ETypeConstructPhase);
SURVIVORLOBBY_API UClass* Z_Construct_UClass_USurvivorLobby(ETypeConstructPhase);
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadController(ETypeConstructPhase);
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadHUD(ETypeConstructPhase);
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadMode(ETypeConstructPhase);
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadPlayer(ETypeConstructPhase);
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadStandIn(ETypeConstructPhase);
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadState(ETypeConstructPhase);
SURVIVORLOBBY_API UClass* Z_Construct_UClass_USurvivorLobby(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class USurvivorLobby ***********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_USurvivorLobby_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "IncludePath", "SurvivorLobby.h" },
		{ "ModuleRelativePath", "Private/SurvivorLobby.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class USurvivorLobby constinit property declarations ***************************
// ********** End Class USurvivorLobby constinit property declarations *****************************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<USurvivorLobby>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UGameInstanceSubsystem,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_SurvivorLobby,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_USurvivorLobby,
	nullptr,
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	0,
	0,
	0x000000A0u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_USurvivorLobby;
UClass* Z_Construct_UClass_USurvivorLobby(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = USurvivorLobby;
		if (!Z_Registration_Info_UClass_USurvivorLobby.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SurvivorLobby"),
				Z_Registration_Info_UClass_USurvivorLobby.InnerSingleton,
				nullptr,
				DataSizeOf<TClass>(),
				alignof(TClass),
				TClass::StaticClassFlags,
				TClass::StaticClassCastFlags(),
				TClass::StaticConfigName(),
				(UClass::ClassConstructorType)InternalConstructor<TClass>,
				(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
				UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
				&TClass::Super::StaticClass,
				&TClass::WithinClass::StaticClass
			);
		}
		return Z_Registration_Info_UClass_USurvivorLobby.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_USurvivorLobby.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_USurvivorLobby.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_USurvivorLobby.OuterSingleton;
}
#undef UHT_STATICS
USurvivorLobby::USurvivorLobby(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, USurvivorLobby);
USurvivorLobby::~USurvivorLobby() {}
// ********** End Class USurvivorLobby *************************************************************

// ********** Begin Class ASquadState **************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_ASquadState_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "HideCategories", "Input Movement Collision Rendering HLOD WorldPartition DataLayers Transformation" },
		{ "IncludePath", "SurvivorLobby.h" },
		{ "ModuleRelativePath", "Private/SurvivorLobby.h" },
		{ "ShowCategories", "Input|MouseInput Input|TouchInput" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Ballot_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Low byte is the destination, remaining bits invalidate stale ready votes.\n" },
#endif
		{ "ModuleRelativePath", "Private/SurvivorLobby.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Low byte is the destination, remaining bits invalidate stale ready votes." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class ASquadState constinit property declarations ******************************
	static const UECodeGen_Private::FUInt32PropertyParams NewProp_Ballot;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class ASquadState constinit property declarations ********************************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ASquadState>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class ASquadState Property Definitions *****************************************
const UECodeGen_Private::FUInt32PropertyParams UHT_STATICS::NewProp_Ballot = { "Ballot", nullptr, (EPropertyFlags)0x0010000000000020, UECodeGen_Private::EPropertyGenFlags::UInt32, nullptr, nullptr, 1, STRUCT_OFFSET(ASquadState, Ballot), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Ballot_MetaData), NewProp_Ballot_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Ballot,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class ASquadState Property Definitions *******************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_AGameStateBase,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_SurvivorLobby,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_ASquadState,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	UHT_STATICS::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	0,
	0x008002A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_ASquadState;
UClass* Z_Construct_UClass_ASquadState(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = ASquadState;
		if (!Z_Registration_Info_UClass_ASquadState.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SquadState"),
				Z_Registration_Info_UClass_ASquadState.InnerSingleton,
				nullptr,
				DataSizeOf<TClass>(),
				alignof(TClass),
				TClass::StaticClassFlags,
				TClass::StaticClassCastFlags(),
				TClass::StaticConfigName(),
				(UClass::ClassConstructorType)InternalConstructor<TClass>,
				(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
				UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
				&TClass::Super::StaticClass,
				&TClass::WithinClass::StaticClass
			);
		}
		return Z_Registration_Info_UClass_ASquadState.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_ASquadState.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ASquadState.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_ASquadState.OuterSingleton;
}
#if VALIDATE_CLASS_REPS
void ASquadState::ValidateGeneratedRepEnums(const TArray<struct FRepRecord>& ClassReps) const
{
	static FName Name_Ballot(TEXT("Ballot"));
	const bool bIsValid = true
		&& Name_Ballot == ClassReps[(int32)ENetFields_Private::Ballot].Property->GetFName();
	checkf(bIsValid, TEXT("UHT Generated Rep Indices do not match runtime populated Rep Indices for properties in ASquadState"));
}
#endif
#undef UHT_STATICS
ASquadState::ASquadState(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, ASquadState);
ASquadState::~ASquadState() {}
// ********** End Class ASquadState ****************************************************************

// ********** Begin Class ASquadMode ***************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_ASquadMode_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "HideCategories", "Info Rendering MovementReplication Replication Actor Input Movement Collision Rendering HLOD WorldPartition DataLayers Transformation" },
		{ "IncludePath", "SurvivorLobby.h" },
		{ "ModuleRelativePath", "Private/SurvivorLobby.h" },
		{ "ShowCategories", "Input|MouseInput Input|TouchInput" },
	};
#endif // WITH_METADATA

// ********** Begin Class ASquadMode constinit property declarations *******************************
// ********** End Class ASquadMode constinit property declarations *********************************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ASquadMode>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_AGameModeBase,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_SurvivorLobby,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_ASquadMode,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	0,
	0,
	0x008002ACu,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_ASquadMode;
UClass* Z_Construct_UClass_ASquadMode(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = ASquadMode;
		if (!Z_Registration_Info_UClass_ASquadMode.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SquadMode"),
				Z_Registration_Info_UClass_ASquadMode.InnerSingleton,
				nullptr,
				DataSizeOf<TClass>(),
				alignof(TClass),
				TClass::StaticClassFlags,
				TClass::StaticClassCastFlags(),
				TClass::StaticConfigName(),
				(UClass::ClassConstructorType)InternalConstructor<TClass>,
				(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
				UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
				&TClass::Super::StaticClass,
				&TClass::WithinClass::StaticClass
			);
		}
		return Z_Registration_Info_UClass_ASquadMode.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_ASquadMode.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ASquadMode.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_ASquadMode.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, ASquadMode);
ASquadMode::~ASquadMode() {}
// ********** End Class ASquadMode *****************************************************************

// ********** Begin Class ASquadPlayer *************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_ASquadPlayer_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "HideCategories", "Input Movement Collision Rendering HLOD WorldPartition DataLayers Transformation" },
		{ "IncludePath", "SurvivorLobby.h" },
		{ "ModuleRelativePath", "Private/SurvivorLobby.h" },
		{ "ShowCategories", "Input|MouseInput Input|TouchInput" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Seat_MetaData[] = {
		{ "ModuleRelativePath", "Private/SurvivorLobby.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Ready_MetaData[] = {
		{ "ModuleRelativePath", "Private/SurvivorLobby.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class ASquadPlayer constinit property declarations *****************************
	static const UECodeGen_Private::FIntPropertyParams NewProp_Seat;
	static void NewProp_Ready_SetBit(void* Obj)
	{
		((ASquadPlayer*)Obj)->Ready = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_Ready;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class ASquadPlayer constinit property declarations *******************************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ASquadPlayer>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class ASquadPlayer Property Definitions ****************************************
const UECodeGen_Private::FIntPropertyParams UHT_STATICS::NewProp_Seat = { "Seat", nullptr, (EPropertyFlags)0x0010000000000020, UECodeGen_Private::EPropertyGenFlags::Int, nullptr, nullptr, 1, STRUCT_OFFSET(ASquadPlayer, Seat), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Seat_MetaData), NewProp_Seat_MetaData) };
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_Ready = { "Ready", nullptr, (EPropertyFlags)0x0010000000000020, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(ASquadPlayer), &UHT_STATICS::NewProp_Ready_SetBit, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Ready_MetaData), NewProp_Ready_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Seat,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Ready,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class ASquadPlayer Property Definitions ******************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_APlayerState,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_SurvivorLobby,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_ASquadPlayer,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	UHT_STATICS::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	0,
	0x008002A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_ASquadPlayer;
UClass* Z_Construct_UClass_ASquadPlayer(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = ASquadPlayer;
		if (!Z_Registration_Info_UClass_ASquadPlayer.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SquadPlayer"),
				Z_Registration_Info_UClass_ASquadPlayer.InnerSingleton,
				nullptr,
				DataSizeOf<TClass>(),
				alignof(TClass),
				TClass::StaticClassFlags,
				TClass::StaticClassCastFlags(),
				TClass::StaticConfigName(),
				(UClass::ClassConstructorType)InternalConstructor<TClass>,
				(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
				UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
				&TClass::Super::StaticClass,
				&TClass::WithinClass::StaticClass
			);
		}
		return Z_Registration_Info_UClass_ASquadPlayer.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_ASquadPlayer.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ASquadPlayer.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_ASquadPlayer.OuterSingleton;
}
#if VALIDATE_CLASS_REPS
void ASquadPlayer::ValidateGeneratedRepEnums(const TArray<struct FRepRecord>& ClassReps) const
{
	static FName Name_Seat(TEXT("Seat"));
	static FName Name_Ready(TEXT("Ready"));
	const bool bIsValid = true
		&& Name_Seat == ClassReps[(int32)ENetFields_Private::Seat].Property->GetFName()
		&& Name_Ready == ClassReps[(int32)ENetFields_Private::Ready].Property->GetFName();
	checkf(bIsValid, TEXT("UHT Generated Rep Indices do not match runtime populated Rep Indices for properties in ASquadPlayer"));
}
#endif
#undef UHT_STATICS
ASquadPlayer::ASquadPlayer(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, ASquadPlayer);
ASquadPlayer::~ASquadPlayer() {}
// ********** End Class ASquadPlayer ***************************************************************

// ********** Begin Class ASquadController Function SelectDestination ******************************
struct SquadController_eventSelectDestination_Parms
{
	uint8 Index;
};
static FName NAME_ASquadController_SelectDestination = FName(TEXT("SelectDestination"));
void ASquadController::SelectDestination(uint8 Index)
{
	SquadController_eventSelectDestination_Parms Parms;
	Parms.Index=Index;
	UFunction* Func = FindFunctionChecked(NAME_ASquadController_SelectDestination);
	ProcessEvent(Func,&Parms);
}
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_ASquadController_SelectDestination_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "Private/SurvivorLobby.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function SelectDestination constinit property declarations *********************
	static const UECodeGen_Private::FBytePropertyParams NewProp_Index;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function SelectDestination constinit property declarations ***********************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function SelectDestination Property Definitions ********************************
const UECodeGen_Private::FBytePropertyParams UHT_STATICS::NewProp_Index = { "Index", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Byte, nullptr, nullptr, 1, STRUCT_OFFSET(SquadController_eventSelectDestination_Parms, Index), nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Index,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function SelectDestination Property Definitions **********************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_ASquadController, nullptr, "SelectDestination", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<SquadController_eventSelectDestination_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00220CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(SquadController_eventSelectDestination_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ASquadController_SelectDestination(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(ASquadController::execSelectDestination)
{
	P_GET_PROPERTY(FByteProperty,Z_Param_Index);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SelectDestination_Implementation(Z_Param_Index);
	P_NATIVE_END;
}
// ********** End Class ASquadController Function SelectDestination ********************************

// ********** Begin Class ASquadController Function SetSquadReady **********************************
struct SquadController_eventSetSquadReady_Parms
{
	bool Value;
	uint32 Ballot;
};
static FName NAME_ASquadController_SetSquadReady = FName(TEXT("SetSquadReady"));
void ASquadController::SetSquadReady(bool Value, uint32 Ballot)
{
	SquadController_eventSetSquadReady_Parms Parms;
	Parms.Value=Value ? true : false;
	Parms.Ballot=Ballot;
	UFunction* Func = FindFunctionChecked(NAME_ASquadController_SetSquadReady);
	ProcessEvent(Func,&Parms);
}
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_ASquadController_SetSquadReady_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "Private/SurvivorLobby.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function SetSquadReady constinit property declarations *************************
	static void NewProp_Value_SetBit(void* Obj)
	{
		((SquadController_eventSetSquadReady_Parms*)Obj)->Value = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_Value;
	static const UECodeGen_Private::FUInt32PropertyParams NewProp_Ballot;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function SetSquadReady constinit property declarations ***************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function SetSquadReady Property Definitions ************************************
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_Value = { "Value", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(SquadController_eventSetSquadReady_Parms), &UHT_STATICS::NewProp_Value_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FUInt32PropertyParams UHT_STATICS::NewProp_Ballot = { "Ballot", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::UInt32, nullptr, nullptr, 1, STRUCT_OFFSET(SquadController_eventSetSquadReady_Parms, Ballot), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Value,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Ballot,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function SetSquadReady Property Definitions **************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_ASquadController, nullptr, "SetSquadReady", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<SquadController_eventSetSquadReady_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00220CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(SquadController_eventSetSquadReady_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ASquadController_SetSquadReady(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(ASquadController::execSetSquadReady)
{
	P_GET_UBOOL(Z_Param_Value);
	P_GET_PROPERTY(FUInt32Property,Z_Param_Ballot);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SetSquadReady_Implementation(Z_Param_Value,Z_Param_Ballot);
	P_NATIVE_END;
}
// ********** End Class ASquadController Function SetSquadReady ************************************

// ********** Begin Class ASquadController Function StartSquad *************************************
static FName NAME_ASquadController_StartSquad = FName(TEXT("StartSquad"));
void ASquadController::StartSquad()
{
	UFunction* Func = FindFunctionChecked(NAME_ASquadController_StartSquad);
	ProcessEvent(Func,NULL);
}
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_ASquadController_StartSquad_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "Private/SurvivorLobby.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function StartSquad constinit property declarations ****************************
// ********** End Function StartSquad constinit property declarations ******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_ASquadController, nullptr, "StartSquad", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00220CC0, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
UFunction* Z_Construct_UFunction_ASquadController_StartSquad(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(ASquadController::execStartSquad)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->StartSquad_Implementation();
	P_NATIVE_END;
}
// ********** End Class ASquadController Function StartSquad ***************************************

// ********** Begin Class ASquadController *********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_ASquadController_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "HideCategories", "Collision Rendering Transformation" },
		{ "IncludePath", "SurvivorLobby.h" },
		{ "ModuleRelativePath", "Private/SurvivorLobby.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class ASquadController constinit property declarations *************************
// ********** End Class ASquadController constinit property declarations ***************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("SelectDestination"), .Pointer = &ASquadController::execSelectDestination },
		{ .NameUTF8 = UTF8TEXT("SetSquadReady"), .Pointer = &ASquadController::execSetSquadReady },
		{ .NameUTF8 = UTF8TEXT("StartSquad"), .Pointer = &ASquadController::execStartSquad },
	};
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_ASquadController_SelectDestination, "SelectDestination" }, // c2d5f662de5ccbb0235cf7ebacdbe01ead75e188
		{ &Z_Construct_UFunction_ASquadController_SetSquadReady, "SetSquadReady" }, // 2982601f83c78e7638fe355d66d6a7cf6f7ba87f
		{ &Z_Construct_UFunction_ASquadController_StartSquad, "StartSquad" }, // 24c3744c7b0f6892700bf0fe3b4ce9eea530df62
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ASquadController>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_APlayerController,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_SurvivorLobby,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_ASquadController,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	0,
	0,
	0x008002A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static void ASquadController_StaticRegisterNativesASquadController()
{
	UClass* Class = ASquadController::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, 		MakeConstArrayView(UHT_STATICS::Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_ASquadController;
UClass* Z_Construct_UClass_ASquadController(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = ASquadController;
		if (!Z_Registration_Info_UClass_ASquadController.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SquadController"),
				Z_Registration_Info_UClass_ASquadController.InnerSingleton,
				ASquadController_StaticRegisterNativesASquadController,
				DataSizeOf<TClass>(),
				alignof(TClass),
				TClass::StaticClassFlags,
				TClass::StaticClassCastFlags(),
				TClass::StaticConfigName(),
				(UClass::ClassConstructorType)InternalConstructor<TClass>,
				(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
				UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
				&TClass::Super::StaticClass,
				&TClass::WithinClass::StaticClass
			);
		}
		return Z_Registration_Info_UClass_ASquadController.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_ASquadController.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ASquadController.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_ASquadController.OuterSingleton;
}
#undef UHT_STATICS
ASquadController::ASquadController(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, ASquadController);
ASquadController::~ASquadController() {}
// ********** End Class ASquadController ***********************************************************

// ********** Begin Class ASquadStandIn ************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_ASquadStandIn_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "HideCategories", "Navigation" },
		{ "IncludePath", "SurvivorLobby.h" },
		{ "ModuleRelativePath", "Private/SurvivorLobby.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class ASquadStandIn constinit property declarations ****************************
// ********** End Class ASquadStandIn constinit property declarations ******************************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ASquadStandIn>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_APawn,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_SurvivorLobby,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_ASquadStandIn,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	0,
	0,
	0x008000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_ASquadStandIn;
UClass* Z_Construct_UClass_ASquadStandIn(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = ASquadStandIn;
		if (!Z_Registration_Info_UClass_ASquadStandIn.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SquadStandIn"),
				Z_Registration_Info_UClass_ASquadStandIn.InnerSingleton,
				nullptr,
				DataSizeOf<TClass>(),
				alignof(TClass),
				TClass::StaticClassFlags,
				TClass::StaticClassCastFlags(),
				TClass::StaticConfigName(),
				(UClass::ClassConstructorType)InternalConstructor<TClass>,
				(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
				UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
				&TClass::Super::StaticClass,
				&TClass::WithinClass::StaticClass
			);
		}
		return Z_Registration_Info_UClass_ASquadStandIn.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_ASquadStandIn.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ASquadStandIn.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_ASquadStandIn.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, ASquadStandIn);
ASquadStandIn::~ASquadStandIn() {}
// ********** End Class ASquadStandIn **************************************************************

// ********** Begin Class ASquadHUD ****************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_ASquadHUD_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "HideCategories", "Rendering Actor Input Replication" },
		{ "IncludePath", "SurvivorLobby.h" },
		{ "ModuleRelativePath", "Private/SurvivorLobby.h" },
		{ "ShowCategories", "Input|MouseInput Input|TouchInput" },
	};
#endif // WITH_METADATA

// ********** Begin Class ASquadHUD constinit property declarations ********************************
// ********** End Class ASquadHUD constinit property declarations **********************************
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ASquadHUD>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_AHUD,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_SurvivorLobby,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_ASquadHUD,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	nullptr,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	0,
	0,
	0,
	0x008002ACu,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
FClassRegistrationInfo Z_Registration_Info_UClass_ASquadHUD;
UClass* Z_Construct_UClass_ASquadHUD(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = ASquadHUD;
		if (!Z_Registration_Info_UClass_ASquadHUD.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SquadHUD"),
				Z_Registration_Info_UClass_ASquadHUD.InnerSingleton,
				nullptr,
				DataSizeOf<TClass>(),
				alignof(TClass),
				TClass::StaticClassFlags,
				TClass::StaticClassCastFlags(),
				TClass::StaticConfigName(),
				(UClass::ClassConstructorType)InternalConstructor<TClass>,
				(UClass::ClassVTableHelperCtorCallerType)InternalVTableHelperCtorCaller<TClass>,
				UOBJECT_CPPCLASS_STATICFUNCTIONS_FORCLASS(TClass),
				&TClass::Super::StaticClass,
				&TClass::WithinClass::StaticClass
			);
		}
		return Z_Registration_Info_UClass_ASquadHUD.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_ASquadHUD.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ASquadHUD.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_ASquadHUD.OuterSingleton;
}
#undef UHT_STATICS
ASquadHUD::ASquadHUD(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, ASquadHUD);
ASquadHUD::~ASquadHUD() {}
// ********** End Class ASquadHUD ******************************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h__Script_SurvivorLobby_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_USurvivorLobby, TEXT("USurvivorLobby"), &Z_Registration_Info_UClass_USurvivorLobby, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(USurvivorLobby), 3032669744U) },
		{ Z_Construct_UClass_ASquadState, TEXT("ASquadState"), &Z_Registration_Info_UClass_ASquadState, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ASquadState), 3827830272U) },
		{ Z_Construct_UClass_ASquadMode, TEXT("ASquadMode"), &Z_Registration_Info_UClass_ASquadMode, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ASquadMode), 2692823923U) },
		{ Z_Construct_UClass_ASquadPlayer, TEXT("ASquadPlayer"), &Z_Registration_Info_UClass_ASquadPlayer, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ASquadPlayer), 1631953777U) },
		{ Z_Construct_UClass_ASquadController, TEXT("ASquadController"), &Z_Registration_Info_UClass_ASquadController, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ASquadController), 129375729U) },
		{ Z_Construct_UClass_ASquadStandIn, TEXT("ASquadStandIn"), &Z_Registration_Info_UClass_ASquadStandIn, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ASquadStandIn), 164433217U) },
		{ Z_Construct_UClass_ASquadHUD, TEXT("ASquadHUD"), &Z_Registration_Info_UClass_ASquadHUD, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ASquadHUD), 782761609U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h__Script_SurvivorLobby_8a321ec6cb476fceb5e072cde377a7495710cf69{
	TEXT("/Script/SurvivorLobby"),
	UHT_STATICS::ClassInfo, UE_ARRAY_COUNT(UHT_STATICS::ClassInfo),
	nullptr, 0,
	nullptr, 0,
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS
