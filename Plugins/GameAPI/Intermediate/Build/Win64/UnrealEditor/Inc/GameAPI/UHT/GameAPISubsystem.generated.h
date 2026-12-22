// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "GameAPISubsystem.h"

#ifdef GAMEAPI_GameAPISubsystem_generated_h
#error "GameAPISubsystem.generated.h already included, missing '#pragma once' in GameAPISubsystem.h"
#endif
#define GAMEAPI_GameAPISubsystem_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "Templates/IsUEnumClass.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
struct FGamePlayerProfile;

// ********** Begin ScriptStruct FGamePlayerProfile ************************************************
struct Z_Construct_UScriptStruct_FGamePlayerProfile_Statics;
GAMEAPI_API UScriptStruct* Z_Construct_UScriptStruct_FGamePlayerProfile(ETypeConstructPhase);

#define FID_SurvivorDemo_Plugins_GameAPI_Source_GameAPI_Public_GameAPISubsystem_h_11_GENERATED_BODY \
	friend struct ::Z_Construct_UScriptStruct_FGamePlayerProfile_Statics; \
	UE_NODEBUG static UScriptStruct* StaticStruct() { return Z_Construct_UScriptStruct_FGamePlayerProfile(ETypeConstructPhase::Inner); }


struct FGamePlayerProfile;
// ********** End ScriptStruct FGamePlayerProfile **************************************************

// ********** Begin Class UGameAPISubsystem ********************************************************
#define FID_SurvivorDemo_Plugins_GameAPI_Source_GameAPI_Public_GameAPISubsystem_h_27_RPC_WRAPPERS_NO_PURE_DECLS \
	DECLARE_FUNCTION(execIsBusy); \
	DECLARE_FUNCTION(execIsAuthenticated); \
	DECLARE_FUNCTION(execCheckConnection); \
	DECLARE_FUNCTION(execLogout); \
	DECLARE_FUNCTION(execUpdateDisplayName); \
	DECLARE_FUNCTION(execRefreshProfile); \
	DECLARE_FUNCTION(execDevLogin);


struct Z_Construct_UClass_UGameAPISubsystem_Statics;
GAMEAPI_API UClass* Z_Construct_UClass_UGameAPISubsystem(ETypeConstructPhase);

#define FID_SurvivorDemo_Plugins_GameAPI_Source_GameAPI_Public_GameAPISubsystem_h_27_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_UGameAPISubsystem_Statics; \
	friend GAMEAPI_API UClass* ::Z_Construct_UClass_UGameAPISubsystem(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(UGameAPISubsystem, UGameInstanceSubsystem, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/GameAPI"), Z_Construct_UClass_UGameAPISubsystem) \
	DECLARE_SERIALIZER(UGameAPISubsystem) \
	static constexpr const TCHAR* StaticConfigName() {return TEXT("Game");} \



#define FID_SurvivorDemo_Plugins_GameAPI_Source_GameAPI_Public_GameAPISubsystem_h_27_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API UGameAPISubsystem(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	UGameAPISubsystem(UGameAPISubsystem&&) = delete; \
	UGameAPISubsystem(const UGameAPISubsystem&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, UGameAPISubsystem); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(UGameAPISubsystem); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(UGameAPISubsystem) \
	NO_API virtual ~UGameAPISubsystem();


#define FID_SurvivorDemo_Plugins_GameAPI_Source_GameAPI_Public_GameAPISubsystem_h_24_PROLOG
#define FID_SurvivorDemo_Plugins_GameAPI_Source_GameAPI_Public_GameAPISubsystem_h_27_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_SurvivorDemo_Plugins_GameAPI_Source_GameAPI_Public_GameAPISubsystem_h_27_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_SurvivorDemo_Plugins_GameAPI_Source_GameAPI_Public_GameAPISubsystem_h_27_INCLASS_NO_PURE_DECLS \
	FID_SurvivorDemo_Plugins_GameAPI_Source_GameAPI_Public_GameAPISubsystem_h_27_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class UGameAPISubsystem;

// ********** End Class UGameAPISubsystem **********************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_SurvivorDemo_Plugins_GameAPI_Source_GameAPI_Public_GameAPISubsystem_h

// ********** Begin Enum EGameAPIStatus ************************************************************
#define FOREACH_ENUM_EGAMEAPISTATUS(op) \
	op(EGameAPIStatus::Unknown) \
	op(EGameAPIStatus::Online) \
	op(EGameAPIStatus::Offline) 

enum class EGameAPIStatus : uint8;
template<> struct TIsUEnumClass<EGameAPIStatus> { enum { Value = true }; };
template<> UE_NODEBUG GAMEAPI_NON_ATTRIBUTED_API UEnum* StaticEnum<EGameAPIStatus>();
// ********** End Enum EGameAPIStatus **************************************************************

PRAGMA_ENABLE_DEPRECATION_WARNINGS
