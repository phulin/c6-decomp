#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlotUnitList.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMap.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Shared/Lua_ScopedInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Hexspace_Functions.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc3290
void IMap::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lFindWater, "FindWater");
    RegisterMethod(L, lFindSecondContinent, "FindSecondContinent");
    RegisterMethod(L, lGetGridSize, "GetGridSize");
    RegisterMethod(L, lGetPlotCount, "GetPlotCount");
    RegisterMethod(L, lGetResourceCount, "GetResourceCount");
    RegisterMethod(L, lGetLandResourceCount, "GetLandResourceCount");
    RegisterMethod(L, lGetFeatureCount, "GetFeatureCount");
    RegisterMethod(L, lGetPlot, "GetPlot");
    RegisterMethod(L, lGetPlotByIndex, "GetPlotByIndex");
    RegisterMethod(L, lGetPlotXY, "GetPlotXY");
    RegisterMethod(L, lGetPlotLocation, "GetPlotLocation");
    RegisterMethod(L, lGetPlotIndex, "GetPlotIndex");
    RegisterMethod(L, lGetLandPlotCount, "GetLandPlotCount");
    RegisterMethod(L, lGetMapSize, "GetMapSize");
    RegisterMethod(L, lIsPlot, "IsPlot");
    RegisterMethod(L, lIsWrapX, "IsWrapX");
    RegisterMethod(L, lIsWrapY, "IsWrapY");
    RegisterMethod(L, lGetMaxPlotDistance, "GetMaxPlotDistance");
    RegisterMethod(L, lGetPlotDistance, "GetPlotDistance");
    RegisterMethod(L, lGetPlotXYWithRangeCheck, "GetPlotXYWithRangeCheck");
    RegisterMethod(L, lGetAdjacentPlot, "GetAdjacentPlot");
    RegisterMethod(L, lGetAdjacentPlots, "GetAdjacentPlots");
    RegisterMethod(L, lGetRingPlots, "GetRingPlots");
    RegisterMethod(L, lGetNeighborPlots, "GetNeighborPlots");
    RegisterMethod(L, lGetContinentsInUse, "GetContinentsInUse");
    RegisterMethod(L, lGetContinentPlots, "GetContinentPlots");
    RegisterMethod(L, lGetContinentCoastalPlots, "GetContinentCoastalPlots");
    RegisterMethod(L, lGetContinentPlotsWaterAvailability, "GetContinentPlotsWaterAvailability");
    RegisterMethod(L, lGetContinentPlotsAppeal, "GetContinentPlotsAppeal");
    RegisterMethod(L, lGetUnitsAt, "GetUnitsAt");
}

// Linux XP2 RVA 0x2cc3990
int32 IMap::lGetMapSize(lua_State* L) {
    lua_pushinteger(L, int(Context::Globals::GetMap()->GetMapSize()));
    return 1;
}

// Linux XP2 RVA 0x2cc3530
int32 IMap::lFindWater(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const int range = luaL_checkinteger(L, 2);
    const bool fresh = lua_toboolean(L, 3);
    const bool result = Context::Globals::GetMap()->FindWater(plot, range, fresh);
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc35a0
int32 IMap::lFindSecondContinent(lua_State* L) {
    auto* plot = IMapPlot::GetInstance(L, 1, true);
    const int range = luaL_checkinteger(L, 2);
    const bool result = Context::Globals::GetMap()->FindSecondContinent(plot, range);
    lua_pushboolean(L, result);
    return 1;
}

// Linux XP2 RVA 0x2cc35f0
int32 IMap::lGetGridSize(lua_State* L) {
    const auto* map = Context::Globals::GetMap();
    const int width = map->GetGridWidth();
    const int height = map->GetGridHeight();
    lua_pushinteger(L, width);
    lua_pushinteger(L, height);
    return 2;
}

// Linux XP2 RVA 0x2cc3640
int32 IMap::lGetPlotCount(lua_State* L) {
    lua_pushinteger(L, Context::Globals::GetMap()->GetPlotCount());
    return 1;
}

// Linux XP2 RVA 0x2cc3670
int32 IMap::lGetResourceCount(lua_State* L) {
    const ResourceTypes resource = ResourceTypes(Utility::GetNumberOrHash(L, 1));
    lua_pushinteger(L, Context::Globals::GetMap()->GetResourceCount(resource));
    return 1;
}

// Linux XP2 RVA 0x2cc36b0
int32 IMap::lGetLandResourceCount(lua_State* L) {
    const ResourceTypes resource = ResourceTypes(Utility::GetNumberOrHash(L, 1));
    lua_pushinteger(L, Context::Globals::GetMap()->GetLandResourceCount(resource));
    return 1;
}

// Linux XP2 RVA 0x2cc36f0
int32 IMap::lGetFeatureCount(lua_State* L) {
    const FeatureTypes feature = FeatureTypes(Utility::GetNumberOrHash(L, 1));
    lua_pushinteger(L, Context::Globals::GetMap()->GetFeatureCount(feature));
    return 1;
}

// Linux XP2 RVA 0x2cc3730
int32 IMap::lGetPlot(lua_State* L) {
    const int x = lua_tointeger(L, 1);
    const int y = lua_tointeger(L, 2);
    const auto* plot = Context::Globals::GetMap()->GetPlot(x, y);
    if (plot != nullptr) {
        IMapPlot::Push(L, const_cast<Map::Plot::Instance*>(plot));
    } else {
        return 0;
    }
    return 1;
}

// Linux XP2 RVA 0x2cc37a0
int32 IMap::lGetPlotByIndex(lua_State* L) {
    const int index = lua_tointeger(L, 1);
    const auto* plot = Context::Globals::GetMap()->GetPlot(index);
    if (plot != nullptr) {
        IMapPlot::Push(L, const_cast<Map::Plot::Instance*>(plot));
    } else {
        return 0;
    }
    return 1;
}

// Linux XP2 RVA 0x2cc37f0
int32 IMap::lGetPlotXY(lua_State* L) {
    int x, y, dx, dy;
    const int count = lua_gettop(L);
    if (count == 2) {
        x = 0;
        y = 0;
        dx = lua_tointeger(L, 1);
        dy = lua_tointeger(L, 2);
    } else {
        x = lua_tointeger(L, 1);
        y = lua_tointeger(L, 2);
        dx = lua_tointeger(L, 3);
        dy = lua_tointeger(L, 4);
    }
    PlotCoord kLoc(x, y);
    const auto* pkPlot = Context::Globals::GetMap()->GetPlotFromDelta(kLoc, dx, dy);
    IMapPlot::Push(L, const_cast<Map::Plot::Instance*>(pkPlot));
    return 1;
}

// Linux XP2 RVA 0x2cc3960
int32 IMap::lGetLandPlotCount(lua_State* L) {
    lua_pushinteger(L, Context::Globals::GetMap()->GetLandPlotCount());
    return 1;
}

// Linux XP2 RVA 0x2cc3c40
int32 IMap::lGetAdjacentPlot(lua_State* L) {
    const int x = lua_tointeger(L, 1);
    const int y = lua_tointeger(L, 2);
    const DirectionTypes direction = DirectionTypes(lua_tointeger(L, 3));
    const auto* plot = Context::Globals::GetMap()->GetAdjacentPlot(x, y, direction);
    IMapPlot::Push(L, const_cast<Map::Plot::Instance*>(plot));
    return 1;
}

// Linux XP2 RVA 0x2cc3b80
int32 IMap::lGetPlotXYWithRangeCheck(lua_State* L) {
    const int x = lua_tointeger(L, 1);
    const int y = lua_tointeger(L, 2);
    const int dx = lua_tointeger(L, 3);
    const int dy = lua_tointeger(L, 4);
    const int range = lua_tointeger(L, 5);
    const PlotCoord origin(x, y);
    const auto* plot = Context::Globals::GetMap()->GetPlotFromDeltaWithRangeCheck(origin, dx, dy, range);
    IMapPlot::Push(L, const_cast<Map::Plot::Instance*>(plot));
    return 1;
}

// Linux XP2 RVA 0x2cc3ed0
int32 IMap::lGetContinentsInUse(lua_State* L) {
    const int count = Definitions::GetContinentDefinitions().GetCount();
    lua_createtable(L, count, 0);
    int index = 1;
    for (int i = 0; i < count; ++i) {
        if (Context::Globals::EditMap()->GetContinentInUse(ContinentTypes(i))) {
            lua_pushinteger(L, i);
            lua_rawseti(L, -2, index++);
        }
    }
    return 1;
}

// Linux XP2 RVA 0x2cc3f60
int32 IMap::lGetContinentPlots(lua_State* L) {
    const auto continent = ContinentTypes(lua_tointeger(L, 1));
    const int count = Context::Globals::GetMap()->GetPlotCount();
    lua_createtable(L, count, 0);
    int index = 1;
    for (int i = 0; i < count; ++i) {
        if (Context::Globals::GetMap()->GetPlot(i)->GetContinentType() == continent) {
            lua_pushinteger(L, i);
            lua_rawseti(L, -2, index++);
        }
    }
    return 1;
}

// Linux XP2 RVA 0x2cc3aa0
int32 IMap::lGetPlotDistance(lua_State* L) {
    if (lua_gettop(L) == 2) {
        const int first = int(lua_tointeger(L, 1)), second = int(lua_tointeger(L, 2));
        lua_pushinteger(L, Context::Globals::GetMap()->GetPlotDistance(first, second));
    } else if (lua_gettop(L) == 4) {
        const int x1 = int(lua_tointeger(L, 1)), y1 = int(lua_tointeger(L, 2));
        const int x2 = int(lua_tointeger(L, 3)), y2 = int(lua_tointeger(L, 4));
        lua_pushinteger(L, Context::Globals::GetMap()->GetPlotDistance(x1, y1, x2, y2));
    } else {
        lua_pushinteger(L, Context::Globals::GetMap()->GetGridWidth());
    }
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc3a70
int32 IMap::lGetMaxPlotDistance(lua_State * L) {
    lua_pushinteger(L, GameCore::Context::Globals::GetMap()->GetMaxPlotDistance());
    return 1;
}

// Linux XP2 RVA 0x2cc3920
int32 IMap::lGetPlotIndex(lua_State * L) {
    int intValue;
    if (GameCore::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        lua_pushinteger(L, intValue);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cc3a10
int32 IMap::lIsWrapX(lua_State * L) {
    lua_pushboolean(L, GameCore::Context::Globals::GetMap()->IsWrapX());
    return 1;
}

// Linux XP2 RVA 0x2cc3a40
int32 IMap::lIsWrapY(lua_State * L) {
    lua_pushboolean(L, GameCore::Context::Globals::GetMap()->IsWrapY());
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc38c0
int32 IMap::lGetPlotLocation(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    if (GameCore::Lua::Utility::GetPlotLocation(L, &plotCoord, 1, 0, nullptr)) {
        lua_pushinteger(L, plotCoord.x);
        lua_pushinteger(L, plotCoord.y);
        return 2;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc39c0
int32 IMap::lIsPlot(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    const auto value2 = lua_tointeger(L, 2);
    auto* map = GameCore::Context::Globals::GetMap();
    lua_pushboolean(L, map->IsPlot(value, value2));
    return 1;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc3cb0
int32 IMap::lGetAdjacentPlots(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    const auto value2 = lua_tointeger(L, 2);
    lua_createtable(L, 6, 0);
    int i2 = 1;
    do {
        auto* map = GameCore::Context::Globals::GetMap();
        auto* adjacentPlot = map->GetAdjacentPlot(value, value2, static_cast<GameCore::DirectionTypes>(i2 - 1));
        if (adjacentPlot) {
            GameCore::Lua::IMapPlot::Push(L, const_cast<GameCore::Map::Plot::Instance *>(adjacentPlot));
        } else {
            lua_pushnil(L);
        }
        lua_rawseti(L, -2, i2);
        ++i2;
    } while (i2 != 7);
    return 1;
}

// Linux XP2 RVA 0x2cc4660
int32 IMap::lGetUnitsAt(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    if (GameCore::Lua::Utility::GetPlotLocation(L, &plotCoord, 1, 0, nullptr)) {
        auto* instance = GetInstance(L, 1);
        if (instance->IsPlot(plotCoord)) {
            auto& units = instance->GetUnits();
            GameCore::Lua::IMapPlotUnitList::Push(L, const_cast<GameCore::Map::ComponentIDFixedVector *>(&units.GetUnits(plotCoord)));
            return 1;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc3280
GameCore::Map::Instance * IMap::GetInstance(lua_State * arg1, int arg2) {
    return GameCore::Context::Globals::EditMap();
}

} // namespace GameCore::Lua

namespace GameCore::Lua {

// Linux XP2 RVA 0x2cc4430
int32 IMap::lGetContinentPlotsAppeal(lua_State * L) {
    const auto plotCount = GameCore::Context::Globals::GetMap()->GetPlotCount();
    const auto localPlayer = GameCore::Context::Globals::GetLocalPlayer();
    auto* map = GameCore::Context::Globals::GetMap();
    auto& playerVisibility = map->GetPlayerVisibility(localPlayer);
    lua_createtable(L, plotCount, 0);
    lua_createtable(L, plotCount, 0);
    lua_createtable(L, plotCount, 0);
    lua_createtable(L, plotCount, 0);
    lua_createtable(L, plotCount, 0);
    if (static_cast<int>(localPlayer) >= 0) {
        for (int i2 = 0; plotCount != i2; ++i2) {
            auto* map2 = GameCore::Context::Globals::GetMap();
            auto* plot = map2->GetPlot(i2);
            const auto x = plot->GetX();
            const auto y = plot->GetY();
            if (!playerVisibility.IsVisible(x, y)) {
                if (playerVisibility.IsRevealed(x, y) && static_cast<int>(plot->GetContinentType()) >= 0) {
                    const auto appeal = plot->GetAppeal();
                    if (appeal >= 4) {
                        lua_pushinteger(L, i2);
                        lua_rawseti(L, -6, 1);
                    } else {
                        if (appeal >= 2) {
                            lua_pushinteger(L, i2);
                            lua_rawseti(L, -5, 1);
                        } else {
                            if (appeal >= -1) {
                                lua_pushinteger(L, i2);
                                lua_rawseti(L, -4, 1);
                            } else {
                                lua_pushinteger(L, i2);
                                if (appeal >= -3) {
                                    lua_rawseti(L, -3, 1);
                                } else {
                                    lua_rawseti(L, -2, 1);
                                }
                            }
                        }
                    }
                }
            } else {
                if (static_cast<int>(plot->GetContinentType()) >= 0) {
                    const auto appeal2 = plot->GetAppeal();
                    if (appeal2 >= 4) {
                        lua_pushinteger(L, i2);
                        lua_rawseti(L, -6, 1);
                    } else {
                        if (appeal2 >= 2) {
                            lua_pushinteger(L, i2);
                            lua_rawseti(L, -5, 1);
                        } else {
                            if (appeal2 >= -1) {
                                lua_pushinteger(L, i2);
                                lua_rawseti(L, -4, 1);
                            } else {
                                lua_pushinteger(L, i2);
                                if (appeal2 >= -3) {
                                    lua_rawseti(L, -3, 1);
                                } else {
                                    lua_rawseti(L, -2, 1);
                                }
                            }
                        }
                    }
                }
            }
        }
        return 5;
    }
    return 5;
}

// Linux XP2 RVA 0x2cc4200
int32 IMap::lGetContinentPlotsWaterAvailability(lua_State * L) {
    const auto plotCount = GameCore::Context::Globals::GetMap()->GetPlotCount();
    const auto localPlayer = GameCore::Context::Globals::GetLocalPlayer();
    auto* map = GameCore::Context::Globals::GetMap();
    auto& playerVisibility = map->GetPlayerVisibility(localPlayer);
    lua_createtable(L, plotCount, 0);
    lua_createtable(L, plotCount, 0);
    lua_createtable(L, plotCount, 0);
    lua_createtable(L, plotCount, 0);
    if (static_cast<int>(localPlayer) >= 0) {
        for (int i2 = 0; plotCount != i2; ++i2) {
            auto* map2 = GameCore::Context::Globals::GetMap();
            auto* plot = map2->GetPlot(i2);
            const auto x = plot->GetX();
            const auto y = plot->GetY();
            if (playerVisibility.IsVisible(x, y) && playerVisibility.IsRevealed(x, y) && static_cast<int>(plot->GetContinentType()) >= 0) {
                if (GameCore::City::Placement::IsValidFoundLocation(static_cast<GameCore::PlayerTypes>(-1), x, y) == static_cast<GameCore::City::Placement::PLACEMENT_RESULT>(1)) {
                    if (plot->IsFreshWater()) {
                        lua_pushinteger(L, i2);
                        lua_rawseti(L, -5, 1);
                    } else {
                        const auto coastalLand = plot->IsCoastalLand(-1);
                        lua_pushinteger(L, i2);
                        if (coastalLand) {
                            lua_rawseti(L, -4, 1);
                        } else {
                            lua_rawseti(L, -3, 1);
                        }
                    }
                } else {
                    lua_pushinteger(L, i2);
                    lua_rawseti(L, -2, 1);
                }
            }
        }
        return 4;
    }
    return 4;
}

} // namespace GameCore::Lua

#ifdef _MSC_VER
#include "Host/Windows/PushNeighborPlot.inl"

namespace GameCore::Lua {

int32 IMap::lGetNeighborPlots(lua_State* L) {
    const int x = lua_tointeger(L, 1);
    const int y = lua_tointeger(L, 2);
    const int range = lua_tointeger(L, 3);
    lua_createtable(L, 0, 0);
    Context::Globals::GetMap()->IterateNeighbors(x, y, range, GameCore::Lua::PushNeighborPlot{L});
    return 1;
}

} // namespace GameCore::Lua
#endif

#ifdef _MSC_VER

namespace GameCore::Lua {

int32 IMap::lGetRingPlots(lua_State* L) {
    const int x = lua_tointeger(L, 1);
    const int y = lua_tointeger(L, 2);
    const int range = lua_tointeger(L, 3);
    lua_createtable(L, 0, 0);
    Context::Globals::GetMap()->IterateRing(x, y, range, GameCore::Lua::PushNeighborPlot{L});
    return 1;
}

} // namespace GameCore::Lua
#endif

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
namespace GameCore::Lua {

int32 IMap::lGetContinentCoastalPlots(lua_State* L) {
    const auto type = ContinentTypes(lua_tointeger(L, 1));
    const int range = lua_tointeger(L, 2);
    const auto* map = Context::Globals::GetMap();
    for (const auto& continent : map->GetContinents()) {
        if (continent.GetContinentType() != type) continue;
        const auto& b = continent.GetBoundaries();
        const int width = map->GetPlotDistance(b.m_iWestEdge, b.m_iNorthEdge, b.m_iEastEdge, b.m_iNorthEdge);
        const int height = map->GetPlotDistance(b.m_iWestEdge, b.m_iSouthEdge, b.m_iWestEdge, b.m_iNorthEdge);
        lua_createtable(L, (width + 1) * (height + 1), 0);
        const PlotCoord origin(b.m_iWestEdge, b.m_iSouthEdge);
        int index = 1;
        for (int y = 0; y <= height; ++y) {
            for (int x = 0; x <= width; ++x) {
                auto* plot = map->GetPlotFromDelta(origin, x, y);
                if (plot && plot->IsWater() && !plot->IsLake() &&
                    plot->GetTerrainType() == TerrainTypes::TERRAIN_COAST &&
                    map->IsNearContinent(plot, type, range)) {
                    lua_pushinteger(L, plot->GetIndex());
                    lua_rawseti(L, -2, index++);
                }
            }
        }
        return 1;
    }
    lua_createtable(L, 0, 0);
    return 1;
}

} // namespace GameCore::Lua
#endif
