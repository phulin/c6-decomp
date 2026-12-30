#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_DynamicPropertiesHelpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/Platform/Common/Platform_Assert.h"
#include "CivTech/Libs/Platform/Common/Platform_dprintf.h"
#include "CivTech/Libs/String/Common/String_Encoding.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameHeroesManager.h"
#include "CivTech/Libs/Platform/Common/Platform_Memory.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "CivTech/SDKSources/HavokScript/source/lua.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cbdf20
int32 IGameHeroesManager::lCreateHero(lua_State * L) {
    const auto playerId = GameCore::Lua::Utility::GetNumberOrHash(L, 2);
    const auto heroClass = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
    GameCore::PlotCoord plotCoord;
    plotCoord.x = lua_tointeger(L, 4);
    plotCoord.y = lua_tointeger(L, 5);
    if (plotCoord.IsValid()) {
        GameCore::Game::HeroesManager::Edit().CreateHero(
            static_cast<GameCore::PlayerTypes>(playerId), static_cast<GameCore::HeroClassTypes>(heroClass),
            plotCoord, static_cast<GameCore::BuildingTypes>(-1));
    }
    return 0;
}

// Linux XP2 RVA 0x2cbdea0
int32 IGameHeroesManager::lIsHeroDiscovered(lua_State * L) {
    const auto playerId = GameCore::Lua::Utility::GetNumberOrHash(L, 2);
    const auto heroClass = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
    bool result = false;
    auto& manager = GameCore::Player::Manager::Get();
    if (manager.IsValid(static_cast<GameCore::PlayerTypes>(playerId)) && heroClass != -1) {
        result = GameCore::Player::Manager::Get().GetPlayer(static_cast<GameCore::PlayerTypes>(playerId))
            .GetHeroes().IsHeroDiscovered(static_cast<GameCore::HeroClassTypes>(heroClass));
    }
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cbdfb0
int32 IGameHeroesManager::lPlayerDiscoverNextHero(lua_State * L) {
    const auto playerId = GameCore::Lua::Utility::GetNumberOrHash(L, 2);
    if (playerId != -1) {
        auto& players = GameCore::Player::Manager::Edit();
        auto& player = players.EditPlayer(static_cast<GameCore::PlayerTypes>(playerId));
        const auto nextHeroClassDiscovery = player.EditHeroes().GetNextHeroClassDiscovery();
        if (nextHeroClassDiscovery != static_cast<GameCore::HeroClassTypes>(-1)) {
            auto& heroes = player.EditHeroes();
            heroes.SetHeroDiscovered(nextHeroClassDiscovery, true, GameCore::Player::HeroDiscoverySourceData());
            GameCore::Game::HeroesManager::Get().LogEvent(nextHeroClassDiscovery,
                static_cast<GameCore::PlayerTypes>(playerId), String::Basic("Discovered by: Script Call"));
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2cbddf0
int32 IGameHeroesManager::lSetHeroDiscovered(lua_State * L) {
    const auto playerId = GameCore::Lua::Utility::GetNumberOrHash(L, 2);
    const auto heroClass = GameCore::Lua::Utility::GetNumberOrHash(L, 3);
    const auto discovered = lua_toboolean(L, 4);
    auto& manager = GameCore::Player::Manager::Get();
    if (manager.IsValid(static_cast<GameCore::PlayerTypes>(playerId)) && heroClass != -1) {
        auto& players = GameCore::Player::Manager::Edit();
        auto& heroes = players.EditPlayer(static_cast<GameCore::PlayerTypes>(playerId)).EditHeroes();
        heroes.SetHeroDiscovered(static_cast<GameCore::HeroClassTypes>(heroClass), discovered,
            GameCore::Player::HeroDiscoverySourceData());
    }
    return 0;
}

// Linux XP2 RVA 0x2cbdd20
void IGameHeroesManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x2cbdd30
void IGameHeroesManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lSetHeroDiscovered, 0, "lSetHeroDiscovered", 0);
    lua_setfield(L, t, "SetHeroDiscovered");
    hks_pushnamedcclosure(L, lIsHeroDiscovered, 0, "lIsHeroDiscovered", 0);
    lua_setfield(L, t, "IsHeroDiscovered");
    hks_pushnamedcclosure(L, lCreateHero, 0, "lCreateHero", 0);
    lua_setfield(L, t, "CreateHero");
    hks_pushnamedcclosure(L, lPlayerDiscoverNextHero, 0, "lPlayerDiscoverNextHero", 0);
    lua_setfield(L, t, "PlayerDiscoverNextHero");
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

void IGameHeroesManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Lua\Lua_IGameHeroesManager.cpp)", "Shared/Base/Lua/Lua_IGameHeroesManager.cpp"),
            32, 51, 0) IGameHeroesManager());
    }
}

} // namespace GameCore::Lua
