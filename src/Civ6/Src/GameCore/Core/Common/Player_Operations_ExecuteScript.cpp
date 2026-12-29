#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_ExecuteScript.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_ExecuteScript.parts/ExecuteScript.auto.inl"

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x2b560c0
bool ExecuteScript::TryScriptCallback(const char * sCallbackFunctionTypeName) {
    const auto * pkVariant = m_kParameters.FindVariant(
        m_kParameters.GetManager()->CreateKey(sCallbackFunctionTypeName));
    if (!pkVariant) return false;

    String::BasicU8 sCallbackFunctionName(pkVariant->GetValue());
    if (sCallbackFunctionName.IsEmpty()) return false;

    auto * pkScriptSystem = Context::Globals::GetScriptSystem();
    auto * pkArgs = pkScriptSystem->CreateArgs();
    pkArgs->Push(static_cast<int>(m_ePlayer));
    pkArgs->Push(m_kParameters);

    bool bResult = false;
    if (Lua::Utility::CallHook(pkScriptSystem, sCallbackFunctionName.c_str(), pkArgs, bResult))
        bResult = true;
    pkScriptSystem->DestroyArgs(pkArgs);
    return bResult;
}

// Linux XP2 RVA 0x2b561e0
void ExecuteScript::Start() {
    TryScriptCallback("OnStart");
}

} // namespace GameCore::Player::Operations

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x2b561d0
bool ExecuteScript::CanStart(bool bIsExclusionTest, ResultsType * pkResults) const {
    return true;
}

// Linux XP2 RVA 0x2b561f0
bool ExecuteScript::MakeRequest(PlayerTypes ePlayer, const ParameterMap & kParameters, Request * pkRequest) const {
    if (!pkRequest || !BaseHandler::MakeRequest(ePlayer, kParameters, pkRequest)) return false;
    pkRequest->EditParameters() = kParameters;
    return true;
}

// Linux XP2 RVA 0x2b56240
bool ExecuteScript::Write(::Serialization::OStream & saveTo) const {
    return true;
}

// Linux XP2 RVA 0x2b56250
bool ExecuteScript::Read(::Serialization::IStream & loadFrom) {
    return true;
}

// Linux XP2 RVA 0x2b56260
BaseHandler * ExecuteScript::Create() {
    return new (Platform::GetMemBlockType(),
        C6_SRC_CORE_COMMON("Player_Operations_ExecuteScript.cpp"),
        100, 51, 0) ExecuteScript();
}

} // namespace GameCore::Player::Operations
