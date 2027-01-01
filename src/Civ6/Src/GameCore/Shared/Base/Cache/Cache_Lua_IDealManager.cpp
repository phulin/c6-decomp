#include "Civ6/Src/GameCore/Shared/ToString_Helpers.h"

#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IDealManager.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IDealManager.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Deal_Manager.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.h"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2780050
void IDealManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_IDealManager.cpp)", "Shared/Base/Cache/Cache_Lua_IDealManager.cpp"),
            33, 51, 0) IDealManager());
    }
    RegisterMethods(L);
}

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

// Linux XP2 RVA 0x27801c0
int32 IDealManager::lGetWorkingDeal(lua_State * L) {
    return GameCore::Lua::IDealManager::lGetWorkingDeal(L);
}

// Linux XP2 RVA 0x27801d0
int32 IDealManager::lEditWorkingDeal(lua_State * L) {
    return GameCore::Lua::IDealManager::lGetWorkingDeal(L);
}

// Linux XP2 RVA 0x27801e0
int32 IDealManager::lClearWorkingDeal(lua_State * L) {
    return GameCore::Lua::IDealManager::lClearWorkingDeal(L);
}

// Linux XP2 RVA 0x27801f0
int32 IDealManager::lCopyIncomingToOutgoingWorkingDeal(lua_State * L) {
    return GameCore::Lua::IDealManager::lCopyIncomingToOutgoingWorkingDeal(L);
}

// Linux XP2 RVA 0x2780200
int32 IDealManager::lSendWorkingDeal(lua_State * L) {
    return GameCore::Lua::IDealManager::lSendWorkingDeal(L);
}

// Linux XP2 RVA 0x2780220
int32 IDealManager::lAreWorkingDealsEqual(lua_State * L) {
    return GameCore::Lua::IDealManager::lAreWorkingDealsEqual(L);
}

// Linux XP2 RVA 0x2780210
int32 IDealManager::lHasPendingDeal(lua_State * L) {
    return GameCore::Lua::IDealManager::lHasPendingDeal(L);
}

// Linux XP2 RVA 0x2780230
int32 IDealManager::lGetPossibleDealItems(lua_State * L) {
    return GameCore::Lua::IDealManager::lGetPossibleDealItems(L);
}

// Linux XP2 RVA 0x2780240
int32 IDealManager::lViewPendingDeal(lua_State * L) {
    lua_pushboolean(L, GameCore::Cache::Diplomacy::Deal::Manager::ViewPendingDeal(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 1)), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2780280
int32 IDealManager::lGetPlayerDeals(lua_State * L) {
    return GameCore::Lua::IDealManager::lGetPlayerDeals(L);
}

} // namespace GameCore::Cache::Lua
