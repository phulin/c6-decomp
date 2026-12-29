#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route_XP2.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Route.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Era_Shared.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/VisibilityUpdates.inl"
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
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Command_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Route.parts/Route.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Map_Route.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.h"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueEntry.inl"
#include "Reconstruction/inc/Data/TypedVariantManager.hpp"
#include "Reconstruction/src/GameCore/Lua/API.hpp"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/CommonData.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MapSettings.auto.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Mod_Manager.parts/MetaData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Route_Builder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"

#include <array>
#include <cstdint>

namespace GameCore::Map::Route {

// Linux XP2 RVA 0x2bcd460
void Builder::SetRouteType(GameCore::Map::Plot::Instance* pkPlot,
                           GameCore::RouteTypes eNewValue,
                           GameCore::PlayerTypes eResponsiblePlayer) {
    const GameCore::RouteTypes eOldValue = pkPlot->GetRouteType();
    if (eNewValue == eOldValue) return;

    SetRoutePillaged(pkPlot, false);
    if (eOldValue != static_cast<GameCore::RouteTypes>(-1)) {
        auto& kVisManager = Context::Globals::EditMap()->GetPlayerVisibility();
        if (!kVisManager.AreVisibilityUpdateMessagesDisabled()) {
            GameCore::Reporting::Event::Send(
                0xc197426a, pkPlot->GetLocation());
        }
    }

    pkPlot->m_kVariants.m_eRouteType = static_cast<std::int8_t>(eNewValue);
    if (eNewValue == static_cast<GameCore::RouteTypes>(-1)) {
        pkPlot->m_kVariants.m_eRouteEra = -1;
        pkPlot->m_kVariants.m_bRouteIsBridgey = false;
    } else {
        const GameCore::Definition::Route* const pkNewRouteInfo =
            GameCore::Definitions::GetRouteDefinitions().At(
                static_cast<unsigned int>(eNewValue));
        if (!pkNewRouteInfo) return;

        const GameCore::Definition::Era* const pkNewRouteEraInfo =
            pkNewRouteInfo->GetPrereqEraReference();
        GameCore::EraTypes eRouteEra;
        if (pkNewRouteEraInfo)
            eRouteEra = static_cast<GameCore::EraTypes>(
                pkNewRouteEraInfo->GetCollectionIndex());
        else
            eRouteEra = GameCore::Rules::Era::Get().GetFirstEra();
        pkPlot->m_kVariants.m_eRouteEra = static_cast<std::int8_t>(eRouteEra);
        pkPlot->m_kVariants.m_bRouteIsBridgey =
            pkNewRouteInfo->IsSupportsBridges();
        RestoreVisualState(pkPlot, true);
    }

    if (!GameCore::WorldBuilder::Manager::GetInstance().IsActive()) {
        GameCore::Game::Instance* pkGame = Context::Globals::EditGame();
        if (pkGame) {
            auto& routeChanged = pkGame->GetSignals().OnRouteChanged;
            const GameCore::PlotCoord location = pkPlot->GetLocation();
            routeChanged.Dispatch(location, eNewValue, eResponsiblePlayer);
        }
    }
}

// Linux XP2 RVA 0x2bcd5c0
void Builder::SetRouteType(const GameCore::PlotCoord& kLocation,
                           GameCore::RouteTypes eNewValue,
                           GameCore::PlayerTypes eResponsiblePlayer) {
    SetRouteType(Context::Globals::EditMap()->EditPlot(kLocation), eNewValue, eResponsiblePlayer);
}

// Linux XP2 RVA 0x2bcd600
void Builder::SetRoutePillaged(GameCore::Map::Plot::Instance* pkPlot, bool bPillaged) {
    const bool bWasPillaged = pkPlot->IsRoutePillaged();
    if (bWasPillaged != bPillaged) {
        pkPlot->m_kVariants.m_bRoutePillaged = bPillaged;
        RouteConnectivity nConnectivityMask = CalculateRouteConnectivity(pkPlot, 0x3f);
        auto& kVisManager = Context::Globals::EditMap()->GetPlayerVisibility();
        if (!kVisManager.AreVisibilityUpdateMessagesDisabled()) {
            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0x7b65ff2e, 0x51330671), pkPlot->GetLocation(), nConnectivityMask.GetHighBits(),
                nConnectivityMask.GetLowBits());
        }
    }
}

// Linux XP2 RVA 0x2bcd910
void Builder::SetRoutePillaged(const GameCore::PlotCoord& kLocation, bool bPillaged) {
    SetRoutePillaged(Context::Globals::EditMap()->EditPlot(kLocation), bPillaged);
}

// Linux XP2 RVA 0x2bcd6c0
bool Builder::RestoreVisualState(const GameCore::Map::Plot::Instance* pkPlot, const bool bFull) {
    const GameCore::RouteTypes eRoute = pkPlot->GetRouteType();
    if (eRoute == static_cast<GameCore::RouteTypes>(-1)) return true;

    uint32 NeighborsToUpdate = 0x1c;
    if (bFull) NeighborsToUpdate = 0x3f;
    RouteConnectivity nConnectivityMask =
        CalculateRouteConnectivity(pkPlot, NeighborsToUpdate);
    auto& kVisManager = Context::Globals::EditMap()->GetPlayerVisibility();
    if (!kVisManager.AreVisibilityUpdateMessagesDisabled()) {
        GameCore::Reporting::Event::Send(0x5d0f4014,
            pkPlot->GetLocation(), nConnectivityMask.GetHighBits(), nConnectivityMask.GetLowBits());
    }

    for (GameCore::Player::Instance* pkPlayer : GameCore::Player::Manager::GetInstance().GetAlive()) {
        if (Context::Globals::GetPlayerVisibility(pkPlayer->GetID()).IsVisible(pkPlot->GetLocation())) {
            kVisManager.SetRevealedRouteType(pkPlayer->GetID(), pkPlot->GetIndex(), eRoute);
        }
    }

    kVisManager.SetRevealedRouteType(static_cast<GameCore::PlayerTypes>(1000),
                                     pkPlot->GetIndex(), eRoute);
    if (!kVisManager.AreVisibilityUpdateMessagesDisabled() &&
        kVisManager.GetRevealedRouteType(Context::Globals::GetLocalObserver(), pkPlot->GetIndex()) == eRoute) {
        GameCore::Reporting::Event::Send(0x33d8725a,
            pkPlot->GetLocation(), static_cast<int>(kVisManager.GetVisibility(Context::Globals::GetLocalObserver())
                .GetRevealedState(static_cast<unsigned int>(pkPlot->GetIndex()))));
    }
    return true;
}

// Linux XP2 RVA 0x2bcd940
GameCore::Map::Route::Connections Builder::CalculateRouteConnectivity(
    const GameCore::Map::Plot::Instance* pkPlot, const uint32 NeighborsToUpdate) {
    RouteConnectivity nRouteConnectivityMask;
    if (!pkPlot) return nRouteConnectivityMask;
    const GameCore::Map::Instance* pkMap = Context::Globals::GetMap();
    if (!pkMap) return nRouteConnectivityMask;

    GameCore::RouteTypes pNeighboringRoutes[6] = {
        static_cast<GameCore::RouteTypes>(-1),
        static_cast<GameCore::RouteTypes>(-1),
        static_cast<GameCore::RouteTypes>(-1),
        static_cast<GameCore::RouteTypes>(-1),
        static_cast<GameCore::RouteTypes>(-1),
        static_cast<GameCore::RouteTypes>(-1)
    };
    for (uint32 nDirection = 0; nDirection != 6; ++nDirection) {
        const GameCore::Map::Plot::Instance* pkNeighboringPlot =
            pkMap->GetAdjacentPlot(
                pkPlot->GetLocation(),
                static_cast<GameCore::DirectionTypes>(nDirection));
        if (pkNeighboringPlot)
            pNeighboringRoutes[nDirection] = pkNeighboringPlot->GetRouteType();
    }

    for (uint32 nDirIn = 0; nDirIn < 6; ++nDirIn) {
        if (pNeighboringRoutes[nDirIn] ==
            static_cast<GameCore::RouteTypes>(-1))
            continue;

        bool bTwoEdges = false;
        for (uint32 nDirOut = 0; nDirOut < 6; ++nDirOut) {
            if (nDirIn != nDirOut &&
                pNeighboringRoutes[nDirOut] !=
                    static_cast<GameCore::RouteTypes>(-1)) {
                const GameCore::DirectionTypes eDirIn =
                    static_cast<GameCore::DirectionTypes>(nDirIn);
                const GameCore::DirectionTypes eDirOut =
                    static_cast<GameCore::DirectionTypes>(nDirOut);
                nRouteConnectivityMask.SetConnection(eDirIn, eDirOut);
                bTwoEdges = true;
            }
        }

        const GameCore::Map::Plot::Instance* pkNeighboringPlot =
            pkMap->GetAdjacentPlot(
                pkPlot->GetLocation(),
                static_cast<GameCore::DirectionTypes>(nDirIn));
        if (pkNeighboringPlot &&
            pkNeighboringPlot->GetRouteType() !=
                static_cast<GameCore::RouteTypes>(-1) &&
            (NeighborsToUpdate & (1u << nDirIn))) {
            RouteConnectivity nNeighboringConnectivityMask =
                CalculateRouteConnectivity(pkNeighboringPlot, 0);
            auto& kVisManager = Context::Globals::EditMap()->GetPlayerVisibility();
            if (!kVisManager.AreVisibilityUpdateMessagesDisabled()) {
                GameCore::Reporting::Event::Send(
                    GameCore::Reporting::Event::Type(0x7b65ff2e, 0xa5eea1c0), pkNeighboringPlot->GetLocation(),
                    nNeighboringConnectivityMask.GetHighBits(),
                    nNeighboringConnectivityMask.GetLowBits());
            }
        }

        if (bTwoEdges) continue;
        nRouteConnectivityMask.SetBits(
            (std::uint64_t(nDirIn + 1) << 60) & UINT64_C(0x7000000000000000));
        break;
    }
    return nRouteConnectivityMask;
}

// Linux XP2 RVA 0x2bcdb70
bool Builder::CanHaveRoute(const GameCore::Map::Plot::Instance* pkPlot,
                           GameCore::RouteTypes eRoute) const {
    if (!pkPlot) return false;
    if (eRoute != static_cast<GameCore::RouteTypes>(-1)) {
        if (pkPlot->IsWater()) return false;

        const GameCore::Definition::Route* const pkRouteInfo =
            GameCore::Definitions::GetRouteDefinitions().At(
                static_cast<unsigned int>(eRoute));
        if (!pkRouteInfo) return false;
        if (pkRouteInfo->IsPlacementRequiresRoutePresent() && !pkPlot->IsRoute())
            return false;

        const GameCore::RouteTypes eExistingRoute = pkPlot->GetRouteType();
        if (eExistingRoute != static_cast<GameCore::RouteTypes>(-1)) {
            const GameCore::Definition::Route* const pkExistingRouteInfo =
                GameCore::Definitions::GetRouteDefinitions().At(
                    static_cast<unsigned int>(eExistingRoute));
            if (pkExistingRouteInfo &&
                pkExistingRouteInfo->GetPlacementValue() >
                    pkRouteInfo->GetPlacementValue())
                return false;
        }
        return true;
    }
    return true;
}

// Linux XP2 RVA 0x2bcdc10
GameCore::RouteTypes Builder::GetBestRouteToBuild(
    const GameCore::PlotCoord& kLocation, GameCore::PlayerTypes ePlayer,
    GameCore::UnitTypes eBuildUnit) const {
    return GetBestRouteToBuild(Context::Globals::GetMap()->GetPlot(kLocation),
                               ePlayer, eBuildUnit);
}

// Linux XP2 RVA 0x2bcdc40
GameCore::RouteTypes Builder::GetBestRouteToBuild(
    const GameCore::Map::Plot::Instance* pkPlot, GameCore::PlayerTypes ePlayer,
    GameCore::UnitTypes eBuildUnit) const {
    GameCore::RouteTypes eBestRoute = static_cast<GameCore::RouteTypes>(-1);
    if (!pkPlot) return eBestRoute;
    if (ePlayer == static_cast<GameCore::PlayerTypes>(-1)) return eBestRoute;

    const GameCore::Player::Instance& kPlayer = Context::Globals::GetPlayer(ePlayer);
    int iBestValue = -1;
    for (auto* pkRouteInfo : GameCore::Definitions::GetRouteDefinitions()) {
        if (!pkRouteInfo) continue;
        if (iBestValue >= pkRouteInfo->GetPlacementValue()) continue;

        const GameCore::RouteTypes eRoute =
            static_cast<GameCore::RouteTypes>(pkRouteInfo->GetCollectionIndex());
        if (!CanHaveRoute(pkPlot, eRoute)) continue;
        if (pkRouteInfo->IsPlacementRequiresOwnedTile() &&
            pkPlot->GetOwner() != ePlayer)
            continue;

        const GameCore::Definition::Era* const pkPrereqEraInfo =
            pkRouteInfo->GetPrereqEraReference();
        if (pkPrereqEraInfo) {
            const GameCore::EraTypes ePlayerEra = kPlayer.GetEra();
            const GameCore::EraTypes ePrereqEra =
                static_cast<GameCore::EraTypes>(
                    pkPrereqEraInfo->GetCollectionIndex());
            if (ePlayerEra != ePrereqEra &&
                GameCore::Rules::Era::Get().GetMaxEra(ePlayerEra, ePrereqEra) ==
                    ePrereqEra)
                continue;
        }

        const GameCore::Definition::Route_XP2* const pkRouteXP2Info =
            GameCore::Definitions::GetRoute_XP2Definitions().Find(
                pkRouteInfo->GetRouteTypeHash());
        if (pkRouteXP2Info) {
            if (pkRouteXP2Info->IsBuildOnlyWithUnit() &&
                eBuildUnit == static_cast<GameCore::UnitTypes>(-1))
                continue;
            if (pkRouteXP2Info->GetPrereqTechReference()) {
                const GameCore::TechTypes ePrereqTech =
                    static_cast<GameCore::TechTypes>(
                        pkRouteXP2Info->GetPrereqTechReference()->GetCollectionIndex());
                if (!kPlayer.GetTechs().HasTech(ePrereqTech)) continue;
            }
        }

        if (iBestValue < pkRouteInfo->GetPlacementValue()) {
            iBestValue = pkRouteInfo->GetPlacementValue();
            eBestRoute = eRoute;
        }
    }

    const GameCore::PlayerTypes eOwner = pkPlot->GetOwner();
    if (eOwner != static_cast<GameCore::PlayerTypes>(-1)) {
        const GameCore::Player::Instance& kOwner =
            Context::Globals::GetPlayer(eOwner);
        const int iLevelBoost = kOwner.GetTrade().GetImprovedRouteLevel();
        if (iBestValue >= 0 && iLevelBoost > 0) {
            const int iPlacementValueToFind = iBestValue + iLevelBoost;
            for (auto* pkRouteInfo : GameCore::Definitions::GetRouteDefinitions()) {
                if (!pkRouteInfo) continue;
                const GameCore::Definition::Route_XP2* const pkRouteXP2Info =
                    GameCore::Definitions::GetRoute_XP2Definitions().Find(
                        pkRouteInfo->GetRouteTypeHash());
                if (pkRouteXP2Info && pkRouteXP2Info->IsBuildOnlyWithUnit())
                    continue;
                if (pkRouteInfo->GetPlacementValue() == iPlacementValueToFind)
                    eBestRoute = static_cast<GameCore::RouteTypes>(
                        pkRouteInfo->GetCollectionIndex());
            }
        }
    }
    return eBestRoute;
}

// Linux XP2 RVA 0x2bcdf00
GameCore::RouteTypes Builder::GetBestRoutePossibleInGame() const {
    GameCore::RouteTypes eBestRoute = static_cast<GameCore::RouteTypes>(-1);
    int iBestValue = -1;
    for (auto* pkRouteInfo : GameCore::Definitions::GetRouteDefinitions()) {
        if (!pkRouteInfo) continue;
        const int iPlacementValue = pkRouteInfo->GetPlacementValue();
        if (iPlacementValue <= iBestValue) continue;
        eBestRoute = static_cast<GameCore::RouteTypes>(
            pkRouteInfo->GetCollectionIndex());
        iBestValue = pkRouteInfo->GetPlacementValue();
    }
    return eBestRoute;
}

// Linux XP2 RVA 0x2bcdf80
void Builder::PlaceRouteForPlayer(GameCore::City::Instance* pkFromCity,
                                  GameCore::City::Instance* pkToCity,
                                  GameCore::PlayerTypes ePlayer) {
    if (!pkFromCity || !pkToCity ||
        ePlayer == static_cast<GameCore::PlayerTypes>(-1))
        return;
    if (pkFromCity->GetLocation() != pkToCity->GetLocation()) {
        const GameCore::Game::Instance* const pkGame = Context::Globals::GetGame();
        if (!pkGame) return;

        GameCore::Trade::Manager& kTradeManager = GameCore::Trade::Manager::Edit();
        if (kTradeManager.HasExistingPath(pkFromCity->GetComponentID(),
                                          pkToCity->GetComponentID())) {
            const GameCore::Trade::PlotIndexArray* pkPath =
                kTradeManager.GetExistingPath(pkFromCity->GetComponentID(),
                                              pkToCity->GetComponentID());
            if (pkPath)
                kTradeManager.PlaceRoadAlongPath(*pkPath, ePlayer);
        } else {
            GameCore::Trade::PlotIndexArray kNewPath;
            const bool bFoundNewPath =
                kTradeManager.FindNewPath(pkFromCity->GetComponentID(),
                                          pkToCity->GetComponentID(), kNewPath);
            if (bFoundNewPath) {
                kTradeManager.m_kGraph.AddPathToCity(
                    pkFromCity->GetComponentID(), pkToCity->GetComponentID(), kNewPath);
                kTradeManager.PlaceRoadAlongPath(kNewPath, ePlayer);
            }
        }
    }
}

// Linux XP2 RVA 0x2bce120
void Builder::UpgradePlayerRoutes(GameCore::PlayerTypes ePlayer) {
    GameCore::Map::IInstance* pkMap = Context::Globals::EditMap();
    if (!pkMap) return;
    const int iNumPlots = pkMap->GetPlotCount();
    if (0 >= iNumPlots) return;

    for (int iI = 0; iI < iNumPlots; ++iI) {
        GameCore::Map::Plot::Instance* pkPlot =
            pkMap->EditPlot(iI);
        if (!pkPlot || pkPlot->GetOwner() != ePlayer || !pkPlot->IsRoute())
            continue;

        const GameCore::RouteTypes eNewRoute =
            GetBestRouteToBuild(pkPlot, ePlayer,
                                static_cast<GameCore::UnitTypes>(-1));
        if (eNewRoute == static_cast<GameCore::RouteTypes>(-1) ||
            !CanHaveRoute(pkPlot, eNewRoute))
            continue;

        const GameCore::RouteTypes eOldRoute = pkPlot->GetRouteType();
        const bool bOldRoutePillaged = pkPlot->IsRoutePillaged();
        if (eOldRoute != eNewRoute) {
            SetRouteType(pkPlot, eNewRoute, ePlayer);
            if (bOldRoutePillaged) SetRoutePillaged(pkPlot, true);
        }
    }
}

// Linux XP2 RVA 0x2bce230
bool Builder::RestoreVisualState() {
    const GameCore::Map::IInstance* pkMap = Context::Globals::GetMap();
    for (int iI = 0, n_end = pkMap->GetPlotCount(); iI < n_end; ++iI)
        RestoreVisualState(pkMap->GetPlotUnchecked(iI), false);
    return true;
}

// Linux XP2 RVA 0x2bce340
bool Builder::RestoreVisibility() {
    const GameCore::Map::IInstance* pkMap = Context::Globals::GetMap();
    for (int iI = 0; iI < pkMap->GetPlotCount(); ++iI)
        RestoreVisibility(pkMap->GetPlotUnchecked(iI));
    return true;
}

// Linux XP2 RVA 0x2bce390
bool Builder::SwapVisibility(GameCore::PlayerTypes ePrevPlayer) {
    bool bResult = true;
    if (ePrevPlayer == static_cast<GameCore::PlayerTypes>(-1))
        return RestoreVisibility();

    const GameCore::Map::Instance& kMap = GameCore::Map::GetInstance();
    const GameCore::Map::Player::Visibility::Manager& kPlayerVisManager =
        kMap.GetPlayerVisibility();
    const GameCore::PlayerTypes ePlayer = Context::Globals::GetLocalObserver();
    if (ePlayer == ePrevPlayer) return bResult;

    const GameCore::Map::Player::Visibility::Instance& kPlayerVis =
        Context::Globals::GetPlayerVisibility(ePlayer);
    const GameCore::Map::Player::Visibility::Instance& kPrevPlayerVis =
        Context::Globals::GetPlayerVisibility(ePrevPlayer);
    for (int iI = 0, n_end = kMap.GetPlotCount(); iI < n_end; ++iI) {
        const GameCore::Map::Plot::Instance* pkPlot =
            kMap.GetPlotUnchecked(iI);
        const GameCore::RouteTypes eRoute = pkPlot->GetRouteType();
        if (eRoute == static_cast<GameCore::RouteTypes>(-1)) continue;

        const bool bPrevCouldSeeRoute =
            kPlayerVisManager.GetRevealedRouteType(ePrevPlayer, iI) == eRoute;
        const auto ePrevRevealedState =
            kPrevPlayerVis.GetRevealedState(static_cast<unsigned int>(iI));
        const bool bCanSeeRoute =
            kPlayerVisManager.GetRevealedRouteType(ePlayer, iI) == eRoute;
        const auto eRevealedState =
            kPlayerVis.GetRevealedState(static_cast<unsigned int>(iI));
        if (bPrevCouldSeeRoute != bCanSeeRoute ||
            ePrevRevealedState != eRevealedState) {
            GameCore::Reporting::Event::Send(0x33d8725a,
                pkPlot->GetLocation(), static_cast<int>(eRevealedState));
        }
    }
    return bResult;
}

// Linux XP2 RVA 0x2bce500
bool Builder::HasTwoCitiesConnectedByRoute(
    const GameCore::PlotCoord kLocation, GameCore::RouteTypes eNeededRouteType,
    GameCore::PlayerTypes eCitiesOwner,
    eastl::pair<GameCore::PlotCoord, GameCore::PlotCoord>& foundCities) const {
    foundCities.first.SetInvalid();
    foundCities.second.SetInvalid();
    const GameCore::Map::Instance* const pkMap = Context::Globals::GetMap();
    if (!pkMap) return false;

    eastl::hash_set<int, eastl::hash<int>, eastl::equal_to<int>,
                    eastl::allocator, false> visited;
    FindTwoCitiesConnectedByRoute(kLocation, eNeededRouteType, eCitiesOwner,
                                  foundCities, visited, pkMap);
    return foundCities.first.IsValid() && foundCities.second.IsValid();
}

// Linux XP2 RVA 0x2bce5f0
bool Builder::FindTwoCitiesConnectedByRoute(
    const GameCore::PlotCoord kLocation, GameCore::RouteTypes eNeededRouteType,
    GameCore::PlayerTypes eCitiesOwner,
    eastl::pair<GameCore::PlotCoord, GameCore::PlotCoord>& foundCities,
    eastl::hash_set<int, eastl::hash<int>, eastl::equal_to<int>,
                    eastl::allocator, false>& visited,
    const GameCore::Map::Instance* pkMap) const {
    if (foundCities.first.IsValid() && foundCities.second.IsValid()) return true;
    if (!pkMap) return false;

    const GameCore::Map::Plot::Instance* const pkPlot = pkMap->GetPlot(kLocation);
    if (!pkPlot || visited.count(pkPlot->GetIndex())) return false;
    const int iPlotIndex = pkPlot->GetIndex();
    visited.insert(iPlotIndex);

    if (pkPlot->IsCity()) {
        if (pkPlot->GetOwner() == eCitiesOwner) {
            if (!foundCities.first.IsValid()) {
                foundCities.first = kLocation;
            } else if (!foundCities.second.IsValid()) {
                foundCities.second = kLocation;
                return true;
            }
        }
    } else if (pkPlot->GetRouteType() != eNeededRouteType) {
        return false;
    }

    bool bFoundTwoCities = false;
    // Linux XP2 RVA 0x2bce900
    auto visitNeighbor =
        [this, &bFoundTwoCities, eNeededRouteType, eCitiesOwner, &foundCities,
         &visited, pkMap](const GameCore::Map::Plot::Instance* pkNeighboringPlot) {
            if (!bFoundTwoCities && pkNeighboringPlot) {
                bFoundTwoCities = FindTwoCitiesConnectedByRoute(
                    pkNeighboringPlot->GetLocation(), eNeededRouteType, eCitiesOwner,
                    foundCities, visited, pkMap);
            }
        };
    pkMap->IterateNeighbors(pkPlot, 1, visitNeighbor);
    return bFoundTwoCities;
}

} // namespace GameCore::Map::Route
