#include "Civ6/Src/GameCore/XP2/Common/MapGen/Area_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Cache/Cache_Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.h"
#include "Civ6/Src/GameCore/Core/Common/Map_CityContainer.h"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Landmass_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Area_Container.parts/Container.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Landmass_Container.parts/Container.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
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
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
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
#include "Civ6/Src/GameCore/Core/Cache/Cache_Map_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.parts/TerrainClass.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Area_Builder.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_FeaturePlots.parts/FeatureLayout.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/PackedCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNodeCacheData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_PlotYields.parts/PlotYieldData.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate5.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"

namespace GameCore::Map {

// Linux XP2 RVA 0x2cebd40
Area::Builder::Builder(GameCore::Map::Instance * pkParent) : m_pkParent(pkParent), m_pkAreaFinder(nullptr) {}

// Linux XP2 RVA 0x2cebd60
void Area::Builder::Initialize() {
    if (m_pkAreaFinder != nullptr) {
        if (!(m_pkAreaFinder->GetWidth() != m_pkParent->GetGridWidth() ||
            m_pkAreaFinder->GetHeight() != m_pkParent->GetGridHeight())) {
            m_pkAreaFinder->SetWrap(m_pkParent->IsWrapX(), m_pkParent->IsWrapY());
            m_pkAreaFinder->ForceReset();
            if (m_pkAreaFinder != nullptr) {
                return;
            }
        } else {
            if (m_pkAreaFinder != nullptr) {
                delete m_pkAreaFinder;
            }
            m_pkAreaFinder = nullptr;
        }
    }

    m_pkAreaFinder = new GameCore::Pathfinder::Instance();

    GameCore::Pathfinder::InitializationParameters parameters;
    parameters.iColumns = m_pkParent->GetGridWidth();
    parameters.iRows = m_pkParent->GetGridHeight();
    parameters.bWrapX = m_pkParent->IsWrapX();
    parameters.bWrapY = m_pkParent->IsWrapY();
    parameters.IsPathDestDelegate = fastdelegate::MakeDelegate(this, &Area::Builder::PathDest);
    parameters.ValidDelegate = fastdelegate::MakeDelegate(this, &Area::Builder::AreaValid);
    parameters.NotifyListDelegate = fastdelegate::MakeDelegate(this, &Area::Builder::JoinArea);
    m_pkAreaFinder->Initialize(parameters);
}

// Linux XP2 RVA 0x2cebf00
int Area::Builder::PathDest(int iToX, int iToY, const void *, GameCore::Pathfinder::Instance * pkFinder) {
    if (pkFinder->GetDestX() == iToX) {
        if (pkFinder->GetDestY() == iToY) {
            return 1;
        }
    }
    return 0;
}

// Linux XP2 RVA 0x2cebf40
int Area::Builder::AreaValid(GameCore::Pathfinder::WorkingNode * parent,
                             GameCore::Pathfinder::WorkingNode * node,
                             int,
                             const void *,
                             GameCore::Pathfinder::Instance *) {
    if (parent == nullptr) {
        return 1;
    }

    GameCore::Map::Instance * map = m_pkParent;
    if (map->GetPlotUnchecked(parent->m_iX, parent->m_iY)->IsImpassable() !=
        map->GetPlotUnchecked(node->m_iX, node->m_iY)->IsImpassable()) {
        return 0;
    }
    return map->GetPlotUnchecked(parent->m_iX, parent->m_iY)->IsWater() ==
           map->GetPlotUnchecked(node->m_iX, node->m_iY)->IsWater();
}

// Linux XP2 RVA 0x2cec000
int Area::Builder::JoinArea(GameCore::Pathfinder::WorkingNode *,
                            GameCore::Pathfinder::WorkingNode * node,
                            int data,
                            const void *,
                            GameCore::Pathfinder::Instance *) {
    if (data == 3) {
        GameCore::Map::Plot::Instance * plot =
            m_pkParent->EditPlotUnchecked(node->m_iX, node->m_iY);
        plot->m_pkArea = m_pkBuildArea;
        m_pkBuildArea->ChangePlotCount(1);

        if (plot->IsCoastalLand(-1)) {
            m_pkBuildArea->ChangeCoastalPlotCount(1);
            if (plot->IsHills() || plot->IsMountain()) {
                m_pkBuildArea->ChangeCoastalHillMountainCount(1);
            }
        }

        if (plot->IsNEOfRiver() || plot->IsWOfRiver() || plot->IsNWOfRiver()) {
            m_pkBuildArea->ChangeRiverEdgeCount(1);
        }

        const GameCore::ResourceTypes resource = plot->GetResourceType();
        if (resource != static_cast<GameCore::ResourceTypes>(-1)) {
            m_pkBuildArea->ChangeResourceCount(resource, plot->GetResourceCount());
        }
        if (plot->GetImprovementType() != static_cast<GameCore::ImprovementTypes>(-1)) {
            m_pkBuildArea->ChangeResourceCount(resource, plot->GetResourceCount());
        }

        if (plot->IsNaturalWonder()) {
            const GameCore::Map::FeatureLayout * layout = plot->GetFeatureLayout();
            if (layout == nullptr || plot->GetIndex() == layout->GetLowestPlotIndex()) {
                m_pkBuildArea->ChangeNaturalWonderCount(1);
            }
        }
        return 1;
    }
    return 1;
}

// Linux XP2 RVA 0x2cec150
void Area::Builder::Recalculate() {
    const int plotCount = m_pkParent->GetPlotCount();
    for (int i = 0; i < plotCount; ++i) {
        m_pkParent->EditPlotUnchecked(i)->m_pkArea = nullptr;
    }
    m_pkParent->EditAreas().Clear();
    Calculate();
    m_pkParent->GetLandmassBuilder().Recalculate();
}

// Linux XP2 RVA 0x2cec1c0
void Area::Builder::Calculate() {
    const int plotCount = m_pkParent->GetPlotCount();
    m_pkAreaFinder->SetValidDelegate(fastdelegate::MakeDelegate(this, &Area::Builder::AreaValid));
    m_pkAreaFinder->SetNotifyListDelegate(fastdelegate::MakeDelegate(this, &Area::Builder::JoinArea));

    for (int i = 0; i < plotCount; ++i) {
        GameCore::Map::Plot::Instance * plot = m_pkParent->EditPlotUnchecked(i);
        if (plot == nullptr) {
            continue;
        }

        if (plot->GetArea() == nullptr) {
            GameCore::Map::Area::Instance * area = m_pkParent->EditAreas().Add();
            const int areaID = area->GetID();
            area->Initialize(areaID, plot->IsWater());
            area->SetMountains(plot->IsMountain());
            area->SetCanyons(plot->IsCanyon());
            plot->m_pkArea = area;
            m_pkBuildArea = area;

            GameCore::Pathfinder::Instance * finder = m_pkAreaFinder;
            const int x = plot->GetX();
            const int y = plot->GetY();
            finder->GeneratePath(x, y, -1, -1, 0, false);

            GameCore::Map::Area::Boundaries boundaries;
            boundaries.m_iEastEdge = plot->GetX();
            boundaries.m_iWestEdge = plot->GetX();
            boundaries.m_iNorthEdge = plot->GetY();
            boundaries.m_iSouthEdge = plot->GetY();
            area->SetBoundaries(boundaries);
        } else {
            GameCore::Map::Area::Instance * area = plot->GetArea();
            GameCore::Map::Area::Boundaries boundaries = area->GetBoundaries();
            const int x = plot->GetX();
            const int y = plot->GetY();
            if (x < boundaries.m_iWestEdge) {
                boundaries.m_iWestEdge = x;
            } else if (x > boundaries.m_iEastEdge) {
                boundaries.m_iEastEdge = x;
            } else if (y < boundaries.m_iSouthEdge) {
                boundaries.m_iSouthEdge = y;
            } else if (y > boundaries.m_iNorthEdge) {
                boundaries.m_iNorthEdge = y;
            }
            area->SetBoundaries(boundaries);
        }
    }
}

} // namespace GameCore::Map

namespace GameCore::Map::Area {

Builder::~Builder() {
    delete m_pkAreaFinder;
}

} // namespace GameCore::Map::Area

class FAutoVariableBase;
namespace Data { class TypedVariantMap; }
namespace GameCore::Events { class EventData1; }
namespace GameCore::Pathfinder { class Instance; class WorkingNode; }
namespace GameCore::Formation { class Movement; }
namespace GameCore::Map::Area { class Builder; }
namespace GameCore::Map::Region { class Builder; }
namespace GameCore::Map::Territory { class Builder; }
namespace GameCore::Player { class Instance; }
namespace GameCore::Trade { class Movement; }

namespace fastdelegate {

using GameCore::Events::CacheEventData;
using GameCore::Events::EventData1;
using GameCore::Pathfinder::WorkingNode;
using Finder = GameCore::Pathfinder::Instance;
using Player = GameCore::Player::Instance;
using Cost = FixedPointT<8u>;

template void FastDelegate1<const CacheEventData&, void>::operator=(const FastDelegate1&);
template bool FastDelegate1<const CacheEventData&, void>::empty() const;
template FastDelegate1<FAutoVariableBase*, void>::FastDelegate1(const FastDelegate1&);
template void FastDelegate1<FAutoVariableBase*, void>::bind(void (*)(FAutoVariableBase*));
template void FastDelegate1<FAutoVariableBase*, void>::InvokeStaticFunction(FAutoVariableBase*) const;
template int FastDelegate1<const Player*, int>::operator()(const Player*) const;

template void FastDelegate2<const void*, Finder*, void>::operator=(const FastDelegate2&);
template bool FastDelegate2<const void*, Finder*, void>::empty() const;
template void FastDelegate2<WorkingNode*, Finder*, int>::operator=(int (*)(WorkingNode*, Finder*));
template void FastDelegate2<unsigned short, const char*, unsigned short>::bind(unsigned short (*)(unsigned short, const char*));
template unsigned short FastDelegate2<unsigned short, const char*, unsigned short>::InvokeStaticFunction(unsigned short, const char*) const;

using EventDelegate = FastDelegate3<unsigned int, const EventData1*, const Data::TypedVariantMap*, void>;
template void EventDelegate::operator=(const EventDelegate&);
template void EventDelegate::bind(void (*)(unsigned int, const EventData1*, const Data::TypedVariantMap*));
template void EventDelegate::operator()(unsigned int, const EventData1*, const Data::TypedVariantMap*) const;
template bool EventDelegate::empty() const;
template void EventDelegate::InvokeStaticFunction(unsigned int, const EventData1*, const Data::TypedVariantMap*) const;

using HeuristicDelegate = FastDelegate4<int, int, const void*, Finder*, int>;
template HeuristicDelegate::FastDelegate4(
    GameCore::Formation::Movement*, int (GameCore::Formation::Movement::*)(int, int, const void*, Finder*));
// Linux XP2 RVA 0x2cec440
template HeuristicDelegate::FastDelegate4(GameCore::Map::Area::Builder*, int (GameCore::Map::Area::Builder::*)(int, int, const void*, Finder*));
// Linux XP2 RVA 0x2d09420
template HeuristicDelegate::FastDelegate4(GameCore::Map::Region::Builder*, int (GameCore::Map::Region::Builder::*)(int, int, const void*, Finder*));
// Linux XP2 RVA 0x2d1df10
template HeuristicDelegate::FastDelegate4(GameCore::Map::Territory::Builder*, int (GameCore::Map::Territory::Builder::*)(int, int, const void*, Finder*));
// Linux XP2 RVA 0x2c11070
template HeuristicDelegate::FastDelegate4(GameCore::Trade::Movement*, int (GameCore::Trade::Movement::*)(int, int, const void*, Finder*));
template void HeuristicDelegate::operator=(const HeuristicDelegate&);
template void HeuristicDelegate::operator=(int (*)(int, int, const void*, Finder*));
template void HeuristicDelegate::bind(int (*)(int, int, const void*, Finder*));
template int HeuristicDelegate::operator()(int, int, const void*, Finder*) const;
// (conversion instantiation removed)
template bool HeuristicDelegate::operator!=(int (*)(int, int, const void*, Finder*));
template bool HeuristicDelegate::empty() const;
template int HeuristicDelegate::InvokeStaticFunction(int, int, const void*, Finder*) const;

template void FastDelegate5<WorkingNode*, WorkingNode*, int, const void*, Finder*, Cost>::operator=(const FastDelegate5&);
using RangeDelegate = FastDelegate5<int, int, int, int, Cost, int>;
template void RangeDelegate::operator=(int (*)(int, int, int, int, Cost));
template void RangeDelegate::bind(int (*)(int, int, int, int, Cost));
template int RangeDelegate::operator()(int, int, int, int, Cost) const;
template bool RangeDelegate::operator==(int (*)(int, int, int, int, Cost));
template int RangeDelegate::InvokeStaticFunction(int, int, int, int, Cost) const;
template bool FastDelegate5<WorkingNode*, WorkingNode*, int, const void*, Finder*, int>::empty() const;

} // namespace fastdelegate
