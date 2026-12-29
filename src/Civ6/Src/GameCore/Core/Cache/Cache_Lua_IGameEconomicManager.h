#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game::Economic { class Manager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IGameEconomicManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameEconomicManager, GameCore::Cache::Game::Economic::Manager> {
public:
    // XP2 declaration 0x278bc40
    static void Register(lua_State * L);
    // XP2 declaration 0x278bcc0
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x278bcb0
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x278b230
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x278bf10
    static int32 lGetMapResources(lua_State * L);
    // XP2 declaration 0x278bfd0
    static int32 lGetNumControlledResources(lua_State * L);
    // XP2 declaration 0x278c030
    static int32 lGetPlayerIndustries(lua_State * L);
    // XP2 declaration 0x278c100
    static int32 lGetPlayerCorporations(lua_State * L);
    // XP2 declaration 0x278c1d0
    static int32 lGetResourceMonopolyPlayer(lua_State * L);
    // XP2 declaration 0x278c220
    static int32 lIsResourceMonopoly(lua_State * L);
    // XP2 declaration 0x278c270
    static int32 lGetCorporationName(lua_State * L);
    // XP2 declaration 0x278c330
    static int32 lCanHaveIndustry(lua_State * L);
    // XP2 declaration 0x278c340
    static int32 lCanHaveCorporation(lua_State * L);
    // XP2 declaration 0x278c350
    static int32 lHasIndustry(lua_State * L);
    // XP2 declaration 0x278c360
    static int32 lHasCorporation(lua_State * L);
    // XP2 declaration 0x278c370
    static int32 lHasIndustryOf(lua_State * L);
    // XP2 declaration 0x278c380
    static int32 lHasCorporationOf(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
namespace GameCore::Cache::Lua {
inline const char * IGameEconomicManager::GetTypeName() { return "CacheGameEconomicManager"; }
}

namespace GameCore::Cache::Lua {
#ifdef _MSC_VER
__declspec(noinline)
#endif

}

#ifdef _MSC_VER
namespace GameCore::Cache::Lua {

inline int32 IGameEconomicManager::lCanHaveIndustry(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto resource = static_cast<ResourceTypes>(lua_tointeger(L, 3));
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto result = manager->CanHaveIndustry(player, resource);
    lua_pushboolean(L, result);
    return 1;
}

inline int32 IGameEconomicManager::lCanHaveCorporation(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto resource = static_cast<ResourceTypes>(lua_tointeger(L, 3));
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto result = manager->CanHaveCorporation(player, resource);
    lua_pushboolean(L, result);
    return 1;
}

inline int32 IGameEconomicManager::lHasIndustry(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto result = manager->HasIndustry(player);
    lua_pushboolean(L, result);
    return 1;
}

inline int32 IGameEconomicManager::lHasCorporation(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto result = manager->HasCorporation(player);
    lua_pushboolean(L, result);
    return 1;
}

inline int32 IGameEconomicManager::lHasIndustryOf(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto resource = static_cast<ResourceTypes>(lua_tointeger(L, 3));
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto result = manager->HasIndustryOf(player, resource);
    lua_pushboolean(L, result);
    return 1;
}

inline int32 IGameEconomicManager::lHasCorporationOf(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto resource = static_cast<ResourceTypes>(lua_tointeger(L, 3));
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto result = manager->HasCorporationOf(player, resource);
    lua_pushboolean(L, result);
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif
