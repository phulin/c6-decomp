#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "EASTL/sort.h"
#include <algorithm>
#include <utility>
#include "EASTL/algorithm.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Map_Generator.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Game_Gossip_Manager.h"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.h"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EraParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/DistrictPopulationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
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
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/ArrayWrapper.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/DefaultInline.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Landmass.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPosInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPositioner.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/ContinentStartInfo.auto.inl"
#include <cstring>

namespace GameCore { extern YieldTypes YIELD_GOLD; }

namespace GameCore::Map {

// Linux XP2 RVA 0x2d0f390
int StartPositioner::GetStartPosition(const GameCore::Map::StartPosInfo& kInfo) const {
    for (const auto& entry : m_StartPositions) {
        if (entry.second == kInfo) return entry.first;
    }
    return -1;
}

// Linux XP2 RVA 0x2d0f610
int StartPositioner::GetStartPositionCount(const GameCore::Map::StartPosInfo& kInfo) const {
    int count = 0;
    for (const auto& entry : m_StartPositions) {
        if (entry.second == kInfo) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2d0f6a0
int StartPositioner::GetStartPositionByIndex(int iIndex,
                                             const GameCore::Map::StartPosInfo& kInfo) const {
    for (const auto& entry : m_StartPositions) {
        if (entry.second == kInfo) {
            if (iIndex <= 0) return entry.first;
            --iIndex;
        }
    }
    return -1;
}

// Linux XP2 RVA 0x2d0f2e0
void StartPositioner::SetStartPosition(int iPlot, const GameCore::Map::StartPosInfo& kInfo) {
    switch (kInfo.m_eType) {
    case StartPosType::RANDOM_MAJOR:
    case StartPosType::RANDOM_MINOR:
        break;
    case StartPosType::NONE:
        ClearStartPosition(iPlot);
        return;
    default: {
        const int existing = GetStartPosition(kInfo);
        if (existing == iPlot) return;
        if (existing != -1) ClearStartPosition(existing);
        break;
    }
    }

    GameCore::Map::StartPosInfo& entry = m_StartPositions[iPlot];
    if (entry.m_eType == StartPosType::PLAYER) {
        GameCore::Map::ClearPlayerStartPositionConfig(entry.m_ePlayer);
    }
    entry = kInfo;
    SetPlotStartPositionState(iPlot, true);
    if (kInfo.m_eType == StartPosType::PLAYER) {
        GameCore::Map::SetPlayerStartPositionConfig(kInfo.m_ePlayer, iPlot);
    }
}

// Linux XP2 RVA 0x2d0f430
void StartPositioner::ClearStartPosition(int iPlot) {
    auto it = m_StartPositions.find(iPlot);
    if (it != m_StartPositions.end()) {
        const GameCore::Map::StartPosInfo info = it->second;
        m_StartPositions.erase(it);
        SetPlotStartPositionState(iPlot, false);
        if (info.m_eType == StartPosType::PLAYER) {
            GameCore::Map::ClearPlayerStartPositionConfig(info.m_ePlayer);
        }
    }
}

// Linux XP2 RVA 0x2d0f4e0
void StartPositioner::SetPlotStartPositionState(int iPlot, bool bIsStartPos) {
    GameCore::Map::Instance& map = GameCore::Map::EditInstance();
    GameCore::Map::Plot::Instance* plot = map.EditPlot(iPlot);
    if (plot) {
        plot->SetStartingPlot(bIsStartPos);
        GameCore::Reporting::Event::Type eventType(0x9aeed0e9, 0x0ffed77c);
        const GameCore::PlotCoord location = plot->GetLocation();
        GameCore::Reporting::Event::Send(eventType, location);
    }
}

int ms_iGoldExchangeRate = -1;
int ms_iBonusResourceFertility = -1;
int ms_iCoastFertility = -1;
int ms_iFreshWaterFertility = -1;
int ms_iLuxuryResourceFertility = -1;
int ms_iMountainAdjacentFertility = -1;
int ms_iNaturalWonderAdjacentFertility = -1;
int ms_iRiverFertility = -1;
int ms_iSnowIceFertility = -1;
int ms_iStrategicResourceFertility = -1;
int ms_iStrategicResourceAdditional = -1;
int ms_iStrategicResourceRange = -1;
int ms_iAllOceanRadius = 3;
int ms_iTundraFertilityModifier = -1;
FeatureTypes ms_eIce = static_cast<FeatureTypes>(-1);
int ms_numYields = 0;
TerrainTypes ms_eTERRAIN_SNOW = static_cast<TerrainTypes>(-1);
TerrainTypes ms_eTERRAIN_SNOW_HILLS = static_cast<TerrainTypes>(-1);
TerrainTypes ms_eTERRAIN_SNOW_MOUNTAIN = static_cast<TerrainTypes>(-1);
TerrainTypes ms_eTERRAIN_TUNDRA = static_cast<TerrainTypes>(-1);
TerrainTypes ms_eTERRAIN_TUNDRA_HILLS = static_cast<TerrainTypes>(-1);
TerrainTypes ms_eTERRAIN_TUNDRA_MOUNTAIN = static_cast<TerrainTypes>(-1);

// Linux XP2 RVA 0x2d0cf40
void StartPositioner::Initialize() {
    m_iNumMajorCivs = 0;
    m_iNumMinorCivs = 0;
    m_ContinentInfo.clear();
    m_MajorStartRegions.clear();
    m_MinorStartRegions.clear();
    m_StartPositions.clear();
    m_aOceanStartTiles.clear();

    ms_iGoldExchangeRate = GameCore::Context::Globals::GetParameters()->GOLD_EQUIVALENT_OTHER_YIELDS();
    ms_iBonusResourceFertility = GameCore::Context::Globals::GetParameters()->BONUS_RESOURCE_FERTILITY();
    ms_iCoastFertility = GameCore::Context::Globals::GetParameters()->COAST_FERTILITY();
    ms_iFreshWaterFertility = GameCore::Context::Globals::GetParameters()->FRESH_WATER_FERTILITY();
    ms_iLuxuryResourceFertility = GameCore::Context::Globals::GetParameters()->LUXURY_RESOURCE_FERTILITY();
    ms_iMountainAdjacentFertility = GameCore::Context::Globals::GetParameters()->MOUNTAIN_ADJACENT_FERTILITY();
    ms_iNaturalWonderAdjacentFertility = GameCore::Context::Globals::GetParameters()->NATURAL_WONDER_ADJACENT_FERTILITY();
    ms_iRiverFertility = GameCore::Context::Globals::GetParameters()->RIVER_FERTILITY();
    ms_iSnowIceFertility = GameCore::Context::Globals::GetParameters()->SNOW_ICE_FERTILITY();
    ms_iTundraFertilityModifier = GameCore::Context::Globals::GetParameters()->TUNDRA_FERTILITY_MODIFIER();
    ms_iStrategicResourceFertility = GameCore::Context::Globals::GetParameters()->STRATEGIC_RESOURCE_FERTILITY();
    ms_iStrategicResourceAdditional = GameCore::Context::Globals::GetParameters()->STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_ADDITIONAL();
    ms_iStrategicResourceRange = GameCore::Context::Globals::GetParameters()->STRATEGIC_RESOURCE_FERTILITY_STARTING_ERA_RANGE();

    ms_eIce = GameCore::Types::GetIndex(static_cast<FeatureTypes>(0x5bec0394));
    ms_numYields = GameCore::Definitions::GetYieldDefinitions().GetCount();
    ms_eTERRAIN_SNOW = GameCore::Types::GetIndex(static_cast<TerrainTypes>(0x67ea840f));
    ms_eTERRAIN_SNOW_HILLS = GameCore::Types::GetIndex(static_cast<TerrainTypes>(static_cast<int>(0xe5031280u)));
    ms_eTERRAIN_SNOW_MOUNTAIN = GameCore::Types::GetIndex(static_cast<TerrainTypes>(0x29b146f4));
    ms_eTERRAIN_TUNDRA = GameCore::Types::GetIndex(static_cast<TerrainTypes>(0x48f29eab));
    ms_eTERRAIN_TUNDRA_HILLS = GameCore::Types::GetIndex(static_cast<TerrainTypes>(static_cast<int>(0xeb62b0f6u)));
    ms_eTERRAIN_TUNDRA_MOUNTAIN = GameCore::Types::GetIndex(static_cast<TerrainTypes>(static_cast<int>(0xdf49ddbdu)));
}

// Linux XP2 RVA 0x2d0cd10
StartPositioner::StartPositioner(Map::Instance* map) : m_map(map) {
    Uninitialize();
}

// Linux XP2 RVA 0x2d0cde0
void StartPositioner::Uninitialize() {
    m_iNumMajorCivs = m_iNumMinorCivs = 0;
    m_ContinentInfo.clear();
    m_MajorStartRegions.clear();
    m_MinorStartRegions.clear();
    m_StartPositions.clear();
    m_aOceanStartTiles.clear();
    ms_iGoldExchangeRate = -1;
    ms_iBonusResourceFertility = -1;
    ms_iCoastFertility = -1;
    ms_iFreshWaterFertility = -1;
    ms_iLuxuryResourceFertility = -1;
    ms_iMountainAdjacentFertility = -1;
    ms_iNaturalWonderAdjacentFertility = -1;
    ms_iRiverFertility = -1;
    ms_iSnowIceFertility = -1;
    ms_iStrategicResourceFertility = -1;
    ms_iStrategicResourceAdditional = -1;
    ms_iStrategicResourceRange = -1;
    ms_eIce = static_cast<FeatureTypes>(-1);
    ms_numYields = 0;
    ms_eTERRAIN_SNOW = static_cast<TerrainTypes>(-1);
    ms_eTERRAIN_SNOW_HILLS = static_cast<TerrainTypes>(-1);
    ms_eTERRAIN_SNOW_MOUNTAIN = static_cast<TerrainTypes>(-1);
}

// Linux XP2 RVA 0x2d0da20
void StartPositioner::MarkMajorRegionUsed(int iIndex) {
    m_MajorStartRegions[iIndex].SetUsed(true);
}

// Linux XP2 RVA 0x2d0e020
int StartPositioner::GetTotalOceanStartCandidates(bool bWaterMap) const {
    int iReturnValue = 0;
    Instance& kMap = EditInstance();
    int iRange = ms_iAllOceanRadius;
    if (bWaterMap)
        iRange = std::max(1, iRange - 1);

    int iConsecutiveCandidates = 0;
    eastl::vector<int> aCandidateIndices;
    for (int iI = 0; iI < kMap.GetPlotCount(); ++iI) {
        Plot::Instance* pkPlot = kMap.EditPlotUnchecked(iI);
        if (pkPlot->GetTerrainType() == static_cast<TerrainTypes>(16) && pkPlot->GetFeatureType() == static_cast<FeatureTypes>(-1)) {
            ++iConsecutiveCandidates;
            if (iConsecutiveCandidates > 2 * iRange)
                ++iReturnValue;
        } else {
            iConsecutiveCandidates = 0;
        }
    }
    return iReturnValue;
}

// Linux XP2 RVA 0x2d0def0
int StartPositioner::FindNearestCiv(int iTileIndex, eastl::vector<int>& aLandStartIndices,
                                    eastl::vector<int>& aSelectedWaterIndices) {
    GameCore::Map::Instance& map = GameCore::Map::EditInstance();
    int distance = 0x7fffffff;
    for (int other : aLandStartIndices) {
        const int current = map.GetPlotDistance(iTileIndex, other);
        if (current < distance) distance = current;
    }
    for (int other : aSelectedWaterIndices) {
        const int current = map.GetPlotDistance(iTileIndex, other);
        if (current < distance) distance = current;
    }
    return distance;
}

// Linux XP2 RVA 0x2d0da40
int StartPositioner::PlaceOceanStartCivs(bool bWaterMap, int iNumOceanCivs,
                                         eastl::vector<int>& aLandStartIndices) {
    GameCore::Map::Instance& map = GameCore::Map::EditInstance();
    int radius = ms_iAllOceanRadius;
    if (bWaterMap) radius = std::max(1, radius - 2);

    int run = 0;
    eastl::vector<int> candidates;
    for (int i = 0; i < map.GetPlotCount(); ++i) {
        auto* plot = map.EditPlotUnchecked(i);
        if (plot->GetTerrainType() == static_cast<TerrainTypes>(16) && plot->GetFeatureType() == static_cast<FeatureTypes>(-1)) {
            ++run;
            if (run > radius * 2) candidates.push_back(plot->GetIndex() - radius);
        } else {
            run = 0;
        }
    }

    eastl::vector<int> eligible;
    while (int(eligible.size()) < iNumOceanCivs && radius >= 0) {
        for (int& candidate : candidates) {
            bool clear = true;
            for (int x = -radius; x <= radius && clear; ++x) {
                for (uint y = -radius; y <= radius && clear; ++y) {
                    const auto* neighbor = map.GetPlotFromDeltaWithRangeCheck(
                        map.GetPlot(candidate)->GetLocation(), x, y, radius);
                    if (neighbor && (neighbor->GetTerrainType() != static_cast<TerrainTypes>(16) ||
                                     neighbor->GetFeatureType() != static_cast<FeatureTypes>(-1))) {
                        clear = false;
                    }
                }
            }
            if (clear) eligible.push_back(candidate);
        }
        --radius;
    }

    struct FinalOceanCandidate {
        int m_iPlot;
        int m_iDistance;
    };
    eastl::vector<int> chosen;
    while (int(eligible.size()) >= iNumOceanCivs && int(chosen.size()) < iNumOceanCivs) {
        eastl::vector<FinalOceanCandidate> ranked;
        for (int& candidate : eligible) {
            const int distance = FindNearestCiv(candidate, aLandStartIndices, chosen);
            FinalOceanCandidate item;
            item.m_iPlot = candidate;
            item.m_iDistance = distance;
            ranked.push_back(item);
        }
        eastl::sort(ranked.begin(), ranked.end(), [](const FinalOceanCandidate& a, const FinalOceanCandidate& b) {
            return a.m_iDistance > b.m_iDistance;
        });
        chosen.push_back(ranked[0].m_iPlot);
        eastl::vector<int> backup(eligible);
        eligible.clear();
        for (int& candidate : backup) eligible.push_back(candidate);
    }
    for (int& candidate : chosen) m_aOceanStartTiles.push_back(candidate);
    return int(chosen.size());
}

// Linux XP2 RVA 0x2d0e1b0
int StartPositioner::GetNumDivisionsPlanned(bool bMajor) const {
    unsigned total = 0;
    if (bMajor) {
        for (const auto& region : m_MajorStartRegions) total += region.GetNumDivisions();
    } else {
        for (const auto& region : m_MinorStartRegions) total += region.GetNumDivisions();
    }
    return int(total);
}

// Linux XP2 RVA 0x2d0f550
GameCore::Map::StartPosInfo StartPositioner::GetStartPosInfo(int iPlot) const {
    const auto found = m_StartPositions.find(iPlot);
    if (found != m_StartPositions.end()) return found->second;
    return StartPosInfo::None();
}

// Linux XP2 RVA 0x2d0edd0
bool StartPositioner::IsTooCloseToRegionEdge(const GameCore::Map::Plot::Instance* pkPlot,
                                             int iMajorIndex, int iTolerance) const {
    if (iMajorIndex < 0 || iMajorIndex > int(m_MajorStartRegions.size())) return false;
    GameCore::Map::StartRegion::Instance region = m_MajorStartRegions[iMajorIndex];
    if (region.WasChoppedNorthEdge()) {
        int y = pkPlot->GetY();
        y += iTolerance;
        if (y > region.GetBoundaries().m_iNorthEdge) return true;
    }
    if (region.WasChoppedSouthEdge()) {
        int y = pkPlot->GetY();
        y -= iTolerance;
        if (y < region.GetBoundaries().m_iSouthEdge) return true;
    }
    if (region.WasChoppedEastEdge()) {
        int y = pkPlot->GetY();
        y += iTolerance;
        if (y > region.GetBoundaries().m_iEastEdge) return true;
    }
    if (!region.WasChoppedWestEdge()) return false;
    int y = pkPlot->GetY();
    y -= iTolerance;
    if (y < region.GetBoundaries().m_iWestEdge) return true;

}

// Linux XP2 RVA 0x2d0e240
unsigned int StartPositioner::GetPlotFertility(const GameCore::Map::Plot::Instance* pkPlot,
                                               int iMajorIndex, bool bCheckOthers) const {
    bool bAdjacentIce = false;
    int total = 0;
    const int majorDistance = GameCore::Context::Globals::GetParameters()->START_DISTANCE_MAJOR_CIVILIZATION();
    if (IsTooCloseToRegionEdge(pkPlot, iMajorIndex, majorDistance / 3)) return 0;
    int penalty = 0;
    if (bCheckOthers) {
        penalty = GetRegionEdgePenalty(pkPlot, iMajorIndex);
        penalty += GetTooCloseFertilityPenalty(pkPlot, iMajorIndex);
    }

    const GameCore::Map::Instance& map = GameCore::Map::GetInstance();
    const TerrainTypes terrain = pkPlot->GetTerrainType();
    if (terrain == ms_eTERRAIN_SNOW || terrain == ms_eTERRAIN_SNOW_HILLS ||
        terrain == ms_eTERRAIN_SNOW_MOUNTAIN) {
        bAdjacentIce = true;
    } else if (pkPlot->IsMountain()) {
        return 0;
    } else {
        if (pkPlot->GetResourceCount() > 0) {
            const GameCore::Definition::Resource* resource =
                GameCore::Definitions::GetResourceDefinitions().At(
                    static_cast<uint32_t>(pkPlot->GetResourceType()));
            const uint32 resourceClass = resource->GetResourceClassTypeHash();
            switch (resourceClass) {
            case 0xa3fcd07b:
                total = ms_iBonusResourceFertility;
                break;
            case 0xa9f06a65:
                total = ms_iLuxuryResourceFertility;
                break;
            case 0xc163880a: {
                total = ms_iStrategicResourceFertility;
                int requiredEra = 1;
                const GameCore::Definition::Technology* tech = resource->GetPrereqTechReference();
                const GameCore::Definition::Civic* civic = resource->GetPrereqCivicReference();
                const GameCore::Configuration::Game::Instance& config =
                    GameCore::Context::Globals::GetContext()->GetConfiguration();
                if (tech) {
                    const GameCore::Definition::Era* era = tech->GetEraReference();
                    if (era && era->GetChronologyIndex() > 1) requiredEra = era->GetChronologyIndex();
                }
                if (civic) {
                    const GameCore::Definition::Era* era = civic->GetEraReference();
                    if (era && era->GetChronologyIndex() > requiredEra) requiredEra = era->GetChronologyIndex();
                }
                const auto eEra = config.GetStartEra();
                const GameCore::Definition::Era* startEra =
                    GameCore::Definitions::GetEraDefinitions().Find(
                        static_cast<uint32_t>(eEra));
                if (startEra) {
                    int chronology = startEra->GetChronologyIndex();
                    if (chronology - ms_iStrategicResourceRange <= requiredEra &&
                        chronology + ms_iStrategicResourceRange >= requiredEra) {
                        total += ms_iStrategicResourceAdditional;
                    }
                }
                break;
            }
            }
        }

        if (terrain == ms_eTERRAIN_TUNDRA || terrain == ms_eTERRAIN_TUNDRA_HILLS ||
            terrain == ms_eTERRAIN_TUNDRA_MOUNTAIN) {
            total += ms_iTundraFertilityModifier;
        }
        if (pkPlot->IsCoastalLand(-1)) total += ms_iCoastFertility;
        if (pkPlot->IsFreshWater()) total += ms_iFreshWaterFertility;

        const auto& kFeatureDefs = GameCore::Definitions::GetFeatureDefinitions();
        bool naturalWonder = false;
        const GameCore::PlotCoord location = pkPlot->GetLocation();
        for (int direction = 0; direction < 6; ++direction) {
            const GameCore::Map::Plot::Instance* adjacent =
                map.GetAdjacentPlot(location, static_cast<GameCore::DirectionTypes>(direction));
            if (!adjacent) continue;
            const FeatureTypes feature = adjacent->GetFeatureType();
            if (feature == ms_eIce) {
                bAdjacentIce = true;
                break;
            }
            if (feature != static_cast<FeatureTypes>(-1) &&
                kFeatureDefs.At(
                    static_cast<uint32_t>(adjacent->GetFeatureType()))->IsNaturalWonder()) {
                naturalWonder = true;
            }
            if (adjacent->IsMountain()) total += ms_iMountainAdjacentFertility;
        }
        if (!bAdjacentIce) {
            if (naturalWonder) total += ms_iNaturalWonderAdjacentFertility;
            if (pkPlot->IsRiver()) total += ms_iRiverFertility;
        }
    }
    if (bAdjacentIce) {
        return std::max(0, ms_iSnowIceFertility);
    }
    for (uint i = 0; i < static_cast<uint>(ms_numYields); ++i) {
        const int value = pkPlot->GetYield(static_cast<YieldTypes>(i), static_cast<PlayerTypes>(-1), true);
        const int rate = i == uint(GameCore::YIELD_GOLD) ? 1 : ms_iGoldExchangeRate;
        total += value * rate;
    }
    if (penalty > 0) total = total * (100 - penalty) / 100;
    return total > 0 ? unsigned(total) : 0u;
}

// Linux XP2 RVA 0x2d0d1d0
void StartPositioner::ComputeTileFertilityValues() {
    auto& map = Map::EditInstance();
    for (int i = 0; i < map.GetPlotCount(); ++i) {
        const auto* plot = map.EditPlotUnchecked(i);
        const auto continent = plot->GetContinentType();
        if (continent == static_cast<ContinentTypes>(-1)) continue;
        const auto fertility = GetPlotFertility(plot, -1, false);
        // XP2 changes a copy before recording the persistent area data.
        auto continents = map.GetContinents();
        // Linux XP2 RVA 0x2d113b0
        auto match = eastl::find_if(continents.begin(), continents.end(), [&](const Continent::Instance& row) {
            return continent == row.GetContinentType();
        });
        match->ChangePlotCount(1);
        match->ChangeFertility(fertility);
        AddAreaInfo(plot, fertility);
    }
    // Linux XP2 RVA 0x2d11850
    eastl::sort(m_ContinentInfo.begin(), m_ContinentInfo.end(), [](const GameCore::ContinentStartInfo& a, const GameCore::ContinentStartInfo& b) {
        return a.m_uiFertility > b.m_uiFertility;
    });
}

// Linux XP2 RVA 0x2d0d750
void StartPositioner::RecomputeRegionFertility() {
    auto& map = Map::EditInstance();
    for (auto& region : m_MinorStartRegions) {
        unsigned fertility = 0;
        for (int i = 0; i < map.GetPlotCount(); ++i) {
            const auto* plot = map.GetPlotUnchecked(i);
            const auto* landmass = plot->GetLandmass();
            if (region.GetContinentType() != plot->GetContinentType() ||
                region.GetLandmassID() != landmass->GetID() ||
                region.GetBoundaries().m_iNorthEdge < plot->GetY() ||
                region.GetBoundaries().m_iSouthEdge > plot->GetY() ||
                region.GetBoundaries().m_iEastEdge < plot->GetX() ||
                region.GetBoundaries().m_iWestEdge > plot->GetX()) continue;
            fertility += GetPlotFertility(plot, -1, true);
        }
        region.SetFertility(fertility);
    }
}

// Linux XP2 RVA 0x2d0d3e0
void StartPositioner::CreateMajorRegions(unsigned int uiMinMajorCivFertility, unsigned int uiMinMinorCivFertility, int iLargestLandmass) {
    for (auto& area : m_ContinentInfo) {
        if (area.m_uiFertility < uiMinMinorCivFertility) continue;
        if ((iLargestLandmass == -1 || area.m_iLandmassID == iLargestLandmass) &&
            area.m_uiFertility >= uiMinMajorCivFertility) {
            GameCore::Map::StartRegion::Instance region;
            region.ChangePlotCount(area.m_iPlotCount);
            region.SetContinentType(area.m_eContinent);
            region.SetLandmassID(area.m_iLandmassID);
            region.SetFertility(area.m_uiFertility);
            region.SetBoundaries(area.m_Boundaries);
            m_MajorStartRegions.push_back(region);
        } else {
            GameCore::Map::StartRegion::Instance region;
            region.ChangePlotCount(area.m_iPlotCount);
            region.SetContinentType(area.m_eContinent);
            region.SetLandmassID(area.m_iLandmassID);
            region.SetFertility(area.m_uiFertility);
            region.SetBoundaries(area.m_Boundaries);
            m_MinorStartRegions.push_back(region);
        }
    }
}

// Linux XP2 RVA 0x2d0d5c0
void StartPositioner::DivideMajorRegions() {
    auto regions = m_MajorStartRegions;
    m_MajorStartRegions.clear();
    for (auto& region : regions) DivideContinentIntoRegions(region, true);
}

// Linux XP2 RVA 0x2d0d140
void StartPositioner::DivideMapIntoMajorRegions(int iNumMajorCivs, unsigned int uiMinMajorCivFertility, unsigned int uiMinMinorCivFertility, bool bStartLargestLandmassOnly) {
    Initialize();
    ComputeTileFertilityValues();
    CreateMajorRegions(uiMinMajorCivFertility, uiMinMinorCivFertility,
                       bStartLargestLandmassOnly ? FindLargestLandmass() : -1);
    m_iNumMajorCivs = iNumMajorCivs;
    ComputeNumMajorDivisionsNeeded(iNumMajorCivs);
    DivideMajorRegions();
    // Linux XP2 RVA 0x2d0fd80
    eastl::sort(m_MajorStartRegions.begin(), m_MajorStartRegions.end(), [](const GameCore::Map::StartRegion::Instance& a, const GameCore::Map::StartRegion::Instance& b) {
        return a.GetFertility() > b.GetFertility();
    });
}

// Linux XP2 RVA 0x2d0d980
void StartPositioner::DivideMinorRegions() {
    auto regions = m_MinorStartRegions;
    m_MinorStartRegions.clear();
    for (auto& region : regions) DivideContinentIntoRegions(region, false);
}

// Linux XP2 RVA 0x2d0d660
void StartPositioner::DivideMapIntoMinorRegions(int iNumMinorCivs) {
    for (auto region : m_MajorStartRegions) {
        region.SetUsed(false);
        region.SetNumDivisions(0);
        m_MinorStartRegions.push_back(region);
    }
    RecomputeRegionFertility();
    ComputeNumMinorDivisionsNeeded(iNumMinorCivs);
    DivideMinorRegions();
    // Linux XP2 RVA 0x2d10660
    eastl::sort(m_MinorStartRegions.begin(), m_MinorStartRegions.end(), [](const GameCore::Map::StartRegion::Instance& a, const GameCore::Map::StartRegion::Instance& b) {
        return a.GetFertility() > b.GetFertility();
    });
}

// Linux XP2 RVA 0x2d0d310
int StartPositioner::FindLargestLandmass() const {
    int id = -1, largest = 0;
    for (const auto& land : Map::GetInstance().GetLandmasses().GetLandmasses()) {
        if (land.IsWater()) continue;
        const int count = land.GetPlotCount();
        if (count > largest) {
            id = land.GetID();
            largest = count;
        }
    }
    return id;
}

// Linux XP2 RVA 0x2d0e6d0
void StartPositioner::AddAreaInfo(const GameCore::Map::Plot::Instance* pkPlot,
                                  unsigned int uiFertility) {
    const int landmassID = pkPlot->GetLandmass()->GetID();
    const GameCore::ContinentTypes continent = pkPlot->GetContinentType();
    auto it = eastl::find_if(m_ContinentInfo.begin(), m_ContinentInfo.end(),
                             [&landmassID, &continent](const GameCore::ContinentStartInfo& row) {
        return landmassID == row.m_iLandmassID && continent == row.m_eContinent;
    });
    if (it == m_ContinentInfo.end()) {
        GameCore::ContinentStartInfo info;
        info.m_eContinent = continent;
        info.m_iLandmassID = landmassID;
        info.m_iPlotCount = 1;
        info.m_uiFertility = uiFertility;
        info.m_Boundaries.m_iEastEdge = pkPlot->GetX();
        info.m_Boundaries.m_iWestEdge = pkPlot->GetX();
        info.m_Boundaries.m_iNorthEdge = pkPlot->GetY();
        info.m_Boundaries.m_iSouthEdge = pkPlot->GetY();
        m_ContinentInfo.push_back(info);
    } else {
        ++it->m_iPlotCount;
        it->m_uiFertility += uiFertility;
        const int x = pkPlot->GetX();
        const int y = pkPlot->GetY();
        if (x < it->m_Boundaries.m_iWestEdge) it->m_Boundaries.m_iWestEdge = x;
        else if (x > it->m_Boundaries.m_iEastEdge) it->m_Boundaries.m_iEastEdge = x;
        else if (y < it->m_Boundaries.m_iSouthEdge) it->m_Boundaries.m_iSouthEdge = y;
        else if (y > it->m_Boundaries.m_iNorthEdge) it->m_Boundaries.m_iNorthEdge = y;
    }
}

// Linux XP2 RVA 0x2d0ecd0
unsigned int StartPositioner::ComputeRowFertility(GameCore::ContinentTypes eContinent,
                                                  GameCore::IDType iLandmassID,
                                                  int xMin, int xMax, int yMin, int yMax) {
    const GameCore::Map::Instance& map = GameCore::Map::GetInstance();
    if (yMin < 0) yMin = 0;
    if (yMax >= map.GetGridHeight()) yMax = map.GetGridHeight() - 1;
    unsigned int total = 0;
    for (int y = yMin; y <= yMax; ++y) {
        for (int x = xMin; x <= xMax; ++x) {
            const GameCore::Map::Plot::Instance* plot = m_map->GetPlot(x, y);
            if (plot) {
                if (plot->GetContinentType() != eContinent) continue;
                if (plot->GetLandmass()->GetID() == int(iLandmassID)) {
                    total += GetPlotFertility(plot, -1, false);
                }
            }
        }
    }
    return total;
}

// Linux XP2 RVA 0x2d0ea50
void StartPositioner::ChopIntoTwoRegions(bool bTaller,
                                         GameCore::Map::StartRegion::Instance& kFirstRegion,
                                         GameCore::Map::StartRegion::Instance& kSecondRegion,
                                         int iChopPercent) {
    kSecondRegion.SetContinentType(kFirstRegion.GetContinentType());
    kSecondRegion.SetLandmassID(kFirstRegion.GetLandmassID());
    int score = 0;
    int target = kFirstRegion.GetFertility() * iChopPercent / 100;
    if (bTaller) {
        GameCore::Map::Area::Boundaries first = kFirstRegion.GetBoundaries();
        GameCore::Map::Area::Boundaries second = kFirstRegion.GetBoundaries();
        int cursor = first.m_iSouthEdge;
        while (score < target && cursor < first.m_iNorthEdge) {
            score += ComputeRowFertility(kFirstRegion.GetContinentType(), kFirstRegion.GetLandmassID(),
                                         first.m_iWestEdge, first.m_iEastEdge, cursor, cursor);
            ++cursor;
        }
        first.m_iNorthEdge = cursor - 1;
        kFirstRegion.SetBoundaries(first);
        kFirstRegion.SetChoppedNorthEdge(true);
        second.m_iSouthEdge = cursor;
        kSecondRegion.SetBoundaries(second);
        kSecondRegion.SetChoppedSouthEdge(true);
    } else {
        GameCore::Map::Area::Boundaries first = kFirstRegion.GetBoundaries();
        GameCore::Map::Area::Boundaries second = kFirstRegion.GetBoundaries();
        int cursor = first.m_iWestEdge;
        while (score < target && cursor < first.m_iEastEdge) {
            score += ComputeRowFertility(kFirstRegion.GetContinentType(), kFirstRegion.GetLandmassID(),
                                         cursor, cursor, first.m_iSouthEdge, first.m_iNorthEdge);
            ++cursor;
        }
        first.m_iEastEdge = cursor - 1;
        kFirstRegion.SetBoundaries(first);
        kFirstRegion.SetChoppedEastEdge(true);
        second.m_iWestEdge = cursor;
        kSecondRegion.SetBoundaries(second);
        kSecondRegion.SetChoppedWestEdge(true);
    }
    kSecondRegion.SetFertility(kFirstRegion.GetFertility() - score);
    kFirstRegion.SetFertility(score);
}

// Linux XP2 RVA 0x2d0e830
void StartPositioner::SubdivideRegion(GameCore::Map::StartRegion::Instance& kRegion, bool bMajor) {
    const int numDivisions = kRegion.GetNumDivisions();
    if (numDivisions <= 1) {
        if (bMajor) m_MajorStartRegions.push_back(kRegion);
        else m_MinorStartRegions.push_back(kRegion);
        return;
    }

    const int width = kRegion.GetBoundaries().m_iEastEdge -
                      kRegion.GetBoundaries().m_iWestEdge;
    int children = 0;
    int divisions = 0;
    switch (numDivisions) {
    case 2: children = 2; divisions = 1; break;
    case 3: children = 3; divisions = 1; break;
    case 4: children = 2; divisions = 2; break;
    case 5:
    case 6: children = 3; divisions = 2; break;
    case 7:
    case 8: children = 2; divisions = 4; break;
    case 9: children = 3; divisions = 3; break;
    case 10:
    case 11:
    case 12: children = 3; divisions = 4; break;
    case 13:
    case 14:
    case 15:
    case 16: children = 2; divisions = 8; break;
    case 17:
    case 18: children = 3; divisions = 6; break;
    case 19:
    case 20: children = 2; divisions = 10; break;
    case 21:
    case 22:
    case 23:
    case 24: children = 3; divisions = 8; break;
    default: return;
    }

    const bool taller = kRegion.GetBoundaries().m_iNorthEdge -
                       kRegion.GetBoundaries().m_iSouthEdge >= width;

    if (children == 2) {
        GameCore::Map::StartRegion::Instance second;
        ChopIntoTwoRegions(taller, kRegion, second, 50);
        kRegion.SetNumDivisions(divisions);
        SubdivideRegion(kRegion, bMajor);
        second.SetNumDivisions(divisions);
        SubdivideRegion(second, bMajor);
    } else {
        GameCore::Map::StartRegion::Instance second;
        GameCore::Map::StartRegion::Instance third;
        ChopIntoThreeRegions(taller, kRegion, second, third);
        kRegion.SetNumDivisions(divisions);
        SubdivideRegion(kRegion, bMajor);
        second.SetNumDivisions(divisions);
        SubdivideRegion(second, bMajor);
        third.SetNumDivisions(divisions);
        SubdivideRegion(third, bMajor);
    }
}

// Linux XP2 RVA 0x2d0f750
bool StartPositioner::RestoreVisualState() {
    if (!GameCore::Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled()) {
        const auto& map = GameCore::Map::GetInstance();
        const int plotCount = map.GetPlotCount();
        for (int i = 0; i < plotCount; ++i) {
            const GameCore::Map::Plot::Instance* plot = map.GetPlotUnchecked(i);
            if (plot->IsStartingPlot())
                GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type(0x9aeed0e9, 0x0ffed77c), plot->GetLocation());
        }
    }
    return true;
}

StartPositioner::~StartPositioner() = default;
}

namespace GameCore::Map {

int StartPositioner::GetRegionEdgePenalty(const GameCore::Map::Plot::Instance* pkPlot,
                                          int iMajorIndex) const {
    int iPenalty = 0;
    if (iMajorIndex < 0 || iMajorIndex > int(m_MajorStartRegions.size())) return iPenalty;
    GameCore::Map::StartRegion::Instance region = m_MajorStartRegions[iMajorIndex];
    const int x = (region.GetBoundaries().m_iEastEdge + region.GetBoundaries().m_iWestEdge) / 2;
    const int y = (region.GetBoundaries().m_iNorthEdge + region.GetBoundaries().m_iSouthEdge) / 2;
    GameCore::PlotCoord midpoint(x, y);
    if (midpoint.y == region.GetBoundaries().m_iNorthEdge ||
        midpoint.x == region.GetBoundaries().m_iEastEdge) return 100;
    const int dy = (10 * (pkPlot->GetY() - midpoint.y)) /
                   (region.GetBoundaries().m_iNorthEdge - midpoint.y);
    const int dx = (10 * (pkPlot->GetX() - midpoint.x)) /
                   (region.GetBoundaries().m_iEastEdge - midpoint.x);
    iPenalty = std::abs(dy) + std::abs(dx);
    return iPenalty;
}

// Linux XP2 RVA 0x2d0f800
StartPosInfo::StartPosInfo(GameCore::LeaderTypes eLeader) : m_eType(StartPosType::LEADER), m_eLeader(GameCore::Types::GetIndex(eLeader)) {}

// Linux XP2 RVA 0x2d0f820
StartPosInfo::StartPosInfo(GameCore::CivilizationTypes eCiv) : m_eType(StartPosType::CIV), m_eCiv(GameCore::Types::GetIndex(eCiv)) {}

} // namespace GameCore::Map

namespace GameCore::Configuration::Player {
extern ::Data::VariantKey Key_StartingPosition;
}

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Reconstruction/inc/GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Reconstruction/inc/GameCore/Cache/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/auto/GameCore/Cache/Map/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"

namespace GameCore::Map {

// Linux XP2 RVA 0x2d0f1d0
void SetPlayerStartPositionConfig(GameCore::PlayerTypes ePlayer, int iPlot) {
    GameCore::Player::Manager& kManager = GameCore::Player::Manager::GetInstance();
    if (!kManager.IsValidRange(ePlayer)) return;
    const GameCore::PlotCoord kLocation = GetInstance().IsPlot(iPlot) ? GetInstance().GetPlotXY(iPlot) : GameCore::PlotCoord();
    auto& kConfig = GameCore::Context::Globals::EditContext()->EditConfiguration()
        .EditPlayerConfiguration(static_cast<uint>(ePlayer));
    kConfig.SetStartingPosition(kLocation);
    if (kManager.IsValid(ePlayer)) {
        kManager.GetPlayer(ePlayer).EditStartingValues().SetLocation(
            kManager.GetPlayer(ePlayer), kLocation);
    }
    GameCore::Reporting::ConfigurationEvent::Type kType(
        0x6d134254u, GameCore::Configuration::Player::Key_StartingPosition);
    auto& kRootValues = GameCore::Context::Globals::EditContext()->EditConfiguration().EditRootValues();
    GameCore::Reporting::ConfigurationEvent::Send(kType, ePlayer, kRootValues);
}

// Linux XP2 RVA 0x2d0d540
void StartPositioner::ComputeNumMajorDivisionsNeeded(int iMajorRegionsNeeded) {
    while (!m_MajorStartRegions.empty() && GetNumDivisionsPlanned(true) < iMajorRegionsNeeded) {
        // Linux XP2 RVA 0x2d12040
        eastl::sort(m_MajorStartRegions.begin(), m_MajorStartRegions.end(), [](const GameCore::Map::StartRegion::Instance& a, const GameCore::Map::StartRegion::Instance& b) {
            return a.GetFertility() / (a.GetNumDivisions() + 1u) >
                   b.GetFertility() / (b.GetNumDivisions() + 1u);
        });
        m_MajorStartRegions[0].ChangeNumDivisions(1);
    }
}

// Linux XP2 RVA 0x2d0d900
void StartPositioner::ComputeNumMinorDivisionsNeeded(int iMinorRegionsNeeded) {
    while (!m_MinorStartRegions.empty() && GetNumDivisionsPlanned(false) < iMinorRegionsNeeded) {
        // Linux XP2 RVA 0x2d12940
        eastl::sort(m_MinorStartRegions.begin(), m_MinorStartRegions.end(), [](const GameCore::Map::StartRegion::Instance& a, const GameCore::Map::StartRegion::Instance& b) {
            return a.GetFertility() / (a.GetNumDivisions() + 1u) >
                   b.GetFertility() / (b.GetNumDivisions() + 1u);
        });
        m_MinorStartRegions[0].ChangeNumDivisions(1);
    }
}

// Linux XP2 RVA 0x2d0e110
unsigned int StartPositioner::GetTotalMapFertility() const {
    unsigned total = 0;
    for (const auto& area : m_ContinentInfo) total += area.m_uiFertility;
    return total;
}

// Linux XP2 RVA 0x2d0e160
unsigned StartPositioner::GetTotalMajorRegionFertility() const {
    unsigned total = 0;
    for (const auto& region : m_MajorStartRegions) total += region.GetFertility();
    return total;
}

// Linux XP2 RVA 0x2d0e820
void StartPositioner::DivideContinentIntoRegions(GameCore::Map::StartRegion::Instance & region, bool major) {
    SubdivideRegion(region, major);
}

// Linux XP2 RVA 0x2d0ec90
void StartPositioner::ChopIntoThreeRegions(bool bTaller,
                                           GameCore::Map::StartRegion::Instance& kFirstRegion,
                                           GameCore::Map::StartRegion::Instance& kSecondRegion,
                                           GameCore::Map::StartRegion::Instance& kThirdRegion) {
    ChopIntoTwoRegions(bTaller, kFirstRegion, kSecondRegion, 33);
    ChopIntoTwoRegions(bTaller, kSecondRegion, kThirdRegion, 50);
}

// Linux XP2 RVA 0x2d0f040
int StartPositioner::GetTooCloseFertilityPenalty(const GameCore::Map::Plot::Instance* pkPlot,
                                                 int iMajorIndex) const {
    int zone = GameCore::Context::Globals::GetParameters()->START_DISTANCE_FERTILITY_EXCLUSION_ZONE();
    int maximum = 0;
    const StartPosMap& positions = GetStartPositions();
    for (const auto& start : positions) {
        const int startIndex = start.first;
        const GameCore::Map::IInstance& map = GameCore::Map::GetInstance();
        const int plotIndex = pkPlot->GetIndex();
        const int distance = map.GetPlotDistance(startIndex, plotIndex);
        if (iMajorIndex < 0 || iMajorIndex > int(m_MajorStartRegions.size())) zone /= 2;
        int iThisCivPenalty = 0;
        if (distance == zone + 2) iThisCivPenalty = 25;
        else if (distance == zone + 1) iThisCivPenalty = 50;
        else if (distance == zone) iThisCivPenalty = 75;
        else if (distance < zone) return 100;
        if (iThisCivPenalty > maximum) maximum = iThisCivPenalty;
    }
    return maximum;
}

// Linux XP2 RVA 0x2d0f5b0
GameCore::Map::StartPosType StartPositioner::GetStartPosType(int iPlot) const {
    const auto found = m_StartPositions.find(iPlot);
    return found != m_StartPositions.end() ? found->second.m_eType : StartPosType::NONE;
}

} // namespace GameCore::Map
