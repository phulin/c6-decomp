#include "GameCore/Game/Functions.hpp"
#include "GameCore/Player/ComponentIDValue.inl"
#include "GameCore/Player/ComponentIDAccess.inl"
#include "GameCore/Context/EngineUtilityAccess.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Functions.hpp"
#include "GameCore/Lua/IGameRandomEvents.hpp"
#include "GameCore/Game/RandomEvents.hpp"
#include "GameCore/Scripting/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticInstance.inl"
#include "au/GameCore/Lua/IGameRandomEvents.cpp.h"

namespace GameCore::Lua {



// Linux XP2 RVA 0x2cbe0d0
void IGameRandomEvents::RegisterMembers(lua_State* L) {
    RegisterMethod(L, lGetCurrentTurnEvent, "GetCurrentTurnEvent");
    RegisterMethod(L, lGetEventsForTurn, "GetEventsForTurn");
    RegisterMethod(L, lGetCurrentAffectedCities, "GetCurrentAffectedCities");
    RegisterMethod(L, lGetCurrentTurnEventAtPlot, "GetCurrentTurnEventAtPlot");
    if (GameCore::Scripting::Manager::GetInstance().IsGameCoreState(L)) {
        RegisterMethod(L, lApplyEvent, "ApplyEvent");
    }
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbe290
int32 IGameRandomEvents::lGetCurrentAffectedCities(lua_State * L) {
    GameCore::Context::Globals::GetEngineUtility()->GetGameCoreLock();
    auto currentAffectedCities = GetInstance(L, 1)->GetCurrentAffectedCities();
    lua_createtable(L, currentAffectedCities.size(), 0);
    auto* begin2 = currentAffectedCities.begin();
    auto* end2 = currentAffectedCities.end();
    GameCore::Player::CityID * it2 = begin2;
    int i2 = 1;
    while (end2 != it2) {
        lua_createtable(L, 0, 2);
        lua_pushinteger(L, static_cast<int>(it2->GetOwner()));
        lua_setfield(L, -2, "CityOwner");
        lua_pushinteger(L, it2->GetID());
        lua_setfield(L, -2, "CityID");
        lua_rawseti(L, -2, i2);
        ++it2;
        ++i2;
    }
    GameCore::Context::Globals::GetEngineUtility()->ReleaseGameCoreLock();
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbe0c0
GameCore::Game::RandomEvents * IGameRandomEvents::GetInstance(lua_State * arg1, int arg2) {
    return &GameCore::Game::RandomEvents::Edit();
}

} // namespace GameCore::Lua
