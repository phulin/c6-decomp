#include "Lua/Table.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/EmergencyTypes.hpp"
#include "auto/GameEffects/GreatPersonIndividualReference.inl"
#include "auto/GameCore/City/Districts.inl"
#include "auto/GameCore/City/Operations/Build.inl"
#include "GameCore/Cache/Lua/IEmergencyManager.hpp"
#include "GameCore/Cache/Emergency/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedInstance.inl"
#include "au/GameCore/Cache/Lua/IEmergencyManager.cpp.h"

namespace GameCore::Cache::Lua {





// Linux XP2 RVA 0x27824d0
void IEmergencyManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetEmergencyInfoTable, 0, "lGetEmergencyInfoTable", 0);
    lua_setfield(L, t, "GetEmergencyInfoTable");
    hks_pushnamedcclosure(L, lGetNextBlockingEmergency, 0, "lGetNextBlockingEmergency", 0);
    lua_setfield(L, t, "GetNextBlockingEmergency");
    hks_pushnamedcclosure(L, lGetSingleEmergency, 0, "lGetSingleEmergency", 0);
    lua_setfield(L, t, "GetSingleEmergency");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2784090
int32 IEmergencyManager::lGetNextBlockingEmergency(lua_State * L) {
    GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    auto create = ::Lua::Table::Create(L, 2, 0);
    auto& value2 = GameCore::Emergency::Manager::Get();
    GameCore::PlayerTypes playerTypes;
    GameCore::EmergencyTypes emergencyTypes;
    if (value2.GetNextEmergencyThatNeedsPlayerAttention(static_cast<GameCore::PlayerTypes>(value), playerTypes, emergencyTypes)) {
        create["eTarget"] = playerTypes;
        create["eEmergencyType"] = emergencyTypes;
        create.Push();
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua
