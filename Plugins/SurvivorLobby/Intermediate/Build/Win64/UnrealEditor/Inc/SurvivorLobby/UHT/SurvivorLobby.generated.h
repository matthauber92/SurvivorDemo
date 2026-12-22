// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "SurvivorLobby.h"

#ifdef SURVIVORLOBBY_SurvivorLobby_generated_h
#error "SurvivorLobby.generated.h already included, missing '#pragma once' in SurvivorLobby.h"
#endif
#define SURVIVORLOBBY_SurvivorLobby_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS

// ********** Begin Class USurvivorLobby ***********************************************************
struct Z_Construct_UClass_USurvivorLobby_Statics;
SURVIVORLOBBY_API UClass* Z_Construct_UClass_USurvivorLobby(ETypeConstructPhase);

#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_17_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_USurvivorLobby_Statics; \
	friend SURVIVORLOBBY_API UClass* ::Z_Construct_UClass_USurvivorLobby(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(USurvivorLobby, UGameInstanceSubsystem, COMPILED_IN_FLAGS(0), CASTCLASS_None, TEXT("/Script/SurvivorLobby"), Z_Construct_UClass_USurvivorLobby) \
	DECLARE_SERIALIZER(USurvivorLobby)


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_17_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API USurvivorLobby(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	USurvivorLobby(USurvivorLobby&&) = delete; \
	USurvivorLobby(const USurvivorLobby&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, USurvivorLobby); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(USurvivorLobby); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(USurvivorLobby) \
	NO_API virtual ~USurvivorLobby();


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_14_PROLOG
#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_17_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_17_INCLASS_NO_PURE_DECLS \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_17_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class USurvivorLobby;

// ********** End Class USurvivorLobby *************************************************************

// ********** Begin Class ASquadState **************************************************************
struct Z_Construct_UClass_ASquadState_Statics;
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadState(ETypeConstructPhase);

#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_51_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ASquadState_Statics; \
	friend SURVIVORLOBBY_API UClass* ::Z_Construct_UClass_ASquadState(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ASquadState, AGameStateBase, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/SurvivorLobby"), Z_Construct_UClass_ASquadState) \
	DECLARE_SERIALIZER(ASquadState) \
	enum class ENetFields_Private : uint16 \
	{ \
		NETFIELD_REP_START=(uint16)((int32)Super::ENetFields_Private::NETFIELD_REP_END + (int32)1), \
		Ballot=NETFIELD_REP_START, \
		NETFIELD_REP_END=Ballot	}; \
	DECLARE_VALIDATE_GENERATED_REP_ENUMS(NO_API)


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_51_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API ASquadState(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	ASquadState(ASquadState&&) = delete; \
	ASquadState(const ASquadState&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ASquadState); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ASquadState); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(ASquadState) \
	NO_API virtual ~ASquadState();


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_48_PROLOG
#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_51_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_51_INCLASS_NO_PURE_DECLS \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_51_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ASquadState;

// ********** End Class ASquadState ****************************************************************

// ********** Begin Class ASquadMode ***************************************************************
struct Z_Construct_UClass_ASquadMode_Statics;
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadMode(ETypeConstructPhase);

#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_61_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ASquadMode_Statics; \
	friend SURVIVORLOBBY_API UClass* ::Z_Construct_UClass_ASquadMode(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ASquadMode, AGameModeBase, COMPILED_IN_FLAGS(0 | CLASS_Transient | CLASS_Config), CASTCLASS_None, TEXT("/Script/SurvivorLobby"), Z_Construct_UClass_ASquadMode) \
	DECLARE_SERIALIZER(ASquadMode)


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_61_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ASquadMode(ASquadMode&&) = delete; \
	ASquadMode(const ASquadMode&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ASquadMode); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ASquadMode); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(ASquadMode) \
	NO_API virtual ~ASquadMode();


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_58_PROLOG
#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_61_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_61_INCLASS_NO_PURE_DECLS \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_61_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ASquadMode;

// ********** End Class ASquadMode *****************************************************************

// ********** Begin Class ASquadPlayer *************************************************************
struct Z_Construct_UClass_ASquadPlayer_Statics;
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadPlayer(ETypeConstructPhase);

#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_79_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ASquadPlayer_Statics; \
	friend SURVIVORLOBBY_API UClass* ::Z_Construct_UClass_ASquadPlayer(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ASquadPlayer, APlayerState, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/SurvivorLobby"), Z_Construct_UClass_ASquadPlayer) \
	DECLARE_SERIALIZER(ASquadPlayer) \
	enum class ENetFields_Private : uint16 \
	{ \
		NETFIELD_REP_START=(uint16)((int32)Super::ENetFields_Private::NETFIELD_REP_END + (int32)1), \
		Seat=NETFIELD_REP_START, \
		Ready, \
		NETFIELD_REP_END=Ready	}; \
	DECLARE_VALIDATE_GENERATED_REP_ENUMS(NO_API)


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_79_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API ASquadPlayer(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	ASquadPlayer(ASquadPlayer&&) = delete; \
	ASquadPlayer(const ASquadPlayer&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ASquadPlayer); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ASquadPlayer); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(ASquadPlayer) \
	NO_API virtual ~ASquadPlayer();


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_76_PROLOG
#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_79_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_79_INCLASS_NO_PURE_DECLS \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_79_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ASquadPlayer;

// ********** End Class ASquadPlayer ***************************************************************

// ********** Begin Class ASquadController *********************************************************
#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_89_RPC_WRAPPERS_NO_PURE_DECLS \
	virtual void StartSquad_Implementation(); \
	virtual void SelectDestination_Implementation(uint8 Index); \
	virtual void SetSquadReady_Implementation(bool Value, uint32 Ballot); \
	DECLARE_FUNCTION(execStartSquad); \
	DECLARE_FUNCTION(execSelectDestination); \
	DECLARE_FUNCTION(execSetSquadReady);


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_89_CALLBACK_WRAPPERS
struct Z_Construct_UClass_ASquadController_Statics;
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadController(ETypeConstructPhase);

#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_89_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ASquadController_Statics; \
	friend SURVIVORLOBBY_API UClass* ::Z_Construct_UClass_ASquadController(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ASquadController, APlayerController, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/SurvivorLobby"), Z_Construct_UClass_ASquadController) \
	DECLARE_SERIALIZER(ASquadController)


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_89_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API ASquadController(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	ASquadController(ASquadController&&) = delete; \
	ASquadController(const ASquadController&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ASquadController); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ASquadController); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(ASquadController) \
	NO_API virtual ~ASquadController();


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_86_PROLOG
#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_89_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_89_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_89_CALLBACK_WRAPPERS \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_89_INCLASS_NO_PURE_DECLS \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_89_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ASquadController;

// ********** End Class ASquadController ***********************************************************

// ********** Begin Class ASquadStandIn ************************************************************
struct Z_Construct_UClass_ASquadStandIn_Statics;
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadStandIn(ETypeConstructPhase);

#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_100_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ASquadStandIn_Statics; \
	friend SURVIVORLOBBY_API UClass* ::Z_Construct_UClass_ASquadStandIn(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ASquadStandIn, APawn, COMPILED_IN_FLAGS(0 | CLASS_Config), CASTCLASS_None, TEXT("/Script/SurvivorLobby"), Z_Construct_UClass_ASquadStandIn) \
	DECLARE_SERIALIZER(ASquadStandIn)


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_100_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ASquadStandIn(ASquadStandIn&&) = delete; \
	ASquadStandIn(const ASquadStandIn&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ASquadStandIn); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ASquadStandIn); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(ASquadStandIn) \
	NO_API virtual ~ASquadStandIn();


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_97_PROLOG
#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_100_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_100_INCLASS_NO_PURE_DECLS \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_100_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ASquadStandIn;

// ********** End Class ASquadStandIn **************************************************************

// ********** Begin Class ASquadHUD ****************************************************************
struct Z_Construct_UClass_ASquadHUD_Statics;
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadHUD(ETypeConstructPhase);

#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_110_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ASquadHUD_Statics; \
	friend SURVIVORLOBBY_API UClass* ::Z_Construct_UClass_ASquadHUD(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ASquadHUD, AHUD, COMPILED_IN_FLAGS(0 | CLASS_Transient | CLASS_Config), CASTCLASS_None, TEXT("/Script/SurvivorLobby"), Z_Construct_UClass_ASquadHUD) \
	DECLARE_SERIALIZER(ASquadHUD)


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_110_ENHANCED_CONSTRUCTORS \
	/** Standard constructor, called after all reflected properties have been initialized */ \
	NO_API ASquadHUD(const FObjectInitializer& ObjectInitializer = FObjectInitializer::Get()); \
	/** Deleted move- and copy-constructors, should never be used */ \
	ASquadHUD(ASquadHUD&&) = delete; \
	ASquadHUD(const ASquadHUD&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ASquadHUD); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ASquadHUD); \
	DEFINE_DEFAULT_OBJECT_INITIALIZER_CONSTRUCTOR_CALL(ASquadHUD) \
	NO_API virtual ~ASquadHUD();


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_107_PROLOG
#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_110_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_110_INCLASS_NO_PURE_DECLS \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h_110_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ASquadHUD;

// ********** End Class ASquadHUD ******************************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SurvivorLobby_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
