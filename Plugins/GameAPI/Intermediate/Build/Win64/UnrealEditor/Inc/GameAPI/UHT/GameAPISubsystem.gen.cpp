// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "GameAPISubsystem.h"
#include "Engine/GameInstance.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeGameAPISubsystem() {}

// ********** Begin Cross Module References ********************************************************
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FDateTime(ETypeConstructPhase);
COREUOBJECT_API UScriptStruct* Z_Construct_UScriptStruct_FGuid(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_UGameInstanceSubsystem(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_GameAPI(ETypeConstructPhase);
GAMEAPI_API UEnum* Z_Construct_UEnum_GameAPI_EGameAPIStatus(ETypeConstructPhase);
GAMEAPI_API UClass* Z_Construct_UClass_UGameAPISubsystem(ETypeConstructPhase);
GAMEAPI_API UScriptStruct* Z_Construct_UScriptStruct_FGamePlayerProfile(ETypeConstructPhase);
GAMEAPI_API UFunction* Z_Construct_UDelegateFunction_GameAPI_GameProfileChanged__DelegateSignature(ETypeConstructPhase);
GAMEAPI_API UFunction* Z_Construct_UDelegateFunction_GameAPI_GameRequestFinished__DelegateSignature(ETypeConstructPhase);
GAMEAPI_API UClass* Z_Construct_UClass_UGameAPISubsystem(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin ScriptStruct FGamePlayerProfile ************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UScriptStruct_FGamePlayerProfile_Statics
struct UHT_STATICS
{
	static inline consteval int32 GetStructSize() { return DataSizeOf<FGamePlayerProfile>(); }
	static inline consteval int16 GetStructAlignment() { return alignof(FGamePlayerProfile); }
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Id_MetaData[] = {
		{ "Category", "GameAPI" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_DisplayName_MetaData[] = {
		{ "Category", "GameAPI" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_CreatedAt_MetaData[] = {
		{ "Category", "GameAPI" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LastLoginAt_MetaData[] = {
		{ "Category", "GameAPI" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin ScriptStruct FGamePlayerProfile constinit property declarations ****************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Id;
	static const UECodeGen_Private::FStrPropertyParams NewProp_DisplayName;
	static const UECodeGen_Private::FStructPropertyParams NewProp_CreatedAt;
	static const UECodeGen_Private::FStructPropertyParams NewProp_LastLoginAt;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End ScriptStruct FGamePlayerProfile constinit property declarations ******************
	static void* NewStructOps()
	{
		return (UScriptStruct::ICppStructOps*)new UScriptStruct::TCppStructOps<FGamePlayerProfile>();
	}
	static const UECodeGen_Private::FStructParams StructParams;
}; // struct UHT_STATICS

// ********** Begin ScriptStruct FGamePlayerProfile Property Definitions ***************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Id = { "Id", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(FGamePlayerProfile, Id), Z_Construct_UScriptStruct_FGuid, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Id_MetaData), NewProp_Id_MetaData) };
const UECodeGen_Private::FStrPropertyParams UHT_STATICS::NewProp_DisplayName = { "DisplayName", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Str, nullptr, nullptr, 1, STRUCT_OFFSET(FGamePlayerProfile, DisplayName), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_DisplayName_MetaData), NewProp_DisplayName_MetaData) };
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_CreatedAt = { "CreatedAt", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(FGamePlayerProfile, CreatedAt), Z_Construct_UScriptStruct_FDateTime, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_CreatedAt_MetaData), NewProp_CreatedAt_MetaData) };
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_LastLoginAt = { "LastLoginAt", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(FGamePlayerProfile, LastLoginAt), Z_Construct_UScriptStruct_FDateTime, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LastLoginAt_MetaData), NewProp_LastLoginAt_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Id,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_DisplayName,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_CreatedAt,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_LastLoginAt,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End ScriptStruct FGamePlayerProfile Property Definitions *****************************
const UECodeGen_Private::FStructParams UHT_STATICS::StructParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_GameAPI,
	nullptr,
	&NewStructOps,
	"GamePlayerProfile",
	UHT_STATICS::PropPointers,
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	DataSizeOf<FGamePlayerProfile>(),
	alignof(FGamePlayerProfile),
	RF_Public|RF_Transient|RF_MarkAsNative,
	EStructFlags(0x00000201),
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FStructRegistrationInfo Z_Registration_Info_UScriptStruct_FGamePlayerProfile;
UScriptStruct* Z_Construct_UScriptStruct_FGamePlayerProfile(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!Z_Registration_Info_UScriptStruct_FGamePlayerProfile.OuterSingleton)
		{
			Z_Registration_Info_UScriptStruct_FGamePlayerProfile.OuterSingleton = GetStaticStruct(Z_Construct_UScriptStruct_FGamePlayerProfile, (UObject*)Z_Construct_UPackage__Script_GameAPI(ETypeConstructPhase::Outer), TEXT("GamePlayerProfile"));
		}
		return Z_Registration_Info_UScriptStruct_FGamePlayerProfile.OuterSingleton;
	}
	if (!Z_Registration_Info_UScriptStruct_FGamePlayerProfile.InnerSingleton)
	{
		UECodeGen_Private::ConstructUScriptStruct(Z_Registration_Info_UScriptStruct_FGamePlayerProfile.InnerSingleton, UHT_STATICS::StructParams);
	}
	return CastChecked<UScriptStruct>(Z_Registration_Info_UScriptStruct_FGamePlayerProfile.InnerSingleton);
}
#undef UHT_STATICS
// ********** End ScriptStruct FGamePlayerProfile **************************************************

// ********** Begin Enum EGameAPIStatus ************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UEnum_GameAPI_EGameAPIStatus_Statics
template<> GAMEAPI_NON_ATTRIBUTED_API UEnum* StaticEnum<EGameAPIStatus>()
{
	return Z_Construct_UEnum_GameAPI_EGameAPIStatus(ETypeConstructPhase::Outer);
}
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "BlueprintType", "true" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
		{ "Offline.Name", "EGameAPIStatus::Offline" },
		{ "Online.Name", "EGameAPIStatus::Online" },
		{ "Unknown.Name", "EGameAPIStatus::Unknown" },
	};
#endif // WITH_METADATA
	static constexpr UECodeGen_Private::FEnumeratorParam Enumerators[] = {
		{ "EGameAPIStatus::Unknown", (int64)EGameAPIStatus::Unknown },
		{ "EGameAPIStatus::Online", (int64)EGameAPIStatus::Online },
		{ "EGameAPIStatus::Offline", (int64)EGameAPIStatus::Offline },
	};
	static const UECodeGen_Private::FEnumParams EnumParams;
}; // struct UHT_STATICS 
const UECodeGen_Private::FEnumParams UHT_STATICS::EnumParams = {
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_GameAPI,
	nullptr,
	"EGameAPIStatus",
	"EGameAPIStatus",
	UHT_STATICS::Enumerators,
	RF_Public|RF_Transient|RF_MarkAsNative,
	UE_ARRAY_COUNT(UHT_STATICS::Enumerators),
	EEnumFlags::None,
	(uint8)UEnum::ECppForm::EnumClass,
	(uint8)UEnum::EUnderlyingType::uint8,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static FEnumRegistrationInfo ZRIE_EGameAPIStatus;
UEnum* Z_Construct_UEnum_GameAPI_EGameAPIStatus(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Outer)
	{
		if (!ZRIE_EGameAPIStatus.OuterSingleton)
		{
			ZRIE_EGameAPIStatus.OuterSingleton = GetStaticEnum(Z_Construct_UEnum_GameAPI_EGameAPIStatus, (UObject*)Z_Construct_UPackage__Script_GameAPI(ETypeConstructPhase::Outer), TEXT("EGameAPIStatus"));
		}
		return ZRIE_EGameAPIStatus.OuterSingleton;
	}
	if (!ZRIE_EGameAPIStatus.InnerSingleton)
	{
		UECodeGen_Private::ConstructUEnum(ZRIE_EGameAPIStatus.InnerSingleton, UHT_STATICS::EnumParams);
	}
	return ZRIE_EGameAPIStatus.InnerSingleton;
}
#undef UHT_STATICS
// ********** End Enum EGameAPIStatus **************************************************************

// ********** Begin Delegate FGameProfileChanged ***************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UDelegateFunction_GameAPI_GameProfileChanged__DelegateSignature_Statics
struct UHT_STATICS
{
	struct _Script_GameAPI_eventGameProfileChanged_Parms
	{
		FGamePlayerProfile Profile;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FGameProfileChanged constinit property declarations *******************
	static const UECodeGen_Private::FStructPropertyParams NewProp_Profile;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Delegate FGameProfileChanged constinit property declarations *********************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};

// ********** Begin Delegate FGameProfileChanged Property Definitions ******************************
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Profile = { "Profile", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_GameAPI_eventGameProfileChanged_Parms, Profile), Z_Construct_UScriptStruct_FGamePlayerProfile, METADATA_PARAMS(0, nullptr) }; // 360837c6164655cdb511f5eea3e3a952c6f1e43f
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Profile,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Delegate FGameProfileChanged Property Definitions ********************************
const UECodeGen_Private::FDelegateFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UPackage__Script_GameAPI, nullptr, "GameProfileChanged__DelegateSignature", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::_Script_GameAPI_eventGameProfileChanged_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::_Script_GameAPI_eventGameProfileChanged_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_GameAPI_GameProfileChanged__DelegateSignature(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
// ********** End Delegate FGameProfileChanged *****************************************************

// ********** Begin Delegate FGameRequestFinished **************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UDelegateFunction_GameAPI_GameRequestFinished__DelegateSignature_Statics
struct UHT_STATICS
{
	struct _Script_GameAPI_eventGameRequestFinished_Parms
	{
		bool Success;
		FString Message;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Delegate FGameRequestFinished constinit property declarations ******************
	static void NewProp_Success_SetBit(void* Obj)
	{
		((_Script_GameAPI_eventGameRequestFinished_Parms*)Obj)->Success = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_Success;
	static const UECodeGen_Private::FStrPropertyParams NewProp_Message;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Delegate FGameRequestFinished constinit property declarations ********************
	static const UECodeGen_Private::FDelegateFunctionParams FuncParams;
};

// ********** Begin Delegate FGameRequestFinished Property Definitions *****************************
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_Success = { "Success", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(_Script_GameAPI_eventGameRequestFinished_Parms), &UHT_STATICS::NewProp_Success_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FStrPropertyParams UHT_STATICS::NewProp_Message = { "Message", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, nullptr, nullptr, 1, STRUCT_OFFSET(_Script_GameAPI_eventGameRequestFinished_Parms, Message), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Success,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Message,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Delegate FGameRequestFinished Property Definitions *******************************
const UECodeGen_Private::FDelegateFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UPackage__Script_GameAPI, nullptr, "GameRequestFinished__DelegateSignature", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::_Script_GameAPI_eventGameRequestFinished_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00130000, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::_Script_GameAPI_eventGameRequestFinished_Parms) < MAX_uint16);
UFunction* Z_Construct_UDelegateFunction_GameAPI_GameRequestFinished__DelegateSignature(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUDelegateFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
// ********** End Delegate FGameRequestFinished ****************************************************

// ********** Begin Class UGameAPISubsystem Function CheckConnection *******************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UGameAPISubsystem_CheckConnection_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "GameAPI" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function CheckConnection constinit property declarations ***********************
// ********** End Function CheckConnection constinit property declarations *************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UGameAPISubsystem, nullptr, "CheckConnection", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
UFunction* Z_Construct_UFunction_UGameAPISubsystem_CheckConnection(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UGameAPISubsystem::execCheckConnection)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->CheckConnection();
	P_NATIVE_END;
}
// ********** End Class UGameAPISubsystem Function CheckConnection *********************************

// ********** Begin Class UGameAPISubsystem Function DevLogin **************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UGameAPISubsystem_DevLogin_Statics
struct UHT_STATICS
{
	struct GameAPISubsystem_eventDevLogin_Parms
	{
		FString Account;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "GameAPI" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Account_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA

// ********** Begin Function DevLogin constinit property declarations ******************************
	static const UECodeGen_Private::FStrPropertyParams NewProp_Account;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function DevLogin constinit property declarations ********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function DevLogin Property Definitions *****************************************
const UECodeGen_Private::FStrPropertyParams UHT_STATICS::NewProp_Account = { "Account", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, nullptr, nullptr, 1, STRUCT_OFFSET(GameAPISubsystem_eventDevLogin_Parms, Account), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Account_MetaData), NewProp_Account_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Account,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function DevLogin Property Definitions *******************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UGameAPISubsystem, nullptr, "DevLogin", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::GameAPISubsystem_eventDevLogin_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::GameAPISubsystem_eventDevLogin_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UGameAPISubsystem_DevLogin(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UGameAPISubsystem::execDevLogin)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_Account);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->DevLogin(Z_Param_Account);
	P_NATIVE_END;
}
// ********** End Class UGameAPISubsystem Function DevLogin ****************************************

// ********** Begin Class UGameAPISubsystem Function IsAuthenticated *******************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UGameAPISubsystem_IsAuthenticated_Statics
struct UHT_STATICS
{
	struct GameAPISubsystem_eventIsAuthenticated_Parms
	{
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "GameAPI" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function IsAuthenticated constinit property declarations ***********************
	static void NewProp_ReturnValue_SetBit(void* Obj)
	{
		((GameAPISubsystem_eventIsAuthenticated_Parms*)Obj)->ReturnValue = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function IsAuthenticated constinit property declarations *************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function IsAuthenticated Property Definitions **********************************
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(GameAPISubsystem_eventIsAuthenticated_Parms), &UHT_STATICS::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function IsAuthenticated Property Definitions ************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UGameAPISubsystem, nullptr, "IsAuthenticated", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::GameAPISubsystem_eventIsAuthenticated_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::GameAPISubsystem_eventIsAuthenticated_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UGameAPISubsystem_IsAuthenticated(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UGameAPISubsystem::execIsAuthenticated)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->IsAuthenticated();
	P_NATIVE_END;
}
// ********** End Class UGameAPISubsystem Function IsAuthenticated *********************************

// ********** Begin Class UGameAPISubsystem Function IsBusy ****************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UGameAPISubsystem_IsBusy_Statics
struct UHT_STATICS
{
	struct GameAPISubsystem_eventIsBusy_Parms
	{
		bool ReturnValue;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "GameAPI" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function IsBusy constinit property declarations ********************************
	static void NewProp_ReturnValue_SetBit(void* Obj)
	{
		((GameAPISubsystem_eventIsBusy_Parms*)Obj)->ReturnValue = 1;
	}
	static const UECodeGen_Private::FBoolPropertyParams NewProp_ReturnValue;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function IsBusy constinit property declarations **********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function IsBusy Property Definitions *******************************************
const UECodeGen_Private::FBoolPropertyParams UHT_STATICS::NewProp_ReturnValue = { "ReturnValue", nullptr, (EPropertyFlags)0x0010000000000580, UECodeGen_Private::EPropertyGenFlags::Bool | UECodeGen_Private::EPropertyGenFlags::NativeBool, nullptr, nullptr, 1, sizeof(bool), sizeof(GameAPISubsystem_eventIsBusy_Parms), &UHT_STATICS::NewProp_ReturnValue_SetBit, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_ReturnValue,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function IsBusy Property Definitions *********************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UGameAPISubsystem, nullptr, "IsBusy", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::GameAPISubsystem_eventIsBusy_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x54020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::GameAPISubsystem_eventIsBusy_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UGameAPISubsystem_IsBusy(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UGameAPISubsystem::execIsBusy)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	*(bool*)Z_Param__Result=P_THIS->IsBusy();
	P_NATIVE_END;
}
// ********** End Class UGameAPISubsystem Function IsBusy ******************************************

// ********** Begin Class UGameAPISubsystem Function Logout ****************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UGameAPISubsystem_Logout_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "GameAPI" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function Logout constinit property declarations ********************************
// ********** End Function Logout constinit property declarations **********************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UGameAPISubsystem, nullptr, "Logout", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
UFunction* Z_Construct_UFunction_UGameAPISubsystem_Logout(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UGameAPISubsystem::execLogout)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->Logout();
	P_NATIVE_END;
}
// ********** End Class UGameAPISubsystem Function Logout ******************************************

// ********** Begin Class UGameAPISubsystem Function RefreshProfile ********************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UGameAPISubsystem_RefreshProfile_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "GameAPI" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Function RefreshProfile constinit property declarations ************************
// ********** End Function RefreshProfile constinit property declarations **************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UGameAPISubsystem, nullptr, "RefreshProfile", nullptr, 0, 0, RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
UFunction* Z_Construct_UFunction_UGameAPISubsystem_RefreshProfile(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UGameAPISubsystem::execRefreshProfile)
{
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->RefreshProfile();
	P_NATIVE_END;
}
// ********** End Class UGameAPISubsystem Function RefreshProfile **********************************

// ********** Begin Class UGameAPISubsystem Function UpdateDisplayName *****************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_UGameAPISubsystem_UpdateDisplayName_Statics
struct UHT_STATICS
{
	struct GameAPISubsystem_eventUpdateDisplayName_Parms
	{
		FString NewName;
	};
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "Category", "GameAPI" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_NewName_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA

// ********** Begin Function UpdateDisplayName constinit property declarations *********************
	static const UECodeGen_Private::FStrPropertyParams NewProp_NewName;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function UpdateDisplayName constinit property declarations ***********************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function UpdateDisplayName Property Definitions ********************************
const UECodeGen_Private::FStrPropertyParams UHT_STATICS::NewProp_NewName = { "NewName", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Str, nullptr, nullptr, 1, STRUCT_OFFSET(GameAPISubsystem_eventUpdateDisplayName_Parms, NewName), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_NewName_MetaData), NewProp_NewName_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_NewName,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function UpdateDisplayName Property Definitions **********************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_UGameAPISubsystem, nullptr, "UpdateDisplayName", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<UHT_STATICS::GameAPISubsystem_eventUpdateDisplayName_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x04020401, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(UHT_STATICS::GameAPISubsystem_eventUpdateDisplayName_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_UGameAPISubsystem_UpdateDisplayName(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(UGameAPISubsystem::execUpdateDisplayName)
{
	P_GET_PROPERTY(FStrProperty,Z_Param_NewName);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->UpdateDisplayName(Z_Param_NewName);
	P_NATIVE_END;
}
// ********** End Class UGameAPISubsystem Function UpdateDisplayName *******************************

// ********** Begin Class UGameAPISubsystem ********************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_UGameAPISubsystem_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "IncludePath", "GameAPISubsystem.h" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnProfileChanged_MetaData[] = {
		{ "Category", "GameAPI" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_OnRequestFinished_MetaData[] = {
		{ "Category", "GameAPI" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Profile_MetaData[] = {
		{ "Category", "GameAPI" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Status_MetaData[] = {
		{ "Category", "GameAPI" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_LastMessage_MetaData[] = {
		{ "Category", "GameAPI" },
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_BaseUrl_MetaData[] = {
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_TimeoutSeconds_MetaData[] = {
		{ "ModuleRelativePath", "Public/GameAPISubsystem.h" },
	};
#endif // WITH_METADATA

// ********** Begin Class UGameAPISubsystem constinit property declarations ************************
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnProfileChanged;
	static const UECodeGen_Private::FMulticastDelegatePropertyParams NewProp_OnRequestFinished;
	static const UECodeGen_Private::FStructPropertyParams NewProp_Profile;
	static const UECodeGen_Private::FBytePropertyParams NewProp_Status_Underlying;
	static const UECodeGen_Private::FEnumPropertyParams NewProp_Status;
	static const UECodeGen_Private::FStrPropertyParams NewProp_LastMessage;
	static const UECodeGen_Private::FStrPropertyParams NewProp_BaseUrl;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_TimeoutSeconds;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Class UGameAPISubsystem constinit property declarations **************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("CheckConnection"), .Pointer = &UGameAPISubsystem::execCheckConnection },
		{ .NameUTF8 = UTF8TEXT("DevLogin"), .Pointer = &UGameAPISubsystem::execDevLogin },
		{ .NameUTF8 = UTF8TEXT("IsAuthenticated"), .Pointer = &UGameAPISubsystem::execIsAuthenticated },
		{ .NameUTF8 = UTF8TEXT("IsBusy"), .Pointer = &UGameAPISubsystem::execIsBusy },
		{ .NameUTF8 = UTF8TEXT("Logout"), .Pointer = &UGameAPISubsystem::execLogout },
		{ .NameUTF8 = UTF8TEXT("RefreshProfile"), .Pointer = &UGameAPISubsystem::execRefreshProfile },
		{ .NameUTF8 = UTF8TEXT("UpdateDisplayName"), .Pointer = &UGameAPISubsystem::execUpdateDisplayName },
	};
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_UGameAPISubsystem_CheckConnection, "CheckConnection" }, // 49817942806c58aa8e2985f14dd12e2a20a22177
		{ &Z_Construct_UFunction_UGameAPISubsystem_DevLogin, "DevLogin" }, // b233cc339486dbdd4f09a2e953a403f66052877b
		{ &Z_Construct_UFunction_UGameAPISubsystem_IsAuthenticated, "IsAuthenticated" }, // 4fcf6bfc25ced62467ae6e1d1b0e6e8c4425df5c
		{ &Z_Construct_UFunction_UGameAPISubsystem_IsBusy, "IsBusy" }, // fc39fc2d96c102b1d0cf541fc7c8cf83d69b3862
		{ &Z_Construct_UFunction_UGameAPISubsystem_Logout, "Logout" }, // 9b1e035456f805747dd05eadaad8e83c2a0a9baf
		{ &Z_Construct_UFunction_UGameAPISubsystem_RefreshProfile, "RefreshProfile" }, // e1e051f14313d2ef52cd854dc9445d836809ac8a
		{ &Z_Construct_UFunction_UGameAPISubsystem_UpdateDisplayName, "UpdateDisplayName" }, // 7e409fdeaf9bda58e30bb78bb5c9de3d858c6dca
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<UGameAPISubsystem>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS

// ********** Begin Class UGameAPISubsystem Property Definitions ***********************************
const UECodeGen_Private::FMulticastDelegatePropertyParams UHT_STATICS::NewProp_OnProfileChanged = { "OnProfileChanged", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, nullptr, nullptr, 1, STRUCT_OFFSET(UGameAPISubsystem, OnProfileChanged), Z_Construct_UDelegateFunction_GameAPI_GameProfileChanged__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnProfileChanged_MetaData), NewProp_OnProfileChanged_MetaData) }; // bfd92962a41f4bc27fd733c1eb9a9a83dafa32b8
const UECodeGen_Private::FMulticastDelegatePropertyParams UHT_STATICS::NewProp_OnRequestFinished = { "OnRequestFinished", nullptr, (EPropertyFlags)0x0010000010080000, UECodeGen_Private::EPropertyGenFlags::InlineMulticastDelegate, nullptr, nullptr, 1, STRUCT_OFFSET(UGameAPISubsystem, OnRequestFinished), Z_Construct_UDelegateFunction_GameAPI_GameRequestFinished__DelegateSignature, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_OnRequestFinished_MetaData), NewProp_OnRequestFinished_MetaData) }; // d34762b34e1caff62e1e26b5dfdfe397e27bc284
const UECodeGen_Private::FStructPropertyParams UHT_STATICS::NewProp_Profile = { "Profile", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Struct, nullptr, nullptr, 1, STRUCT_OFFSET(UGameAPISubsystem, Profile), Z_Construct_UScriptStruct_FGamePlayerProfile, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Profile_MetaData), NewProp_Profile_MetaData) }; // 360837c6164655cdb511f5eea3e3a952c6f1e43f
const UECodeGen_Private::FBytePropertyParams UHT_STATICS::NewProp_Status_Underlying = { "UnderlyingType", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FEnumPropertyParams UHT_STATICS::NewProp_Status = { "Status", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Enum, nullptr, nullptr, 1, STRUCT_OFFSET(UGameAPISubsystem, Status), Z_Construct_UEnum_GameAPI_EGameAPIStatus, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Status_MetaData), NewProp_Status_MetaData) }; // 3cde2f47a79e08ef12fb524345eff25f7806907d
const UECodeGen_Private::FStrPropertyParams UHT_STATICS::NewProp_LastMessage = { "LastMessage", nullptr, (EPropertyFlags)0x0010000000000014, UECodeGen_Private::EPropertyGenFlags::Str, nullptr, nullptr, 1, STRUCT_OFFSET(UGameAPISubsystem, LastMessage), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_LastMessage_MetaData), NewProp_LastMessage_MetaData) };
const UECodeGen_Private::FStrPropertyParams UHT_STATICS::NewProp_BaseUrl = { "BaseUrl", nullptr, (EPropertyFlags)0x0040000000004000, UECodeGen_Private::EPropertyGenFlags::Str, nullptr, nullptr, 1, STRUCT_OFFSET(UGameAPISubsystem, BaseUrl), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_BaseUrl_MetaData), NewProp_BaseUrl_MetaData) };
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_TimeoutSeconds = { "TimeoutSeconds", nullptr, (EPropertyFlags)0x0040000000004000, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(UGameAPISubsystem, TimeoutSeconds), METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_TimeoutSeconds_MetaData), NewProp_TimeoutSeconds_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_OnProfileChanged,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_OnRequestFinished,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Profile,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Status_Underlying,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Status,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_LastMessage,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_BaseUrl,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_TimeoutSeconds,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Class UGameAPISubsystem Property Definitions *************************************
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_UGameInstanceSubsystem,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_GameAPI,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_UGameAPISubsystem,
	"Game",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	UHT_STATICS::PropPointers,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	UE_ARRAY_COUNT(UHT_STATICS::PropPointers),
	0,
	0x009000A4u,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static void UGameAPISubsystem_StaticRegisterNativesUGameAPISubsystem()
{
	UClass* Class = UGameAPISubsystem::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, 		MakeConstArrayView(UHT_STATICS::Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_UGameAPISubsystem;
UClass* Z_Construct_UClass_UGameAPISubsystem(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = UGameAPISubsystem;
		if (!Z_Registration_Info_UClass_UGameAPISubsystem.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("GameAPISubsystem"),
				Z_Registration_Info_UClass_UGameAPISubsystem.InnerSingleton,
				UGameAPISubsystem_StaticRegisterNativesUGameAPISubsystem,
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
		return Z_Registration_Info_UClass_UGameAPISubsystem.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_UGameAPISubsystem.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_UGameAPISubsystem.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_UGameAPISubsystem.OuterSingleton;
}
#undef UHT_STATICS
UGameAPISubsystem::UGameAPISubsystem(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer) {}
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, UGameAPISubsystem);
UGameAPISubsystem::~UGameAPISubsystem() {}
// ********** End Class UGameAPISubsystem **********************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_SurvivorDemo_Plugins_GameAPI_Source_GameAPI_Public_GameAPISubsystem_h__Script_GameAPI_Statics
struct UHT_STATICS
{
	static constexpr FEnumRegisterCompiledInInfo EnumInfo[] = {
		{ Z_Construct_UEnum_GameAPI_EGameAPIStatus, TEXT("EGameAPIStatus"), &ZRIE_EGameAPIStatus, CONSTRUCT_RELOAD_VERSION_INFO(FEnumReloadVersionInfo, 1021194055U) },
	};
	static constexpr FStructRegisterCompiledInInfo ScriptStructInfo[] = {
		{ Z_Construct_UScriptStruct_FGamePlayerProfile, Z_Construct_UScriptStruct_FGamePlayerProfile_Statics::NewStructOps, TEXT("GamePlayerProfile"),&Z_Registration_Info_UScriptStruct_FGamePlayerProfile, CONSTRUCT_RELOAD_VERSION_INFO(FStructReloadVersionInfo, sizeof(FGamePlayerProfile), 906508230U) },
	};
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_UGameAPISubsystem, TEXT("UGameAPISubsystem"), &Z_Registration_Info_UClass_UGameAPISubsystem, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(UGameAPISubsystem), 737209556U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_SurvivorDemo_Plugins_GameAPI_Source_GameAPI_Public_GameAPISubsystem_h__Script_GameAPI_c20c299d85450fac3430b68a9be6fdf4696f9837{
	TEXT("/Script/GameAPI"),
	UHT_STATICS::ClassInfo, UE_ARRAY_COUNT(UHT_STATICS::ClassInfo),
	UHT_STATICS::ScriptStructInfo, UE_ARRAY_COUNT(UHT_STATICS::ScriptStructInfo),
	UHT_STATICS::EnumInfo, UE_ARRAY_COUNT(UHT_STATICS::EnumInfo),
	nullptr, 0,
};
#undef UHT_STATICS
// ********** End Registration *********************************************************************
#undef UHT_STRUCT_BASE

PRAGMA_ENABLE_DEPRECATION_WARNINGS
