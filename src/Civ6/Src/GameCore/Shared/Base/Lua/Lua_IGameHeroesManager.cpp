#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/Heroes.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Reconstruction/inc/GameCore/Player/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/HeroDiscoverySourceData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "CivTech/Libs/String/Common/String_Encoding.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameHeroesManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_IGameHeroesManager.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"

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
