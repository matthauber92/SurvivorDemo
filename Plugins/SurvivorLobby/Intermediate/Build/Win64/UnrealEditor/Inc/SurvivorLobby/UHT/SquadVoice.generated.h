// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

// IWYU pragma: private, include "SquadVoice.h"

#ifdef SURVIVORLOBBY_SquadVoice_generated_h
#error "SquadVoice.generated.h already included, missing '#pragma once' in SquadVoice.h"
#endif
#define SURVIVORLOBBY_SquadVoice_generated_h

#include "UObject/ObjectMacros.h"
#include "UObject/ReflectedTypeAccessors.h"
#include "UObject/ScriptMacros.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
class APlayerState;

// ********** Begin Class ASquadVoice **************************************************************
#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SquadVoice_h_10_RPC_WRAPPERS_NO_PURE_DECLS \
	virtual void HearFrame_Implementation(APlayerState* Speaker, TArray<uint8> const& Bytes, float Gain); \
	virtual void SendFrame_Implementation(TArray<uint8> const& Bytes); \
	DECLARE_FUNCTION(execHearFrame); \
	DECLARE_FUNCTION(execSendFrame);


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SquadVoice_h_10_CALLBACK_WRAPPERS
struct Z_Construct_UClass_ASquadVoice_Statics;
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadVoice(ETypeConstructPhase);

#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SquadVoice_h_10_INCLASS_NO_PURE_DECLS \
private: \
	friend struct ::Z_Construct_UClass_ASquadVoice_Statics; \
	friend SURVIVORLOBBY_API UClass* ::Z_Construct_UClass_ASquadVoice(ETypeConstructPhase); \
public: \
	DECLARE_CLASS2(ASquadVoice, AActor, COMPILED_IN_FLAGS(0 | CLASS_Transient | CLASS_Config), CASTCLASS_None, TEXT("/Script/SurvivorLobby"), Z_Construct_UClass_ASquadVoice) \
	DECLARE_SERIALIZER(ASquadVoice)


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SquadVoice_h_10_ENHANCED_CONSTRUCTORS \
	/** Deleted move- and copy-constructors, should never be used */ \
	ASquadVoice(ASquadVoice&&) = delete; \
	ASquadVoice(const ASquadVoice&) = delete; \
	DECLARE_VTABLE_PTR_HELPER_CTOR(NO_API, ASquadVoice); \
	DEFINE_VTABLE_PTR_HELPER_CTOR_CALLER(ASquadVoice); \
	DEFINE_DEFAULT_CONSTRUCTOR_CALL(ASquadVoice) \
	NO_API virtual ~ASquadVoice();


#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SquadVoice_h_7_PROLOG
#define FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SquadVoice_h_10_GENERATED_BODY \
PRAGMA_DISABLE_DEPRECATION_WARNINGS \
public: \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SquadVoice_h_10_RPC_WRAPPERS_NO_PURE_DECLS \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SquadVoice_h_10_CALLBACK_WRAPPERS \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SquadVoice_h_10_INCLASS_NO_PURE_DECLS \
	FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SquadVoice_h_10_ENHANCED_CONSTRUCTORS \
private: \
PRAGMA_ENABLE_DEPRECATION_WARNINGS


class ASquadVoice;

// ********** End Class ASquadVoice ****************************************************************

#undef CURRENT_FILE_ID
#define CURRENT_FILE_ID FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SquadVoice_h

PRAGMA_ENABLE_DEPRECATION_WARNINGS
