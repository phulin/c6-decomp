#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.h"

#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"

#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.h"

#include "CivTech/Libs/Types/Types_Vector.h"

#include "CivTech/Libs/Types/Types_GUID.h"

#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"

#include "CivTech/Libs/Lua/Lua_Types.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Core/Lua/Lua_Utility.h"

#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ITradeManager.h"

#include "CivTech/Libs/Platform/Common/Platform_Memory.h"

#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"

#include "CivTech/SDKSources/HavokScript/source/lua.h"

#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.h"

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

namespace GameCore::Cache::Lua {

static void GetOriginAndDestination(lua_State* L, int iFromIndex,
                                    GameCore::Player::CityID& kOrigin,
                                    GameCore::Player::CityID& kDestination);

// Linux XP2 RVA 0x27ac4f0
static void PushVector(lua_State* L, const FixedPointBufferVector& aVector) {
    lua_createtable(L, aVector.size(), 0);
    int i = 1;
    for (const auto x : aVector) {
        lua_pushnumber(L, x.AsFloat());
        lua_rawseti(L, -2, i++);
    }
}

// Linux XP2 RVA 0x27ab950
int32 ITradeManager::lCalculateOriginYieldsFromPotentialRoute(lua_State* L) {
    Trade::Manager* pkTradeManager = GetInstance(L, 1, true);

    GameCore::Player::CityID kOrigin, kDestination;
    GetOriginAndDestination(L, 2, kOrigin, kDestination);

    uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    FixedPointBufferVector aYields(static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * uiYieldCount)), uiYieldCount);

    pkTradeManager->CalculateOriginYieldsFromPotentialRoute(kOrigin.GetPlayer(), kOrigin.GetID(), kDestination.GetPlayer(), kDestination.GetID(), &aYields);

    PushVector(L, aYields);

    return 1;
}

// Linux XP2 RVA 0x27aba50
int32 ITradeManager::lCalculateDestinationYieldsFromPotentialRoute(lua_State* L) {
    Trade::Manager* pkTradeManager = GetInstance(L, 1, true);

    GameCore::Player::CityID kOrigin, kDestination;
    GetOriginAndDestination(L, 2, kOrigin, kDestination);

    uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    FixedPointBufferVector aYields(static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * uiYieldCount)), uiYieldCount);

    pkTradeManager->CalculateDestinationYieldsFromPotentialRoute(kOrigin.GetPlayer(), kOrigin.GetID(), kDestination.GetPlayer(), kDestination.GetID(), &aYields);

    PushVector(L, aYields);

    return 1;
}

// Linux XP2 RVA 0x27abb50
int32 ITradeManager::lCalculateOriginYieldsFromAttachingResource(lua_State* L) {
    Trade::Manager* pkTradeManager = GetInstance(L, 1, true);

    GameCore::Player::CityID kOrigin, kDestination;
    GetOriginAndDestination(L, 2, kOrigin, kDestination);

    ResourceTypes eResource = ResourceTypes::NO_RESOURCE;
    if (lua_gettop(L) >= 6) {
        eResource = static_cast<ResourceTypes>(lua_tointeger(L, 6));
    }

    uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    FixedPointBufferVector aYields(static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * uiYieldCount)), uiYieldCount);

    pkTradeManager->CalculateOriginYieldsFromAttachingResource(kOrigin.GetPlayer(), kOrigin.GetID(), kDestination.GetPlayer(), kDestination.GetID(), &aYields, eResource);

    PushVector(L, aYields);

    return 1;
}

// Linux XP2 RVA 0x27abc90
int32 ITradeManager::lCalculateDestinationYieldsFromAttachingResource(lua_State* L) {
    Trade::Manager* pkTradeManager = GetInstance(L, 1, true);

    GameCore::Player::CityID kOrigin, kDestination;
    GetOriginAndDestination(L, 2, kOrigin, kDestination);

    ResourceTypes eResource = ResourceTypes::NO_RESOURCE;
    if (lua_gettop(L) >= 6) {
        eResource = static_cast<ResourceTypes>(lua_tointeger(L, 6));
    }

    uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    FixedPointBufferVector aYields(static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * uiYieldCount)), uiYieldCount);

    pkTradeManager->CalculateDestinationYieldsFromAttachingResource(kOrigin.GetPlayer(), kOrigin.GetID(), kDestination.GetPlayer(), kDestination.GetID(), &aYields, eResource);

    PushVector(L, aYields);

    return 1;
}

// Linux XP2 RVA 0x27abdd0
int32 ITradeManager::lCalculateOriginYieldsFromPath(lua_State* L) {
    Trade::Manager* pkTradeManager = GetInstance(L, 1, true);

    GameCore::Player::CityID kOrigin, kDestination;
    GetOriginAndDestination(L, 2, kOrigin, kDestination);

    uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    FixedPointBufferVector aYields(static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * uiYieldCount)), uiYieldCount);

    pkTradeManager->CalculateOriginYieldsFromPath(kOrigin.GetPlayer(), kOrigin.GetID(), kDestination.GetPlayer(), kDestination.GetID(), &aYields);

    PushVector(L, aYields);

    return 1;
}

// Linux XP2 RVA 0x27abed0
int32 ITradeManager::lCalculateDestinationYieldsFromPath(lua_State* L) {
    Trade::Manager* pkTradeManager = GetInstance(L, 1, true);

    GameCore::Player::CityID kOrigin, kDestination;
    GetOriginAndDestination(L, 2, kOrigin, kDestination);

    uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    FixedPointBufferVector aYields(static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * uiYieldCount)), uiYieldCount);

    pkTradeManager->CalculateDestinationYieldsFromPath(kOrigin.GetPlayer(), kOrigin.GetID(), kDestination.GetPlayer(), kDestination.GetID(), &aYields);

    PushVector(L, aYields);

    return 1;
}

// Linux XP2 RVA 0x27abfd0
int32 ITradeManager::lCalculateOriginYieldsFromModifiers(lua_State* L) {
    Trade::Manager* pkTradeManager = GetInstance(L, 1, true);

    GameCore::Player::CityID kOrigin, kDestination;
    GetOriginAndDestination(L, 2, kOrigin, kDestination);

    ResourceTypes eResource = ResourceTypes::NO_RESOURCE;
    if (lua_gettop(L) >= 6) {
        eResource = static_cast<ResourceTypes>(lua_tointeger(L, 6));
    }

    uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    FixedPointBufferVector aYields(static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * uiYieldCount)), uiYieldCount);

    pkTradeManager->CalculateOriginYieldsFromModifiers(kOrigin.GetPlayer(), kOrigin.GetID(), kDestination.GetPlayer(), kDestination.GetID(), &aYields, eResource, true, YieldTypes(-1));

    PushVector(L, aYields);

    return 1;
}

// Linux XP2 RVA 0x27ac110
int32 ITradeManager::lCalculateDestinationYieldsFromModifiers(lua_State* L) {
    Trade::Manager* pkTradeManager = GetInstance(L, 1, true);

    GameCore::Player::CityID kOrigin, kDestination;
    GetOriginAndDestination(L, 2, kOrigin, kDestination);

    ResourceTypes eResource = ResourceTypes::NO_RESOURCE;
    if (lua_gettop(L) >= 6) {
        eResource = static_cast<ResourceTypes>(lua_tointeger(L, 6));
    }

    uint uiYieldCount = Definitions::GetYieldDefinitions().GetCount();
    FixedPointBufferVector aYields(static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * uiYieldCount)), uiYieldCount);

    pkTradeManager->CalculateDestinationYieldsFromModifiers(kOrigin.GetPlayer(), kOrigin.GetID(), kDestination.GetPlayer(), kDestination.GetID(), &aYields, eResource, true, YieldTypes(-1));

    PushVector(L, aYields);

    return 1;
}

// Linux XP2 RVA 0x27ab340
void ITradeManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_GAME_FILE(R"(Shared\Base\Cache\Cache_Lua_ITradeManager.cpp)", "Shared/Base/Cache/Cache_Lua_ITradeManager.cpp"),
            27, 51, 0) ITradeManager());
    }
}

// Linux XP2 RVA 0x27ab3b0
void ITradeManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

// Linux XP2 RVA 0x27ab3c0
void ITradeManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lCanStartRoute, 0, "lCanStartRoute", 0);
    lua_setfield(L, t, "CanStartRoute");
    hks_pushnamedcclosure(L, lCanStartRouteWithResource, 0, "lCanStartRouteWithResource", 0);
    lua_setfield(L, t, "CanStartRouteWithResource");
    hks_pushnamedcclosure(L, lIsRouteAllowed, 0, "lIsRouteAllowed", 0);
    lua_setfield(L, t, "IsRouteAllowed");
    hks_pushnamedcclosure(L, lCalculateOriginYieldFromPotentialRoute, 0, "lCalculateOriginYieldFromPotentialRoute", 0);
    lua_setfield(L, t, "CalculateOriginYieldFromPotentialRoute");
    hks_pushnamedcclosure(L, lCalculateOriginYieldsFromPotentialRoute, 0, "lCalculateOriginYieldsFromPotentialRoute", 0);
    lua_setfield(L, t, "CalculateOriginYieldsFromPotentialRoute");
    hks_pushnamedcclosure(L, lCalculateDestinationYieldFromPotentialRoute, 0, "lCalculateDestinationYieldFromPotentialRoute", 0);
    lua_setfield(L, t, "CalculateDestinationYieldFromPotentialRoute");
    hks_pushnamedcclosure(L, lCalculateDestinationYieldsFromPotentialRoute, 0, "lCalculateDestinationYieldsFromPotentialRoute", 0);
    lua_setfield(L, t, "CalculateDestinationYieldsFromPotentialRoute");
    hks_pushnamedcclosure(L, lCalculateOriginYieldFromAttachingResource, 0, "lCalculateOriginYieldFromAttachingResource", 0);
    lua_setfield(L, t, "CalculateOriginYieldFromAttachingResource");
    hks_pushnamedcclosure(L, lCalculateOriginYieldsFromAttachingResource, 0, "lCalculateOriginYieldsFromAttachingResource", 0);
    lua_setfield(L, t, "CalculateOriginYieldsFromAttachingResource");
    hks_pushnamedcclosure(L, lCalculateDestinationYieldFromAttachingResource, 0, "lCalculateDestinationYieldFromAttachingResource", 0);
    lua_setfield(L, t, "CalculateDestinationYieldFromAttachingResource");
    hks_pushnamedcclosure(L, lCalculateDestinationYieldsFromAttachingResource, 0, "lCalculateDestinationYieldsFromAttachingResource", 0);
    lua_setfield(L, t, "CalculateDestinationYieldsFromAttachingResource");
    hks_pushnamedcclosure(L, lCalculateOriginYieldFromPath, 0, "lCalculateOriginYieldFromPath", 0);
    lua_setfield(L, t, "CalculateOriginYieldFromPath");
    hks_pushnamedcclosure(L, lCalculateOriginYieldsFromPath, 0, "lCalculateOriginYieldsFromPath", 0);
    lua_setfield(L, t, "CalculateOriginYieldsFromPath");
    hks_pushnamedcclosure(L, lCalculateDestinationYieldFromPath, 0, "lCalculateDestinationYieldFromPath", 0);
    lua_setfield(L, t, "CalculateDestinationYieldFromPath");
    hks_pushnamedcclosure(L, lCalculateDestinationYieldsFromPath, 0, "lCalculateDestinationYieldsFromPath", 0);
    lua_setfield(L, t, "CalculateDestinationYieldsFromPath");
    hks_pushnamedcclosure(L, lCalculateOriginYieldFromModifiers, 0, "lCalculateOriginYieldFromModifiers", 0);
    lua_setfield(L, t, "CalculateOriginYieldFromModifiers");
    hks_pushnamedcclosure(L, lCalculateOriginYieldsFromModifiers, 0, "lCalculateOriginYieldsFromModifiers", 0);
    lua_setfield(L, t, "CalculateOriginYieldsFromModifiers");
    hks_pushnamedcclosure(L, lCalculateDestinationYieldFromModifiers, 0, "lCalculateDestinationYieldFromModifiers", 0);
    lua_setfield(L, t, "CalculateDestinationYieldFromModifiers");
    hks_pushnamedcclosure(L, lCalculateDestinationYieldsFromModifiers, 0, "lCalculateDestinationYieldsFromModifiers", 0);
    lua_setfield(L, t, "CalculateDestinationYieldsFromModifiers");
    hks_pushnamedcclosure(L, lCalculateOriginReligiousPressureFromPotentialRoute, 0, "lCalculateOriginReligiousPressureFromPotentialRoute", 0);
    lua_setfield(L, t, "CalculateOriginReligiousPressureFromPotentialRoute");
    hks_pushnamedcclosure(L, lCalculateDestinationReligiousPressureFromPotentialRoute, 0, "lCalculateDestinationReligiousPressureFromPotentialRoute", 0);
    lua_setfield(L, t, "CalculateDestinationReligiousPressureFromPotentialRoute");
    hks_pushnamedcclosure(L, lCalculateYieldFromOutgoingRoutes, 0, "lCalculateYieldFromOutgoingRoutes", 0);
    lua_setfield(L, t, "CalculateYieldFromOutgoingRoutes");
    hks_pushnamedcclosure(L, lCalculateYieldFromIncomingRoutes, 0, "lCalculateYieldFromIncomingRoutes", 0);
    lua_setfield(L, t, "CalculateYieldFromIncomingRoutes");
    hks_pushnamedcclosure(L, lGetTradeRoutePath, 0, "lGetTradeRoutePath", 0);
    lua_setfield(L, t, "GetTradeRoutePath");
}

// Linux XP2 RVA 0x27ab7f0
int32 ITradeManager::lCanStartRoute(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
#ifdef _MSC_VER
    const auto originPlayer = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2));
    const auto originCity = lua_tointeger(L, 3);
    const auto destinationPlayer = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 4));
    const auto destinationCity = lua_tointeger(L, 5);
    const bool allowed = instance->CanStartRoute(originPlayer, originCity, destinationPlayer, destinationCity,
        GameCore::luaL_optbool(L, 6, false));
    lua_pushboolean(L, allowed);
#else
    lua_pushboolean(L, instance->CanStartRoute(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)), lua_tointeger(L, 3), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 4)), lua_tointeger(L, 5), GameCore::luaL_optbool(L, 6, false)));
#endif
    return 1;
}

// Linux XP2 RVA 0x27ab8a0
int32 ITradeManager::lIsRouteAllowed(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
#ifdef _MSC_VER
    const auto originPlayer = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2));
    const auto originCity = lua_tointeger(L, 3);
    const auto destinationPlayer = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 4));
    const auto destinationCity = lua_tointeger(L, 5);
    const bool allowed = instance->IsRouteAllowed(originPlayer, originCity, destinationPlayer, destinationCity,
        GameCore::luaL_optbool(L, 6, false));
    lua_pushboolean(L, allowed);
#else
    lua_pushboolean(L, instance->IsRouteAllowed(static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2)), lua_tointeger(L, 3), static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 4)), lua_tointeger(L, 5), GameCore::luaL_optbool(L, 6, false)));
#endif
    return 1;
}

// Linux XP2 RVA 0x27ac480
static void GetOriginAndDestination(lua_State* L, int iFromIndex,
                                    GameCore::Player::CityID& kOrigin,
                                    GameCore::Player::CityID& kDestination) {
    const auto eOriginPlayer = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, iFromIndex));
    const int iOriginCityID = lua_tointeger(L, iFromIndex + 1);
    kOrigin.ComponentID::Set(eOriginPlayer, iOriginCityID);
    const auto eDestinationPlayer = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, iFromIndex + 2));
    const int iDestinationCityID = lua_tointeger(L, iFromIndex + 3);
    kDestination.ComponentID::Set(eDestinationPlayer, iDestinationCityID);
}

// Linux XP2 RVA 0x27ac250
int32 ITradeManager::lGetTradeRoutePath(lua_State* L) {
    Trade::Manager* pkTradeManager = GetInstance(L, 1, true);
    PlayerTypes eOriginCityPlayer = static_cast<PlayerTypes>(lua_tointeger(L, 2));
    int iOriginCityID = lua_tointeger(L, 3);
    PlayerTypes eDestinationCityPlayer = static_cast<PlayerTypes>(lua_tointeger(L, 4));
    int iDestinationCityID = lua_tointeger(L, 5);

    ::Types::Vector<Trade::MovementNode, ::Types::LinearAlloc::Default<1u, 0u>> pathPlots;
    pkTradeManager->GetTradeRoutePath(eOriginCityPlayer, iOriginCityID, eDestinationCityPlayer, iDestinationCityID, pathPlots);
    const uint nPathSize = pathPlots.size();

    lua_createtable(L, nPathSize, 0);
    int i = 1;
    for (const auto kPathNode : pathPlots) {
        lua_pushinteger(L, kPathNode.m_iPlotIndex);
        lua_rawseti(L, -2, i++);
    }

    {
        ::Lua::Table kTable = ::Lua::Table::Create(L, nPathSize, 0);
        int iTableIndex = 1;
        for (const auto kPathNode : pathPlots) {
            kTable.SetField(iTableIndex++, kPathNode.m_iPortalSource);
        }
        kTable.Push();
    }

    {
        ::Lua::Table kTable = ::Lua::Table::Create(L, nPathSize, 0);
        int iTableIndex = 1;
        for (const auto kPathNode : pathPlots) {
            kTable.SetField(iTableIndex++, kPathNode.m_iPortalDestination);
        }
        kTable.Push();
    }

    return 3;
}

} // namespace GameCore::Cache::Lua
