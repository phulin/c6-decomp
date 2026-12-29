#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Reflection_BaseInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InitializationParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2b51060
OStream& operator<<(OStream& stream, const GameCore::Player::Manager& value) {
    stream << CurrentVersion;
    stream << value.m_uiPlayerCount;
    for (unsigned i = 0; i < value.m_uiPlayerCount; ++i) {
        const auto* player = value.m_aIndexToPlayer[i];
        stream << player->GetID();
        stream << *player;
    }
    return stream;
}

// Linux XP2 RVA 0x2b510f0
IStream& operator>>(IStream& stream, GameCore::Player::Manager& value) {
    int version;
    unsigned count;
    stream >> version;
    stream >> count;
    value.m_uiPlayerCount = 0;
    for (unsigned i = 0; i < count; ++i) {
        GameCore::Player::InitializationParameters params;
        params.m_bSerialization = true;
        stream >> params.m_ePlayer;
        stream >> *value.InitializePlayer(params);
    }
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_FirstMeeting.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Reporting/ConfigurationEvent/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/inc/Platform/Functions.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "CivTech/Libs/String/Common/String_Base.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/CivilizationTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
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
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"
#include "CivTech/Libs/Platform/Common/Platform_Atomics.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/String/Common/String_Palette.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_List.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civilization.parts/Civilization.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement_FirstMeeting.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_ConfigurationEvent.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Platform/Functions.inl"

namespace GameCore::Player {
extern const PropertyValue ms_kEmptyValue;
}
namespace GameCore::Configuration::Player {
extern Data::VariantKey Key_SlotStatus;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b52d80
void Manager::InitializeLocalObserver(GameCore::PlayerTypes ePlayer) {
    m_eLocalObserver = ePlayer;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b51830
bool GameCore::Player::Manager::IsInitialized() const { return m_Initialized; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b51210
Manager::Manager() : m_Initialized(false), m_uiPlayerCount(0) { ClearLists(); }

// Linux XP2 RVA 0x2b51570
void Manager::ClearLists() {
    m_aAlivePlayers.Clear();
    m_aAlivePlayerIDs.clear();
    m_aWasEverAlivePlayers.Clear();
    m_aWasEverAlivePlayerIDs.clear();
    m_aAliveMajorCivs.Clear();
    m_aAliveMajorCivIDs.clear();
    m_aWasEverAliveMajorCivs.Clear();
    m_aWasEverAliveMajorCivIDs.clear();
    m_aAliveMinorCivs.Clear();
    m_aAliveMinorCivIDs.clear();
    m_aWasEverAliveMinorCivs.Clear();
    m_aAliveFreeCityCivs.Clear();
    m_aAliveFreeCityCivIDs.clear();
    m_aAliveBarbarianCivs.Clear();
    m_aAliveBarbarianCivIDs.clear();
    m_aTeamPlayersMap.clear();
}

// Linux XP2 RVA 0x2b51770
bool Manager::Initialize() {
    if (!m_Initialized) {
        m_aIDToIndex.clear();
        m_aIDToIndex.resize(static_cast<unsigned>(PlayerTypes::MAX_PLAYER_ID), -1);
        m_aIDToID.clear();
        m_aIDToID.resize(static_cast<unsigned>(PlayerTypes::MAX_PLAYER_ID), PlayerTypes::NO_PLAYER);
        m_aIDToPlayer.clear();
        m_aIDToPlayer.resize(static_cast<unsigned>(PlayerTypes::MAX_PLAYER_ID), nullptr);
        m_aIndexToPlayer.clear();
        m_aIndexToPlayer.resize(static_cast<unsigned>(PlayerTypes::MAX_PLAYER_ID), nullptr);
        m_uiPlayerCount = 0;
        m_eLocalPlayer = PlayerTypes::NO_PLAYER;
        m_eLocalObserver = PlayerTypes::NO_PLAYER;
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x2b51840
void Manager::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    for (auto& player : m_aAllocatedPlayers) {
        if (player) {
            const PlayerTypes id = player->GetID();
            player->Uninitialize();
            DeallocateInstance(id, player.get());
        }
    }
    m_aAllocatedPlayers.clear();
    m_uiPlayerCount = 0;
    m_eLocalPlayer = PlayerTypes::NO_PLAYER;
    m_eLocalObserver = PlayerTypes::NO_PLAYER;
    ClearLists();
}

// Linux XP2 RVA 0x2b51910
void Manager::DeallocateInstance(PlayerTypes eID, Instance* pkInstance) {
    if (!pkInstance || eID == PlayerTypes::NO_PLAYER) return;
    const int index = m_aIDToIndex[static_cast<int>(eID)];
    if (index >= 0) {
        m_aIndexToPlayer[static_cast<std::size_t>(index)] = nullptr;
        m_aAllocatedPlayers[static_cast<std::size_t>(index)].reset();
    } else {
        delete pkInstance;
    }
    m_aIDToPlayer[static_cast<int>(eID)] = nullptr;
    m_aIDToIndex[static_cast<int>(eID)] = -1;
    m_aIDToID[static_cast<int>(eID)] = PlayerTypes::NO_PLAYER;
    if (static_cast<int>(eID) < 64) --m_uiPlayerCount;
}

// Linux XP2 RVA 0x2b519d0
Instance* Manager::AllocateInstance(PlayerTypes eID) {
    const int id = static_cast<int>(eID);
    Instance* player = m_aIDToPlayer[id];
    if (player) return player;

    auto* allocated = new (Platform::GetMemBlockType(),
        C6_SRC_XP2_COMMON("Player_Manager.cpp"),
        174, 51, 0) Instance(eID);

    int iIndex = 0;
    for (; iIndex < static_cast<int>(m_aAllocatedPlayers.size()); ++iIndex) {
        if (!m_aAllocatedPlayers[static_cast<std::size_t>(iIndex)]) {
            m_aAllocatedPlayers[static_cast<std::size_t>(iIndex)].reset(allocated);
            break;
        }
    }
    if (iIndex >= static_cast<int>(m_aAllocatedPlayers.size())) {
        iIndex = static_cast<int>(m_aAllocatedPlayers.size());
        m_aAllocatedPlayers.push_back(PlayerPtr(allocated));
    }

    m_aIndexToPlayer[static_cast<std::size_t>(iIndex)] = allocated;
    m_aIDToPlayer[id] = allocated;
    m_aIDToIndex[id] = iIndex;
    m_aIDToID[id] = eID;
    if (id < 64) ++m_uiPlayerCount;

    if (allocated->GetComponentCount() == 0) {
        for (auto& component : m_kPlayerComponentRegistry)
            allocated->AddComponent(component.m_kCreator());
    }
    if (allocated->GetAIComponentCount() == 0) {
        for (auto& component : m_kAIPlayerComponentRegistry)
            allocated->AddComponent(component.m_kCreator());
    }
    return allocated;
}

// Linux XP2 RVA 0x2b51c10
void Manager::InitializeLists() {
    ClearLists();
    for (uint index = 0; index < static_cast<uint>(PlayerTypes::MAX_PLAYERS); ++index) {
        Instance* player = m_aIndexToPlayer[index];
        if (!player) continue;
        if (player->IsAlive()) {
            m_aAlivePlayers.Add(player);
            static_cast<GameCore::Player::IDList::base_type&>(m_aAlivePlayerIDs).push_back(player->GetID());
            if (player->IsMajor()) {
                m_aAliveMajorCivs.Add(player);
                static_cast<GameCore::Player::IDList::base_type&>(m_aAliveMajorCivIDs).push_back(player->GetID());
            } else if (player->IsBarbarian()) {
                m_aAliveBarbarianCivs.Add(player);
                static_cast<GameCore::Player::IDList::base_type&>(m_aAliveBarbarianCivIDs).push_back(player->GetID());
            } else if (player->IsFreeCities()) {
                m_aAliveFreeCityCivs.Add(player);
                static_cast<GameCore::Player::IDList::base_type&>(m_aAliveFreeCityCivIDs).push_back(player->GetID());
            } else {
                m_aAliveMinorCivs.Add(player);
                static_cast<GameCore::Player::IDList::base_type&>(m_aAliveMinorCivIDs).push_back(player->GetID());
            }
        }
        if (player->WasEverAlive()) {
            m_aWasEverAlivePlayers.Add(player);
            static_cast<GameCore::Player::IDList::base_type&>(m_aWasEverAlivePlayerIDs).push_back(player->GetID());
            if (player->IsMajor()) {
                m_aWasEverAliveMajorCivs.Add(player);
                static_cast<GameCore::Player::IDList::base_type&>(m_aWasEverAliveMajorCivIDs).push_back(player->GetID());
                TeamTypes team = player->GetTeam();
                if (team != TeamTypes::NO_TEAM) {
                    GameCore::Player::List::base_type & teamMembers = EditTeamPlayers(team);
                    teamMembers.push_back(player);
                }
            } else if (player->IsBarbarian() || player->IsFreeCities()) continue;
            m_aWasEverAliveMinorCivs.Add(player);

        }
    }
}

// Linux XP2 RVA 0x2b51ec0
void Manager::UninitializePlayer(PlayerTypes ePlayer) {
    if (ePlayer == PlayerTypes::NO_PLAYER) return;
    Instance* player = m_aIDToPlayer[static_cast<int>(ePlayer)];
    if (!player) return;
    player->Uninitialize();
    DeallocateInstance(ePlayer, player);
    InitializeLists();
    Reporting::Event::Send(0x45cc4a59, static_cast<int>(ePlayer));
}

// Linux XP2 RVA 0x2b51180
Instance* Manager::InitializePlayer(const InitializationParameters& kParams) {
    if (m_Initialized) {
        Instance* player = AllocateInstance(kParams.m_ePlayer);
        if (!player) return nullptr;
        player->Initialize(kParams);
        InitializeLists();
        Map::Player::Visibility::Manager::GetInstance().InitializePlayer(player->GetID());
        Reporting::Event::Send(0x237ddda8, static_cast<int>(kParams.m_ePlayer));
        return player;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2b52a60
bool Manager::SetAsHuman(PlayerTypes ePlayer) {
    if (!IsAlive(ePlayer) || GetPlayer(ePlayer).IsHuman()) return false;
    auto& config = Context::Globals::EditContext()->EditConfiguration().EditPlayerConfiguration(
        static_cast<uint>(ePlayer));
    config.SetAsHuman();
    Reporting::ConfigurationEvent::Send(
        Reporting::ConfigurationEvent::Type(0x6d134254, Configuration::Player::Key_SlotStatus), ePlayer,
        Context::Globals::EditContext()->EditConfiguration().EditRootValues());
    return false;
}

// Linux XP2 RVA 0x2b52af0
bool Manager::SetAsAI(PlayerTypes ePlayer) {
    if (!IsAlive(ePlayer) || !GetPlayer(ePlayer).IsHuman()) return false;
    auto& config = Context::Globals::EditContext()->EditConfiguration().EditPlayerConfiguration(
        static_cast<uint>(ePlayer));
    config.SetAsAI();
    Reporting::ConfigurationEvent::Send(
        Reporting::ConfigurationEvent::Type(0x6d134254, Configuration::Player::Key_SlotStatus), ePlayer,
        Context::Globals::EditContext()->EditConfiguration().EditRootValues());
    Processor::PlayerTypeChanged(ePlayer);
    return false;
}

// Linux XP2 RVA 0x2b52b80
void Manager::SetAsObserver(PlayerTypes ePlayer) {
    if (IsAlive(ePlayer) || !GetPlayer(ePlayer).IsHuman()) return;
    Context::Globals::EditConfiguration()->EditPlayerConfiguration(static_cast<uint>(ePlayer))
        .SetSlotStatus(static_cast<GameCore::SlotStatus>(4));
    Reporting::ConfigurationEvent::Send(
        Reporting::ConfigurationEvent::Type(0x6d134254, Configuration::Player::Key_SlotStatus), ePlayer,
        Context::Globals::EditContext()->EditConfiguration().EditRootValues());
    Processor::PlayerTypeChanged(ePlayer);
    if (ePlayer == Context::Globals::GetLocalPlayer())
        SetLocalObserverTo(PlayerTypes::OBSERVER_ID);
}

// Linux XP2 RVA 0x2b52c30
bool Manager::SetLocalObserverTo(PlayerTypes ePlayer) {
    const PlayerTypes oldObserver = m_eLocalObserver;
    if (oldObserver != ePlayer) {
        m_eLocalObserver = ePlayer;
        Game::GetInstance().SwapVisibility(oldObserver);
    }
    return true;
}

// Linux XP2 RVA 0x2b52ca0
bool Manager::SetLocalPlayerAndObserver(PlayerTypes eLocalPlayer, PlayerTypes eLocalObserver,
                                         bool updateSlotStatus) {
    bool changed = false;
    if (m_eLocalPlayer != eLocalPlayer) {
        PlayerTypes eOldPlayer = m_eLocalPlayer;
        if (updateSlotStatus) {
            if (eOldPlayer != PlayerTypes::NO_PLAYER) SetAsAI(eOldPlayer);
            if (eLocalPlayer != PlayerTypes::NO_PLAYER) SetAsHuman(eLocalPlayer);
        }
        m_eLocalPlayer = eLocalPlayer;
        changed = true;
    }
    if (m_eLocalPlayer != PlayerTypes::NO_PLAYER) {
        if (m_eLocalObserver != eLocalPlayer) {
            m_eLocalObserver = eLocalPlayer;
            changed = true;
        }
    } else {
        if (m_eLocalObserver != eLocalObserver) {
            m_eLocalObserver = eLocalObserver;
            changed = true;
        }
    }
    if (changed) {
        if (!Context::Globals::GetPlayerVisibility().AreVisibilityUpdateMessagesDisabled())
            Reporting::Event::Send(0xc0372152, static_cast<int>(m_eLocalPlayer));
        Game::GetInstance().RestoreVisibility();
    }
    return true;
}

// Linux XP2 RVA 0x2b51f50
void Manager::Meet(PlayerTypes ePlayer1, PlayerTypes ePlayer2,
                   const Map::Plot::Instance* pkPlot, ComponentID kViewingObject) {
    if (ePlayer1 == PlayerTypes::NO_PLAYER || ePlayer2 == PlayerTypes::NO_PLAYER) return;
    Instance& player1 = Context::Globals::GetPlayer(ePlayer1);
    Instance& player2 = Context::Globals::GetPlayer(ePlayer2);
    if (ePlayer1 == ePlayer2 || !player1.IsAlive() || !player2.IsAlive() ||
        player1.GetDiplomacy().HasMet(ePlayer2)) return;

    player1.EditDiplomacy().SetHasMet(ePlayer2);
    player2.EditDiplomacy().SetHasMet(ePlayer1);
    Unit::Placement::CompleteMovement(kViewingObject);

    if (player1.IsBarbarian() || player2.IsBarbarian()) {
        Reporting::Event::Send(0x09a285e8, kViewingObject,
                               static_cast<int>(ePlayer1), static_cast<int>(ePlayer2));
        return;
    }

    bool bSendNotification = pkPlot != nullptr;
    if (Context::Globals::GetConfiguration()->IsAnyMultiplayer() &&
        player1.IsMajor() && player2.IsMajor() &&
        player1.IsHuman() != player2.IsHuman()) {
        bSendNotification = false;
    }
    if (bSendNotification) {
        Localization::String message;
        message = static_cast<const Localization::String &>(Localization::Lookup(
            player2.IsMajor() ? "LOC_NOTIFICATION_PLAYER_MET_MESSAGE_CIV"
                              : "LOC_NOTIFICATION_PLAYER_MET_MESSAGE_CITY_STATE"));
        Localization::String summary;
        summary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_PLAYER_MET_SUMMARY"));
        String::BasicA name(player2.IsMajor()
            ? player2.GetName()
            : Localization::Lookup("LOC_REPRESENTATIVE").toUTF8());
        summary << name.c_str();
        summary << player2.GetCivilizationDescription();
        Reporting::Notification::Send(ePlayer1, 0x8953b839,
                                      pkPlot->GetLocation(), message, summary);

        message = static_cast<const Localization::String &>(Localization::Lookup(
            player1.IsMajor() ? "LOC_NOTIFICATION_PLAYER_MET_MESSAGE_CIV"
                              : "LOC_NOTIFICATION_PLAYER_MET_MESSAGE_CITY_STATE"));
        summary = static_cast<const Localization::String &>(
            Localization::Lookup("LOC_NOTIFICATION_PLAYER_MET_SUMMARY"));
        name = player1.IsMajor()
            ? player1.GetName()
            : Localization::Lookup("LOC_REPRESENTATIVE").toUTF8();
        summary << name.c_str();
        summary << player1.GetCivilizationDescription();
        Reporting::Notification::Send(ePlayer2, 0x8953b839,
                                      pkPlot->GetLocation(), message, summary);
    }

    Reporting::Event::Send(0x133d411c, kViewingObject,
                           static_cast<int>(ePlayer1), static_cast<int>(ePlayer2));
    if ((player1.IsMajor() && player2.GetLevel() == CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE) ||
        (player1.GetLevel() == CivilizationLevelTypes::CIVILIZATION_LEVEL_CITY_STATE && player2.IsMajor())) {
        Reporting::Event::Send(0x08b3bf96, kViewingObject,
                               static_cast<int>(ePlayer1), static_cast<int>(ePlayer2));
    }

    if (player1.IsMajor() && player2.IsMajor() && pkPlot) {
        Reporting::Event::Send(0x892f171c, kViewingObject,
                               static_cast<int>(ePlayer1), static_cast<int>(ePlayer2));
        if (!Context::Globals::IsGenerating() && player1.IsHuman() != player2.IsHuman()) {
            int firstDistance = 0x7fffffff;
            int secondDistance = 0x7fffffff;
            auto* firstCity = player1.GetCities().FindClosest(pkPlot, false, PlayerTypes::NO_PLAYER);
            if (firstCity) {
                firstDistance = Context::Globals::GetMap()->GetPlotDistance(firstCity->GetLocation(), pkPlot->GetLocation());
            }
            auto* secondCity = player2.GetCities().FindClosest(pkPlot, false, PlayerTypes::NO_PLAYER);
            if (secondCity) {
                secondDistance = Context::Globals::GetMap()->GetPlotDistance(secondCity->GetLocation(), pkPlot->GetLocation());
            }

            PlotCoord hospitalityLocation;
            const int hospitalityDistance = Context::Globals::GetParameters()
                ->DIPLOMACY_FIRST_MEET_HOSPITALITY_DISTANCE();
            uint statementType = 0xd69a0de2;
            if (firstDistance <= hospitalityDistance) {
                if (firstDistance < secondDistance) {
                    hospitalityLocation = firstCity->GetLocation();
                    statementType = 0x411e77e0;
                } else {
                    hospitalityLocation = secondCity->GetLocation();
                    statementType = 0x6c01793e;
                }
            } else if (secondDistance <= hospitalityDistance) {
                hospitalityLocation = secondCity->GetLocation();
                statementType = 0x6c01793e;
            }
            auto* statement = GameCore::Diplomacy::Statement::FirstMeeting::Create(
                GameCore::Diplomacy::Statement::Types::Type(statementType),
                player1.IsHuman() ? ePlayer2 : ePlayer1, player1.IsHuman() ? ePlayer1 : ePlayer2);
            statement->SetHospitalityCityLocation(hospitalityLocation);
            GameCore::Diplomacy::Manager::RequestSession(statement);
        }
    }
    Context::Globals::GetGame()->GetSignals().OnPlayersMet.Dispatch(&player1, &player2);
}

// Linux XP2 RVA 0x2b52e70
const PropertyValue* Manager::FindProperty(PlayerTypes ePlayer, PropertyKey kKey) const {
    const Instance* player = GetValidPlayer(ePlayer);
    if (player) return player->GetDynamicProperties().FindVariant(kKey);
    return FindDefaultProperty(kKey);
}

// Linux XP2 RVA 0x2b52eb0
const PropertyValue* Manager::FindDefaultProperty(PropertyKey kKey) const {
    return m_kDefaultProperties.FindVariant(kKey);
}

// Linux XP2 RVA 0x2b52ec0
const PropertyValue* Manager::FindProperty(PlayerTypes ePlayer, PropertyKey kSection,
                                            PropertyKey kKey) const {
    if (const Instance* player = GetValidPlayer(ePlayer)) {
        const auto* section = player->GetDynamicProperties().FindVariant(kSection);
        if (section) {
            const auto* properties = static_cast<const Data::TypedVariantKeyedContainer*>(*section);
            if (properties) return properties->FindVariant(kKey);
        }
    }
    return FindDefaultProperty(kSection, kKey);
}

// Linux XP2 RVA 0x2b52f20
const PropertyValue* Manager::FindDefaultProperty(PropertyKey kSection, PropertyKey kKey) const {
    const auto* section = m_kDefaultProperties.FindVariant(kSection);
    if (!section) return nullptr;
    const auto* properties = static_cast<const Data::TypedVariantKeyedContainer*>(*section);
    return properties ? properties->FindVariant(kKey) : nullptr;
}

// Linux XP2 RVA 0x2b52f60
const PropertyValue& Manager::GetProperty(PlayerTypes ePlayer, PropertyKey kKey) const {
    const PropertyValue* value = FindProperty(ePlayer, kKey);
    return value ? *value : ms_kEmptyValue;
}

// Linux XP2 RVA 0x2b52f80
const PropertyValue& Manager::GetProperty(PlayerTypes ePlayer, PropertyKey kSection,
                                           PropertyKey kKey) const {
    const PropertyValue* value = FindProperty(ePlayer, kSection, kKey);
    return value ? *value : ms_kEmptyValue;
}

// Linux XP2 RVA 0x2b52fa0
const PropertyValue& Manager::GetDefaultProperty(PropertyKey kKey) const {
    const PropertyValue* value = FindDefaultProperty(kKey);
    return value ? *value : ms_kEmptyValue;
}

// Linux XP2 RVA 0x2b52fc0
const PropertyValue& Manager::GetDefaultProperty(PropertyKey kSection, PropertyKey kKey) const {
    const PropertyValue* value = FindDefaultProperty(kSection, kKey);
    return value ? *value : ms_kEmptyValue;
}

// Linux XP2 RVA 0x2b52ff0
uint Manager::RegisterComponent(const char* pszComponentName, CreateComponentFunc kFunc) {
    if (pszComponentName) {
        uint uiComponentID = Utilities::MakeHash(pszComponentName);
        auto itr = m_kPlayerComponentRegistry.begin();
        uint uiIndex = 0;
        for (; itr != m_kPlayerComponentRegistry.end(); ++itr, ++uiIndex) {
            if (itr->m_uiID == uiComponentID) break;
        }
        if (itr != m_kPlayerComponentRegistry.end()) {
            itr->m_uiID = uiComponentID;
            itr->m_szID = pszComponentName;
            itr->m_kCreator = kFunc;
            return uiIndex;
        }
        PlayerComponentEntry entry;
        entry.m_uiID = uiComponentID;
        entry.m_szID = pszComponentName;
        entry.m_kCreator = kFunc;
        uiIndex = static_cast<uint>(m_kPlayerComponentRegistry.size());
        m_kPlayerComponentRegistry.push_back(std::move(entry));
        return uiIndex;
    }
    return static_cast<uint>(-1);
}

// Linux XP2 RVA 0x2b53120
uint Manager::RegisterAIComponent(const char* pszComponentName, CreateAIComponentFunc kFunc) {
    if (pszComponentName) {
        uint uiComponentID = Utilities::MakeHash(pszComponentName);
        auto itr = m_kAIPlayerComponentRegistry.begin();
        uint uiIndex = 0;
        for (; itr != m_kAIPlayerComponentRegistry.end(); ++itr, ++uiIndex) {
            if (itr->m_uiID == uiComponentID) break;
        }
        if (itr != m_kAIPlayerComponentRegistry.end()) {
            itr->m_uiID = uiComponentID;
            itr->m_szID = pszComponentName;
            itr->m_kCreator = kFunc;
            return uiIndex;
        }
        AIPlayerComponentEntry entry;
        entry.m_uiID = uiComponentID;
        entry.m_szID = pszComponentName;
        entry.m_kCreator = kFunc;
        uiIndex = static_cast<uint>(m_kAIPlayerComponentRegistry.size());
        m_kAIPlayerComponentRegistry.push_back(std::move(entry));
        return uiIndex;
    }
    return static_cast<uint>(-1);
}

Manager* Manager::ms_pkInstance;

// Linux XP2 RVA 0x2b51640
Manager::~Manager() {
    if (ms_pkInstance == this) ms_pkInstance = nullptr;
}

// Linux XP2 RVA 0x2b52940
const List * Manager::GetTeamPlayers(TeamTypes eTeam) const {
    const auto it = m_aTeamPlayersMap.find(eTeam);
    if (it != m_aTeamPlayersMap.end()) return &it->second;
    return nullptr;
}

// Linux XP2 RVA 0x2b529b0
TeamTypes Manager::GetListTeamID(const List * teamMembers) const {
    return teamMembers && !teamMembers->empty() ? teamMembers->front()->GetTeam() : TeamTypes(-1);
}

// Linux XP2 RVA 0x2b52c80
bool Manager::SetLocalPlayerTo(PlayerTypes ePlayer) {
    SetLocalPlayerAndObserver(ePlayer, m_eLocalObserver, false);
    return true;
}

// Linux XP2 RVA 0x2b52d60
void Manager::InitializeLocalPlayer(PlayerTypes ePlayer) {
    m_eLocalPlayer = ePlayer;
    m_eLocalObserver = ePlayer == PlayerTypes::NO_PLAYER ? PlayerTypes::OBSERVER_ID : ePlayer;
}

// Linux XP2 RVA 0x2b52d90
PlayerTypes Manager::GetFirstTurnActiveHuman() const {
    for (const auto* player : Context::Globals::GetPlayerManager().GetAliveMajors()) {
        if (player->IsHuman() && player->IsTurnActive()) return player->GetID();
    }
    return PlayerTypes::NO_PLAYER;
}

// Linux XP2 RVA 0x2b52fe0
Manager::PropertyMap & Manager::EditDefaultProperties() {
    return m_kDefaultProperties;
}

// Linux XP2 RVA 0x2b53270
const Manager & Manager::Get() {
    return *ms_pkInstance;
}

// Linux XP2 RVA 0x2b53280
Manager & Manager::EditInstance() {
    return *ms_pkInstance;
}

// Linux XP2 RVA 0x2b53290
Manager & Manager::Edit() {
    return *ms_pkInstance;
}

// Linux XP2 RVA 0x2b532a0
bool Manager::HasInstance() {
    return ms_pkInstance != nullptr;
}

// Linux XP2 RVA 0x2b532b0
void Manager::SetInstance(Manager * pkInstance) {
    if (ms_pkInstance == pkInstance) return;
    delete ms_pkInstance;
    ms_pkInstance = pkInstance;
}

// Linux XP2 RVA 0x2b52740
bool Manager::IsAlive(PlayerTypes ePlayer) const {
    if (IsValid(ePlayer)) return GetPlayer(ePlayer).IsAlive();
    return false;
}

// Linux XP2 RVA 0x2b52780
bool Manager::WasEverAlive(PlayerTypes ePlayer) const {
    if (IsValid(ePlayer)) return GetPlayer(ePlayer).WasEverAlive();
    return false;
}

// Linux XP2 RVA 0x2b527c0
bool Manager::IsBarbarian(PlayerTypes ePlayer) const {
    if (IsValid(ePlayer)) return GetPlayer(ePlayer).IsBarbarian();
    return false;
}

// Linux XP2 RVA 0x2b52840
bool Manager::IsMajor(PlayerTypes ePlayer) const {
    if (IsValid(ePlayer)) return GetPlayer(ePlayer).IsMajor();
    return false;
}

// Linux XP2 RVA 0x2b52880
bool Manager::IsMinor(PlayerTypes ePlayer) const {
    if (IsValid(ePlayer)) return GetPlayer(ePlayer).IsMinor();
    return false;
}

// Linux XP2 RVA 0x2b528c0
bool Manager::IsHuman(PlayerTypes ePlayer) const {
    if (IsValid(ePlayer)) return GetPlayer(ePlayer).IsHuman();
    return false;
}

// Linux XP2 RVA 0x2b52900
bool Manager::IsAI(PlayerTypes ePlayer) const {
    if (IsValid(ePlayer)) return GetPlayer(ePlayer).IsAI();
    return false;
}

} // namespace GameCore::Player

#ifdef _MSC_VER

namespace GameCore::Player {

const PropertyValue ms_kEmptyValue{};

} // namespace GameCore::Player
#endif

namespace GameCore::Player {

// Linux XP2 RVA 0x2b52c60
bool Manager::SetLocalPlayerToObserver() {
    if (m_eLocalPlayer != PlayerTypes::NO_PLAYER) SetAsAI(m_eLocalPlayer);
    return true;
}

// Linux XP2 RVA 0x2b51f30
List & Manager::EditTeamPlayers(TeamTypes eTeam) {
    return m_aTeamPlayersMap[eTeam];
}

// Linux XP2 RVA 0x2b52800
bool Manager::IsFreeCities(PlayerTypes ePlayer) const {
    return IsValid(ePlayer) && GetPlayer(ePlayer).IsFreeCities();
}

// Linux XP2 RVA 0x2b529e0
Instance* Manager::GetScratchPlayer(bool bInitialize) {
    Instance* player = m_aIDToPlayer[static_cast<int>(PlayerTypes::SCRATCH_PLAYER)];
    if (!player || bInitialize) {
        InitializationParameters params;
        params.m_ePlayer = PlayerTypes::SCRATCH_PLAYER;
        params.m_bIsScratch = true;
        player = InitializePlayer(params);
    }
    return m_aIDToPlayer[static_cast<int>(PlayerTypes::SCRATCH_PLAYER)];
}

// Linux XP2 RVA 0x2b52e00
const char* Manager::GetCivilizationName(PlayerTypes ePlayer) const {
    if (IsValid(ePlayer)) {
        const auto& config = Context::Globals::GetContext()->GetConfiguration();
        const auto* civilization = Definitions::GetCivilizationDefinitions().Find(
            static_cast<uint>(config.GetPlayerConfiguration(static_cast<uint>(ePlayer)).GetCivilizationTypeID()));
        if (civilization) return civilization->GetTypeName();
    }
    return "Unknown Civ";
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2b53250
void GameCore::Player::Manager::CreateComponents() {}
