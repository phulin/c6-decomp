#include "GameCore/Lua/IDealManager.hpp"
#include "GameCore/Lua/Functions.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/Cache/Lua/IDealManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Cache/Diplomacy/Deal/Manager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/StaticVirtualInstance.inl"
#include "au/GameCore/Cache/Lua/IDealManager.cpp.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27800d0
void IDealManager::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetWorkingDeal, "GetWorkingDeal");
    RegisterMethod(L, lEditWorkingDeal, "EditWorkingDeal");
    RegisterMethod(L, lClearWorkingDeal, "ClearWorkingDeal");
    RegisterMethod(L, lCopyIncomingToOutgoingWorkingDeal, "CopyIncomingToOutgoingWorkingDeal");
    RegisterMethod(L, lSendWorkingDeal, "SendWorkingDeal");
    RegisterMethod(L, lHasPendingDeal, "HasPendingDeal");
    RegisterMethod(L, lAreWorkingDealsEqual, "AreWorkingDealsEqual");
    RegisterMethod(L, lGetPossibleDealItems, "GetPossibleDealItems");
    RegisterMethod(L, lViewPendingDeal, "ViewPendingDeal");
    RegisterMethod(L, lGetPlayerDeals, "GetPlayerDeals");
}

// Linux XP2 RVA 0x2780050
void IDealManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            "../../Public/Mac/../../../Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDealManager.cpp",
            33, 51, 0) IDealManager());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2780240
int32 IDealManager::lViewPendingDeal(lua_State * L) {
    lua_pushboolean(L, GameCore::Cache::Diplomacy::Deal::Manager::ViewPendingDeal(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 1)), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2))));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2780220
int32 IDealManager::lAreWorkingDealsEqual(lua_State * L) {
    return GameCore::Lua::IDealManager::lAreWorkingDealsEqual(L);
}

// Linux XP2 RVA 0x27801e0
int32 IDealManager::lClearWorkingDeal(lua_State * L) {
    return GameCore::Lua::IDealManager::lClearWorkingDeal(L);
}

// Linux XP2 RVA 0x27801f0
int32 IDealManager::lCopyIncomingToOutgoingWorkingDeal(lua_State * L) {
    return GameCore::Lua::IDealManager::lCopyIncomingToOutgoingWorkingDeal(L);
}

// Linux XP2 RVA 0x27801c0
int32 IDealManager::lGetWorkingDeal(lua_State * L) {
    return GameCore::Lua::IDealManager::lGetWorkingDeal(L);
}

// Linux XP2 RVA 0x27801d0
int32 IDealManager::lEditWorkingDeal(lua_State * L) {
    return GameCore::Lua::IDealManager::lGetWorkingDeal(L);
}

// Linux XP2 RVA 0x2780280
int32 IDealManager::lGetPlayerDeals(lua_State * L) {
    return GameCore::Lua::IDealManager::lGetPlayerDeals(L);
}

// Linux XP2 RVA 0x2780230
int32 IDealManager::lGetPossibleDealItems(lua_State * L) {
    return GameCore::Lua::IDealManager::lGetPossibleDealItems(L);
}

// Linux XP2 RVA 0x2780210
int32 IDealManager::lHasPendingDeal(lua_State * L) {
    return GameCore::Lua::IDealManager::lHasPendingDeal(L);
}

// Linux XP2 RVA 0x2780200
int32 IDealManager::lSendWorkingDeal(lua_State * L) {
    return GameCore::Lua::IDealManager::lSendWorkingDeal(L);
}

} // namespace GameCore::Cache::Lua
