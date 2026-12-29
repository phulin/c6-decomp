#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ITradeManager.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_FixedPointBufferVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/Base/Lua/Lua_ITradeManager.parts/TradeArguments.inl"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cdf800
void ITradeManager::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lCanStartRoute, 0, "lCanStartRoute", 0);
    lua_setfield(L, t, "CanStartRoute");
    hks_pushnamedcclosure(L, lCanStartRouteWithResource, 0, "lCanStartRouteWithResource", 0);
    lua_setfield(L, t, "CanStartRouteWithResource");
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
    hks_pushnamedcclosure(L, lCalculateYieldFromOutgoingRoutes, 0, "lCalculateYieldFromOutgoingRoutes", 0);
    lua_setfield(L, t, "CalculateYieldFromOutgoingRoutes");
    hks_pushnamedcclosure(L, lCalculateYieldFromIncomingRoutes, 0, "lCalculateYieldFromIncomingRoutes", 0);
    lua_setfield(L, t, "CalculateYieldFromIncomingRoutes");
}

// Linux XP2 RVA 0x2ce0cd0
int32 ITradeManager::lCalculateYieldFromOutgoingRoutes(lua_State* L) {
    auto* trade = GetInstance(L, 1, true);
    const auto owner = PlayerTypes(lua_tointeger(L, 2));
    const Player::CityID city(owner, lua_tointeger(L, 3));
    const auto yield = YieldTypes(lua_tointeger(L, 4));
    lua_pushnumber(L, trade->CalculateYieldFromOutgoingRoutes(city, yield).AsFloat());
    return 1;
}

// Linux XP2 RVA 0x2ce0d80
int32 ITradeManager::lCalculateYieldFromIncomingRoutes(lua_State* L) {
    auto* trade = GetInstance(L, 1, true);
    const auto owner = PlayerTypes(lua_tointeger(L, 2));
    const Player::CityID city(owner, lua_tointeger(L, 3));
    const auto yield = YieldTypes(lua_tointeger(L, 4));
    lua_pushnumber(L, trade->CalculateYieldFromIncomingRoutes(city, yield).AsFloat());
    return 1;
}

// Linux XP2 RVA 0x2ce0ec0
static void PushVector(lua_State* L, const FixedPointBufferVector& amounts) {
    lua_createtable(L, int(amounts.size()), 0);
    int index = 1;
    for (auto amount : amounts) {
        lua_pushnumber(L, amount.AsFloat());
        lua_rawseti(L, -2, index++);
    }
}

// Linux XP2 RVA 0x2cdfb80
int32 ITradeManager::lCanStartRoute(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    const bool valid = GetOriginAndDestination(L, 2, from, to);
    bool allowed = false;
    if (valid) {
        allowed = manager->CanStartRoute(from, to, false);
    }
    lua_pushboolean(L, allowed);
    return 1;
}

// Linux XP2 RVA 0x2cdfc20
int32 ITradeManager::lCanStartRouteWithResource(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    const bool valid = GetOriginAndDestination(L, 2, from, to);
    bool allowed = false;
    if (valid) {
        const auto resource = ResourceTypes(lua_tointeger(L, 6));
        allowed = manager->CanStartRouteWithResource(from, to, resource);
    }
    lua_pushboolean(L, allowed);
    return 1;
}

// Linux XP2 RVA 0x2cdfcd0
int32 ITradeManager::lCalculateOriginYieldFromPotentialRoute(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    if (!GetOriginAndDestination(L, 2, from, to)) {
        lua_pushnumber(L, 0);
        return 1;
    }
    const auto yield = YieldTypes(lua_tointeger(L, 6));
    lua_pushnumber(L, manager->CalculateOriginYieldFromPotentialRoute(from, to, yield).AsFloat());
    return 1;
}

// Linux XP2 RVA 0x2cdfda0
int32 ITradeManager::lCalculateOriginYieldsFromPotentialRoute(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * count));
    FixedPointBufferVector amounts(storage, count);
    Player::CityID from, to;
    const bool valid = GetOriginAndDestination(L, 2, from, to);
    if (valid) {
        manager->CalculateOriginYieldsFromPotentialRoute(from, to, &amounts);
    } else {
        amounts.assign(amounts.size(), FixedPoint(0));
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2cdfeb0
int32 ITradeManager::lCalculateDestinationYieldFromPotentialRoute(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    if (!GetOriginAndDestination(L, 2, from, to)) {
        lua_pushnumber(L, 0);
        return 1;
    }
    const auto yield = YieldTypes(lua_tointeger(L, 6));
    lua_pushnumber(L, manager->CalculateDestinationYieldFromPotentialRoute(from, to, yield).AsFloat());
    return 1;
}

// Linux XP2 RVA 0x2cdff80
int32 ITradeManager::lCalculateDestinationYieldsFromPotentialRoute(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * count));
    FixedPointBufferVector amounts(storage, count);
    Player::CityID from, to;
    const bool valid = GetOriginAndDestination(L, 2, from, to);
    if (valid) {
        manager->CalculateDestinationYieldsFromPotentialRoute(from, to, &amounts);
    } else {
        amounts.assign(amounts.size(), FixedPoint(0));
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce0090
int32 ITradeManager::lCalculateOriginYieldFromAttachingResource(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    if (!GetOriginAndDestination(L, 2, from, to)) {
        lua_pushnumber(L, 0);
        return 1;
    }
    const auto yield = YieldTypes(lua_tointeger(L, 6));
    const auto resource = ResourceTypes(lua_tointeger(L, 7));
    lua_pushnumber(L, manager->CalculateOriginYieldFromAttachingResource(from, to, yield, resource).AsFloat());
    return 1;
}

// Linux XP2 RVA 0x2ce0170
int32 ITradeManager::lCalculateOriginYieldsFromAttachingResource(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * count));
    FixedPointBufferVector amounts(storage, count);
    Player::CityID from, to;
    const bool valid = GetOriginAndDestination(L, 2, from, to);
    if (valid) {
        const auto resource = ResourceTypes(lua_tointeger(L, 6));
        manager->CalculateOriginYieldsFromAttachingResource(from, to, &amounts, resource);
    } else {
        amounts.assign(amounts.size(), FixedPoint(0));
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce02a0
int32 ITradeManager::lCalculateDestinationYieldFromAttachingResource(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    if (!GetOriginAndDestination(L, 2, from, to)) {
        lua_pushnumber(L, 0);
        return 1;
    }
    const auto yield = YieldTypes(lua_tointeger(L, 6));
    const auto resource = ResourceTypes(lua_tointeger(L, 7));
    lua_pushnumber(L, manager->CalculateDestinationYieldFromAttachingResource(from, to, yield, resource).AsFloat());
    return 1;
}

// Linux XP2 RVA 0x2ce0380
int32 ITradeManager::lCalculateDestinationYieldsFromAttachingResource(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * count));
    FixedPointBufferVector amounts(storage, count);
    Player::CityID from, to;
    const bool valid = GetOriginAndDestination(L, 2, from, to);
    if (valid) {
        const auto resource = ResourceTypes(lua_tointeger(L, 6));
        manager->CalculateDestinationYieldsFromAttachingResource(from, to, &amounts, resource);
    } else {
        amounts.assign(amounts.size(), FixedPoint(0));
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce04b0
int32 ITradeManager::lCalculateOriginYieldFromPath(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    if (!GetOriginAndDestination(L, 2, from, to)) {
        lua_pushnumber(L, 0);
        return 1;
    }
    const auto yield = YieldTypes(lua_tointeger(L, 6));
    lua_pushnumber(L, manager->CalculateOriginYieldFromPath(from, to, yield).AsFloat());
    return 1;
}

// Linux XP2 RVA 0x2ce0580
int32 ITradeManager::lCalculateOriginYieldsFromPath(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * count));
    FixedPointBufferVector amounts(storage, count);
    Player::CityID from, to;
    const bool valid = GetOriginAndDestination(L, 2, from, to);
    if (valid) {
        manager->CalculateOriginYieldsFromPath(from, to, &amounts);
    } else {
        amounts.assign(amounts.size(), FixedPoint(0));
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce0690
int32 ITradeManager::lCalculateDestinationYieldFromPath(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    if (!GetOriginAndDestination(L, 2, from, to)) {
        lua_pushnumber(L, 0);
        return 1;
    }
    const auto yield = YieldTypes(lua_tointeger(L, 6));
    lua_pushnumber(L, manager->CalculateDestinationYieldFromPath(from, to, yield).AsFloat());
    return 1;
}

// Linux XP2 RVA 0x2ce0760
int32 ITradeManager::lCalculateDestinationYieldsFromPath(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * count));
    FixedPointBufferVector amounts(storage, count);
    Player::CityID from, to;
    const bool valid = GetOriginAndDestination(L, 2, from, to);
    if (valid) {
        manager->CalculateDestinationYieldsFromPath(from, to, &amounts);
    } else {
        amounts.assign(amounts.size(), FixedPoint(0));
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce0870
int32 ITradeManager::lCalculateOriginYieldFromModifiers(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    if (!GetOriginAndDestination(L, 2, from, to)) {
        lua_pushnumber(L, 0);
        return 1;
    }
    const auto yield = YieldTypes(lua_tointeger(L, 6));
    const auto resource = ResourceTypes(lua_tointeger(L, 7));
    lua_pushnumber(L, manager->CalculateOriginYieldFromModifiers(from, to, yield, resource, true).AsFloat());
    return 1;
}

// Linux XP2 RVA 0x2ce0960
int32 ITradeManager::lCalculateOriginYieldsFromModifiers(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * count));
    FixedPointBufferVector amounts(storage, count);
    Player::CityID from, to;
    const bool valid = GetOriginAndDestination(L, 2, from, to);
    if (valid) {
        const auto resource = ResourceTypes(lua_tointeger(L, 6));
        manager->CalculateOriginYieldsFromModifiers(from, to, &amounts, resource, true, YieldTypes(-1));
    } else {
        amounts.assign(amounts.size(), FixedPoint(0));
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce0aa0
int32 ITradeManager::lCalculateDestinationYieldFromModifiers(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    Player::CityID from, to;
    if (!GetOriginAndDestination(L, 2, from, to)) {
        lua_pushnumber(L, 0);
        return 1;
    }
    const auto yield = YieldTypes(lua_tointeger(L, 6));
    const auto resource = ResourceTypes(lua_tointeger(L, 7));
    lua_pushnumber(L, manager->CalculateDestinationYieldFromModifiers(from, to, yield, resource, true).AsFloat());
    return 1;
}

// Linux XP2 RVA 0x2ce0b90
int32 ITradeManager::lCalculateDestinationYieldsFromModifiers(lua_State* L) {
    auto* manager = GetInstance(L, 1, true);
    const auto count = Definitions::GetYieldDefinitions().GetCount();
    auto* storage = static_cast<FixedPoint*>(__builtin_alloca(sizeof(FixedPoint) * count));
    FixedPointBufferVector amounts(storage, count);
    Player::CityID from, to;
    const bool valid = GetOriginAndDestination(L, 2, from, to);
    if (valid) {
        const auto resource = ResourceTypes(lua_tointeger(L, 6));
        manager->CalculateDestinationYieldsFromModifiers(from, to, &amounts, resource, true, YieldTypes(-1));
    } else {
        amounts.assign(amounts.size(), FixedPoint(0));
    }
    PushVector(L, amounts);
    return 1;
}

// Linux XP2 RVA 0x2ce0e30
void ITradeManager::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Lua
