// Copyright Epic Games, Inc. All Rights Reserved.
/*===========================================================================
	Generated code exported from UnrealHeaderTool.
	DO NOT modify this manually! Edit the corresponding .h files instead!
===========================================================================*/

#include "UObject/GeneratedCppIncludes.h"
#include "SquadVoice.h"

PRAGMA_DISABLE_DEPRECATION_WARNINGS
static_assert(!UE_WITH_CONSTINIT_UOBJECT, "This generated code can only be compiled with !UE_WITH_CONSTINIT_UOBJECT");
void EmptyLinkFunctionForGeneratedCodeSquadVoice() {}

// ********** Begin Cross Module References ********************************************************
ENGINE_API UClass* Z_Construct_UClass_AActor(ETypeConstructPhase);
ENGINE_API UClass* Z_Construct_UClass_APlayerState(ETypeConstructPhase);
// ********** End Cross Module References **********************************************************

// ********** Begin Same Module References *********************************************************
UPackage* Z_Construct_UPackage__Script_SurvivorLobby(ETypeConstructPhase);
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadVoice(ETypeConstructPhase);
SURVIVORLOBBY_API UClass* Z_Construct_UClass_ASquadVoice(ETypeConstructPhase);
// ********** End Same Module References ***********************************************************
#define UHT_STRUCT_BASE(INIT) UE::CodeGen::ConstInit::TCompiledInObjectPtr<const FStructBaseChain>(UE::Private::AsStructBaseChain(INIT))

// ********** Begin Class ASquadVoice Function HearFrame *******************************************
struct SquadVoice_eventHearFrame_Parms
{
	APlayerState* Speaker;
	TArray<uint8> Bytes;
	float Gain;
};
static FName NAME_ASquadVoice_HearFrame = FName(TEXT("HearFrame"));
void ASquadVoice::HearFrame(APlayerState* Speaker, TArray<uint8> const& Bytes, float Gain)
{
	SquadVoice_eventHearFrame_Parms Parms;
	Parms.Speaker=Speaker;
	Parms.Bytes=Bytes;
	Parms.Gain=Gain;
	UFunction* Func = FindFunctionChecked(NAME_ASquadVoice_HearFrame);
	ProcessEvent(Func,&Parms);
}
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_ASquadVoice_HearFrame_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "Private/SquadVoice.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Bytes_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA

// ********** Begin Function HearFrame constinit property declarations *****************************
	static const UECodeGen_Private::FObjectPropertyParams NewProp_Speaker;
	static const UECodeGen_Private::FBytePropertyParams NewProp_Bytes_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Bytes;
	static const UECodeGen_Private::FFloatPropertyParams NewProp_Gain;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function HearFrame constinit property declarations *******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function HearFrame Property Definitions ****************************************
const UECodeGen_Private::FObjectPropertyParams UHT_STATICS::NewProp_Speaker = { "Speaker", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Object, nullptr, nullptr, 1, STRUCT_OFFSET(SquadVoice_eventHearFrame_Parms, Speaker), Z_Construct_UClass_APlayerState, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FBytePropertyParams UHT_STATICS::NewProp_Bytes_Inner = { "Bytes", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams UHT_STATICS::NewProp_Bytes = { "Bytes", nullptr, (EPropertyFlags)0x0010000008000082, UECodeGen_Private::EPropertyGenFlags::Array, nullptr, nullptr, 1, STRUCT_OFFSET(SquadVoice_eventHearFrame_Parms, Bytes), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Bytes_MetaData), NewProp_Bytes_MetaData) };
const UECodeGen_Private::FFloatPropertyParams UHT_STATICS::NewProp_Gain = { "Gain", nullptr, (EPropertyFlags)0x0010000000000080, UECodeGen_Private::EPropertyGenFlags::Float, nullptr, nullptr, 1, STRUCT_OFFSET(SquadVoice_eventHearFrame_Parms, Gain), METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Speaker,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Bytes_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Bytes,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Gain,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function HearFrame Property Definitions ******************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_ASquadVoice, nullptr, "HearFrame", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<SquadVoice_eventHearFrame_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x01020C40, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(SquadVoice_eventHearFrame_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ASquadVoice_HearFrame(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(ASquadVoice::execHearFrame)
{
	P_GET_OBJECT(APlayerState,Z_Param_Speaker);
	P_GET_TARRAY(uint8,Z_Param_Bytes);
	P_GET_PROPERTY(FFloatProperty,Z_Param_Gain);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->HearFrame_Implementation(Z_Param_Speaker,Z_Param_Bytes,Z_Param_Gain);
	P_NATIVE_END;
}
// ********** End Class ASquadVoice Function HearFrame *********************************************

// ********** Begin Class ASquadVoice Function SendFrame *******************************************
struct SquadVoice_eventSendFrame_Parms
{
	TArray<uint8> Bytes;
};
static FName NAME_ASquadVoice_SendFrame = FName(TEXT("SendFrame"));
void ASquadVoice::SendFrame(TArray<uint8> const& Bytes)
{
	SquadVoice_eventSendFrame_Parms Parms;
	Parms.Bytes=Bytes;
	UFunction* Func = FindFunctionChecked(NAME_ASquadVoice_SendFrame);
	ProcessEvent(Func,&Parms);
}
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UFunction_ASquadVoice_SendFrame_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
		{ "ModuleRelativePath", "Private/SquadVoice.h" },
	};
	static constexpr UECodeGen_Private::FMetaDataPairParam NewProp_Bytes_MetaData[] = {
		{ "NativeConst", "" },
	};
#endif // WITH_METADATA

// ********** Begin Function SendFrame constinit property declarations *****************************
	static const UECodeGen_Private::FBytePropertyParams NewProp_Bytes_Inner;
	static const UECodeGen_Private::FArrayPropertyParams NewProp_Bytes;
	static const UECodeGen_Private::FPropertyParamsBase* const PropPointers[];
// ********** End Function SendFrame constinit property declarations *******************************
	static const UECodeGen_Private::FFunctionParams FuncParams;
};

// ********** Begin Function SendFrame Property Definitions ****************************************
const UECodeGen_Private::FBytePropertyParams UHT_STATICS::NewProp_Bytes_Inner = { "Bytes", nullptr, (EPropertyFlags)0x0000000000000000, UECodeGen_Private::EPropertyGenFlags::Byte, nullptr, nullptr, 1, 0, nullptr, METADATA_PARAMS(0, nullptr) };
const UECodeGen_Private::FArrayPropertyParams UHT_STATICS::NewProp_Bytes = { "Bytes", nullptr, (EPropertyFlags)0x0010000008000082, UECodeGen_Private::EPropertyGenFlags::Array, nullptr, nullptr, 1, STRUCT_OFFSET(SquadVoice_eventSendFrame_Parms, Bytes), EArrayPropertyFlags::None, METADATA_PARAMS(UE_ARRAY_COUNT(NewProp_Bytes_MetaData), NewProp_Bytes_MetaData) };
const UECodeGen_Private::FPropertyParamsBase* const UHT_STATICS::PropPointers[] = {
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Bytes_Inner,
	(const UECodeGen_Private::FPropertyParamsBase*)&UHT_STATICS::NewProp_Bytes,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::PropPointers) < 2048);
// ********** End Function SendFrame Property Definitions ******************************************
const UECodeGen_Private::FFunctionParams UHT_STATICS::FuncParams = { { (FTypeConstructFunc*)Z_Construct_UClass_ASquadVoice, nullptr, "SendFrame", UHT_STATICS::PropPointers, UE_ARRAY_COUNT(UHT_STATICS::PropPointers), DataSizeOf<SquadVoice_eventSendFrame_Parms>(), RF_Public|RF_Transient|RF_MarkAsNative, (EFunctionFlags)0x00220C40, 0, 0, METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)},  };
static_assert(sizeof(SquadVoice_eventSendFrame_Parms) < MAX_uint16);
UFunction* Z_Construct_UFunction_ASquadVoice_SendFrame(ETypeConstructPhase Phase)
{
	static UFunction* ReturnFunction = nullptr;
	if (!ReturnFunction)
	{
		UECodeGen_Private::ConstructUFunction(&ReturnFunction, UHT_STATICS::FuncParams);
	}
	return ReturnFunction;
}
#undef UHT_STATICS
DEFINE_FUNCTION(ASquadVoice::execSendFrame)
{
	P_GET_TARRAY(uint8,Z_Param_Bytes);
	P_FINISH;
	P_NATIVE_BEGIN;
	P_THIS->SendFrame_Implementation(Z_Param_Bytes);
	P_NATIVE_END;
}
// ********** End Class ASquadVoice Function SendFrame *********************************************

// ********** Begin Class ASquadVoice **************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_Construct_UClass_ASquadVoice_Statics
struct UHT_STATICS
{
#if WITH_METADATA
	static constexpr UECodeGen_Private::FMetaDataPairParam Type_MetaData[] = {
#if !UE_BUILD_SHIPPING
		{ "Comment", "// Only the owning connection sees this endpoint. The server supplies identity and position.\n" },
#endif
		{ "IncludePath", "SquadVoice.h" },
		{ "IsBlueprintBase", "false" },
		{ "ModuleRelativePath", "Private/SquadVoice.h" },
#if !UE_BUILD_SHIPPING
		{ "ToolTip", "Only the owning connection sees this endpoint. The server supplies identity and position." },
#endif
	};
#endif // WITH_METADATA

// ********** Begin Class ASquadVoice constinit property declarations ******************************
// ********** End Class ASquadVoice constinit property declarations ********************************
	static constexpr UE::CodeGen::FClassNativeFunction Funcs[] = {
		{ .NameUTF8 = UTF8TEXT("HearFrame"), .Pointer = &ASquadVoice::execHearFrame },
		{ .NameUTF8 = UTF8TEXT("SendFrame"), .Pointer = &ASquadVoice::execSendFrame },
	};
	static FTypeConstructFunc* DependentSingletons[];
	static constexpr FClassFunctionLinkInfo FuncInfo[] = {
		{ &Z_Construct_UFunction_ASquadVoice_HearFrame, "HearFrame" }, // 09fa1d6ec16b0446ec3fea3a0dad5d92966f4a8d
		{ &Z_Construct_UFunction_ASquadVoice_SendFrame, "SendFrame" }, // 876388f743fd60dacd84f39be1847dfebfb87921
	};
	static_assert(UE_ARRAY_COUNT(FuncInfo) < 2048);
	static constexpr FCppClassTypeInfoStatic StaticCppClassTypeInfo = {
		TCppClassTypeTraits<ASquadVoice>::IsAbstract,
	};
	static const UECodeGen_Private::FClassParams ClassParams;
}; // struct UHT_STATICS
FTypeConstructFunc* UHT_STATICS::DependentSingletons[] = {
	(FTypeConstructFunc*)Z_Construct_UClass_AActor,
	(FTypeConstructFunc*)Z_Construct_UPackage__Script_SurvivorLobby,
};
static_assert(UE_ARRAY_COUNT(UHT_STATICS::DependentSingletons) < 16);
const UECodeGen_Private::FClassParams UHT_STATICS::ClassParams = {
	&Z_Construct_UClass_ASquadVoice,
	"Engine",
	&StaticCppClassTypeInfo,
	DependentSingletons,
	FuncInfo,
	nullptr,
	nullptr,
	UE_ARRAY_COUNT(DependentSingletons),
	UE_ARRAY_COUNT(FuncInfo),
	0,
	0,
	0x008000ACu,
	METADATA_PARAMS(UE_ARRAY_COUNT(UHT_STATICS::Type_MetaData), UHT_STATICS::Type_MetaData)
};
static void ASquadVoice_StaticRegisterNativesASquadVoice()
{
	UClass* Class = ASquadVoice::StaticClass();
	FNativeFunctionRegistrar::RegisterFunctions(Class, 		MakeConstArrayView(UHT_STATICS::Funcs));
}
FClassRegistrationInfo Z_Registration_Info_UClass_ASquadVoice;
UClass* Z_Construct_UClass_ASquadVoice(ETypeConstructPhase Phase)
{
	if (Phase == ETypeConstructPhase::Inner)
	{
		using TClass = ASquadVoice;
		if (!Z_Registration_Info_UClass_ASquadVoice.InnerSingleton)
		{
			GetPrivateStaticClassBody(
				TClass::StaticPackage(),
				TEXT("SquadVoice"),
				Z_Registration_Info_UClass_ASquadVoice.InnerSingleton,
				ASquadVoice_StaticRegisterNativesASquadVoice,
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
		return Z_Registration_Info_UClass_ASquadVoice.InnerSingleton;
	}
	if (!Z_Registration_Info_UClass_ASquadVoice.OuterSingleton)
	{
		UECodeGen_Private::ConstructUClass(Z_Registration_Info_UClass_ASquadVoice.OuterSingleton, UHT_STATICS::ClassParams);
	}
	return Z_Registration_Info_UClass_ASquadVoice.OuterSingleton;
}
#undef UHT_STATICS
DEFINE_VTABLE_PTR_HELPER_CTOR_NS(, ASquadVoice);
ASquadVoice::~ASquadVoice() {}
// ********** End Class ASquadVoice ****************************************************************

// ********** Begin Registration *******************************************************************
#ifdef UHT_STATICS
#error UHT_STATICS already defined
#endif
#define UHT_STATICS Z_CompiledInDeferFile_FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SquadVoice_h__Script_SurvivorLobby_Statics
struct UHT_STATICS
{
	static constexpr FClassRegisterCompiledInInfo ClassInfo[] = {
		{ Z_Construct_UClass_ASquadVoice, TEXT("ASquadVoice"), &Z_Registration_Info_UClass_ASquadVoice, CONSTRUCT_RELOAD_VERSION_INFO(FClassReloadVersionInfo, sizeof(ASquadVoice), 3643957426U) },
	};
}; // UHT_STATICS 
static FRegisterCompiledInInfo Z_CompiledInDeferFile_FID_SurvivorDemo_Plugins_SurvivorLobby_Source_SurvivorLobby_Private_SquadVoice_h__Script_SurvivorLobby_4aeeae1791ea679331514735332915653167b5a8{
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
