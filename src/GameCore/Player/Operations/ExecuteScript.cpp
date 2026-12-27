#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Interfaces/IScriptSystem1.hpp"
#include "GameCore/Player/Operations/ExecuteScript.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "Platform/Memory.hpp"
#include "Serialization/IStream.hpp"
#include "Serialization/OStream.hpp"
#include "String/BasicU8.hpp"
#include "au/GameCore/Player/Operations/ExecuteScript.cpp.h"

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

// Linux XP2 RVA 0x2b560a0
ExecuteScript::ExecuteScript() {
    m_eOperationType = Types::TypeHash::EXECUTE_SCRIPT;
}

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
        "../../Public/Mac/../../../Civ6/Src/GameCore/Core/Common/Player_Operations_ExecuteScript.cpp",
        100, 51, 0) ExecuteScript();
}

} // namespace GameCore::Player::Operations
