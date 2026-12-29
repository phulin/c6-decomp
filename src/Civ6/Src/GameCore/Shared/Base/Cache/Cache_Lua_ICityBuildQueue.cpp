#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityBuildQueue.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_City_BuildQueue.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Reconstruction/inc/Lua/Details/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/src/GameCore/Interfaces/IScriptSystem1.hpp"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "CivTech/Libs/Lua/Lua_Types.parts/Table.inl"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedVirtualInstance.inl"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICity.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_ICityBuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "CivTech/Libs/Lua/Lua_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"

namespace Lua::Details { void TableToTypedVariantMap(lua_State* L, int index, ::Data::TypedVariantMap* map); }

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2773eb0
void ICityBuildQueue::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_ICityBuildQueue.cpp"),
            27, 51, 0) ICityBuildQueue());
    }
}

// Linux XP2 RVA 0x2773f30
void ICityBuildQueue::PushMethods(lua_State* L, int t) {
    hks_pushnamedcclosure(L, lGetCity, 0, "lGetCity", 0);
    lua_setfield(L, t, "GetCity");
    hks_pushnamedcclosure(L, lGetProductionYield, 0, "lGetProductionYield", 0);
    lua_setfield(L, t, "GetProductionYield");
    hks_pushnamedcclosure(L, lGetPreviousProductionTypeHash, 0, "lGetPreviousProductionTypeHash", 0);
    lua_setfield(L, t, "GetPreviousProductionTypeHash");
    hks_pushnamedcclosure(L, lGetCurrentProductionTypeHash, 0, "lGetCurrentProductionTypeHash", 0);
    lua_setfield(L, t, "GetCurrentProductionTypeHash");
    hks_pushnamedcclosure(L, lCanProduce, 0, "lCanProduce", 0);
    lua_setfield(L, t, "CanProduce");
    hks_pushnamedcclosure(L, lGetTurnsLeft, 0, "lGetTurnsLeft", 0);
    lua_setfield(L, t, "GetTurnsLeft");
    hks_pushnamedcclosure(L, lHasProductionProgress, 0, "lHasProductionProgress", 0);
    lua_setfield(L, t, "HasProductionProgress");
    hks_pushnamedcclosure(L, lHasBeenPlaced, 0, "lHasBeenPlaced", 0);
    lua_setfield(L, t, "HasBeenPlaced");
    hks_pushnamedcclosure(L, lGetConstructionsAtLocation, 0, "lGetConstructionsAtLocation", 0);
    lua_setfield(L, t, "GetConstructionsAtLocation");
    hks_pushnamedcclosure(L, lGetConstructionPlot, 0, "lGetConstructionPlot", 0);
    lua_setfield(L, t, "GetConstructionPlot");
    hks_pushnamedcclosure(L, lGetNumEntriesOfProductionTypeHash, 0, "lGetNumEntriesOfProductionTypeHash", 0);
    lua_setfield(L, t, "GetNumEntriesOfProductionTypeHash");
    hks_pushnamedcclosure(L, lGetUnitProgress, 0, "lGetUnitProgress", 0);
    lua_setfield(L, t, "GetUnitProgress");
    hks_pushnamedcclosure(L, lGetBuildingProgress, 0, "lGetBuildingProgress", 0);
    lua_setfield(L, t, "GetBuildingProgress");
    hks_pushnamedcclosure(L, lGetDistrictProgress, 0, "lGetDistrictProgress", 0);
    lua_setfield(L, t, "GetDistrictProgress");
    hks_pushnamedcclosure(L, lGetProjectProgress, 0, "lGetProjectProgress", 0);
    lua_setfield(L, t, "GetProjectProgress");
    hks_pushnamedcclosure(L, lGetUnitCost, 0, "lGetUnitCost", 0);
    lua_setfield(L, t, "GetUnitCost");
    hks_pushnamedcclosure(L, lGetUnitCorpsCost, 0, "lGetUnitCorpsCost", 0);
    lua_setfield(L, t, "GetUnitCorpsCost");
    hks_pushnamedcclosure(L, lGetUnitArmyCost, 0, "lGetUnitArmyCost", 0);
    lua_setfield(L, t, "GetUnitArmyCost");
    hks_pushnamedcclosure(L, lGetBuildingCost, 0, "lGetBuildingCost", 0);
    lua_setfield(L, t, "GetBuildingCost");
    hks_pushnamedcclosure(L, lGetDistrictCost, 0, "lGetDistrictCost", 0);
    lua_setfield(L, t, "GetDistrictCost");
    hks_pushnamedcclosure(L, lGetProjectCost, 0, "lGetProjectCost", 0);
    lua_setfield(L, t, "GetProjectCost");
    hks_pushnamedcclosure(L, lGetCurrentProductionTypeModifier, 0, "lGetCurrentProductionTypeModifier", 0);
    lua_setfield(L, t, "GetCurrentProductionTypeModifier");
    hks_pushnamedcclosure(L, lGetSize, 0, "lGetSize", 0);
    lua_setfield(L, t, "GetSize");
    hks_pushnamedcclosure(L, lGetAt, 0, "lGetAt", 0);
    lua_setfield(L, t, "GetAt");
}

// Linux XP2 RVA 0x2774360
int32 ICityBuildQueue::lGetCity(lua_State* L) {
    ICity::Push(L, GetInstance(L, 1, true)->GetCity());
    return 1;
}

// Linux XP2 RVA 0x2774390
int32 ICityBuildQueue::lGetProductionYield(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetProductionYield());
    return 1;
}

// Linux XP2 RVA 0x27743c0
int32 ICityBuildQueue::lGetPreviousProductionTypeHash(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetPreviousProductionTypeHash());
    return 1;
}

// Linux XP2 RVA 0x27743f0
int32 ICityBuildQueue::lGetCurrentProductionTypeHash(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetCurrentProductionTypeHash());
    return 1;
}

// Linux XP2 RVA 0x27748d0
int32 ICityBuildQueue::lGetTurnsLeft(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    int turns;
    if (lua_gettop(L) >= 2) {
        const uint type = Utility::GetTypeHash(L, 2);
        if (lua_isnumber(L, 3)) {
            const uint modifier = lua_tointeger(L, 3);
            static_cast<void>(modifier);
            turns = queue->GetTurnsLeft(HashID(type), lua_tointeger(L, 3));
        } else {
            turns = queue->GetTurnsLeft(HashID(type));
        }
    } else {
        turns = queue->GetTurnsLeft();
    }
    lua_pushinteger(L, turns);
    return 1;
}

// Linux XP2 RVA 0x2774990
int32 ICityBuildQueue::lHasProductionProgress(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    lua_pushboolean(L, queue->HasProductionProgress(HashID(Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x27749f0
int32 ICityBuildQueue::lHasBeenPlaced(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    lua_pushboolean(L, queue->HasBeenPlaced(HashID(Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2774a50
int32 ICityBuildQueue::lGetConstructionsAtLocation(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    ::Types::Vector<BuildingTypes, ::Types::LinearAlloc::Default<1, 0>> buildings;
    int plot;
    if (Utility::GetPlotIndex(L, &plot, 2, 0, nullptr)) {
        queue->GetConstructionsAtLocation(plot, buildings);
        lua_createtable(L, buildings.size(), 0);
        int index = 1;
        for (const auto building : buildings) {
            lua_pushinteger(L, static_cast<int>(building));
            lua_rawseti(L, -2, index);
            ++index;
        }
    }
    return 1;
}

// Linux XP2 RVA 0x2774b40
int32 ICityBuildQueue::lGetConstructionPlot(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    lua_pushinteger(L, queue->GetConstructionPlot(HashID(Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2774ba0
int32 ICityBuildQueue::lGetNumEntriesOfProductionTypeHash(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    lua_pushinteger(L, queue->NumEntries(HashID(Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2774c00
int32 ICityBuildQueue::lGetUnitProgress(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    lua_pushinteger(L, queue->GetUnitProgress(static_cast<UnitTypes>(Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2774c50
int32 ICityBuildQueue::lGetBuildingProgress(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    lua_pushinteger(L, queue->GetBuildingProgress(static_cast<BuildingTypes>(Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2774ca0
int32 ICityBuildQueue::lGetDistrictProgress(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    lua_pushinteger(L, queue->GetDistrictProgress(static_cast<DistrictTypes>(Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2774cf0
int32 ICityBuildQueue::lGetProjectProgress(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    lua_pushinteger(L, queue->GetProjectProgress(static_cast<ProjectTypes>(Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2774d40
int32 ICityBuildQueue::lGetUnitCost(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    lua_pushinteger(L, queue->GetUnitCost(static_cast<UnitTypes>(Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2774d90
int32 ICityBuildQueue::lGetUnitCorpsCost(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    lua_pushinteger(L, queue->GetUnitCorpsCost(static_cast<UnitTypes>(Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2774de0
int32 ICityBuildQueue::lGetUnitArmyCost(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    lua_pushinteger(L, queue->GetUnitArmyCost(static_cast<UnitTypes>(Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2774e30
int32 ICityBuildQueue::lGetBuildingCost(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    lua_pushinteger(L, queue->GetBuildingCost(static_cast<BuildingTypes>(Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2774e80
int32 ICityBuildQueue::lGetDistrictCost(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    lua_pushinteger(L, queue->GetDistrictCost(static_cast<DistrictTypes>(Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2774ed0
int32 ICityBuildQueue::lGetProjectCost(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    lua_pushinteger(L, queue->GetProjectCost(static_cast<ProjectTypes>(Utility::GetTypeHash(L, 2))));
    return 1;
}

// Linux XP2 RVA 0x2774f20
int32 ICityBuildQueue::lGetCurrentProductionTypeModifier(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetCurrentProductionTypeModifier());
    return 1;
}

// Linux XP2 RVA 0x2774f50
int32 ICityBuildQueue::lGetSize(lua_State* L) {
    lua_pushinteger(L, GetInstance(L, 1, true)->GetSize());
    return 1;
}

// Linux XP2 RVA 0x2774420
int32 ICityBuildQueue::lCanProduce(lua_State* L) {
    const auto* queue = GetInstance(L, 1, true);
    ::Data::TypedVariantMap parameters;
    bool wantsResults = false;
    bool exclusionTest = false;
    bool hasParameters = false;
    bool hasExclusionTest = false;
    bool hasHash = false;
    uint productionHash = ~0u;
    const int count = lua_gettop(L);
    if (count < 2) {
        lua_pushboolean(L, false);
    } else {
        if (lua_istable(L, 2)) {
            ::Lua::Details::TableToTypedVariantMap(L, 2, &parameters);
            hasParameters = true;
            if (count >= 3) {
                if (lua_isboolean(L, 3)) {
                    exclusionTest = lua_toboolean(L, 3);
                    hasExclusionTest = true;
                }
                if (count >= 4 && lua_isboolean(L, 4)) wantsResults = lua_toboolean(L, 4);
            }
        } else {
            productionHash = Utility::GetTypeHash(L, 2);
            hasHash = true;
            if (count >= 3) {
                int next = 3;
                if (lua_isboolean(L, 3)) {
                    exclusionTest = lua_toboolean(L, 3);
                    hasExclusionTest = true;
                    next = 4;
                    if (lua_istable(L, 4)) {
                        ::Lua::Details::TableToTypedVariantMap(L, 4, &parameters);
                        hasParameters = true;
                        next = 5;
                    }
                } else if (lua_istable(L, 3)) {
                    ::Lua::Details::TableToTypedVariantMap(L, 3, &parameters);
                    hasParameters = true;
                    next = 4;
                }
                if (count >= next && lua_isboolean(L, next)) wantsResults = lua_toboolean(L, next);
            }
        }
        if (wantsResults) {
            ::Data::TypedVariantMap results;
            if (hasParameters) {
                if (hasHash) {
                    if (hasExclusionTest) lua_pushboolean(L, queue->CanProduce(productionHash, parameters, exclusionTest, &results));
                    else lua_pushboolean(L, queue->CanProduce(productionHash, parameters, &results));
                } else if (hasExclusionTest) {
                    lua_pushboolean(L, queue->CanProduce(parameters, exclusionTest, &results));
                } else {
                    lua_pushboolean(L, queue->CanProduce(parameters, &results));
                }
            } else {
                lua_pushboolean(L, queue->CanProduce(productionHash, exclusionTest, GameCore::PlotCoord(), &results));
            }
            if (results.GetSize()) GameCore::Context::Globals::GetScriptSystem()->PushDataVariantMap(L, results, false);
            else lua_pushnil(L);
            return 2;
        }
        if (hasParameters) {
            if (hasHash) {
                if (hasExclusionTest) lua_pushboolean(L, queue->CanProduce(productionHash, parameters, exclusionTest, nullptr));
                else lua_pushboolean(L, queue->CanProduce(productionHash, parameters, nullptr));
            } else if (hasExclusionTest) {
                lua_pushboolean(L, queue->CanProduce(parameters, exclusionTest, nullptr));
            } else {
                lua_pushboolean(L, queue->CanProduce(parameters, nullptr));
            }
        } else {
            lua_pushboolean(L, queue->CanProduce(productionHash, exclusionTest, GameCore::PlotCoord(), nullptr));
        }

    }
    return 1;
}

// Linux XP2 RVA 0x2774f80
int32 ICityBuildQueue::lGetAt(lua_State* L) {
    auto* queue = GetInstance(L, 1, true);
    const auto index = static_cast<uint>(lua_tointeger(L, 2));
    if (index < queue->GetSize()) {
        if (const auto* node = queue->GetAt(index)) {
            ::Lua::Table entry = ::Lua::Table::Create(L, 0, 6);
            entry["Directive"] = static_cast<int>(node->eDirective);
            switch (node->eDirective) {
            case OrderTypes::ORDER_CONSTRUCT:
                entry["BuildingType"] = static_cast<int>(node->GetBuildingType());
                break;
            case OrderTypes::ORDER_TRAIN:
                entry["UnitType"] = static_cast<int>(node->GetUnitType());
                entry["MilitaryFormationType"] = static_cast<int>(node->GetMilitaryFormationType());
                break;
            case OrderTypes::ORDER_ZONE:
                entry["DistrictType"] = static_cast<int>(node->GetDistrictType());
                break;
            case OrderTypes::ORDER_ADVANCE:
                entry["ProjectType"] = static_cast<int>(node->GetProjectType());
                break;
            }
            entry["Modifiers"] = static_cast<int>(node->uiModifiers);

            {
                ::Lua::Table location = ::Lua::Table::Create(L, 0, 2);
                location["x"] = static_cast<int>(node->GetLocation().x);
                location["y"] = static_cast<int>(node->GetLocation().y);
                entry["Location"] = location;
            }
            entry.Push();
            return 1;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2773f20
void ICityBuildQueue::HandleMissingInstance(lua_State * L) { DefaultHandleMissingInstance(L); }

} // namespace GameCore::Cache::Lua
