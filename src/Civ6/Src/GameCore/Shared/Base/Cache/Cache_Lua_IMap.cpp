#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Reconstruction/inc/GameCore/City/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IMap.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IMapPlotUnitList.h"
#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapPlot.h"
#include "Reconstruction/inc/GameCore/Lua/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IMapCityPlots.h"
#include "Reconstruction/inc/GameCore/Cache/Lua/Functions.hpp"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Reconstruction/inc/GameCore/Cache/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Cache/Cache_Lua_IMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/inc/GameCore/Cache/Context/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticVirtualInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Default.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27979b0
void IMap::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lGetGridSize, "GetGridSize");
    RegisterMethod(L, lGetPlotCount, "GetPlotCount");
    RegisterMethod(L, lGetResourceCount, "GetResourceCount");
    RegisterMethod(L, lGetLandResourceCount, "GetLandResourceCount");
    RegisterMethod(L, lGetFeatureCount, "GetFeatureCount");
    RegisterMethod(L, lGetPlot, "GetPlot");
    RegisterMethod(L, lGetPlotByIndex, "GetPlotByIndex");
    RegisterMethod(L, lGetPlotXY, "GetPlotXY");
    RegisterMethod(L, lGetPlotIndex, "GetPlotIndex");
    RegisterMethod(L, lGetPlotLocation, "GetPlotLocation");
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
    RegisterMethod(L, lGetNeighborPlots, "GetNeighborPlots");
    RegisterMethod(L, lGetCityPlots, "GetCityPlots");
    RegisterMethod(L, lGetContinentsInUse, "GetContinentsInUse");
    RegisterMethod(L, lGetContinentPlots, "GetContinentPlots");
    RegisterMethod(L, lGetContinentPlotsWaterAvailability, "GetContinentPlotsWaterAvailability");
    RegisterMethod(L, lGetContinentPlotsAppeal, "GetContinentPlotsAppeal");
    RegisterMethod(L, lGetVisibleContinentPlots, "GetVisibleContinentPlots");
    RegisterMethod(L, lGetUnitsAt, "GetUnitsAt");
}

// Linux XP2 RVA 0x2797930
void IMap::Register(lua_State* L) {
    if (!ms_pkInitializer) {
        ms_pkInitializer.reset(new (Platform::GetMemBlockType(),
            C6_SRC_SHARED_BASE_CACHE("Cache_Lua_IMap.cpp"),
            35, 51, 0) IMap());
    }
    RegisterMethods(L);
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2797c20
int32 IMap::lGetGridSize(lua_State * L) {
    auto& map = GameCore::Cache::Context::GetMap();
    const auto gridWidth = map.GetGridWidth();
    const auto gridHeight = map.GetGridHeight();
    lua_pushinteger(L, gridWidth);
    lua_pushinteger(L, gridHeight);
    return 2;
}

// Linux XP2 RVA 0x27980c0
int32 IMap::lGetMaxPlotDistance(lua_State * L) {
    lua_pushinteger(L, GameCore::Cache::Context::GetMap().GetMaxPlotDistance());
    return 1;
}

// Linux XP2 RVA 0x2797c70
int32 IMap::lGetPlotCount(lua_State * L) {
    lua_pushinteger(L, GameCore::Cache::Context::GetMap().GetPlotCount());
    return 1;
}

// Linux XP2 RVA 0x2798060
int32 IMap::lIsWrapX(lua_State * L) {
    lua_pushboolean(L, GameCore::Cache::Context::GetMap().IsWrapX());
    return 1;
}

// Linux XP2 RVA 0x2798090
int32 IMap::lIsWrapY(lua_State * L) {
    lua_pushboolean(L, GameCore::Cache::Context::GetMap().IsWrapY());
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2797d20
int32 IMap::lGetFeatureCount(lua_State * L) {
    const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 1);
    auto& map = GameCore::Cache::Context::GetMap();
    lua_pushinteger(L, map.GetFeatureCount(static_cast<GameCore::FeatureTypes>(numberOrHash)));
    return 1;
}

// Linux XP2 RVA 0x2797ce0
int32 IMap::lGetLandResourceCount(lua_State * L) {
    const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 1);
    auto& map = GameCore::Cache::Context::GetMap();
    lua_pushinteger(L, map.GetLandResourceCount(static_cast<GameCore::ResourceTypes>(numberOrHash)));
    return 1;
}

// Linux XP2 RVA 0x2797fb0
int32 IMap::lGetMapSize(lua_State * L) {
    lua_pushinteger(L, static_cast<int>(GameCore::Cache::Context::GetMap().GetMapSize()));
    return 1;
}

// Linux XP2 RVA 0x2797f10
int32 IMap::lGetPlotIndex(lua_State * L) {
    int intValue;
    if (GameCore::Cache::Lua::Utility::GetPlotIndex(L, &intValue, 1, 0, nullptr)) {
        lua_pushinteger(L, intValue);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2797ca0
int32 IMap::lGetResourceCount(lua_State * L) {
    const auto numberOrHash = GameCore::Lua::Utility::GetNumberOrHash(L, 1);
    auto& map = GameCore::Cache::Context::GetMap();
    lua_pushinteger(L, map.GetResourceCount(static_cast<GameCore::ResourceTypes>(numberOrHash)));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x27980f0
int32 IMap::lGetPlotDistance(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    const auto value2 = lua_tointeger(L, 2);
    const auto value3 = lua_tointeger(L, 3);
    const auto value4 = lua_tointeger(L, 4);
    auto& map = GameCore::Cache::Context::GetMap();
    lua_pushinteger(L, map.GetPlotDistance(value, value2, value3, value4));
    return 1;
}

// Linux XP2 RVA 0x2797f50
int32 IMap::lGetPlotLocation(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 1, 0, nullptr)) {
        lua_pushinteger(L, plotCoord.x);
        lua_pushinteger(L, plotCoord.y);
        return 2;
    }
    return 0;
}

// Linux XP2 RVA 0x2797fe0
int32 IMap::lIsPlot(lua_State * L) {
    lua_pushboolean(L, (lua_gettop(L) == 1 ? GameCore::Cache::Context::GetMap().IsPlot(lua_tointeger(L, 1)) : GameCore::Cache::Context::GetMap().IsPlot(lua_tointeger(L, 1), lua_tointeger(L, 2))));
    return 1;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2798400
int32 IMap::lGetCityPlots(lua_State * L) {
    GameCore::Cache::Lua::IMapCityPlots::Push(L, const_cast<GameCore::Cache::Map::CityPlots *>(&GameCore::Cache::Context::GetMap().GetCityPlots()));
    return 1;
}

// Linux XP2 RVA 0x2798bc0
int32 IMap::lGetUnitsAt(lua_State * L) {
    GameCore::PlotCoord plotCoord;
    if (GameCore::Cache::Lua::Utility::GetPlotLocation(L, &plotCoord, 1, 0, nullptr)) {
        auto* instance = GetInstance(L, 1);
        if (instance->IsPlot(plotCoord)) {
            auto& units = instance->GetUnits();
            GameCore::Cache::Lua::IMapPlotUnitList::Push(L, const_cast<GameCore::Map::ComponentIDFixedVector *>(&units.GetUnits(plotCoord)));
            return 1;
        }
        return 0;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2798500
int32 IMap::lGetContinentPlots(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    const auto plotCount = GameCore::Cache::Context::GetMap().GetPlotCount();
    lua_createtable(L, plotCount, 0);
    int i2 = 1;
    int i3 = 0;
    while (plotCount != i3) {
        auto& map = GameCore::Cache::Context::GetMap();
        const auto continentType = map.GetPlotByIndex(i3)->GetContinentType();
        if (static_cast<int>(continentType) == static_cast<int>(value)) {
            lua_pushinteger(L, i3);
            lua_rawseti(L, -2, i2);
        }
        i2 = (static_cast<int>(continentType) == static_cast<int>(value) ? i2 + 1 : i2);
        ++i3;
    }
    return 1;
}

// Linux XP2 RVA 0x2798820
int32 IMap::lGetContinentPlotsAppeal(lua_State * L) {
    const auto plotCount = GameCore::Cache::Context::GetMap().GetPlotCount();
    const auto localPlayer = GameCore::Cache::Context::GetLocalPlayer();
    if (static_cast<int>(localPlayer) >= 0) {
        auto& map = GameCore::Cache::Context::GetMap();
        auto& playerVisibility = map.GetPlayerVisibility(localPlayer);
        lua_createtable(L, plotCount, 0);
        lua_createtable(L, plotCount, 0);
        lua_createtable(L, plotCount, 0);
        lua_createtable(L, plotCount, 0);
        lua_createtable(L, plotCount, 0);
        for (int i2 = 0; plotCount != i2; ++i2) {
            auto& map2 = GameCore::Cache::Context::GetMap();
            auto* plotByIndex = map2.GetPlotByIndex(i2);
            const auto x = plotByIndex->GetX();
            const auto y = plotByIndex->GetY();
            if (!playerVisibility.IsVisible(x, y)) {
                if (playerVisibility.IsRevealed(x, y) && static_cast<int>(plotByIndex->GetContinentType()) >= 0) {
                    const auto appeal = plotByIndex->GetAppeal();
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
                if (static_cast<int>(plotByIndex->GetContinentType()) >= 0) {
                    const auto appeal2 = plotByIndex->GetAppeal();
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
    return 0;
}

// Linux XP2 RVA 0x27985b0
int32 IMap::lGetContinentPlotsWaterAvailability(lua_State * L) {
    GameCore::Definitions::GetContinentDefinitions().GetCount();
    const auto plotCount = GameCore::Cache::Context::GetMap().GetPlotCount();
    const auto localPlayer = GameCore::Cache::Context::GetLocalPlayer();
    if (static_cast<int>(localPlayer) >= 0) {
        auto& map = GameCore::Cache::Context::GetMap();
        auto& playerVisibility = map.GetPlayerVisibility(localPlayer);
        lua_createtable(L, plotCount, 0);
        lua_createtable(L, plotCount, 0);
        lua_createtable(L, plotCount, 0);
        lua_createtable(L, plotCount, 0);
        for (int i2 = 0; plotCount != i2; ++i2) {
            auto& map2 = GameCore::Cache::Context::GetMap();
            auto* plotByIndex = map2.GetPlotByIndex(i2);
            const auto x = plotByIndex->GetX();
            const auto y = plotByIndex->GetY();
            if (!playerVisibility.IsVisible(x, y)) {
                if (playerVisibility.IsRevealed(x, y) && static_cast<int>(plotByIndex->GetContinentType()) >= 0) {
                    if (plotByIndex->IsValidFoundLocation()) {
                        if (plotByIndex->IsFreshWater()) {
                            lua_pushinteger(L, i2);
                            lua_rawseti(L, -5, 1);
                        } else {
                            const auto coastalLand = plotByIndex->IsCoastalLand(-1);
                            lua_pushinteger(L, i2);
                            if (coastalLand) {
                                lua_rawseti(L, -4, 1);
                            } else {
                                lua_rawseti(L, -3, 1);
                            }
                        }
                    } else {
                        if (plotByIndex->GetOwner() == localPlayer) {
                            if (GameCore::City::Placement::IsValidFoundLocation(localPlayer, plotByIndex->GetX(), plotByIndex->GetY()) != static_cast<GameCore::City::Placement::PLACEMENT_RESULT>(1)) {
                                lua_pushinteger(L, i2);
                                lua_rawseti(L, -2, 1);
                            } else {
                                if (plotByIndex->IsFreshWater()) {
                                    lua_pushinteger(L, i2);
                                    lua_rawseti(L, -5, 1);
                                } else {
                                    const auto coastalLand2 = plotByIndex->IsCoastalLand(-1);
                                    lua_pushinteger(L, i2);
                                    if (coastalLand2) {
                                        lua_rawseti(L, -4, 1);
                                    } else {
                                        lua_rawseti(L, -3, 1);
                                    }
                                }
                            }
                        } else {
                            lua_pushinteger(L, i2);
                            lua_rawseti(L, -2, 1);
                        }
                    }
                }
            } else {
                if (static_cast<int>(plotByIndex->GetContinentType()) >= 0) {
                    if (plotByIndex->IsValidFoundLocation()) {
                        if (plotByIndex->IsFreshWater()) {
                            lua_pushinteger(L, i2);
                            lua_rawseti(L, -5, 1);
                        } else {
                            const auto coastalLand3 = plotByIndex->IsCoastalLand(-1);
                            lua_pushinteger(L, i2);
                            if (coastalLand3) {
                                lua_rawseti(L, -4, 1);
                            } else {
                                lua_rawseti(L, -3, 1);
                            }
                        }
                    } else {
                        if (plotByIndex->GetOwner() == localPlayer) {
                            if (GameCore::City::Placement::IsValidFoundLocation(localPlayer, plotByIndex->GetX(), plotByIndex->GetY()) != static_cast<GameCore::City::Placement::PLACEMENT_RESULT>(1)) {
                                lua_pushinteger(L, i2);
                                lua_rawseti(L, -2, 1);
                            } else {
                                if (plotByIndex->IsFreshWater()) {
                                    lua_pushinteger(L, i2);
                                    lua_rawseti(L, -5, 1);
                                } else {
                                    const auto coastalLand4 = plotByIndex->IsCoastalLand(-1);
                                    lua_pushinteger(L, i2);
                                    if (coastalLand4) {
                                        lua_rawseti(L, -4, 1);
                                    } else {
                                        lua_rawseti(L, -3, 1);
                                    }
                                }
                            }
                        } else {
                            lua_pushinteger(L, i2);
                            lua_rawseti(L, -2, 1);
                        }
                    }
                }
            }
        }
        return 4;
    }
    return 0;
}

// Linux XP2 RVA 0x2798430
int32 IMap::lGetContinentsInUse(lua_State * L) {
    int result;
    const auto count = GameCore::Definitions::GetContinentDefinitions().GetCount();
    lua_createtable(L, count, 0);
    const auto plotCount = GameCore::Cache::Context::GetMap().GetPlotCount();
    if (count > 0) {
        int i2 = 0;
        int i3 = 1;
        do {
            if (plotCount > 0) {
                int i4 = i3;
                int i5 = 0;
                do {
                    auto& map = GameCore::Cache::Context::GetMap();
                    const auto continentType = map.GetPlotByIndex(i5)->GetContinentType();
                    if (static_cast<int>(continentType) == static_cast<int>(i2)) {
                        lua_pushinteger(L, i2);
                        lua_rawseti(L, -2, i4);
                    }
                    i4 = (static_cast<int>(continentType) == static_cast<int>(i2) ? i4 + 1 : i4);
                    i5 = (static_cast<int>(continentType) == static_cast<int>(i2) ? plotCount : i5) + 1;
                } while (i5 < plotCount);
                result = i4;
            } else {
                result = i3;
            }
            ++i2;
            i3 = result;
        } while (i2 != count);
    }
    return 1;
}

// Linux XP2 RVA 0x2798a80
int32 IMap::lGetVisibleContinentPlots(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    const auto plotCount = GameCore::Cache::Context::GetMap().GetPlotCount();
    const auto localPlayer = GameCore::Cache::Context::GetLocalPlayer();
    if (static_cast<int>(localPlayer) >= 0) {
        auto& map = GameCore::Cache::Context::GetMap();
        auto& playerVisibility = map.GetPlayerVisibility(localPlayer);
        lua_createtable(L, plotCount, 0);
        for (int i2 = 0; plotCount != i2; ++i2) {
            auto& map2 = GameCore::Cache::Context::GetMap();
            auto* plotByIndex = map2.GetPlotByIndex(i2);
            const auto x = plotByIndex->GetX();
            const auto y = plotByIndex->GetY();
            if (!playerVisibility.IsVisible(x, y)) {
                if (playerVisibility.IsRevealed(x, y) && static_cast<int>(plotByIndex->GetContinentType()) == static_cast<int>(value)) {
                    lua_pushinteger(L, i2);
                    lua_rawseti(L, -2, 1);
                }
            } else {
                if (static_cast<int>(plotByIndex->GetContinentType()) == static_cast<int>(value)) {
                    lua_pushinteger(L, i2);
                    lua_rawseti(L, -2, 1);
                }
            }
        }
        return 1;
    }
    return 0;
}

} // namespace GameCore::Cache::Lua

namespace GameCore::Cache::Lua {

// Linux XP2 RVA 0x2798230
int32 IMap::lGetAdjacentPlot(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    const auto value2 = lua_tointeger(L, 2);
    const auto value3 = lua_tointeger(L, 3);
    auto& map = GameCore::Cache::Context::GetMap();
    GameCore::Lua::IMapPlot::Push(L, (GameCore::Map::Plot::Instance *)(map.GetAdjacentPlot(value, value2, static_cast<GameCore::DirectionTypes>(value3))));
    return 1;
}

// Linux XP2 RVA 0x27982a0
int32 IMap::lGetAdjacentPlots(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    const auto value2 = lua_tointeger(L, 2);
    lua_createtable(L, 6, 0);
    int i2 = 1;
    do {
        auto& map = GameCore::Cache::Context::GetMap();
        auto* adjacentPlot = map.GetAdjacentPlot(value, value2, static_cast<GameCore::DirectionTypes>(i2 - 1));
        if (adjacentPlot) {
            GameCore::Lua::IMapPlot::Push(L, (GameCore::Map::Plot::Instance *)(adjacentPlot));
        } else {
            lua_pushnil(L);
        }
        lua_rawseti(L, -2, i2);
        ++i2;
    } while (i2 != 7);
    return 1;
}

// Linux XP2 RVA 0x2798dc0
int32 IMap::lGetLandPlotCount(lua_State * L) {
    return BasicLuaMethod<int>(L, &GameCore::Cache::Map::Instance::GetLandPlotCount);
}

// Linux XP2 RVA 0x2797d60
int32 IMap::lGetPlot(lua_State * L) {
    if (lua_gettop(L) == 1) {
        auto& map = GameCore::Cache::Context::GetMap();
        map.GetPlotByIndex(lua_tointeger(L, 1));
        return 0;
    }
    const auto value = lua_tointeger(L, 1);
    const auto value2 = lua_tointeger(L, 2);
    auto& map2 = GameCore::Cache::Context::GetMap();
    auto* plot = map2.GetPlot(value, value2);
    if (plot) {
        GameCore::Lua::IMapPlot::Push(L, (GameCore::Map::Plot::Instance *)(plot));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2797df0
int32 IMap::lGetPlotByIndex(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    auto& map = GameCore::Cache::Context::GetMap();
    auto* plotByIndex = map.GetPlotByIndex(value);
    if (plotByIndex) {
        GameCore::Lua::IMapPlot::Push(L, (GameCore::Map::Plot::Instance *)(plotByIndex));
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2798170
int32 IMap::lGetPlotXYWithRangeCheck(lua_State * L) {
    const auto value = lua_tointeger(L, 1);
    const auto value2 = lua_tointeger(L, 2);
    const auto value3 = lua_tointeger(L, 3);
    const auto value4 = lua_tointeger(L, 4);
    const auto value5 = lua_tointeger(L, 5);
    GameCore::PlotCoord plotCoord(value, value2);
    auto& map = GameCore::Cache::Context::GetMap();
    GameCore::Lua::IMapPlot::Push(L, (GameCore::Map::Plot::Instance *)(map.GetPlotFromDeltaWithRangeCheck(plotCoord, value3, value4, value5)));
    return 1;
}

} // namespace GameCore::Cache::Lua

#ifdef _MSC_VER

namespace GameCore::Cache::Lua {

int32 IMap::lGetPlotXY(lua_State* L) {
    const bool relative = lua_gettop(L) != 2;
    const int x = lua_tointeger(L, 1);
    const int y = lua_tointeger(L, 2);
    const int dx = relative ? lua_tointeger(L, 3) : x;
    const int dy = relative ? lua_tointeger(L, 4) : y;
    const PlotCoord origin(relative ? x : 0, relative ? y : 0);
    const auto* plot = Context::GetMap().GetPlotFromDelta(origin, dx, dy);
    GameCore::Lua::IMapPlot::Push(L, (GameCore::Map::Plot::Instance*)plot);
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif

#ifdef _MSC_VER
#include "Host/Windows/PushNeighborPlot.inl"

namespace GameCore::Cache::Lua {

int32 IMap::lGetNeighborPlots(lua_State* L) {
    const int x = lua_tointeger(L, 1);
    const int y = lua_tointeger(L, 2);
    const int range = lua_tointeger(L, 3);
    lua_createtable(L, 0, 0);
    Context::GetMap().IterateNeighbors(x, y, range, GameCore::Lua::PushNeighborPlot{L});
    return 1;
}

} // namespace GameCore::Cache::Lua
#endif
