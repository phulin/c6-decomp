#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Cache::Game { class HeroesManager; }
struct lua_State;

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"

namespace GameCore::Cache::Lua {

class IGameHeroesManager : public GameCore::Lua::ScopedVirtualInstance<GameCore::Cache::Lua::IGameHeroesManager, GameCore::Cache::Game::HeroesManager> {
public:
    // XP2 declaration 0x278fae0
    static void Register(lua_State * L);
    // XP2 declaration 0x278fb60
    virtual void PushMethods(lua_State * L, int t);
    // XP2 declaration 0x278fb50
    static void HandleMissingInstance(lua_State * L);
    // XP2 declaration 0x278b220
    static const char * GetTypeName();
protected:
    // XP2 declaration 0x278fdb0
    static int32 lGetUnitHeroClass(lua_State * L);
    // XP2 declaration 0x278fdc0
    static int32 lIsHeroDiscovered(lua_State * L);
    // XP2 declaration 0x278fdd0
    static int32 lGetHeroClaimPlayer(lua_State * L);
    // XP2 declaration 0x278fc80
    static int32 lGetHeroOriginCityID(lua_State * L);
    // XP2 declaration 0x278fd00
    static int32 lGetPlayerHeroOriginBuildingType(lua_State * L);
    // XP2 declaration 0x278fd50
    static int32 lGetHeroClassBaseCharges(lua_State * L);
};

} // namespace GameCore::Cache::Lua

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
namespace GameCore::Cache::Lua {
inline const char * IGameHeroesManager::GetTypeName() { return "CacheGameHeroesManager"; }
}

namespace GameCore::Cache::Lua {
#ifdef _MSC_VER
__declspec(noinline)
#endif

}

#ifdef _MSC_VER
namespace GameCore::Cache::Lua {

inline int32 IGameHeroesManager::lGetUnitHeroClass(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto unit = static_cast<UnitTypes>(lua_tointeger(L, 2));
    const auto result = manager->GetUnitHeroClass(unit);
    lua_pushinteger(L, static_cast<int>(result));
    return 1;
}

inline int32 IGameHeroesManager::lIsHeroDiscovered(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto heroclass = static_cast<HeroClassTypes>(lua_tointeger(L, 3));
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto result = manager->IsHeroDiscovered(player, heroclass);
    lua_pushboolean(L, static_cast<int>(result));
    return 1;
}

inline int32 IGameHeroesManager::lGetHeroClaimPlayer(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto heroclass = static_cast<HeroClassTypes>(lua_tointeger(L, 2));
    const auto result = manager->GetHeroClaimPlayer(heroclass);
    lua_pushinteger(L, static_cast<int>(result));
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif
