#include "GameCore/Exports/Context.hpp"
#include "GameCore/Messages/Manager.hpp"
#include "Types/Functions.hpp"
#include "Types/guid_t.hpp"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/Exports/ScriptSystemUtility.hpp"
#include "GameCore/Interfaces/ICity1.hpp"
#include "GameCore/Interfaces/IDistrict1.hpp"
#include "GameCore/Interfaces/IPlayer1.hpp"
#include "GameCore/Interfaces/IPlot1.hpp"
#include "GameCore/Interfaces/IUnit1.hpp"
#include "lua_State.hpp"
#include "au/GameCore/Exports/ScriptSystemUtility.cpp.h"

// Linux XP2 RVA 0x2c92c00
void GameCore::Exports::ScriptSystemUtility::Destroy() {
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92c10
void ScriptSystemUtility::RegisterScriptLibraries(lua_State * L) {
    Lua::Utility::RegisterScriptData(L);
}

} // namespace GameCore::Exports

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92b60
void ScriptSystemUtility::operator delete(void * p) {
    Context::Free(p);
}

// Linux XP2 RVA 0x2c92b70
void * ScriptSystemUtility::operator new(size_t bytes) {
    return Context::Allocate(bytes);
}



// Linux XP2 RVA 0x2c92bb0
void * ScriptSystemUtility::QueryInterface(::Types::GUID id) {
    if (id == Interfaces::ICvUnknown::GetInterfaceId() ||
        id == Interfaces::IScriptSystemUtility1::GetInterfaceId()) return this;
    return nullptr;
}

} // namespace GameCore::Exports

namespace GameCore::Exports {
ScriptSystemUtility::ScriptSystemUtility() = default;
}

namespace GameCore::Exports {
ScriptSystemUtility::~ScriptSystemUtility() = default;
}

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92c20
void ScriptSystemUtility::RegisterScriptLibrariesForUI(lua_State * pkMainState, lua_State * pkThreadState) {
    GameCore::Lua::Utility::RegisterScriptDataForUI(pkMainState, pkThreadState);
}

} // namespace GameCore::Exports
