#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/Repository.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_Repository.parts/GameSummaryRepository.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Summary.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.h"
#include <deque>

namespace Serialization {

static const int CurrentVersion = 4;

// Linux XP2 RVA 0x2a1f610
OStream& operator<<(OStream& stream, const GameCore::GameSummary::Instance& value) {
    stream << CurrentVersion;
    stream << value.m_OldRepository;
    stream << value.m_Repository;
    return stream;
}

// Linux XP2 RVA 0x2a1f660
IStream& operator>>(IStream& stream, GameCore::GameSummary::Instance& value) {
    unsigned version;
    stream >> version;
    stream >> value.m_OldRepository;
    if (version >= 4) stream >> value.m_Repository;
    value.InternalUpdateDataSetReferences(false);
    return stream;
}

} // namespace Serialization

#include "Reconstruction/inc/c6elems.hpp"
#include "Reconstruction/src/MSVC2012.inl"
#include "Reconstruction/src/String/Base.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/MapAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BlackboardVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/CombatOrders.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAiAnalyzers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameEffectAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/GameRequirementAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategicRegions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamMovement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionBestOption.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/TradeItem.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledgeOpponent.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Ability.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/InstanceOwner.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/MemberDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsFinalDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/AttackType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/GameValues.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/PlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.parts/PlayerID.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Discussion.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress_Resolutions.parts/Resolution.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingGrantFortification.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Action.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstanceProposal.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/InstanceState.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/NotificationData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/InstanceEstablished.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWonder.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributesWorking.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/InstanceDistrictValue.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Sparse_Plot_Vector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_StartRegion.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/IncursionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/TreasuryUnitMaintenance.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/ManagerAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/Quests_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Player.parts/PlayerNotifications.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/GameCore/Types/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/EnvironmentalResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WallAttack.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WMDBlastResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/DamageReduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ForceRetreat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperationEnd.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscape.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscaping.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/AiTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.parts/DataEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/BeliefAnalysisJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CityPlanner.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityPlotReservationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/CitySettleSiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CivicAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/CultureAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Culture_GreatWorks.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DealItemEval.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Espionage.parts/EspionageCityAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/ExplorationInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/GreatWorkCollectionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Homeland.parts/HomelandUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/Military.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Military.parts/MilitaryDefense.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/Move.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/OperationEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamDefinition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/TeamRequirement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/PlayerKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/PolicyAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Religious.parts/Religious.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/Research.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/ResolutionAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.parts/RockBandAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechAnalyzer.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Research.parts/TechTreeAnalysis.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/CityTradeConnection.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitEfficiencyInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.parts/UnitProduction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.parts/VictoryStrategy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/WarKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocationEvaluation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Dispatcher.parts/Entry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Visibility_Instance.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Player_Instance.inl"
#include "Civ6/Src/GameCore/Core/Cache/Cache_System_EventStream_IComponentManager.parts/EntryStatus.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Cache/Cache_Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CityIdentityPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/CityReligiousPressure.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/Core/Common/CityCommands/City_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/GreatWorkBuilding.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Diplomacy_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Item_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/ItemCreator.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PendingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/PlayerWorkingDeals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/DiplomacyDeals/Deal_Manager.parts/WorkingDeal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Manager.parts/PendingAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Session.inl"
#include "Civ6/Src/GameCore/XP2/Common/Diplomacy_Statement.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/DroughtID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/EmergencySignal.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Emergency_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Events.parts/CacheEventStreamID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/ArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Autoplay_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/PlayerAllowances.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/CivicNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/ClimateData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Storm.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Gossip_Occurrence.parts/Occurrence.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/RegistrationEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_NationalParks.parts/ParkData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.parts/SecretSociety.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP1/Game_SecretSocietyManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempVectorRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Reconstruction/auto/GameCore/Interfaces/IEngineUtility1.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/CircumCircleFuncPtr.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Region_Builder.parts/ContinentMarking.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.parts/RegionCell.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/IRiverDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_River_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/SparseComponentIDGridEntry.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Start_Positioner.parts/StartPosInfo.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataHandler.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/CoastalLowlandDataModel.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Terrain_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/NationalParkID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/PackedCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/ResultNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_TwoLayer.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.parts/WorkingNodeCacheData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/BuildingFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Congress.parts/Congress.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/CultureBombTrigger.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomaticModifierTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/FeatureUnlock.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/GreatPeoplePoints.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/GreatWorkObjectTourismModifier.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/HeroClaimData.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Player_Heroes.parts/Heroes.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Improvements.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/MessageData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Player_Reflection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/StormID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Edge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Route.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Unit_Manager.parts/MovementNode.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.parts/ArgumentDefinition.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentFunction.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.parts/IRequirementFactory.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierComparator.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfoArgument.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"

// (conversion instantiation removed)

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2a21ee0
Instance::Instance(GameCore::Game::Instance * pkParent)
    : m_pkParent(pkParent), m_bTransferredData(false) {}

} // namespace GameCore::GameSummary

#include "Civ6/Src/GameCore/Shared/GameSummary_DataProviders.h"
#include "Civ6/Src/GameCore/Shared/GameSummary_DataProviders.parts/Registry.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Map.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_VictoryManager.h"
#include "Reconstruction/src/GameCore/Interfaces/IEngineUtility1.hpp"
#include "Reconstruction/src/GameCore/Interfaces/IHallofFame1.hpp"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/FileSystem/Common/Path_Buffer.inl"

#include <chrono>
#include <ctime>
#include <map>
#include <string>
#include <tuple>

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2a1f6b0
void Instance::InternalUpdateDataSetReferences(bool bFullCreate) {
    using CollectionType = Shared::GameSummaryRepository::CollectionType;
    using DataSetMapType = std::map<std::uint64_t,
        std::tuple<DataSetType *, std::string, std::string, std::string, bool,
                   CollectionType>>;
    std::MSVC2012::hash<std::string> hasher;

    m_CultureDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalGoldDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalCitiesBuiltDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalDistrictsBuiltDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalWondersBuiltDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalBuildingsBuiltDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalCitiesCapturedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalCitiesLostDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalCitiesDestroyedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalWarsDeclaredDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalWarsAgainstPlayerDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalWarsWonDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalCombatsDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalUnitsDestroyedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalPlayerUnitsDestroyedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalReligionsFoundedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalPantheonsFoundedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_GreatPeopleEarnedDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_ScorePerTurnDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_SciencePerTurnDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_FaithPerTurnDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_EraScorePerTurnDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalGovernorsDataSet = Shared::GameSummaryRepository::InvalidDataSet;
    m_TotalGovernorTitlesDataSet = Shared::GameSummaryRepository::InvalidDataSet;

    DataSetMapType memberMap = {
        std::make_pair(hasher("REPLAYDATASET_CULTURE"),
            std::make_tuple(&m_CultureDataSet, "REPLAYDATASET_CULTURE",
                "LOC_HOF_GRAPH_PLAYER_CULTURE", "", true,
                CollectionType::DATA_TOTAL)),
        std::make_pair(hasher("REPLAYDATASET_TOTALGOLD"),
            std::make_tuple(&m_TotalGoldDataSet, "REPLAYDATASET_TOTALGOLD",
                "LOC_HOF_GRAPH_PLAYER_GOLD", "", true,
                CollectionType::DATA_TOTAL)),
        std::make_pair(hasher("REPLAYDATASET_TOTALCITIESBUILT"),
            std::make_tuple(&m_TotalCitiesBuiltDataSet, "REPLAYDATASET_TOTALCITIESBUILT",
                "LOC_HOF_GRAPH_PLAYER_CITIES_FOUNDED", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALDISTRICTSBUILT"),
            std::make_tuple(&m_TotalDistrictsBuiltDataSet, "REPLAYDATASET_TOTALDISTRICTSBUILT",
                "LOC_HOF_GRAPH_PLAYER_DISTRICTS", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALWONDERSBUILT"),
            std::make_tuple(&m_TotalWondersBuiltDataSet, "REPLAYDATASET_TOTALWONDERSBUILT",
                "LOC_HOF_GRAPH_PLAYER_WONDERS", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALBUILDINGSBUILT"),
            std::make_tuple(&m_TotalBuildingsBuiltDataSet, "REPLAYDATASET_TOTALBUILDINGSBUILT",
                "LOC_HOF_GRAPH_PLAYER_BUILDINGS", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALCITIESCAPTURED"),
            std::make_tuple(&m_TotalCitiesCapturedDataSet, "REPLAYDATASET_TOTALCITIESCAPTURED",
                "LOC_HOF_GRAPH_PLAYER_CITIES_CAPTURED", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALCITIESLOST"),
            std::make_tuple(&m_TotalCitiesLostDataSet, "REPLAYDATASET_TOTALCITIESLOST",
                "LOC_HOF_GRAPH_PLAYER_CITIES_LOST", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALCITIESDESTROYED"),
            std::make_tuple(&m_TotalCitiesDestroyedDataSet, "REPLAYDATASET_TOTALCITIESDESTROYED",
                "LOC_REPLAYDATASET_TOTALCITIESDESTROYED_NAME", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALWARSDECLARED"),
            std::make_tuple(&m_TotalWarsDeclaredDataSet, "REPLAYDATASET_TOTALWARSDECLARED",
                "LOC_HOF_GRAPH_PLAYER_WARS_DECLARED", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALWARSAGAINSTPLAYER"),
            std::make_tuple(&m_TotalWarsAgainstPlayerDataSet, "REPLAYDATASET_TOTALWARSAGAINSTPLAYER",
                "LOC_HOF_GRAPH_PLAYER_WARS_RECEIVED", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALWARSWON"),
            std::make_tuple(&m_TotalWarsWonDataSet, "REPLAYDATASET_TOTALWARSWON",
                "LOC_REPLAYDATASET_TOTALWARSWON_NAME", "", false,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALCOMBATS"),
            std::make_tuple(&m_TotalCombatsDataSet, "REPLAYDATASET_TOTALCOMBATS",
                "LOC_HOF_GRAPH_PLAYER_COMBATS", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALUNITSDESTROYED"),
            std::make_tuple(&m_TotalUnitsDestroyedDataSet, "REPLAYDATASET_TOTALUNITSDESTROYED",
                "LOC_HOF_GRAPH_PLAYER_UNITS_KILLED", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALPLAYERUNITSDESTROYED"),
            std::make_tuple(&m_TotalPlayerUnitsDestroyedDataSet, "REPLAYDATASET_TOTALPLAYERUNITSDESTROYED",
                "LOC_HOF_GRAPH_PLAYER_UNITS_LOST", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALRELIGIONSFOUNDED"),
            std::make_tuple(&m_TotalReligionsFoundedDataSet, "REPLAYDATASET_TOTALRELIGIONSFOUNDED",
                "LOC_REPLAYDATASET_TOTALRELIGIONSFOUNDED_NAME", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_TOTALPANTHEONSFOUNDED"),
            std::make_tuple(&m_TotalPantheonsFoundedDataSet, "REPLAYDATASET_TOTALPANTHEONSFOUNDED",
                "LOC_REPLAYDATASET_TOTALPANTHEONSFOUNDED_NAME", "", false,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_GREATPEOPLEEARNED"),
            std::make_tuple(&m_GreatPeopleEarnedDataSet, "REPLAYDATASET_GREATPEOPLEEARNED",
                "LOC_HOF_GRAPH_PLAYER_GREAT_PEOPLE", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_SCOREPERTURN"),
            std::make_tuple(&m_ScorePerTurnDataSet, "REPLAYDATASET_SCOREPERTURN",
                "LOC_HOF_GRAPH_PLAYER_SCORE", "", true,
                CollectionType::DATA_TOTAL)),
        std::make_pair(hasher("REPLAYDATASET_SCIENCEPERTURN"),
            std::make_tuple(&m_SciencePerTurnDataSet, "REPLAYDATASET_SCIENCEPERTURN",
                "LOC_HOF_GRAPH_PLAYER_SCIENCE", "", true,
                CollectionType::DATA_TOTAL)),
        std::make_pair(hasher("REPLAYDATASET_FAITHPERTURN"),
            std::make_tuple(&m_FaithPerTurnDataSet, "REPLAYDATASET_FAITHPERTURN",
                "LOC_HOF_GRAPH_PLAYER_FAITH", "", true,
                CollectionType::DATA_TOTAL)),
        std::make_pair(hasher("REPLAYDATASET_ERASCORE"),
            std::make_tuple(&m_EraScorePerTurnDataSet, "REPLAYDATASET_ERASCORE",
                "LOC_HOF_GRAPH_PLAYER_ERASCORE", "", true,
                CollectionType::DATA_TOTAL)),
        std::make_pair(hasher("REPLAYDATASET_GOVERNORS"),
            std::make_tuple(&m_TotalGovernorsDataSet, "REPLAYDATASET_GOVERNORS",
                "LOC_REPLAYDATASET_GOVERNORS_NAME", "", true,
                CollectionType::DATA_DELTA)),
        std::make_pair(hasher("REPLAYDATASET_GOVERNORTITLES"),
            std::make_tuple(&m_TotalGovernorTitlesDataSet, "REPLAYDATASET_GOVERNORTITLES",
                "LOC_REPLAYDATASET_GOVERNORTITLES_NAME", "", true,
                CollectionType::DATA_DELTA))
    };

    if (!bFullCreate) {
        uint dataSetLength = m_OldRepository.GetDataSetCount();
        for (uint dataSetIdx = 0; dataSetIdx < dataSetLength; ++dataSetIdx) {
            const char * dataSetName = m_OldRepository.GetDataSetName(dataSetIdx);
            auto findMember = memberMap.find(hasher(std::string(dataSetName)));
            if (findMember != memberMap.end()) {
                auto& setDetails = findMember->second;
                if (m_OldRepository.UpdateDataSetDisplayInfo(
                        dataSetIdx, std::get<2>(setDetails),
                        std::get<3>(setDetails), std::get<4>(setDetails),
                        std::get<5>(setDetails)))
                    *std::get<0>(setDetails) = dataSetIdx;
            }
        }
    }

    for (auto createSet : memberMap) {
        auto& setDetails = createSet.second;
        if (*std::get<0>(setDetails) == Shared::GameSummaryRepository::InvalidDataSet)
            *std::get<0>(setDetails) = m_OldRepository.AddDataSet(
                std::get<1>(setDetails), std::get<2>(setDetails),
                std::get<3>(setDetails), std::get<4>(setDetails),
                std::get<5>(setDetails));
    }
}

// Linux XP2 RVA 0x2a21f40
void Instance::Initialize() {
    if (!m_pkParent) return;
    m_bTransferredData = false;

    // Linux XP2 RVA 0x2a24b00
    Listen(m_pkParent->GetSignals().PlayerDefeated.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::DefeatTypes) {
            if (GameCore::Game::Autoplay::Manager::IsActive()) return;
            if (GameCore::Context::Globals::GetConfiguration()->GetGameMode()
                == GameCore::Configuration::GameModeTypes::HOTSEAT) {
                const auto& aliveMajors = m_pkParent->GetPlayerManager().GetAliveMajors();
                for (auto* const& aliveMajor : aliveMajors) {
                    if (aliveMajor && aliveMajor->GetID() != player
                        && aliveMajor->IsHuman() && aliveMajor->IsAlive()) return;
                }
            } else if (m_pkParent->GetLocalPlayer() != player) {
                return;
            }
            TransferDataToHallofFame();
        }));
    Listen(m_pkParent->GetSignals().TeamVictorious.Subscribe(
        [this](GameCore::TeamTypes, GameCore::VictoryTypes) {
            if (!GameCore::Game::Autoplay::Manager::IsActive())
                TransferDataToHallofFame();
        }));
    Listen(m_pkParent->GetSignals().OnGameTurnStarted.Subscribe(
        [this](uint turn) { GatherPerTurnStatistics(turn); }));
    Listen(m_pkParent->GetSignals().OnCityBuilt.Subscribe(
        [this](GameCore::City::Instance * city, bool) { OnCityBuilt(city); }));
    Listen(m_pkParent->GetSignals().OnBuildingConstructed.Subscribe(
        [this](GameCore::City::Instance * city, GameCore::BuildingTypes building,
               int plot, bool originalConstruction) {
            OnBuildingConstructed(city, building, plot, originalConstruction);
        }));
    Listen(m_pkParent->GetSignals().OnDistrictConstructed.Subscribe(
        [this](GameCore::District::Instance * district, bool) {
            OnDistrictConstructed(district);
        }));
    Listen(m_pkParent->GetSignals().OnCityConquered.Subscribe(
        [this](GameCore::PlayerTypes player, const GameCore::City::Instance * city) {
            OnCityConquered(player, city);
        }));
    Listen(m_pkParent->GetSignals().OnCityLiberated.Subscribe(
        [this](GameCore::PlayerTypes player, const GameCore::City::Instance * city) {
            OnCityLiberated(player, city);
        }));
    Listen(m_pkParent->GetSignals().OnCityRazed.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::City::Instance * city) {
            OnCityRazed(player, city);
        }));
    Listen(m_pkParent->GetSignals().OnWarDeclared.Subscribe(
        [this](GameCore::Player::Instance * attacker, GameCore::Player::Instance * defender,
               GameCore::WarTypes warType, bool) {
            OnWarDeclared(attacker, defender, warType);
        }));
    Listen(m_pkParent->GetSignals().OnCombatOccurred.Subscribe(
        [this](const GameCore::Combat::Results& result) { OnCombatOccurred(result); }));
    Listen(m_pkParent->GetSignals().OnReligionFounded.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::ReligionTypes religion) {
            OnReligionFounded(player, religion);
        }));
    Listen(m_pkParent->GetSignals().OnPantheonFounded.Subscribe(
        [this](GameCore::PlayerTypes player, GameCore::BeliefTypes belief) {
            OnPantheonFounded(player, belief);
        }));
    Listen(m_pkParent->GetSignals().OnGreatPersonCreated.Subscribe(
        [this](GameCore::Unit::Instance * unit,
               GameCore::GreatPersonIndividualTypes individual,
               GameCore::YieldTypes, int) {
            OnGreatPersonCreated(unit, individual);
        }));
    Listen(m_pkParent->GetSignals().OnCityRenamed.Subscribe(
        [this](const GameCore::City::Instance& city) { OnCityNameChanged(city); }));
    Listen(m_pkParent->GetSignals().OnGovernorAppointed.Subscribe(
        [this](const GameCore::Governor::Instance * governor) {
            OnGovernorAppointed(governor);
        }));
    Listen(m_pkParent->GetSignals().OnGovernorPromoted.Subscribe(
        [this](const GameCore::Governor::Instance * governor,
               GameCore::GovernorPromotionTypes promotion) {
            OnGovernorPromoted(governor, promotion);
        }));

    InternalUpdateDataSetReferences(true);
    auto& types = Registry<IDataProvider>::GetTypes();
    for (auto& type : types) type->Initialize(this);
}

// Linux XP2 RVA 0x2a22ae0
void Instance::InitializeExistingGame() {
    const auto eLocalPlayer = m_pkParent->GetLocalPlayer();
    if (eLocalPlayer == PlayerTypes::NO_PLAYER) return;
    if (!Context::Globals::GetConfiguration()->IsPlayByCloud()) return;

    const Player::Manager& players = m_pkParent->GetPlayerManager();
    const auto& player = players.GetPlayer(eLocalPlayer);
    bool bAlive = true;
    if (player.IsParticipant() && player.WasEverAlive()) bAlive = player.IsAlive();
    if (bAlive && m_pkParent->GetVictoryManager().GetWinningTeam() == TeamTypes::NO_TEAM) return;
    TransferDataToHallofFame();
}

// Linux XP2 RVA 0x2a22b70
void Instance::TransferDataToHallofFame() {
    if (m_bTransferredData) return;

    auto& types = Registry<IDataProvider>::GetTypes();
    for (auto& type : types) type->ProvideData();
    m_bTransferredData = true;

    auto* pEngine = Context::Globals::GetEngineUtility();
    if (!pEngine) return;
    auto* pHallofFame = pEngine->GetHallofFame();
    if (!pHallofFame) return;
    const auto* pConfiguration = Context::Globals::GetConfiguration();
    if (!pConfiguration) return;

    const std::time_t uiTime = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    const auto eGameMode = pConfiguration->GetGameMode();
    const auto eWinner = m_pkParent->GetVictoryManager().GetWinningTeam();
    const auto eVictory = m_pkParent->GetVictoryManager().GetWinningVictoryType();
    const uint uiStartTurn = m_pkParent->GetGameStartTurn();
    const uint uiCurrentTurn = m_pkParent->GetCurrentGameTurn();
    const auto eGameSpeed = pConfiguration->GetGameSpeedType();
    const auto eStartEra = pConfiguration->GetStartEra();
    const auto eMapSize = pConfiguration->GetMapConfiguration().GetMapSize();
    const char* szRuleset = pConfiguration->GetRuleSet();
    const char* szStartEra = Types::GetName(eStartEra);
    const char* szGameSpeed = Types::GetName(eGameSpeed);
    const char* szMapSize = Types::GetName(eMapSize);
    const char* szVictory = eVictory != VictoryTypes::NO_VICTORY ? Types::GetName(eVictory) : nullptr;

    ::Path::FixedBuffer szMapPath;
    pConfiguration->GetMapConfiguration().GetScript(szMapPath.GetBufferWriter(), szMapPath.GetBufferSize());
    ::String::Buffer<260, ::String::Encoding::UTF8> szMap;
    szMap.TranslateFrom<::String::Encoding::WIDE_CHAR>(szMapPath.c_str());

    if (!pHallofFame->BeginGameTransfer(szRuleset)) return;

    pHallofFame->SetRulesetType(szRuleset, szStartEra, "KIND_ERA", Types::GetDisplayName(eStartEra), nullptr);
    pHallofFame->SetRulesetType(szRuleset, szGameSpeed, "KIND_GAMESPEED", Types::GetDisplayName(eGameSpeed), nullptr);
    pHallofFame->SetRulesetType(szRuleset, szMapSize, "KIND_MAPSIZE", Types::GetDisplayName(eMapSize), nullptr);
    if (eVictory != VictoryTypes::NO_VICTORY)
        pHallofFame->SetRulesetType(szRuleset, szVictory, "KIND_VICTORY", Types::GetDisplayName(eVictory), nullptr);

    const int iTurnCount = uiCurrentTurn - uiStartTurn;
    const int iGame = pHallofFame->CreateGame(szRuleset, int(eGameMode), iTurnCount, szGameSpeed,
        szMapSize, szMap.c_str(), szStartEra, uiStartTurn, int(eWinner), szVictory, uiTime);
    if (iGame != 0) {
        // Linux XP2 RVA 0x2a23e30
        const auto NullIfEmpty = [](const std::string& text) -> const char* {
            return text.empty() ? nullptr : text.c_str();
        };

        using IdMap = std::MSVC2012::unordered_map<int, int, std::MSVC2012::hash<int>, std::equal_to<int>,
            std::allocator<std::pair<const int, int>>>;
        IdMap objectIds;
        IdMap playerIds;

        for (auto* const& pPlayer : m_pkParent->GetPlayerManager().GetWasEverAlive()) {
            if (pPlayer->IsScratch() || pPlayer->IsBarbarian() || pPlayer->IsObserver()) continue;

            const auto& playerConfiguration = pPlayer->GetConfiguration();
            const auto eDifficulty = playerConfiguration.GetHandicapTypeID();
            const char* szDifficulty = Types::GetName(eDifficulty);
            const bool bIsLocal = m_pkParent->GetLocalPlayer() == pPlayer->GetID();
            pHallofFame->SetRulesetType(szRuleset, szDifficulty, "KIND_DIFFICULTY", Types::GetDisplayName(eDifficulty), nullptr);

            int iPlayerObject = pHallofFame->CreateObject(iGame, 0, "Player", nullptr, -1, nullptr, nullptr);
            playerIds.emplace(int(pPlayer->GetID()), iPlayerObject);

            Localization::String playerName = Localization::Lookup(playerConfiguration.GetPlayerName());
            Localization::String civilizationName = Localization::Lookup(playerConfiguration.GetCivilizationShortDescription());
            pHallofFame->CreatePlayer(iPlayerObject, bIsLocal, pPlayer->IsAI(), pPlayer->IsMajor(),
                playerConfiguration.GetLeaderTypeName(false), playerName.toUTF8(),
                playerConfiguration.GetCivilizationTypeName(false), civilizationName.toUTF8(),
                szDifficulty, pPlayer->GetScore(), int(pPlayer->GetID()), int(pPlayer->GetTeam()));
        }

        {
            auto objects = m_Repository.GetObjects();
            for (const auto& object : objects) {
                if (object.ComponentId.GetType() != Player::ComponentID::PLAYER
                    && object.OwnerPlayer != PlayerTypes::NO_PLAYER) {
                    bool bHasOwner = false;
                    int iOwnerObject = 0;
                    const auto owner = playerIds.find(int(object.OwnerPlayer));
                    if (owner != playerIds.end()) {
                        iOwnerObject = owner->second;
                        bHasOwner = true;
                    }

                    std::string name;
                    if (!object.Name.empty()) name = object.Name.c_str();
                    ResolveObjectName(object, name);
                    if (!name.empty()) name = Localization::Lookup(name.c_str()).toUTF8();

                    if (bHasOwner) {
                        int iObject = pHallofFame->CreateObject(iGame, iOwnerObject, object.Type.c_str(),
                            NullIfEmpty(name), object.PlotIndex, object.ExtraData.c_str(), object.Icon.c_str());
                        objectIds.emplace(object.Id, iObject);
                    }
                } else {
                    const auto player = playerIds.find(int(object.ComponentId.GetOwner()));
                    if (player != playerIds.end()) objectIds.emplace(object.Id, player->second);
                }
            }
        }

        {
            auto rulesetTypes = m_Repository.GetRulesetTypes();
            for (const auto& type : rulesetTypes) {
                Localization::String name = Localization::Lookup(type.Name.c_str());
                pHallofFame->SetRulesetType(szRuleset, type.Type.c_str(), type.Kind.c_str(), name.toUTF8(), type.Icon.c_str());
            }
        }

        {
            auto dataPoints = m_Repository.GetDataPoints();
            for (const auto& entry : dataPoints) {
                if (!entry.IsValid()) continue;
                const auto& point = entry.Get();

                int iValueObject = 0;
                if (point.ValueObjectId != Object::InvalidId) {
                    const auto object = objectIds.find(point.ValueObjectId);
                    if (object == objectIds.end()) continue;
                    iValueObject = object->second;
                }

                const auto& value = point.ValueNumeric;
                if (point.ObjectId == Object::InvalidId) {
                    pHallofFame->SetGameDataPoint(point.Id.c_str(), iGame, point.ValueType.c_str(), iValueObject,
                        point.ValueString.c_str(), value.IsValid() ? value.Get() : 0, value.IsValid());
                } else {
                    const auto object = objectIds.find(point.ObjectId);
                    if (object == objectIds.end()) continue;
                    const int iObject = object->second;
                    pHallofFame->SetObjectDataPoint(point.Id.c_str(), iObject, point.ValueType.c_str(), iValueObject,
                        point.ValueString.c_str(), value.IsValid() ? value.Get() : 0, value.IsValid());
                }
            }
        }

        {
            auto dataSets = m_Repository.GetDataSets();
            for (const auto& entry : dataSets) {
                if (!entry.IsValid()) continue;
                const auto& dataSet = entry.Get();

                int iDataset;
                if (dataSet.ObjectId != Object::InvalidId) {
                    const auto object = objectIds.find(dataSet.ObjectId);
                    if (object == objectIds.end()) continue;
                    const int iObject = object->second;
                    iDataset = pHallofFame->CreateObjectDataset(dataSet.Id.c_str(), iObject, dataSet.Type.c_str());
                } else {
                    iDataset = pHallofFame->CreateGameDataset(dataSet.Id.c_str(), iGame, dataSet.Type.c_str());
                }

                if (iDataset != 0) {
                    for (const auto& value : dataSet.Values) {
                        const int x = value.first;
                        const int y = value.second;
                        pHallofFame->SetDatasetValue(iDataset, x, y);
                    }
                }
            }
        }
    }
    pHallofFame->FinishedGameTransfer();
}

// Linux XP2 RVA 0x2a23da0
void Instance::ResolveObjectName(const GameCore::GameSummary::Object & object, std::string & name) {
    if (!object.Type.matches("City")) return;
    const auto eOwner = object.OwnerPlayer;
    const Player::ComponentID cityId = object.ComponentId;
    const auto* pCity = Context::Globals::GetPlayer(eOwner).GetCities().Find(cityId.GetID());
    if (pCity && pCity->GetName()) name = pCity->GetName();
}

// Linux XP2 RVA 0x2a23e90
void Instance::GatherPerTurnStatistics(uint turn) {
    if (!m_pkParent) return;
    for (auto* const& pPlayer : m_pkParent->GetPlayerManager().GetAlive()) {
        if (pPlayer && pPlayer->IsAlive() && !pPlayer->IsBarbarian())
            GatherPerTurnPlayerStatistics(turn, *pPlayer);
    }
}

// Linux XP2 RVA 0x2a23f30
void Instance::GatherPerTurnPlayerStatistics(uint turn, const GameCore::Player::Instance & player) {
    const auto ePlayer = player.GetID();
    const FixedPoint xGold = player.GetTreasury().GetGoldBalance();
    const FixedPoint xCulture = player.GetCulture().GetCultureYield();
    const FixedPoint xScience = player.GetTechs().GetScienceYield();
    const FixedPoint xFaith = player.GetReligion().GetFaithYield();
    const int iScore = player.GetScore();
    const int iEraScore = Game::Eras::Get().GetPlayerCurrentScore(ePlayer);

    m_OldRepository.SetDataSetValue(m_TotalGoldDataSet, uint(ePlayer), turn, xGold);
    m_OldRepository.SetDataSetValue(m_CultureDataSet, uint(ePlayer), turn, xCulture);
    m_OldRepository.SetDataSetValue(m_SciencePerTurnDataSet, uint(ePlayer), turn, xScience);
    m_OldRepository.SetDataSetValue(m_FaithPerTurnDataSet, uint(ePlayer), turn, xFaith);
    m_OldRepository.SetDataSetValue(m_ScorePerTurnDataSet, uint(ePlayer), turn, iScore);
    m_OldRepository.SetDataSetValue(m_EraScorePerTurnDataSet, uint(ePlayer), turn, iEraScore);
}

// Linux XP2 RVA 0x2a24160
void Instance::OnBuildingConstructed(GameCore::City::Instance * city, GameCore::BuildingTypes constructedBuilding, int plotIndex, bool originalConstruction) {
    if (!m_pkParent || !city || !originalConstruction) return;
    const uint turn = m_pkParent->GetCurrentGameTurn();
    m_OldRepository.AddValueToDataSet(m_TotalBuildingsBuiltDataSet, uint(city->GetOwner()), turn, 1);
    if (Definitions::GetBuildingDefinitions().At(uint(constructedBuilding))->IsIsWonder())
        m_OldRepository.AddValueToDataSet(m_TotalWondersBuiltDataSet, uint(city->GetOwner()), turn, 1);
}

// Linux XP2 RVA 0x2a24240
void Instance::OnDistrictConstructed(GameCore::District::Instance * district) {
    if (m_pkParent && district && district->IsSpecialty())
        m_OldRepository.AddValueToDataSet(m_TotalDistrictsBuiltDataSet, uint(district->GetOwner()), m_pkParent->GetCurrentGameTurn(), 1);
}

// Linux XP2 RVA 0x2a242c0
void Instance::OnCityConquered(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city) {
    if (!m_pkParent || !city) return;
    const uint turn = m_pkParent->GetCurrentGameTurn();
    m_OldRepository.AddValueToDataSet(m_TotalCitiesCapturedDataSet, uint(city->GetOwner()), turn, 1);
    m_OldRepository.AddValueToDataSet(m_TotalCitiesLostDataSet, uint(previousOwner), turn, 1);
}

// Linux XP2 RVA 0x2a24440
void Instance::OnWarDeclared(GameCore::Player::Instance * attacker, GameCore::Player::Instance * defender, GameCore::WarTypes warType) {
    if (!m_pkParent) return;
    if (attacker)
        m_OldRepository.AddValueToDataSet(m_TotalWarsDeclaredDataSet, uint(attacker->GetID()), m_pkParent->GetCurrentGameTurn(), 1);
    if (defender)
        m_OldRepository.AddValueToDataSet(m_TotalWarsAgainstPlayerDataSet, uint(defender->GetID()), m_pkParent->GetCurrentGameTurn(), 1);
}

// Linux XP2 RVA 0x2a24510
void Instance::OnCombatOccurred(const GameCore::Combat::Results & combatResult) {
    if (!m_pkParent) return;
    const uint turn = m_pkParent->GetCurrentGameTurn();
    const auto* pAttacker = combatResult.GetUnit(Combat::MEMBER_ATTACKER);
    const auto* pDefender = combatResult.GetUnit(Combat::MEMBER_DEFENDER);

    if (const auto* pMember = combatResult.GetCombatMember(Combat::MEMBER_ATTACKER))
        m_OldRepository.AddValueToDataSet(m_TotalCombatsDataSet, uint(pMember->GetPlayer()), turn, 1);
    if (const auto* pMember = combatResult.GetCombatMember(Combat::MEMBER_DEFENDER))
        m_OldRepository.AddValueToDataSet(m_TotalCombatsDataSet, uint(pMember->GetPlayer()), turn, 1);

    if (!pAttacker || !pDefender) return;
    if (pAttacker->IsDead()) {
        m_OldRepository.AddValueToDataSet(m_TotalUnitsDestroyedDataSet, uint(pDefender->GetOwner()), turn, 1);
        m_OldRepository.AddValueToDataSet(m_TotalPlayerUnitsDestroyedDataSet, uint(pAttacker->GetOwner()), turn, 1);
    }
    if (pDefender->IsDead()) {
        m_OldRepository.AddValueToDataSet(m_TotalUnitsDestroyedDataSet, uint(pAttacker->GetOwner()), turn, 1);
        m_OldRepository.AddValueToDataSet(m_TotalPlayerUnitsDestroyedDataSet, uint(pDefender->GetOwner()), turn, 1);
    }
}

// The new name goes into a copy of the list, so it is lost.
// Linux XP2 RVA 0x2a24850
void Instance::OnCityNameChanged(const GameCore::City::Instance & city) {
    auto objects = m_Repository.GetObjects();
    for (auto& object : objects) {
        if (object.Type.matches("City") && object.ComponentId == city.GetComponentID())
            object.Name = m_Repository.PoolString(city.GetName());
    }
}

// Linux XP2 RVA 0x2a23a70
void Instance::Uninitialize() {
    auto& types = Registry<IDataProvider>::GetTypes();
    for (auto& type : types) type->Shutdown();
    for (auto& handle : m_SignalHandles) handle.Unsubscribe();
    m_OldRepository.ClearDataSets();
}

// Linux XP2 RVA 0x2a23e70
GameCore::FixedPoint Instance::SumTurnDataForPlayer(GameCore::PlayerTypes player, uint turn, GameCore::GameSummary::DataSetType dataSet) const {
    return m_OldRepository.SumTurnDataForPlayer(dataSet, unsigned(player), turn);
}

} // namespace GameCore::GameSummary

#ifdef _MSC_VER
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/String/Base.inl"

namespace GameCore::GameSummary {

int Instance::GetPlayerObjectId(PlayerTypes player) {
    const Player::ComponentID component(player, 0, Player::ComponentID::PLAYER);
    const auto id = m_Repository.FindObjectId("Player", PlayerTypes(-1), nullptr, component, -1, nullptr);
    if (id) return id;
    return m_Repository.CreateObject("Player", PlayerTypes(-1), nullptr, component, -1, nullptr, nullptr);
}

int Instance::GetCityObjectId(const City::Instance& city) {
    const auto component = city.GetComponentID();
    const auto id = m_Repository.FindFirstObjectId("City", city.GetOwner(), component, nullptr);
    if (id) return id;
    GetPlayerObjectId(city.GetOwner());
    return m_Repository.CreateObject("City", city.GetOwner(), city.GetName(), component,
                                     city.GetPlot()->GetIndex(), nullptr, nullptr);
}

int Instance::GetReligionObjectId(ReligionTypes type) {
    if (!Context::Globals::GetGame()) return 0;
    const auto* religion = Game::Religion::Get().GetReligion(type);
    if (!religion) return 0;
    const auto owner = religion->m_eFounder;
    const Player::ComponentID component(owner, static_cast<uint>(type), Player::ComponentID::GAME_RELIGION);
    const auto id = m_Repository.FindFirstObjectId("Religion", owner, component, nullptr);
    if (id) return id;
    GetPlayerObjectId(owner);
    return m_Repository.CreateObject("Religion", owner, religion->GetName().c_str(), component, -1, nullptr, nullptr);
}

} // namespace GameCore::GameSummary
#endif

using SummaryList = std::deque<GameCore::GameSummary::Object>;

// Linux XP2 RVA 0x2a25ac0
template std::deque<GameCore::GameSummary::Object>::deque(const SummaryList&);

namespace GameCore::GameSummary {

// Linux XP2 RVA 0x2a22890
void Instance::Listen(GameCore::Message::Handle handle) {
    m_SignalHandles.push_back(std::move(handle));
}

// Linux XP2 RVA 0x2a240e0
void Instance::OnCityBuilt(GameCore::City::Instance * city) {
    const uint turn = m_pkParent->GetCurrentGameTurn();
    if (m_pkParent && city && turn == city->GetTurnCityFounded())
        m_OldRepository.AddValueToDataSet(m_TotalCitiesBuiltDataSet, uint(city->GetOwner()), turn, 1);
}

// Linux XP2 RVA 0x2a24360
void Instance::OnCityLiberated(GameCore::PlayerTypes liberator, const GameCore::City::Instance * city) {
    if (m_pkParent && city)
        m_OldRepository.AddValueToDataSet(m_TotalCitiesLostDataSet, uint(city->GetOwner()), m_pkParent->GetCurrentGameTurn(), -1);
}

// Linux XP2 RVA 0x2a243d0
void Instance::OnCityRazed(GameCore::PlayerTypes previousOwner, const GameCore::City::Instance * city) {
    if (m_pkParent && city)
        m_OldRepository.AddValueToDataSet(m_TotalCitiesDestroyedDataSet, uint(previousOwner), m_pkParent->GetCurrentGameTurn(), 1);
}

// Linux XP2 RVA 0x2a24720
void Instance::OnReligionFounded(GameCore::PlayerTypes player, GameCore::ReligionTypes religionType) {
    if (m_pkParent)
        m_OldRepository.AddValueToDataSet(m_TotalReligionsFoundedDataSet, uint(player), m_pkParent->GetCurrentGameTurn(), 1);
}

// Linux XP2 RVA 0x2a24780
void Instance::OnPantheonFounded(GameCore::PlayerTypes player, GameCore::BeliefTypes belief) {
    if (m_pkParent)
        m_OldRepository.AddValueToDataSet(m_TotalPantheonsFoundedDataSet, uint(player), m_pkParent->GetCurrentGameTurn(), 1);
}

// Linux XP2 RVA 0x2a247e0
void Instance::OnGreatPersonCreated(GameCore::Unit::Instance * greatPerson, GameCore::GreatPersonIndividualTypes individualType) {
    if (m_pkParent && greatPerson)
        m_OldRepository.AddValueToDataSet(m_GreatPeopleEarnedDataSet, uint(greatPerson->GetOwner()), m_pkParent->GetCurrentGameTurn(), 1);
}

// Linux XP2 RVA 0x2a24950
void Instance::OnGovernorAppointed(const GameCore::Governor::Instance * governor) {
    if (m_pkParent && governor)
        m_OldRepository.AddValueToDataSet(m_TotalGovernorsDataSet, uint(governor->GetOwner()), m_pkParent->GetCurrentGameTurn(), 1);
}

// Linux XP2 RVA 0x2a249c0
void Instance::OnGovernorPromoted(const GameCore::Governor::Instance * governor, GameCore::GovernorPromotionTypes ePromotion) {
    if (m_pkParent && governor)
        m_OldRepository.AddValueToDataSet(m_TotalGovernorTitlesDataSet, uint(governor->GetOwner()), m_pkParent->GetCurrentGameTurn(), 1);
}

} // namespace GameCore::GameSummary
