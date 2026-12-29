#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.inl"

namespace GameCore::Lua::Args {

// Linux XP2 RVA 0x2d3e750
Handle::Handle() : m_Ptr(nullptr) {
    auto * pScriptSystem = Context::Globals::GetScriptSystem();
    if (pScriptSystem) {
        m_Ptr = pScriptSystem->CreateArgs();
    }
}

// Linux XP2 RVA 0x2d3e7b0
Handle::~Handle() {
    auto * pScriptSystem = Context::Globals::GetScriptSystem();
    if (pScriptSystem) {
        pScriptSystem->DestroyArgs(m_Ptr);
    }
}

} // namespace GameCore::Lua::Args
