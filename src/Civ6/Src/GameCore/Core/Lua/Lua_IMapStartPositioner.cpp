#include "Civ6/Src/GameCore/Core/Lua/Lua_IMapStartPositioner.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "CivTech/SDKSources/HavokScript/source/virtualMachine/State.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/Lua_StaticInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPositioner.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"

namespace GameCore::Lua {

// Linux XP2 RVA 0x2ccca50
void IMapStartPositioner::RegisterMembers(lua_State * L) {
    RegisterMethod(L, lDivideMapIntoMajorRegions, "DivideMapIntoMajorRegions");
    RegisterMethod(L, lDivideMapIntoMinorRegions, "DivideMapIntoMinorRegions");
    RegisterMethod(L, lMarkMajorRegionUsed, "MarkMajorRegionUsed");
    RegisterMethod(L, lGetNumMajorCivStarts, "GetNumMajorCivStarts");
    RegisterMethod(L, lGetNumMinorCivStarts, "GetNumMinorCivStarts");
    RegisterMethod(L, lGetMajorCivStartInfo, "GetMajorCivStartInfo");
    RegisterMethod(L, lGetMinorCivStartInfo, "GetMinorCivStartInfo");
    RegisterMethod(L, lGetMajorCivStartPlots, "GetMajorCivStartPlots");
    RegisterMethod(L, lGetMinorCivStartPlots, "GetMinorCivStartPlots");
    RegisterMethod(L, lGetPlotFertility, "GetPlotFertility");
    RegisterMethod(L, lGetTotalOceanStartCandidates, "GetTotalOceanStartCandidates");
    RegisterMethod(L, lPlaceOceanStartCivs, "PlaceOceanStartCivs");
    RegisterMethod(L, lGetOceanStartTile, "GetOceanStartTile");
}

// Linux XP2 RVA 0x2cccb70
int32 IMapStartPositioner::lDivideMapIntoMajorRegions(lua_State* L) {
    const int count = int(luaL_checkinteger(L, 1));
    const auto major = std::uint32_t(luaL_checkinteger(L, 2));
    const auto minor = std::uint32_t(luaL_checkinteger(L, 3));
    const bool largest = lua_toboolean(L, 4);
    Context::Globals::EditMap()->GetStartPositioner().DivideMapIntoMajorRegions(count, major, minor, largest);
    return 0;
}

// Linux XP2 RVA 0x2cccbf0
int32 IMapStartPositioner::lDivideMapIntoMinorRegions(lua_State* L) {
    const int count = int(luaL_checkinteger(L, 1));
    Context::Globals::EditMap()->GetStartPositioner().DivideMapIntoMinorRegions(count);
    return 0;
}

// Linux XP2 RVA 0x2cccc20
int32 IMapStartPositioner::lMarkMajorRegionUsed(lua_State* L) {
    const int index = luaL_checkinteger(L, 1);
    Context::Globals::EditMap()->GetStartPositioner().MarkMajorRegionUsed(index);
    return 0;
}

// Linux XP2 RVA 0x2cccc50
int32 IMapStartPositioner::lGetNumMajorCivStarts(lua_State* L) {
    lua_pushinteger(L, int(Context::Globals::EditMap()->GetStartPositioner().GetMajorStartRegions().size()));
    return 1;
}

// Linux XP2 RVA 0x2cccc90
int32 IMapStartPositioner::lGetNumMinorCivStarts(lua_State* L) {
    lua_pushinteger(L, int(Context::Globals::EditMap()->GetStartPositioner().GetMinorStartRegions().size()));
    return 1;
}

// Linux XP2 RVA 0x2ccccd0
int32 IMapStartPositioner::lGetMajorCivStartInfo(lua_State* L) {
    int iStartIndex = lua_tointeger(L, 1);
    auto& kStartRegions = Context::Globals::EditMap()->GetStartPositioner().GetMajorStartRegions();
    if (iStartIndex < int(kStartRegions.size())) {
        const auto& kStartRegion = kStartRegions[iStartIndex];
        const auto boundaries = kStartRegion.GetBoundaries();
        const auto eContinent = kStartRegion.GetContinentType();
        const auto iLandmassID = kStartRegion.GetLandmassID();
        const auto uiFertility = kStartRegion.GetFertility();
        const int iTotalPlots = (boundaries.m_iNorthEdge + 1 - boundaries.m_iSouthEdge)
            * (boundaries.m_iEastEdge + 1 - boundaries.m_iWestEdge);

        lua_createtable(L, 0, 3);
        lua_pushstring(L, "ContinentType");
        lua_pushinteger(L, int(eContinent));
        lua_rawset(L, -3);
        lua_pushstring(L, "LandmassID");
        lua_pushinteger(L, iLandmassID);
        lua_rawset(L, -3);
        lua_pushstring(L, "Fertility");
        lua_pushinteger(L, uiFertility);
        lua_rawset(L, -3);
        lua_pushstring(L, "TotalPlots");
        lua_pushinteger(L, iTotalPlots);
        lua_rawset(L, -3);
        lua_pushstring(L, "WestEdge");
        lua_pushinteger(L, boundaries.m_iWestEdge);
        lua_rawset(L, -3);
        lua_pushstring(L, "EastEdge");
        lua_pushinteger(L, boundaries.m_iEastEdge);
        lua_rawset(L, -3);
        lua_pushstring(L, "NorthEdge");
        lua_pushinteger(L, boundaries.m_iNorthEdge);
        lua_rawset(L, -3);
        lua_pushstring(L, "SouthEdge");
        lua_pushinteger(L, boundaries.m_iSouthEdge);
        lua_rawset(L, -3);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2cccee0
int32 IMapStartPositioner::lGetMinorCivStartInfo(lua_State* L) {
    int iStartIndex = lua_tointeger(L, 1);
    auto& kStartRegions = Context::Globals::EditMap()->GetStartPositioner().GetMinorStartRegions();
    if (iStartIndex < int(kStartRegions.size())) {
        const auto& kStartRegion = kStartRegions[iStartIndex];
        const auto boundaries = kStartRegion.GetBoundaries();
        const auto eContinent = kStartRegion.GetContinentType();
        const auto iLandmassID = kStartRegion.GetLandmassID();
        const auto uiFertility = kStartRegion.GetFertility();
        const int iTotalPlots = (boundaries.m_iNorthEdge + 1 - boundaries.m_iSouthEdge)
            * (boundaries.m_iEastEdge + 1 - boundaries.m_iWestEdge);

        lua_createtable(L, 0, 3);
        lua_pushstring(L, "ContinentType");
        lua_pushinteger(L, int(eContinent));
        lua_rawset(L, -3);
        lua_pushstring(L, "LandmassID");
        lua_pushinteger(L, iLandmassID);
        lua_rawset(L, -3);
        lua_pushstring(L, "Fertility");
        lua_pushinteger(L, uiFertility);
        lua_rawset(L, -3);
        lua_pushstring(L, "TotalPlots");
        lua_pushinteger(L, iTotalPlots);
        lua_rawset(L, -3);
        lua_pushstring(L, "WestEdge");
        lua_pushinteger(L, boundaries.m_iWestEdge);
        lua_rawset(L, -3);
        lua_pushstring(L, "EastEdge");
        lua_pushinteger(L, boundaries.m_iEastEdge);
        lua_rawset(L, -3);
        lua_pushstring(L, "NorthEdge");
        lua_pushinteger(L, boundaries.m_iNorthEdge);
        lua_rawset(L, -3);
        lua_pushstring(L, "SouthEdge");
        lua_pushinteger(L, boundaries.m_iSouthEdge);
        lua_rawset(L, -3);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ccd0f0
int32 IMapStartPositioner::lGetMajorCivStartPlots(lua_State* L) {
    int iStartIndex = lua_tointeger(L, 1);
    auto& kStartRegions = Context::Globals::EditMap()->GetStartPositioner().GetMajorStartRegions();
    if (iStartIndex < int(kStartRegions.size())) {
        const auto& kStartRegion = kStartRegions[iStartIndex];
        const auto boundaries = kStartRegion.GetBoundaries();
        const auto eContinent = kStartRegion.GetContinentType();
        const auto iLandmassID = kStartRegion.GetLandmassID();
        const int iTotalPlots = (boundaries.m_iNorthEdge + 1 - boundaries.m_iSouthEdge)
            * (boundaries.m_iEastEdge + 1 - boundaries.m_iWestEdge);
        lua_createtable(L, iTotalPlots, 0);

        const auto* pkMap = Context::Globals::GetMap();
        int i = 1;
        for (int iY = boundaries.m_iSouthEdge; iY <= boundaries.m_iNorthEdge; ++iY) {
            for (int iX = boundaries.m_iWestEdge; iX <= boundaries.m_iEastEdge; ++iX) {
                const auto* pkPlot = pkMap->GetPlot(iX, iY);
                if (pkPlot->GetContinentType() == eContinent) {
                    const auto* pkLandmass = pkPlot->GetLandmass();
                    if (pkLandmass->GetID() == iLandmassID) {
                        lua_pushinteger(L, pkPlot->GetIndex());
                        lua_rawseti(L, -2, i++);
                    }
                }
            }
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ccd280
int32 IMapStartPositioner::lGetMinorCivStartPlots(lua_State* L) {
    int iStartIndex = lua_tointeger(L, 1);
    auto& kStartRegions = Context::Globals::EditMap()->GetStartPositioner().GetMinorStartRegions();
    if (iStartIndex < int(kStartRegions.size())) {
        const auto& kStartRegion = kStartRegions[iStartIndex];
        const auto boundaries = kStartRegion.GetBoundaries();
        const auto eContinent = kStartRegion.GetContinentType();
        const auto iLandmassID = kStartRegion.GetLandmassID();
        const int iTotalPlots = (boundaries.m_iNorthEdge + 1 - boundaries.m_iSouthEdge)
            * (boundaries.m_iEastEdge + 1 - boundaries.m_iWestEdge);
        lua_createtable(L, iTotalPlots, 0);

        const auto* pkMap = Context::Globals::GetMap();
        int i = 1;
        for (int iY = boundaries.m_iSouthEdge; iY <= boundaries.m_iNorthEdge; ++iY) {
            for (int iX = boundaries.m_iWestEdge; iX <= boundaries.m_iEastEdge; ++iX) {
                const auto* pkPlot = pkMap->GetPlot(iX, iY);
                if (pkPlot->GetContinentType() == eContinent) {
                    const auto* pkLandmass = pkPlot->GetLandmass();
                    if (pkLandmass->GetID() == iLandmassID) {
                        lua_pushinteger(L, pkPlot->GetIndex());
                        lua_rawseti(L, -2, i++);
                    }
                }
            }
        }
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ccd490
int32 IMapStartPositioner::lGetTotalOceanStartCandidates(lua_State* L) {
    const bool waterMap = lua_toboolean(L, 1);
    lua_pushinteger(L, Context::Globals::EditMap()->GetStartPositioner().GetTotalOceanStartCandidates(waterMap));
    return 1;
}

// Linux XP2 RVA 0x2ccd610
int32 IMapStartPositioner::lGetOceanStartTile(lua_State* L) {
    const int index = luaL_checkinteger(L, 1);
    lua_pushinteger(L, Context::Globals::EditMap()->GetStartPositioner().GetOceanStartTile(index));
    return 1;
}

// Linux XP2 RVA 0x2ccd410
int32 IMapStartPositioner::lGetPlotFertility(lua_State* L) {
    const int index = lua_tointeger(L, 1);
    const auto* plot = Context::Globals::GetMap()->GetPlot(index);
    const int major = luaL_checkinteger(L, 2);
    const bool checkOthers = lua_toboolean(L, 3);
    lua_pushinteger(L, Context::Globals::GetMap()->GetStartPositioner().GetPlotFertility(plot, major, checkOthers));
    return 1;
}

// Linux XP2 RVA 0x2ccd4e0
int32 IMapStartPositioner::lPlaceOceanStartCivs(lua_State* L) {
    eastl::vector<int, eastl::allocator> aPlotIndices;
    const bool bWaterMap = lua_toboolean(L, 1);
    const int iNumOceanCivs = luaL_checkinteger(L, 2);
    if (iNumOceanCivs > 0) {
        if (lua_istable(L, 3)) {
            size_t count = lua_objlen(L, 3);
            if (count) {
                for (uint i = 1; i <= count; ++i) {
                    lua_rawgeti(L, 3, i);
                    int idx = lua_tointeger(L, -1);
                    aPlotIndices.push_back(idx);
                    lua_pop(L, 1);
                }
            }
        }
        const int iNumPlaced = Context::Globals::EditMap()->GetStartPositioner().PlaceOceanStartCivs(
            bWaterMap, iNumOceanCivs, aPlotIndices);
        lua_pushinteger(L, iNumPlaced);
        return 1;
    }
    return 0;
}

// Linux XP2 RVA 0x2ccca40
Map::StartPositioner* IMapStartPositioner::GetInstance(lua_State*, int) {
    return &Context::Globals::EditMap()->GetStartPositioner();
}

} // namespace GameCore::Lua
