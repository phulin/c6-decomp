#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IScriptSystem.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_ExecuteScript.h"

#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"

#include "CivTech/Libs/String/Common/String_Basic.h"

#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"

#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"

#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"

#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"

#include "CivTech/Libs/DataVariant/Data_Variant.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "CivTech/Libs/String/Common/String_Base.h"

#include "CivTech/Libs/String/Common/String_Buffer.h"

#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"

namespace GameCore::Player::Operations {

// Linux XP2 RVA 0x2b560a0
ExecuteScript::ExecuteScript() {
    m_eOperationType = Types::TypeHash::EXECUTE_SCRIPT;
}

// Linux XP2 RVA 0x2b560c0
bool ExecuteScript::TryScriptCallback(const char * sCallbackFunctionTypeName) {
    const auto startKey = m_kParameters.GetManager()->CreateKey(sCallbackFunctionTypeName);
    auto * pkVariant = m_kParameters.FindVariant(startKey);
    if (!pkVariant) {
        return false;
    }

    String::BasicU8 sFunctionName(pkVariant->GetValue());
    if (sFunctionName.IsEmpty()) {
        return false;
    }

    auto * pScriptSystem = Context::Globals::GetScriptSystem();
    auto * pArgs = pScriptSystem->CreateArgs();
    pArgs->Push(static_cast<int>(m_ePlayer));
    pArgs->Push(m_kParameters);

    bool bSuccess = false;
    if (Lua::Utility::CallHook(pScriptSystem, sFunctionName.c_str(), pArgs, bSuccess)) {
        bSuccess = true;
    }
    pScriptSystem->DestroyArgs(pArgs);
    return bSuccess;
}

// Linux XP2 RVA 0x2b561d0
bool ExecuteScript::CanStart(bool bIsExclusionTest, ResultsType * pkResults) const {
    return true;
}

// Linux XP2 RVA 0x2b561e0
void ExecuteScript::Start() {
    TryScriptCallback("OnStart");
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
        C6_GAME_FILE(R"(Core\Common\Player_Operations_ExecuteScript.cpp)", "Core/Common/Player_Operations_ExecuteScript.cpp"),
        100, 51, 0) ExecuteScript();
}

} // namespace GameCore::Player::Operations
