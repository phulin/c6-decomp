#include "GameCore/Cache/Lua/IGameHistoryManager.hpp"
#include "Platform/Memory.hpp"
#include "Lua/Table.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IGameHistoryManager.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27900c0
void IGameHistoryManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2792c60
const char * IGameHistoryManager::GetTypeName() { return "CacheGameHistoryManager"; }

// Linux XP2 RVA 0x2790050
void IGameHistoryManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/XP1/Cache/Cache_Lua_IGameHistoryManager.cpp",
            45, 51, 0) IGameHistoryManager());
    }
}

// Linux XP2 RVA 0x27900d0
void IGameHistoryManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetMomentType, 0, "lGetMomentType", 0);
    lua_setfield(L, t, "GetMomentType");
    hks_pushnamedcclosure(L, lGetMomentCount, 0, "lGetMomentCount", 0);
    lua_setfield(L, t, "GetMomentCount");
    hks_pushnamedcclosure(L, lGetMomentData, 0, "lGetMomentData", 0);
    lua_setfield(L, t, "GetMomentData");
    hks_pushnamedcclosure(L, lGetAllMomentsData, 0, "lGetAllMomentsData", 0);
    lua_setfield(L, t, "GetAllMomentsData");
    hks_pushnamedcclosure(L, lHasPrideMoments, 0, "lHasPrideMoments", 0);
    lua_setfield(L, t, "HasPrideMoments");
    hks_pushnamedcclosure(L, lWritePrideMomentInfo, 0, "lWritePrideMomentInfo", 0);
    lua_setfield(L, t, "WritePrideMomentInfo");
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2792010
int32 IGameHistoryManager::lGetMomentCount(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::History::Manager::GetMomentCount);
}

// Linux XP2 RVA 0x2792000
int32 IGameHistoryManager::lGetMomentType(lua_State * L) {
    return BasicLuaMethod(L, &GameCore::Cache::Game::History::Manager::GetMomentType);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27901f0
int32 IGameHistoryManager::lGetMomentData(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    ExposeMomentData(L, instance->GetMoment(lua_tointeger(L, 2))).Push();
    return 1;
}

} // namespace GameCore::Cache::Lua
