#include "Civ6/Src/GameCore/Core/Cache/Cache_Lua_IGameEconomicManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Game_EconomicManager.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerCorporation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Lua_IGameEconomicManager.inl"

#ifdef _MSC_VER
#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Reconstruction/src/String/Base.inl"

__declspec(noinline) lua_Integer hksi_lua_tointeger(lua_State*, int);

namespace GameCore::Cache::Lua {

int32 IGameEconomicManager::lGetMapResources(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    eastl::vector<int> resources;
    manager->GetMapResourceList(resources);
    lua_createtable(L, resources.size(), 0);
    for (uint i = 0; i < resources.size(); ++i) {
        lua_pushinteger(L, resources[i]);
        lua_rawseti(L, -2, i);
    }
    return 1;
}

int32 IGameEconomicManager::lGetPlayerIndustries(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto player = static_cast<PlayerTypes>(Utility::GetTypeHash(L, 2));
    eastl::vector<int> resources;
    manager->GetPlayerIndustries(player, resources);
    // The shipped function writes every other entry into the caller's table.
    for (uint i = 0; i < resources.size(); i += 2) {
        lua_pushinteger(L, resources[i]);
        lua_rawseti(L, -2, i);
    }
    return 1;
}

int32 IGameEconomicManager::lGetPlayerCorporations(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto player = static_cast<PlayerTypes>(Utility::GetTypeHash(L, 2));
    eastl::vector<int> resources;
    manager->GetPlayerCorporations(player, resources);
    // The shipped function writes every other entry into the caller's table.
    for (uint i = 0; i < resources.size(); i += 2) {
        lua_pushinteger(L, resources[i]);
        lua_rawseti(L, -2, i);
    }
    return 1;
}

int32 IGameEconomicManager::lGetNumControlledResources(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto player = static_cast<PlayerTypes>(Utility::GetTypeHash(L, 2));
    const auto resource = static_cast<ResourceTypes>(Utility::GetTypeHash(L, 3));
    const auto result = manager->GetNumControlledResources(player, resource);
    lua_pushinteger(L, static_cast<int>(result));
    return 1;
}

int32 IGameEconomicManager::lGetResourceMonopolyPlayer(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto resource = static_cast<ResourceTypes>(Utility::GetTypeHash(L, 2));
    if (resource != ResourceTypes::NO_RESOURCE) {
        const auto result = manager->GetResourceMonopolyPlayer(resource);
        lua_pushinteger(L, static_cast<int>(result));
    }
    return 1;
}

int32 IGameEconomicManager::lIsResourceMonopoly(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto resource = static_cast<ResourceTypes>(Utility::GetTypeHash(L, 2));
    if (resource != ResourceTypes::NO_RESOURCE) {
        const auto result = manager->IsResourceMonopoly(resource);
        lua_pushinteger(L, static_cast<int>(result));
    }
    return 1;
}

int32 IGameEconomicManager::lGetCorporationName(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto player = static_cast<PlayerTypes>(Utility::GetTypeHash(L, 2));
    const auto resource = static_cast<ResourceTypes>(Utility::GetTypeHash(L, 3));
    if (player != PlayerTypes::NO_PLAYER && resource != ResourceTypes::NO_RESOURCE) {
        const auto result = manager->GetCorporationName(player, resource);
        lua_pushstring(L, result.c_str());
    }
    return 1;
}

int32 IGameEconomicManager::lCanHaveIndustry(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto resource = static_cast<ResourceTypes>(lua_tointeger(L, 3));
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto result = manager->CanHaveIndustry(player, resource);
    lua_pushboolean(L, result);
    return 1;
}

int32 IGameEconomicManager::lCanHaveCorporation(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto resource = static_cast<ResourceTypes>(lua_tointeger(L, 3));
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto result = manager->CanHaveCorporation(player, resource);
    lua_pushboolean(L, result);
    return 1;
}

int32 IGameEconomicManager::lHasIndustry(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto result = manager->HasIndustry(player);
    lua_pushboolean(L, result);
    return 1;
}

int32 IGameEconomicManager::lHasCorporation(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto result = manager->HasCorporation(player);
    lua_pushboolean(L, result);
    return 1;
}

int32 IGameEconomicManager::lHasIndustryOf(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto resource = static_cast<ResourceTypes>(lua_tointeger(L, 3));
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto result = manager->HasIndustryOf(player, resource);
    lua_pushboolean(L, result);
    return 1;
}

int32 IGameEconomicManager::lHasCorporationOf(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto resource = static_cast<ResourceTypes>(lua_tointeger(L, 3));
    const auto player = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    const auto result = manager->HasCorporationOf(player, resource);
    lua_pushboolean(L, result);
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif
