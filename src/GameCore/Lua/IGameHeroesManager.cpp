#include "GameCore/PlotCoordOperations.inl"
#include "auto/GameCore/Game/HeroesManager.inl"
#include "GameCore/PlotCoordDefault.inl"
#include "GameCore/PlotCoordXY.inl"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/Functions.hpp"
#include "GameCore/Game/Functions.hpp"
#include "GameCore/PlayerTypes.hpp"
#include "GameCore/HeroClassTypes.hpp"
#include "GameCore/BuildingTypes.hpp"
#include "auto/GameCore/Player/Heroes.inl"
#include "GameCore/Player/HeroesAccess.inl"
#include "auto/GameCore/Player/Manager.inl"
#include "GameCore/Player/Manager.hpp"
#include "GameCore/Player/Functions.hpp"
#include "auto/GameCore/Player/Instance.inl"
#include "auto/GameCore/Player/HeroDiscoverySourceData.inl"
#include "GameCore/Player/HeroDiscoverySourceData.hpp"
#include "String/BasicT.hpp"
#include "String/Functions.hpp"
#include "Platform/StaticHeapAllocator.hpp"
#include "Platform/Functions.hpp"
#include "String/Encoding.hpp"
#include "GameCore/Lua/IGameHeroesManager.hpp"
#include "Platform/Memory.hpp"
#include "GameCore/Game/HeroesManager.hpp"
#include "lua_State.hpp"
#include "GameCore/Lua/API.hpp"
#include "GameCore/Lua/ScopedVirtualInstance.inl"
#include "au/GameCore/Lua/IGameHeroesManager.cpp.h"

namespace GameCore::Lua {









} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbdf20
int32 IGameHeroesManager::lCreateHero(lua_State * L) {
    const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 2);
    const auto numberOrHash2 = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
    GameCore::PlotCoord plotCoord;
    plotCoord.x = lua_tointeger(L, 4);
    plotCoord.y = lua_tointeger(L, 5);
    if (plotCoord.IsValid()) {
        auto& value = GameCore::Game::HeroesManager::Edit();
        value.CreateHero(static_cast<GameCore::PlayerTypes>(numberOrHash), static_cast<GameCore::HeroClassTypes>(numberOrHash2), plotCoord, static_cast<GameCore::BuildingTypes>(-1));
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2cbdea0
int32 IGameHeroesManager::lIsHeroDiscovered(lua_State * L) {
    int result;
    const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 2);
    const auto numberOrHash2 = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
    auto& value = GameCore::Player::Manager::Get();
    const auto valid = value.IsValid(static_cast<GameCore::PlayerTypes>(numberOrHash));
    if (numberOrHash2 != -1) {
        result = valid && GameCore::Player::Manager::Get().GetPlayer(static_cast<GameCore::PlayerTypes>(numberOrHash)).GetHeroes().IsHeroDiscovered(static_cast<GameCore::HeroClassTypes>(numberOrHash2));
    } else {
        result = 0;
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cbdfb0
int32 IGameHeroesManager::lPlayerDiscoverNextHero(lua_State * L) {
    const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 2);
    if (numberOrHash != -1) {
        auto& value = GameCore::Player::Manager::Edit();
        auto& player = value.EditPlayer(static_cast<GameCore::PlayerTypes>(numberOrHash));
        const auto nextHeroClassDiscovery = player.EditHeroes().GetNextHeroClassDiscovery();
        if (nextHeroClassDiscovery != static_cast<GameCore::HeroClassTypes>(-1)) {
            auto& heroes = player.EditHeroes();
            heroes.SetHeroDiscovered(nextHeroClassDiscovery, true, GameCore::Player::HeroDiscoverySourceData());
            auto& value2 = GameCore::Game::HeroesManager::Get();
            value2.LogEvent(nextHeroClassDiscovery, static_cast<GameCore::PlayerTypes>(numberOrHash), String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>("Discovered by: Script Call"));
            return 0;
        }
        return 0;
    }
    return 0;
}

// Linux XP2 RVA 0x2cbddf0
int32 IGameHeroesManager::lSetHeroDiscovered(lua_State * L) {
    const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 2);
    const auto numberOrHash2 = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
    const auto value = lua_toboolean(L, 4);
    auto& value2 = GameCore::Player::Manager::Get();
    if (numberOrHash2 != -1 && value2.IsValid(static_cast<GameCore::PlayerTypes>(numberOrHash))) {
        auto& value3 = GameCore::Player::Manager::Edit();
        auto& heroes = value3.EditPlayer(static_cast<GameCore::PlayerTypes>(numberOrHash)).EditHeroes();
        heroes.SetHeroDiscovered(static_cast<GameCore::HeroClassTypes>(numberOrHash2), value, GameCore::Player::HeroDiscoverySourceData());
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua
