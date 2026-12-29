#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Tree.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 6;

// Linux XP2 RVA 0x2b89f90
OStream& operator<<(OStream& stream, const GameCore::Player::Techs& value) {
    stream << CurrentVersion;
    stream << value.m_kResearchQueue;
    stream << value.m_xResearchOverflow;
    stream << value.m_xScienceRateChange;
    stream << value.m_iModifiedBoost;
    WriteIndexHashArray(stream, &value.m_abHasTech.get().front(),
                        GameCore::Definitions::GetTechnologyDefinitions());
    WriteIndexHashArray(stream, &value.m_abBoostTriggered.get().front(),
                        GameCore::Definitions::GetTechnologyDefinitions());
    WriteIndexHashArray(stream, &value.m_axResearchProgress.get().front(),
                        GameCore::Definitions::GetTechnologyDefinitions());
    stream << value.m_iNumRandomTechBoostsOnNewEra;
    stream << value.m_iNumTechsRepeated;
    stream << value.m_iFreeTechBoostWonderEra;
    return stream;
}

// Linux XP2 RVA 0x2b8a090
IStream& operator>>(IStream& stream, GameCore::Player::Techs& value) {
    int version;
    stream >> version;
    value.Reset();
    stream >> value.m_kResearchQueue;
    stream >> value.m_xResearchOverflow;
    stream >> value.m_xScienceRateChange;
    ReadVersioned(stream, value.m_iModifiedBoost.edit(), version, 3, 0);
    ReadIndexHashArray(stream, &value.m_abHasTech.edit().front(),
                       GameCore::Definitions::GetTechnologyDefinitions());
    ReadIndexHashArray(stream, &value.m_abBoostTriggered.edit().front(),
                       GameCore::Definitions::GetTechnologyDefinitions());
    ReadIndexHashArray(stream, &value.m_axResearchProgress.edit().front(),
                       GameCore::Definitions::GetTechnologyDefinitions());
    ReadVersioned(stream, value.m_iNumRandomTechBoostsOnNewEra.edit(), version, 2, 0);
    if (version <= 4) {
        GameCore::Player::TreeManagement treeManagement;
        stream >> treeManagement;
    }
    ReadVersioned(stream, value.m_iNumTechsRepeated.edit(), version, 4, 0);
    ReadVersioned(stream, value.m_iFreeTechBoostWonderEra.edit(), version, 6, 0);
    return stream;
}

} // namespace Serialization

#include "Reconstruction/src/GameCore/Player/ResearchedTechs.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttributeModifier.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Reconstruction/src/GameCore/Definition/GrievanceEra.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/EraReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/ImprovementTourismSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/ImprovementTourismPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectSpaceRace.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/ProjectTypeHash.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology_XP2.parts/Technology_XP2.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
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
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_GameComponentID.parts/OneOffID.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/ScratchPointers.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Instance.parts/Coordinates.inl"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_NodeVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourceSourceSummary.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.parts/ResourcesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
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
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ChangedObjectEntry.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangeHandler.inl"
#include "Civ6/Src/GameCore/Shared/WorldBuilder_Value_Manager.parts/ValueChangedEntry.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierArchive.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVecConstructors.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueLoad.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValueShrinkToFit.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate3.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate4.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/GameAttribute.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Boost_Manager.h"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidResource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Reconstruction/inc/GameCore/Rules/Districts/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "Reconstruction/inc/GameEffects/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_RequirementSystem.h"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GameSpeed.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "CivTech/Libs/Telemetry/src/Telemetry.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BoostName.parts/BoostName.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernmentTier.parts/GovernmentTier.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.parts/Improvement_Tourism.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Policy.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.parts/Project.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology_XP2.parts/Technology_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/ArchaeologicalRecord.auto.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/PlayerIndustry.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.parts/ResourceMonopolySummary.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Reconstruction/inc/GameCore/Reporting/Notification/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Notification.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Shared/Reporting_Value.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Game_Stats.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/TechNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Techs.parts/Techs.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempArchaeologicalRecord.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.parts/TempVectorRecord.auto.inl"
#include "Civ6/Src/GameCore/Shared/GameSummary_NewRepository.parts/InternedString.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/HashID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgendaForCivic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Visibility.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Initializer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/TourismIntoFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Treasury.parts/Treasury.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_WMDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_GreatPeoplePoints.parts/YieldChangePerEarnedGreatPersonClassOnResourceType.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerCulture_Reflection.inl"
#include "Reconstruction/auto/GameCore/Reporting/Notification/Functions.inl"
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

#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.parts/Era.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_Tourism.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Project.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GreatPeople.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Resource_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Reconstruction/inc/GameCore/Rules/Era/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Era.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"

AutoVariableString& operator<<(AutoVariableString& saveTo, const int& readFrom);

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology_XP2.h"

namespace GameCore { extern YieldTypes YIELD_SCIENCE; }
namespace GameCore::AI { extern AiEvent AI_EVENT_GAIN_TECH; }

namespace GameCore::Player {

// Linux XP2 RVA 0x2b8a400
Techs::Techs(GameCore::Player::Instance* pPlayer)
    : m_syncArchive(*this, AutoVariableString("PlayerTechs"), AutoVariable::GetSyncManager()),
      m_pPlayer(pPlayer),
      m_iModifiedBoost("m_iModifiedBoost", m_syncArchive),
      m_kResearchQueue("m_kResearchQueue", m_syncArchive),
      m_xResearchOverflow("m_xResearchOverflow", m_syncArchive),
      m_xScienceRateChange("m_xScienceRateChange", m_syncArchive),
      m_abHasTech("m_abHasTech", m_syncArchive),
      m_abBoostTriggered("m_abBoostTriggered", m_syncArchive),
      m_axResearchProgress("m_axResearchProgress", m_syncArchive),
      m_iNumRandomTechBoostsOnNewEra("m_iNumRandomTechBoostsOnNewEra", m_syncArchive),
      m_iNumTechsRepeated("m_iNumTechsRepeated", m_syncArchive),
      m_iFreeTechBoostWonderEra("m_iFreeTechBoostWonderEra", m_syncArchive) {}

// Linux XP2 RVA 0x2b8a940
void Techs::Uninitialize() {
    m_syncArchive.SetID(0xffffffffu);
}

// Linux XP2 RVA 0x2b8a8a0
void Techs::Initialize(GameCore::Player::Instance* pkPlayer) {
    {
        const GameCore::ParentPtr<GameCore::Player::Instance> player(pkPlayer);
        m_pPlayer = player;
    }
    Reset();
    if (pkPlayer->IsParticipant()) {
        const ComponentID id(GetPlayer().GetID(), 0, ComponentID::PLAYER_TECHS);
        m_syncArchive.SetID(id.GetBits());
    } else {
        m_syncArchive.SetID(0xffffffffu);
    }
}

// Linux XP2 RVA 0x2b8acb0
int Techs::GetResearchCost(GameCore::TechTypes eTech) const {
    const auto index = Types::GetIndex(eTech);
    return Game::Techs::Get().GetTechCost(index, false);
}

// Linux XP2 RVA 0x2b8b8d0
int Techs::GetTurnsLeft() const {
    const auto tech = GetResearchingTech();
    return tech == TechTypes::NO_TECH ? -1 : GetTurnsLeft(tech);
}

// Linux XP2 RVA 0x2b8c830
uint Techs::NumTechs() const {
    return Game::Techs::Get().GetNumTechs();
}

// Linux XP2 RVA 0x2b8d970
int Techs::GetNumTechsResearched(bool bIncludeRepeatedTechs) const {
    return Detail::CountTechs(m_abHasTech.get(), m_iNumTechsRepeated, bIncludeRepeatedTechs);
}

// Linux XP2 RVA 0x2b8b9b0
int Techs::EstimateTurnsTo(TechTypes tech) const {
    const auto& definitions = Definitions::GetTechnologyDefinitions();
    const auto& game = Game::Techs::Get();
    if (tech == TechTypes::NO_TECH || HasTech(tech) ||
        !definitions.At(static_cast<unsigned>(tech)) || !game.HasTech(tech)) return 0;

    unsigned total = 0;
    for (auto prereq : game.GetTechPrerequisites(tech)) total += EstimateTurnsTo(prereq);
    const int turns = GetTurnsLeft(tech);
    total += turns < 0 ? 10u * GetResearchCost(tech) : turns;
    return static_cast<int>(total);
}

// Linux XP2 RVA 0x2b8a280
void Techs::Reset() {
    m_kResearchQueue.edit().Clear();
    m_iModifiedBoost = 0;
    m_xResearchOverflow = GameCore::FixedPoint(0);
    m_xScienceRateChange = GameCore::FixedPoint(0);
    m_iModifiedBoost = 0;

    const uint uiTechArraySize = Game::Techs::Get().GetNumTechs();
    m_abHasTech.edit().clear();
    m_abHasTech.edit().resize(uiTechArraySize, false);
    m_abBoostTriggered.edit().clear();
    m_abBoostTriggered.edit().resize(uiTechArraySize, false);
    m_axResearchProgress.edit().clear();
    m_axResearchProgress.edit().resize(uiTechArraySize, GameCore::FixedPoint(0));
    m_iNumRandomTechBoostsOnNewEra = 0;
    m_iNumTechsRepeated = 0;
    m_iFreeTechBoostWonderEra = 0;
}

// Linux XP2 RVA 0x2b8a950
void Techs::DoResearch() {
    GameCore::FixedPoint xBeakers = GetScienceYield();
    xBeakers = xBeakers + m_xResearchOverflow.get();
    m_xResearchOverflow = GameCore::FixedPoint(0);

    const GameCore::TechTypes eCurrentResearch = GetResearchingTech();
    if (eCurrentResearch != GameCore::TechTypes::NO_TECH) {
        ChangeResearchProgress(eCurrentResearch, xBeakers);
    } else {
        m_xResearchOverflow = xBeakers;
    }
    NotifyIfTechChange();
}

// Linux XP2 RVA 0x2b8b390

GameAttribute Techs::CalculateScienceYield(bool bIncludeSteps) const {
    GameAttribute result(bIncludeSteps, GameCore::FixedPoint(0), GameCore::FixedPoint(0));
    if (GetPlayer().GetCulture().IsInAnarchy()) {
        result.Base().AddStep("LOC_PLAYER_YIELD_SCIENCE_FROM_ANARCHY");
        return result;
    }

    const auto& cities = GetPlayer().GetCities();
    if (cities.GetCount() != 0) {
        TrackedValue cityYields(bIncludeSteps, GameCore::FixedPoint(0));
        RecycledIDContainer<GameCore::City::Instance, 8, 16>::const_iterator city;
        city = cities.Begin();
        for (; city != cities.End(); city++) {
            const auto& cityInstance = *city;
            cityYields.AddStep(cityInstance.GetYield(GameCore::YIELD_SCIENCE),
                               "LOC_PLAYER_YIELD_SCIENCE_FROM_CITY", cityInstance.GetName());
        }
        result.Base().AddStep(std::move(cityYields), "LOC_PLAYER_YIELD_SCIENCE_FROM_CITIES");
    }

    GameCore::FixedPoint beliefs = GetPlayer().GetReligion().GetYieldFromBeliefs(GameCore::YIELD_SCIENCE);
    result.Base().AddStep(beliefs, "LOC_PLAYER_YIELD_SCIENCE_FROM_BELIEFS");
    GameCore::FixedPoint tokens = GetPlayer().GetInfluence().GetYieldFromGivenTokens(GameCore::YIELD_SCIENCE);
    result.Base().AddStep(tokens, "LOC_PLAYER_YIELD_SCIENCE_FROM_TOKENS");
    GameCore::FixedPoint tributaries = GetPlayer().GetInfluence().GetYieldFromTributaries(GameCore::YIELD_SCIENCE);
    result.Base().AddStep(tributaries, "LOC_PLAYER_YIELD_SCIENCE_FROM_TRIBUTARIES");

    int delegations = GetPlayer().GetDiplomacy().CalculateYieldPerDelegation(GameCore::YIELD_SCIENCE);
    result.Base().AddStep(GameCore::FixedPoint(delegations), "LOC_PLAYER_YIELD_SCIENCE_DELEGATIONS");
    int embassies = GetPlayer().GetDiplomacy().CalculateYieldPerEmbassy(GameCore::YIELD_SCIENCE);
    result.Base().AddStep(GameCore::FixedPoint(embassies), "LOC_PLAYER_YIELD_EMBASSIES");
    GameCore::FixedPoint scienceRateChange = GetScienceRateChange();
    result.Base().AddStep(scienceRateChange, "LOC_PLAYER_YIELD_SCIENCE_FROM_OTHER");

    GameCore::FixedPoint xModifier =
        GetPlayer().GetInfluence().GetYieldModifierFromTributaries(GameCore::YIELD_SCIENCE);
    result.Modifier().AddStep(xModifier,
        "LOC_PLAYER_YIELD_SCIENCE_MODIFIER_FROM_TRIBUTARIES");
    result.Modifier().AddStep(
        GetPlayer().GetGreatPeoplePoints().GetYieldModifierFromEarnedGreatPeople(GameCore::YIELD_SCIENCE),
        "LOC_PLAYER_YIELD_SCIENCE_MODIFIER_FROM_EARNED_GREAT_PEOPLE");
    result.Modifier().AddStep(
        GetPlayer().GetDiplomacy().GetScienceMultiplierFromAlliances(),
        "LOC_PLAYER_YIELD_SCIENCE_MODIFIER_FROM_ALLIANCES");
    return result;
}

// Linux XP2 RVA 0x2b8aa00
GameCore::FixedPoint Techs::GetScienceYield() const {
    return CalculateScienceYield(false).Value();
}

// Linux XP2 RVA 0x2b8aa50
GameCore::TechTypes Techs::GetResearchingTech() const {
    const auto& queue = m_kResearchQueue.get();
    return queue.IsEmpty() ? GameCore::TechTypes::NO_TECH : *queue.Front();
}

// Linux XP2 RVA 0x2b8ba90
void Techs::SetResearchingTech(GameCore::TechTypes eTech, InsertMode eWhere) {
    eTech = GameCore::Types::GetIndex(eTech);
    const auto* tech = GameCore::Definitions::GetTechnologyDefinitions().At(
        static_cast<unsigned int>(eTech));
    if (!tech || !GameCore::Game::Techs::Get().HasTech(eTech)) return;

    bool bFrontChanged = false;
    bool bQueueChanged = false;
    const bool bCanSetResearch = !HasTech(eTech) || tech->IsRepeatable();
    if (eWhere == EXCLUSIVE) {
        if (m_kResearchQueue.get().IsEmpty()) {
            if (bCanSetResearch) {
                m_kResearchQueue.edit().PushBack(eTech);
                bFrontChanged = bQueueChanged = true;
            }
        } else if (eTech == *m_kResearchQueue.get().GetAt(0)) {
            if (m_kResearchQueue.get().GetSize() != 1) {
                m_kResearchQueue.edit().Clear();
                m_kResearchQueue.edit().PushBack(eTech);
                bQueueChanged = true;
            }
        } else if (bCanSetResearch) {
            m_kResearchQueue.edit().Clear();
            m_kResearchQueue.edit().PushBack(eTech);
            bFrontChanged = bQueueChanged = true;
        }
    } else if (APPEND == eWhere) {
        if (bCanSetResearch && !m_kResearchQueue.get().Contains(eTech)) {
            m_kResearchQueue.edit().PushBack(eTech);
            bQueueChanged = true;
            bFrontChanged = m_kResearchQueue.get().GetSize() == 1;
        }
    } else if (eWhere == PREPEND && bCanSetResearch) {
        if (!m_kResearchQueue.get().IsEmpty()) {
            if (*m_kResearchQueue.get().GetAt(0) != eTech) {
                m_kResearchQueue.edit().RemoveByValue(eTech);
                m_kResearchQueue.edit().PushFront(eTech);
                bFrontChanged = bQueueChanged = true;
            }
        } else {
            m_kResearchQueue.edit().PushFront(eTech);
            bFrontChanged = bQueueChanged = true;
        }
    }

    if (bFrontChanged) {
        GameCore::Reporting::Event::Send(
            0x48062f97u,
            static_cast<int>(GetPlayer().GetID()), static_cast<int>(eTech));
    }
    if (bQueueChanged) {
        GameCore::Reporting::Event::Send(
            0x4378a305u, static_cast<int>(GetPlayer().GetID()));
    }
}

// Linux XP2 RVA 0x2b8bcf0
void Techs::SetResearchingTech(const Techs::ResearchQueue& kTechs, Techs::InsertMode eWhere) {
    bool bFrontChanged = false;
    bool bQueueChanged = false;
    switch (eWhere) {
    case EXCLUSIVE:
        if (kTechs != m_kResearchQueue.get()) {
            if (m_kResearchQueue.get().GetSize() == 0) {
                bFrontChanged = kTechs.GetSize() != 0;
            } else if (kTechs.GetSize() == 0) {
                bFrontChanged = true;
            } else if (*m_kResearchQueue.get().GetAt(0) != *kTechs.GetAt(0)) {
                bFrontChanged = true;
            }
            m_kResearchQueue.edit().Clear();
            m_kResearchQueue.edit().PushBack(kTechs);
            bQueueChanged = true;
        }
        break;
    case APPEND:
        if (kTechs != m_kResearchQueue.get()) {
            const auto ePrevFront = m_kResearchQueue.get().GetSize() ? *m_kResearchQueue.get().GetAt(0) : TechTypes::NO_TECH;
            ResearchQueue techList;
            techList.PushBack(kTechs);
            techList.Remove(m_kResearchQueue.get());
            m_kResearchQueue.edit().PushBack(techList);
            const auto eNewFront = m_kResearchQueue.get().GetSize() ? *m_kResearchQueue.get().GetAt(0) : TechTypes::NO_TECH;
            bFrontChanged = eNewFront != ePrevFront;
            bQueueChanged = true;
        }
        break;
    case PREPEND:
        if (kTechs != m_kResearchQueue.get()) {
            const auto ePrevFront = m_kResearchQueue.get().GetSize() ? *m_kResearchQueue.get().GetAt(0) : TechTypes::NO_TECH;
            m_kResearchQueue.edit().Remove(kTechs);
            m_kResearchQueue.edit().PushFront(kTechs);
            const auto eNewFront = m_kResearchQueue.get().GetSize() ? *m_kResearchQueue.get().GetAt(0) : TechTypes::NO_TECH;
            bFrontChanged = eNewFront != ePrevFront;
            bQueueChanged = true;
        }
        break;
    }

    const auto eTech = m_kResearchQueue.get().GetSize() ? *m_kResearchQueue.get().GetAt(0) : TechTypes::NO_TECH;
    if (bFrontChanged)
        GameCore::Reporting::Event::Send(0x48062f97u,
            static_cast<int>(GetPlayer().GetID()), static_cast<int>(eTech));
    if (bQueueChanged)
        GameCore::Reporting::Event::Send(0x4378a305u,
            static_cast<int>(GetPlayer().GetID()));
}

// Linux XP2 RVA 0x2b8ac20
bool Techs::ChangeCurrentResearchProgress(GameCore::FixedPoint xChange) {
    return ChangeResearchProgress(GetResearchingTech(), xChange);
}

// Linux XP2 RVA 0x2b8ac60
bool Techs::HasTech(GameCore::TechTypes eTech) const {
    if (eTech == GameCore::TechTypes::NO_TECH) return false;
    const auto& hasTech = m_abHasTech.get();
    if (static_cast<uint>(eTech) >= hasTech.size()) return false;
    if (Game::Techs::Get().HasTech(eTech)) return hasTech[static_cast<std::ptrdiff_t>(eTech)];
    return false;
}

// Linux XP2 RVA 0x2b8b0f0

void Techs::SetTech(GameCore::TechTypes eTech, bool bValue) {
    if (eTech == GameCore::TechTypes::NO_TECH) return;
    GameCore::Game::Instance* pGame = Context::Globals::GetGame();
    auto& techResearchedEvent = pGame->GetSignals().OnTechnologyResearched;
    const auto index = static_cast<uint>(eTech);
    if (index >= Definitions::GetTechnologyDefinitions().GetCount()) return;
    if (!Game::Techs::Get().HasTech(eTech)) return;

    bool bAlreadyHadTech = m_abHasTech.get()[static_cast<std::ptrdiff_t>(eTech)];
    m_abHasTech.edit()[static_cast<std::ptrdiff_t>(eTech)] = bValue;
    if (!bValue) return;

    if (bAlreadyHadTech) {
        const auto* const pkTechInfo = Definitions::GetTechnologyDefinitions().At(index);
        if (pkTechInfo && pkTechInfo->IsRepeatable()) {
            ++m_iNumTechsRepeated;
        }
    }

    EditPlayer().GetSignals().OnTechAdded.Dispatch(eTech);
    EditPlayer().GetSignals().OnAiUnitEvent.Dispatch(GameCore::AI::AI_EVENT_GAIN_TECH, nullptr);
    EditPlayer().EditUnits().RecomputeAllCosts();
    EditPlayer().EditUnits().DoTechUpdates();
    EditPlayer().EditDistricts().RecomputeAllCosts();
    m_pPlayer->EditDiplomacy().CheckForEarlyResearchAgreementTrigger(eTech);

    for (GameCore::Player::Instance* const otherPlayer : Context::Globals::GetPlayerManager().EditAliveMajors()) {
        if (otherPlayer->GetID() == m_pPlayer->GetID() ||
            otherPlayer->GetTeam() != m_pPlayer->GetTeam()) continue;
        if (!otherPlayer->GetTechs().HasBoostBeenTriggered(eTech)) {
            otherPlayer->EditTechs().TriggerBoost(eTech, static_cast<GameCore::BoostSource>(6));
        }
    }

    techResearchedEvent.Dispatch(m_pPlayer.edit(), eTech);
}

// Linux XP2 RVA 0x2b8c840
bool Techs::HasTechFor(GameCore::UnitTypes unit) const {
    const auto& kTechs = Definitions::GetTechnologyDefinitions();
    const auto& unitInfo =
        Definitions::GetUnitDefinitions().At(static_cast<uint>(unit));
    if (unitInfo && unitInfo->GetPrereqTech() != nullptr) {
        uint prereqHash = GameCore::Utilities::MakeHash(unitInfo->GetPrereqTech());
        // Linux XP2 RVA 0x2b8dc70
        auto it = std::find_if(kTechs.begin(), kTechs.end(),
            [&prereqHash](const Definition::Technology* const& prereq) {
                return prereq->GetTypeHash() == prereqHash;
            });
        if (it != kTechs.end()) {
            return HasTech(static_cast<GameCore::TechTypes>((*it)->GetCollectionIndex()));
        }
    }
    return unitInfo != nullptr;
}

// Linux XP2 RVA 0x2b8c940
bool Techs::HasTechFor(GameCore::BuildingTypes building) const {
    const auto& kTechs = Definitions::GetTechnologyDefinitions();
    const auto& buildingInfo =
        Definitions::GetBuildingDefinitions().At(static_cast<uint>(building));
    if (buildingInfo && buildingInfo->GetPrereqTech() != nullptr) {
        uint prereqHash = GameCore::Utilities::MakeHash(buildingInfo->GetPrereqTech());
        // Linux XP2 RVA 0x2b8dc90
        auto it = std::find_if(kTechs.begin(), kTechs.end(),
            [&prereqHash](const Definition::Technology* const& prereq) {
                return prereq->GetTypeHash() == prereqHash;
            });
        if (it != kTechs.end()) {
            return HasTech(static_cast<GameCore::TechTypes>((*it)->GetCollectionIndex()));
        }
    }
    return buildingInfo != nullptr;
}

// Linux XP2 RVA 0x2b8ca40
bool Techs::HasTechFor(GameCore::ImprovementTypes improvement) const {
    const auto& kTechs = Definitions::GetTechnologyDefinitions();
    const auto& improvementInfo =
        Definitions::GetImprovementDefinitions().At(static_cast<uint>(improvement));
    if (improvementInfo && improvementInfo->GetPrereqTech() != nullptr) {
        uint prereqHash = GameCore::Utilities::MakeHash(improvementInfo->GetPrereqTech());
        // Linux XP2 RVA 0x2b8dcb0
        auto it = std::find_if(kTechs.begin(), kTechs.end(),
            [&prereqHash](const Definition::Technology* const& prereq) {
                return prereq->GetTypeHash() == prereqHash;
            });
        if (it != kTechs.end()) {
            return HasTech(static_cast<GameCore::TechTypes>((*it)->GetCollectionIndex()));
        }
    }
    return improvementInfo != nullptr;
}

// Linux XP2 RVA 0x2b8cb40
bool Techs::HasTechFor(GameCore::DistrictTypes district) const {
    const auto& kTechs = Definitions::GetTechnologyDefinitions();
    const auto& districtInfo =
        Definitions::GetDistrictDefinitions().At(static_cast<uint>(district));
    if (districtInfo && districtInfo->GetPrereqTech() != nullptr) {
        uint prereqHash = GameCore::Utilities::MakeHash(districtInfo->GetPrereqTech());
        // Linux XP2 RVA 0x2b8dcd0
        auto it = std::find_if(kTechs.begin(), kTechs.end(),
            [&prereqHash](const Definition::Technology* const& prereq) {
                return prereq->GetTypeHash() == prereqHash;
            });
        if (it != kTechs.end()) {
            return HasTech(static_cast<GameCore::TechTypes>((*it)->GetCollectionIndex()));
        }
    }
    return districtInfo != nullptr;
}

// Linux XP2 RVA 0x2b8aa80
bool Techs::ChangeResearchProgress(GameCore::TechTypes eTech, GameCore::FixedPoint xChange) {
    const auto* pkTechInfo = Definitions::GetTechnologyDefinitions().At(static_cast<uint>(eTech));
    const auto& kGameTechs = Game::Techs::Get();
    if (eTech == GameCore::TechTypes::NO_TECH || !pkTechInfo || !kGameTechs.HasTech(eTech) ||
        (HasTech(eTech) && !pkTechInfo->IsRepeatable())) {
        m_xResearchOverflow += xChange;
        GameCore::Reporting::Event::Send(
            0xdca96e74u, static_cast<int>(GetPlayer().GetID()));
        return false;
    }

    GameCore::FixedPoint xProgress = m_axResearchProgress.get()[static_cast<std::ptrdiff_t>(eTech)] + xChange;
    const GameCore::FixedPoint xCost(GetResearchCost(eTech));
    if (xProgress > xCost) m_xResearchOverflow = xProgress - xCost;
    return SetResearchProgress(eTech, xProgress);
}

// Linux XP2 RVA 0x2b8acd0

bool Techs::SetResearchProgress(GameCore::TechTypes eTech, GameCore::FixedPoint iNewValue) {
    const auto& kGameTechs = Game::Techs::Get();
    if (!kGameTechs.HasTech(eTech)) return false;

    m_axResearchProgress.edit()[static_cast<size_t>(eTech)] = iNewValue;
    bool bCompleted = false;
    if (m_axResearchProgress.get()[static_cast<size_t>(eTech)]
        >= GetResearchCost(eTech)) {
        SetTech(eTech, true);
        m_axResearchProgress.edit()[static_cast<size_t>(eTech)] = 0;

        GameCore::Reporting::Event::Send(
            0xf621c5acu,
            static_cast<int>(GetPlayer().GetID()), static_cast<int>(eTech));

        {
            Data::TypedVariantVectorMap variables;
            variables.SetVariant(0x772a31a3u, static_cast<int>(eTech));
            const auto& technologyDefinitions = Definitions::GetTechnologyDefinitions();
            Localization::String summary;
            Localization::String message;
            message = Localization::Lookup("LOC_NOTIFICATION_TECH_DISCOVERED_MESSAGE");
            summary = Localization::Lookup("LOC_NOTIFICATION_TECH_DISCOVERED_SUMMARY");
            message << technologyDefinitions.At(static_cast<uint>(eTech))->GetName();
            summary << technologyDefinitions.At(static_cast<uint>(eTech))->GetName();
            GameCore::Reporting::Notification::Send(
                GetPlayer().GetID(), 0x715a6581u,
                message, summary, variables);
        }

        bCompleted = true;
    } else {
        GameCore::Reporting::Event::Send(
            0x48062f97u,
            static_cast<int>(GetPlayer().GetID()), static_cast<int>(eTech));
    }

    if (bCompleted && eTech == GetResearchingTech()) {
        auto& queue = m_kResearchQueue.edit();
        queue.PopFront();
        while (queue.GetSize() && HasTech(*queue.Front())) {
            queue.PopFront();
        }
    }
    return bCompleted;
}

// Linux XP2 RVA 0x2b8b010
bool Techs::MoreToResearch() const {
    const auto& gameTechs = Game::Techs::Get();
    return std::any_of(gameTechs.begin(), gameTechs.end(), [this](GameCore::TechTypes eTech) {
        const auto* pkTechInfo = Definitions::GetTechnologyDefinitions().Find(static_cast<uint>(eTech));
        return pkTechInfo && (pkTechInfo->IsRepeatable() || !HasTech(eTech));
    });
}

// Linux XP2 RVA 0x2b8b080
GameCore::FixedPoint Techs::GetResearchProgress(GameCore::TechTypes eTech) const {
    if (eTech != GameCore::TechTypes::NO_TECH) {
        const auto& progress = m_axResearchProgress.get();
    if (static_cast<uint>(eTech) < progress.size() && Game::Techs::Get().HasTech(eTech)) {
            return progress[static_cast<std::ptrdiff_t>(eTech)];
        }
    }
    return GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x2b8b830
void Techs::SetScienceRateChange(GameCore::FixedPoint xNewValue) {
    if (m_xScienceRateChange.get() != xNewValue) {
        m_xScienceRateChange = xNewValue;
        GameCore::Reporting::Event::Send(
            0xdca96e74u, static_cast<int>(GetPlayer().GetID()));
    }
}

// Linux XP2 RVA 0x2b8b890
bool Techs::IsResearchingTech(GameCore::TechTypes eTech) {
    const auto& queue = m_kResearchQueue.get();
    if (queue.IsEmpty()) return false;
    return *queue.Front() == eTech;
}

// Linux XP2 RVA 0x2b8bfb0
bool Techs::CanResearch(GameCore::TechTypes eTech) const {
    if (eTech == GameCore::TechTypes::NO_TECH) return false;
    const auto* pkTechInfo = Definitions::GetTechnologyDefinitions().At(static_cast<uint>(eTech));
    if (pkTechInfo) {
        const auto& kGameTechs = Game::Techs::Get();
        if (!kGameTechs.HasTech(eTech) || !IsTechRevealed(eTech)) return false;
        if (HasTech(eTech) && !pkTechInfo->IsRepeatable()) return false;
        const auto& prerequisites = kGameTechs.GetTechPrerequisites(eTech);
        for (GameCore::TechTypes ePrereqTech : prerequisites) {
            if (!HasTech(ePrereqTech)) return false;
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b8c080
bool Techs::IsTechRevealed(GameCore::TechTypes eTech) const {
    const auto* pkTechInfo = Definitions::GetTechnologyDefinitions().Find(static_cast<uint>(eTech));
    if (!pkTechInfo) return false;
    const auto* pkTechInfoXP2 = Definitions::GetTechnology_XP2Definitions().Find(pkTechInfo->GetTechnologyTypeHash());
    if (!pkTechInfoXP2 || !pkTechInfoXP2->IsHiddenUntilPrereqComplete() || HasTech(eTech) ||
        HasBoostBeenTriggered(eTech)) {
        return true;
    }
    const auto& kGameTechs = Game::Techs::Get();
    if (!kGameTechs.HasTech(eTech)) return false;
    const auto& prerequisites = kGameTechs.GetTechPrerequisites(eTech);
    if (prerequisites.empty()) return true;
    for (GameCore::TechTypes ePrereqTech : prerequisites) {
        if (HasTech(ePrereqTech)) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2b8cc40
bool Techs::CanTriggerBoost(GameCore::TechTypes eTech) const {
    if (!Game::Techs::Get().HasTech(eTech)) return false;
    const auto& kTechDefinitions = Definitions::GetTechnologyDefinitions();
    for (const auto& kBoost : Definitions::GetBoostDefinitions()) {
        if (!kBoost->GetTechnologyReference()) continue;
        const auto* pkTechnology = kTechDefinitions.At(static_cast<uint>(eTech));
        if (std::strcmp(kBoost->GetTechnologyType(), pkTechnology->GetTechnologyType()) == 0) {
            return GameCore::Boost::Manager::CanTriggerThisBoost(kBoost, m_pPlayer.get());
        }
    }
    return false;
}

// Linux XP2 RVA 0x2b8c1c0

void Techs::TriggerBoost(GameCore::TechTypes eTech, GameCore::BoostSource eSource) {
    if (Game::Techs::Get().HasTech(eTech) && !HasBoostBeenTriggered(eTech) && !HasTech(eTech)) {
        m_abBoostTriggered.edit()[static_cast<std::ptrdiff_t>(eTech)] = true;
        const auto& technologies = Definitions::GetTechnologyDefinitions();
        GameCore::FixedPoint xProgress = GetResearchProgress(eTech);
        for (auto it = Definitions::GetBoostDefinitions().begin(); it != Definitions::GetBoostDefinitions().end(); ++it) {
            if (!(*it)->GetTechnologyReference() || std::strcmp((*it)->GetTechnologyType(),
                            technologies.At(static_cast<uint>(eTech))->GetTechnologyType()) != 0) continue;

            GameCore::Reporting::Event::Send(
                GameCore::Reporting::Event::Type(0xbf48fda8u, static_cast<uint>(eTech)),
                static_cast<int>(GetPlayer().GetID()), xProgress.AsInt(), static_cast<int>(eSource));

            {
                Data::TypedVariantVectorMap variables;
                variables.SetVariant(0x772a31a3u, static_cast<int>(eTech));
                variables.SetVariant(0xf9eab12fu, xProgress.AsInt());
                variables.SetVariant(0xb5a70b6cu, static_cast<int>(eSource));
                Localization::String summary;
                Localization::String message;
                message = Localization::Lookup("LOC_NOTIFICATION_TECH_BOOST_MESSAGE");
                summary = Localization::Lookup("LOC_NOTIFICATION_TECH_BOOST_SUMMARY");
                summary << technologies.At(static_cast<uint>(eTech))->GetName();
                summary << (*it)->GetBoost();
                GameCore::Reporting::Notification::Send(
                    GetPlayer().GetID(), 0x223fbe46u,
                    message, summary, variables);
            }

            if (auto* game = Context::Globals::EditGame()) {
                game->GetSignals().OnTechnologyBoostTriggered.Dispatch(m_pPlayer.edit(), eTech);
            }

            GameCore::FixedPoint xCost(GetResearchCost(eTech));
            if (xCost > GameCore::FixedPoint(0)) {
                GameCore::FixedPoint xBoostPercent =
                    GameCore::FixedPoint(GameCore::Boost::Manager::GetBoostValue(*it)) / xCost
                    * GameCore::FixedPoint(100) + GameCore::FixedPoint(GetModifiedBoost());
                const int iMaximumBoost = xCost.ScaleByPercentage(xBoostPercent, nullptr).AsInt();
                GameCore::FixedPoint xResearchLeft = xCost - xProgress;
                GameCore::FixedPoint xBoostAmount = xResearchLeft <= GameCore::FixedPoint(iMaximumBoost)
                    ? xResearchLeft : GameCore::FixedPoint(iMaximumBoost);
                ChangeResearchProgress(eTech, xBoostAmount);
            }
            break;
        }
        m_pPlayer->EditDiplomacy().CheckForEarlyResearchAgreementTrigger(eTech);
    }
}

// Linux XP2 RVA 0x2b8c170
bool Techs::HasBoostBeenTriggered(GameCore::TechTypes eTech) const {
    if (eTech == GameCore::TechTypes::NO_TECH) return false;
    const auto& hasBoost = m_abBoostTriggered.get();
    if (static_cast<uint>(eTech) >= hasBoost.size()) return false;
    if (Game::Techs::Get().HasTech(eTech)) return hasBoost[static_cast<std::ptrdiff_t>(eTech)];
    return false;
}

// Linux XP2 RVA 0x2b8da30
void Techs::OnPlayerTechResearched(GameCore::Player::Instance* player, GameCore::TechTypes techType) {
    if (player && player->IsMajor() && !HasTech(techType) && !GetPlayer().IsMajor() && !GetPlayer().IsBarbarian()) {
        const int numLivingMajors = Manager::GetInstance().GetAliveMajorsCount();
        const int numNeeded = std::max(1, (numLivingMajors * 50 + 50) / 100);
        int curCount = 0;
        for (GameCore::Player::Instance* major : Manager::GetInstance().GetAliveMajors()) {
            if (major->GetTechs().HasTech(techType)) ++curCount;
        }
        if (curCount >= numNeeded) {
            SetResearchProgress(techType, GameCore::FixedPoint(GetResearchCost(techType) - 1));
        }
    }
}

// Linux XP2 RVA 0x2b8b8f0

int Techs::GetTurnsLeft(GameCore::TechTypes eTech, GameCore::FixedPoint xBeakersPerTurn) const {
    if (eTech == GameCore::TechTypes::NO_TECH) return -1;

    int iCost = GetResearchCost(eTech);
    GameCore::FixedPoint xProgressSoFar = GetResearchProgress(eTech);
    xProgressSoFar = xProgressSoFar + std::max(GameCore::FixedPoint(0), m_xResearchOverflow.get());
    return GameCore::Utilities::ComputeTurnsLeft(iCost, xProgressSoFar, xBeakersPerTurn);
}

// Linux XP2 RVA 0x2b8c6b0
void Techs::SetAllTechsByPreviousEra(GameCore::EraTypes eEraType) {
    auto* game = Context::Globals::GetGame();
    const auto* era = Definitions::GetEraDefinitions().At(static_cast<uint>(eEraType));
    Definitions::GetEraDefinitions();
    if (era->GetChronologyIndex() <= 1) return;

    const auto& gameTechs = Game::Techs::Get();
    const auto techEnd = gameTechs.end();
    auto tech = gameTechs.begin();
    if (tech == techEnd) return;

    auto& technologyResearched = game->GetSignals().OnTechnologyResearched;
    for (; tech != techEnd; ++tech) {
        const GameCore::TechTypes eTech = *tech;
        const auto* techInfo = Definitions::GetTechnologyDefinitions().Find(static_cast<uint>(eTech));
        if (!techInfo) continue;
        if (!techInfo->GetEraReference()) continue;
        const int eraChronology = era->GetChronologyIndex();
        if (eraChronology <= techInfo->GetEraReference()->GetChronologyIndex()) continue;

        m_abHasTech.edit()[static_cast<std::ptrdiff_t>(static_cast<int>(eTech))] = true;
        EditPlayer().EditUnits().RecomputeAllCosts();
        EditPlayer().EditDistricts().RecomputeAllCosts();
        technologyResearched.Dispatch(m_pPlayer.edit(), eTech);
    }
}

// Linux XP2 RVA 0x2b8cd10
void Techs::ReverseBoost(GameCore::TechTypes eTech) {
    const auto eIndex = GameCore::Types::GetIndex(eTech);
    m_abBoostTriggered.edit()[static_cast<std::ptrdiff_t>(eIndex)] = false;
    SetResearchProgress(eIndex, GameCore::FixedPoint(0));
}

// Linux XP2 RVA 0x2b8d010

void Techs::GrantAllBoostsByEra(GameCore::EraTypes eStartEra, GameCore::EraTypes eEndEra) {
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1> technologies;
    const auto& eras = Definitions::GetEraDefinitions();
    const auto& start = eras.At(static_cast<uint>(eStartEra));
    const auto& end = eras.At(static_cast<uint>(eEndEra));
    const auto& gameTechs = Game::Techs::Get();
    if (start && end) {
        for (const auto& era : eras) {
            if (era->GetChronologyIndex() >= start->GetChronologyIndex() &&
                era->GetChronologyIndex() <= end->GetChronologyIndex()) {
                for (const auto& tech : era->GetTechCollectionReference()) {
                    if (!tech) continue;
                    if (GameCore::Boost::Manager::HasBoost(tech)) {
                        auto index = static_cast<GameCore::TechTypes>(tech->GetCollectionIndex());
                        if (gameTechs.HasTech(index)) {
                            if (!HasTech(index) && !HasBoostBeenTriggered(index)) {
                                const int weight = 1;
                                technologies.push_back(index, weight);
                            }
                        }
                    }
                }
            }
        }
    }
    for (int i = 0; i < technologies.size() && technologies.size() > 0; ++i) {
        const auto tech = technologies.GetElement(i);
        TriggerBoost(tech, static_cast<GameCore::BoostSource>(2));
    }
}

// Linux XP2 RVA 0x2b8cd70
void Techs::GrantRandomBoostsByEra(int iNumFreeBoosts, GameCore::EraTypes eStartEra,
        GameCore::EraTypes eEndEra) {
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1> techs;
    const auto& eraDefinitions = GameCore::Definitions::GetEraDefinitions();
    const auto& startEra = eraDefinitions.Find(static_cast<unsigned int>(eStartEra));
    const auto& endEra = eraDefinitions.Find(static_cast<unsigned int>(eEndEra));
    const auto& gameTechs = GameCore::Game::Techs::Get();
    if (startEra && endEra) {
        for (auto* const& era : eraDefinitions) {
            if (era->GetChronologyIndex() < startEra->GetChronologyIndex()) continue;
            if (era->GetChronologyIndex() > endEra->GetChronologyIndex()) continue;
            for (const auto* const& tech : era->GetTechCollectionReference()) {
                if (!tech || !GameCore::Boost::Manager::HasBoost(tech)) continue;
                auto eTech = static_cast<GameCore::TechTypes>(
                    tech->GetCollectionIndex());
                if (gameTechs.HasTech(eTech) && !HasTech(eTech)
                    && !HasBoostBeenTriggered(eTech)) {
                    const int weight = 1;
                    techs.push_back(eTech, weight);
                }
            }
        }
    }

    auto random = fastdelegate::MakeDelegate(GameCore::Context::Globals::GetGame(),
        &GameCore::Game::Instance::GetRandNum);
    AutoVariableString rollName("Choosing random tech boost to grant based on era, Player: ");
    rollName << static_cast<int>(GetPlayer().GetID());
    for (int i = 0; i < iNumFreeBoosts && techs.size() > 0; ++i) {
        auto eTech = techs.RemoveAtRandom(&random, rollName.c_str());
        TriggerBoost(eTech, static_cast<GameCore::BoostSource>(3));
    }
}

// Linux XP2 RVA 0x2b8d500
void Techs::GrantRandomTechs(int iNumTechs) {
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1> technologies;
    const auto& gameTechs = Game::Techs::Get();
    for (GameCore::TechTypes eTech : gameTechs) {
        const auto* const tech = Definitions::GetTechnologyDefinitions().Find(static_cast<uint>(eTech));
        if (tech && !HasTech(eTech) && CanResearch(eTech)) {
            technologies.push_back(eTech, 1);
        }
    }

    auto random = fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    for (int i = 0; i < iNumTechs && technologies.size() > 0; ++i) {
        const auto eTech = technologies.RemoveAtRandom(
            &random, "Choosing random tech to grant based on era");
        if (!HasTech(eTech)) SetResearchProgress(eTech, GameCore::FixedPoint(GetResearchCost(eTech)));
    }
}

// Linux XP2 RVA 0x2b8d220
void Techs::GrantRandomBoostGoodyHut(int iNumFreeBoosts, GameCore::BoostSource eSource) {
    GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1> techs;
    const auto& eraDefinitions = GameCore::Definitions::GetEraDefinitions();
    const auto& gameTechs = GameCore::Game::Techs::Get();
    const GameCore::Definition::Era* earliestEra = nullptr;
    for (GameCore::TechTypes eTech : gameTechs) {
        const auto* const tech = GameCore::Definitions::GetTechnologyDefinitions().Find(
            static_cast<unsigned int>(eTech));
        if (!tech) continue;
        if (HasTech(eTech)) continue;
        if (HasBoostBeenTriggered(eTech)) continue;
        if (earliestEra && tech->GetEraReference()->GetChronologyIndex()
            >= earliestEra->GetChronologyIndex()) continue;
        if (!tech->GetBoostCollectionReference().GetCount()) continue;
        earliestEra = tech->GetEraReference();
    }

    if (earliestEra) {
        for (auto* const& era : eraDefinitions) {
            if (era->GetChronologyIndex() != earliestEra->GetChronologyIndex()) continue;
            for (const auto* const& tech : era->GetTechCollectionReference()) {
                if (!tech || !GameCore::Boost::Manager::HasBoost(tech)) continue;
                auto eTech = static_cast<GameCore::TechTypes>(
                    tech->GetCollectionIndex());
                if (gameTechs.HasTech(eTech) && !HasTech(eTech)
                    && !HasBoostBeenTriggered(eTech)) {
                    const int weight = 1;
                    techs.push_back(eTech, weight);
                }
            }
        }
    }

    auto random = fastdelegate::MakeDelegate(GameCore::Context::Globals::GetGame(),
        &GameCore::Game::Instance::GetRandNum);
    for (int i = 0; i < iNumFreeBoosts && techs.size() > 0; ++i) {
        const auto eTech = techs.RemoveAtRandom(
            &random, "Choosing random tech boost to grant based on era");
        if (!HasBoostBeenTriggered(eTech)) TriggerBoost(eTech, eSource);
    }
}

// Linux XP2 RVA 0x2b8d710

GameCore::TechTypes Techs::FindBestTechtoStealFromPlayer(GameCore::PlayerTypes targetPlayer) const {
    GameCore::TechTypes eReturnValue = GameCore::TechTypes::NO_TECH;
    if (targetPlayer == GameCore::PlayerTypes::NO_PLAYER) return eReturnValue;

    const GameCore::Player::Instance& kTargetedPlayer = Context::Globals::GetPlayer(targetPlayer);
    const GameCore::Player::Instance& kSpyingPlayer = GetPlayer();
    eastl::vector<GameCore::TechTypes> aCriticalBoostsToSteal;
    eastl::vector<GameCore::TechTypes> aNormalBoostsToSteal;
    const auto& kGameTechs = Game::Techs::Get();
    for (GameCore::TechTypes eTech : kGameTechs) {
        const auto* const pkTechInfo = Definitions::GetTechnologyDefinitions().Find(static_cast<uint>(eTech));
        if (!pkTechInfo) continue;
        if (!kTargetedPlayer.GetTechs().HasTech(eTech) &&
            !kTargetedPlayer.GetTechs().HasBoostBeenTriggered(eTech)) continue;
        if (kSpyingPlayer.GetTechs().HasTech(eTech) ||
            kSpyingPlayer.GetTechs().HasBoostBeenTriggered(eTech)) continue;
        if (pkTechInfo->IsRepeatable()) continue;
        if (pkTechInfo->IsCritical()) aCriticalBoostsToSteal.push_back(eTech);
        else aNormalBoostsToSteal.push_back(eTech);
    }
    if (aCriticalBoostsToSteal.size() > 0)
        eReturnValue = aCriticalBoostsToSteal[aCriticalBoostsToSteal.size() - 1];
    else if (aNormalBoostsToSteal.size() > 0)
        eReturnValue = aNormalBoostsToSteal[aNormalBoostsToSteal.size() - 1];
    return eReturnValue;
}

// Linux XP2 RVA 0x2b8d680
void Techs::SetNumFreeTechBoostOnNewEra(int numBoosts, bool applyImmediately) {
    m_iNumRandomTechBoostsOnNewEra += numBoosts;
    if (applyImmediately) {
        const auto ePlayerEra = m_pPlayer->GetEra();
        if (ePlayerEra != GameCore::EraTypes::NO_ERA && numBoosts > 0) {
            GrantRandomBoostsByEra(numBoosts, m_pPlayer->GetEra(), m_pPlayer->GetEra());
        }
    }
}

// Linux XP2 RVA 0x2b8d8e0
int Techs::GetPercentCompleteAllTechs() const {
    const auto& kGameTechs = Game::Techs::Get();
    int iPercentComplete = 100;
    const uint uiNumPossible = kGameTechs.GetNumTechs();
    if (uiNumPossible != 0) {
        int iNumResearched = 0;
        for (GameCore::TechTypes eTech : kGameTechs) if (HasTech(eTech)) ++iNumResearched;
        if (iNumResearched <= uiNumPossible) {
            iPercentComplete = iNumResearched * 100 / static_cast<int>(uiNumPossible);
        }
    }
    return iPercentComplete;
}

// Linux XP2 RVA 0x2b8d9e0
void Techs::OnPlayerEraChanged(GameCore::Player::Instance* player, GameCore::EraTypes eraType) {
    if (player->GetID() == GetPlayer().GetID() && m_iNumRandomTechBoostsOnNewEra.get() > 0) {
        GrantRandomBoostsByEra(m_iNumRandomTechBoostsOnNewEra.get(), eraType, eraType);
    }
}

} // namespace GameCore::Player

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::Player {
Techs::~Techs() = default;
}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b8abe0
void Techs::NotifyIfTechChange() const {
    GameCore::Reporting::Notification::Send(
        GetPlayer().GetID(), 0x592df4c8u);
}

// Linux XP2 RVA 0x2b8db60
void Techs::OnBuildingConstructed(GameCore::City::Instance* city, GameCore::BuildingTypes building,
                                 int, bool originalConstruction) {
    if (city->GetOwner() != GetPlayer().GetID() || originalConstruction != true) return;
    if (GetFreeTechBoostWonderEra() <= 0) return;
    const auto* definition = Definitions::GetBuildingDefinitions().Find(static_cast<uint>(building));
    if (!definition || !definition->IsIsWonder() || !definition->IsIsWonder()) return;
    const auto era = GameCore::Rules::Era::Get().GetEraOfPrereqs(building);
    if (era == GameCore::EraTypes::NO_ERA) return;
    GrantRandomBoostsByEra(GetFreeTechBoostWonderEra(), era, era);
}

} // namespace GameCore::Player
