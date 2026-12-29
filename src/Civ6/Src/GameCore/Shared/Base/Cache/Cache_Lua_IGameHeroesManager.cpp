#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameHeroesManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IGameHeroesManager.inl"

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"

__declspec(noinline) lua_Integer hksi_lua_tointeger(lua_State*, int);

namespace GameCore::Cache::Lua {

int32 IGameHeroesManager::lGetUnitHeroClass(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto unit = static_cast<UnitTypes>(lua_tointeger(L, 2));
    const auto result = manager->GetUnitHeroClass(unit);
    lua_pushinteger(L, static_cast<int>(result));
    return 1;
}

int32 IGameHeroesManager::lIsHeroDiscovered(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto heroclass = static_cast<HeroClassTypes>(lua_tointeger(L, 3));
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto result = manager->IsHeroDiscovered(player, heroclass);
    lua_pushboolean(L, static_cast<int>(result));
    return 1;
}

int32 IGameHeroesManager::lGetHeroClaimPlayer(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto heroclass = static_cast<HeroClassTypes>(lua_tointeger(L, 2));
    const auto result = manager->GetHeroClaimPlayer(heroclass);
    lua_pushinteger(L, static_cast<int>(result));
    return 1;
}

// These three methods read the stack slot directly in the Windows build.
static int ReadHeroArgument(lua_State* L) {
    HksObject* object;
    if (!LookUp(L, 2, object)) return 0;
    return static_cast<int>(hks_obj_tonumber(L, object));
}

int32 IGameHeroesManager::lGetHeroOriginCityID(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto heroclass = static_cast<HeroClassTypes>(ReadHeroArgument(L));
    GameCore::Player::CityID result;
    if (manager && heroclass != HeroClassTypes::NO_HERO_CLASS)
        result = manager->GetHeroOriginCityID(heroclass);
    ::Lua::Details::Push(L, result);
    return 1;
}

int32 IGameHeroesManager::lGetPlayerHeroOriginBuildingType(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto player = static_cast<PlayerTypes>(ReadHeroArgument(L));
    const auto result = manager->GetPlayerHeroOriginBuildingType(player);
    lua_pushinteger(L, static_cast<int>(result));
    return 1;
}

int32 IGameHeroesManager::lGetHeroClassBaseCharges(lua_State* L) {
    GetInstance(L, 1, true);
    const auto heroclass = static_cast<HeroClassTypes>(ReadHeroArgument(L));
    const auto result = GameCore::Game::HeroesManager::GetHeroClassBaseCharges(heroclass);
    lua_pushinteger(L, static_cast<int>(result));
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif
