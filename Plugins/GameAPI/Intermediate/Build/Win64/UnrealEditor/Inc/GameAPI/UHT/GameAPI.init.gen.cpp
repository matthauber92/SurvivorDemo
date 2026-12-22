// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
PRAGMA_DISABLE_DEPRECATION_WARNINGS
void EmptyLinkFunctionForGeneratedCodeGameAPI_init() {}
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_OBJECT");
	GAMEAPI_API UFunction* Z_Construct_UDelegateFunction_GameAPI_GameProfileChanged__DelegateSignature(ETypeConstructPhase);
	GAMEAPI_API UFunction* Z_Construct_UDelegateFunction_GameAPI_GameRequestFinished__DelegateSignature(ETypeConstructPhase);
	static FPackageRegistrationInfo Z_Registration_Info_UPackage__Script_GameAPI;
	FORCENOINLINE UPackage* Z_Construct_UPackage__Script_GameAPI(ETypeConstructPhase)
	{
		if (!Z_Registration_Info_UPackage__Script_GameAPI.OuterSingleton)
		{
		static FTypeConstructFunc* SingletonFuncArray[] = {
			(FTypeConstructFunc*)Z_Construct_UDelegateFunction_GameAPI_GameProfileChanged__DelegateSignature,
			(FTypeConstructFunc*)Z_Construct_UDelegateFunction_GameAPI_GameRequestFinished__DelegateSignature,
		};
		static const UECodeGen_Private::FPackageParams PackageParams = {
			"/Script/GameAPI",
			SingletonFuncArray,
			UE_ARRAY_COUNT(SingletonFuncArray),
			PKG_CompiledIn | 0x00000000,
			0x9C16895A,
			0xE7A521CF,
			METADATA_PARAMS(0, nullptr)
		};
		UECodeGen_Private::ConstructUPackage(Z_Registration_Info_UPackage__Script_GameAPI.OuterSingleton, PackageParams);
	}
	return Z_Registration_Info_UPackage__Script_GameAPI.OuterSingleton;
}
static FRegisterCompiledInInfo Z_CompiledInDeferPackage_UPackage__Script_GameAPI(Z_Construct_UPackage__Script_GameAPI, TEXT("/Script/GameAPI"), Z_Registration_Info_UPackage__Script_GameAPI, CONSTRUCT_RELOAD_VERSION_INFO(FPackageReloadVersionInfo, 0x9C16895A, 0xE7A521CF));
PRAGMA_ENABLE_DEPRECATION_WARNINGS
