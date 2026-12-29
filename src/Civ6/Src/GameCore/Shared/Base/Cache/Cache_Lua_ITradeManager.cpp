#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_ExternalTypes.parts/GreatPersonIndividualReference.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_GUID.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ITradeManager.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ITradeManager.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27ac480
static void GetRouteCities(lua_State * L, GameCore::Player::ComponentID & origin, GameCore::Player::ComponentID & destination) {
    const auto originPlayer = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 2));
    origin.Set(originPlayer, lua_tointeger(L, 3));
    const auto destinationPlayer = static_cast<GameCore::PlayerTypes>(lua_tointeger(L, 4));
    destination.Set(destinationPlayer, lua_tointeger(L, 5));
}

// Linux XP2 RVA 0x27ab340
void ITradeManager::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_ITradeManager.cpp"),
            27, 51, 0) ITradeManager());
    }
}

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

// Linux XP2 RVA 0x27ac250
int32 ITradeManager::lGetTradeRoutePath(lua_State * L) {
    auto* instance = GetInstance(L, 1, true);
    const auto value = lua_tointeger(L, 2);
    const auto value2 = lua_tointeger(L, 3);
    const auto value3 = lua_tointeger(L, 4);
    const auto value4 = lua_tointeger(L, 5);
    ::Types::Vector<GameCore::Cache::Trade::MovementNode, ::Types::LinearAlloc::Default<1u, 0u> > vector;
    instance->GetTradeRoutePath(static_cast<GameCore::PlayerTypes>(value), value2, static_cast<GameCore::PlayerTypes>(value3), value4, vector);
    const auto size2 = vector.size();
    lua_createtable(L, size2, 0);
    int i2 = 1;
    for (auto& value : vector) {
        lua_pushinteger(L, value.m_iPlotIndex);
        lua_rawseti(L, -2, i2);
        ++i2;
    }
    auto create = ::Lua::Table::Create(L, size2, 0);
    auto* begin3 = vector.begin();
    auto* end3 = vector.end();
    int i3 = 1;
    GameCore::Cache::Trade::MovementNode * it3 = begin3;
    while (end3 != it3) {
        create.SetField<short>(i3, it3->m_iPortalSource);
        ++i3;
        ++it3;
    }
    create.Push();
    auto create2 = ::Lua::Table::Create(L, size2, 0);
    auto* begin4 = vector.begin();
    auto* end4 = vector.end();
    int i4 = 1;
    GameCore::Cache::Trade::MovementNode * it4 = begin4;
    while (end4 != it4) {
        create2.SetField<short>(i4, it4->m_iPortalDestination);
        ++i4;
        ++it4;
    }
    create2.Push();
    return 3;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"

namespace GameCore::Cache::Lua {

namespace {
template<class Calculate>
int32 PushRouteYields(lua_State* L, Calculate calculate) {
    GameCore::Player::CityID origin, destination;
    GetRouteCities(L, origin, destination);
    const uint count = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * count));
    FixedPointBufferVector yields(storage, count);
    calculate(origin.GetPlayer(), origin.GetID(), destination.GetPlayer(), destination.GetID(), &yields);
    lua_createtable(L, yields.size(), 0);
    int i = 1;
    for (const auto& value : yields) {
        lua_pushnumber(L, value.AsFloat());
        lua_rawseti(L, -2, i++);
    }
    return 1;
}
} // namespace

int32 ITradeManager::lCalculateOriginYieldsFromPotentialRoute(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    return PushRouteYields(L, [=](PlayerTypes from, int origin, PlayerTypes to, int destination, FixedPointBufferVector* yields) {
        manager->CalculateOriginYieldsFromPotentialRoute(from, origin, to, destination, yields);
    });
}

int32 ITradeManager::lCalculateOriginYieldsFromPath(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    return PushRouteYields(L, [=](PlayerTypes from, int origin, PlayerTypes to, int destination, FixedPointBufferVector* yields) {
        manager->CalculateOriginYieldsFromPath(from, origin, to, destination, yields);
    });
}

int32 ITradeManager::lCalculateOriginYieldsFromAttachingResource(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto resource = static_cast<ResourceTypes>(lua_gettop(L) >= 6 ? lua_tointeger(L, 6) : -1);
    return PushRouteYields(L, [=](PlayerTypes from, int origin, PlayerTypes to, int destination, FixedPointBufferVector* yields) {
        manager->CalculateOriginYieldsFromAttachingResource(from, origin, to, destination, yields, resource);
    });
}

int32 ITradeManager::lCalculateOriginYieldsFromModifiers(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto resource = static_cast<ResourceTypes>(lua_gettop(L) >= 6 ? lua_tointeger(L, 6) : -1);
    return PushRouteYields(L, [=](PlayerTypes from, int origin, PlayerTypes to, int destination, FixedPointBufferVector* yields) {
        manager->CalculateOriginYieldsFromModifiers(from, origin, to, destination, yields, resource, true, YieldTypes(-1));
    });
}

int32 ITradeManager::lCalculateDestinationYieldsFromPotentialRoute(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    return PushRouteYields(L, [=](PlayerTypes from, int origin, PlayerTypes to, int destination, FixedPointBufferVector* yields) {
        manager->CalculateDestinationYieldsFromPotentialRoute(from, origin, to, destination, yields);
    });
}

int32 ITradeManager::lCalculateDestinationYieldsFromPath(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    return PushRouteYields(L, [=](PlayerTypes from, int origin, PlayerTypes to, int destination, FixedPointBufferVector* yields) {
        manager->CalculateDestinationYieldsFromPath(from, origin, to, destination, yields);
    });
}

int32 ITradeManager::lCalculateDestinationYieldsFromAttachingResource(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto resource = static_cast<ResourceTypes>(lua_gettop(L) >= 6 ? lua_tointeger(L, 6) : -1);
    return PushRouteYields(L, [=](PlayerTypes from, int origin, PlayerTypes to, int destination, FixedPointBufferVector* yields) {
        manager->CalculateDestinationYieldsFromAttachingResource(from, origin, to, destination, yields, resource);
    });
}

int32 ITradeManager::lCalculateDestinationYieldsFromModifiers(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto resource = static_cast<ResourceTypes>(lua_gettop(L) >= 6 ? lua_tointeger(L, 6) : -1);
    return PushRouteYields(L, [=](PlayerTypes from, int origin, PlayerTypes to, int destination, FixedPointBufferVector* yields) {
        manager->CalculateDestinationYieldsFromModifiers(from, origin, to, destination, yields, resource, true, YieldTypes(-1));
    });
}

} // namespace GameCore::Cache::Lua
#endif

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27ab3b0
void ITradeManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
