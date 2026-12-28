#include "GameCore/Functions.hpp"
#include "GameCore/Cache/Lua/ICity.hpp"
#include "GameCore/Cache/Lua/Functions.hpp"
#include "GameCore/Exports/City.hpp"
#include "GameCore/Cache/Lua/IDistrict.hpp"
#include "GameCore/Exports/District.hpp"
#include "GameCore/Cache/Lua/IPlayer.hpp"
#include "GameCore/Exports/Player.hpp"
#include "GameCore/Lua/IMapPlot.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Exports/Plot.hpp"
#include "GameCore/Cache/Lua/IUnit.hpp"
#include "GameCore/Exports/Unit.hpp"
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

namespace GameCore::Exports {

// Linux XP2 RVA 0x2c92d50
const GameCore::Interfaces::ICity1 * ScriptSystemUtility::GetCity(lua_State * L, int idx) {
    auto* instance = GameCore::Cache::Lua::ICity::GetInstance(L, idx, false);
    if (instance) return new GameCore::Exports::City(instance);
    return nullptr;
}

// Linux XP2 RVA 0x2c92db0
const GameCore::Interfaces::IDistrict1 * ScriptSystemUtility::GetDistrict(lua_State * L, int idx) {
    auto* instance = GameCore::Cache::Lua::IDistrict::GetInstance(L, idx, false);
    if (instance) return new GameCore::Exports::District(instance);
    return nullptr;
}

// Linux XP2 RVA 0x2c92c30
const GameCore::Interfaces::IPlayer1 * ScriptSystemUtility::GetPlayer(lua_State * L, int idx) {
    auto* playerInstance = GameCore::Cache::Lua::IPlayer::GetPlayerInstance(L, idx);
    if (playerInstance) return new GameCore::Exports::Player(playerInstance);
    return nullptr;
}

// Linux XP2 RVA 0x2c92c90
const GameCore::Interfaces::IPlot1 * ScriptSystemUtility::GetPlot(lua_State * L, int idx) {
    auto* instance = GameCore::Lua::IMapPlot::GetInstance(L, idx, false);
    if (instance) return new GameCore::Exports::Plot(instance);
    return nullptr;
}

// Linux XP2 RVA 0x2c92cf0
const GameCore::Interfaces::IUnit1 * ScriptSystemUtility::GetUnit(lua_State * L, int idx) {
    auto* instance = GameCore::Cache::Lua::IUnit::GetInstance(L, idx, false);
    if (instance) return new GameCore::Exports::Unit(instance);
    return nullptr;
}

} // namespace GameCore::Exports
