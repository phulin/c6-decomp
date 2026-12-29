#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Reconstruction/inc/c6elems.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/Shared/Base/ObjectPairingManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/CombatOrders.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI {

class TacticalAiRecruiter : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x21a3d10
    virtual bool ChooseUnitsFrom(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits);
};

} // namespace GameCore::AI

#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/TacticalUnit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Stats.h"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Reconstruction/inc/GameCore/Types/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_AirAttack.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Deploy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ReBase.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityCommands/City_Commands_RangeAttack.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Reconstruction/inc/GameCore/Rules/Units/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Units.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_CondemnHeretic.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Delete.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Promote.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_FormArmy.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_FormCorps.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_PlunderTradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_CoastalRaid.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_HarvestResource.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RestRepair.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RangeAttack.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SwapUnits.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Reconstruction/inc/GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.hpp"
#include "Reconstruction/inc/Serialization/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/BarbarianKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.inl"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.parts/UnitAiType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/MovementAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/FreeCities_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/Drought.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/NotificationData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.parts/OneOff.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.parts/TurnVisibility.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_HeroesManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.parts/PossibleEvent.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionData.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Religion.parts/ReligionCondemnFavor.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Volcano.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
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
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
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
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.parts/MoveList.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/World_Congress.parts/Policy.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Boost.parts/Boost.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.parts/DiplomaticAction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GoodyHut.parts/GoodyHut.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.parts/Government.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_HeroClass.parts/HeroClass.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.parts/PseudoYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ScoringLineItem.parts/ScoringLineItem.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TurnPhase.parts/TurnPhase.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.parts/UnitAiType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/Movement.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GossipManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Gossip.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_NameManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Game.h"
#include "Civ6/Src/GameCore/XP2/Common/Configuration_Player.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Instance.h"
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
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Game_Capabilities.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/Core/Common/Game_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_EventManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Governors.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorPromotionCondition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Influence.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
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
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/LayeredPlotCoord.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Boundaries.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Area.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Continent.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Eruption.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Ice.auto.inl"
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.parts/Manager.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/MapAnalysis.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.parts/PolicyFavor.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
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
#include "Civ6/Src/GameCore/Shared/Base/Rules_Units_Shared.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location1.auto.inl"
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
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.parts/ArgumentDefinition.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_ArgumentProcessing.parts/ArgumentFunction.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Modifier.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_ModifierObject.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Factories.parts/IRequirementFactory.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSetDefinition.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Modifiers_DynamicModifier.parts/DynamicModifierComparator.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfoArgument.auto.inl"
#include "CivTech/Libs/Math/Common/Math_Hex.parts/HEXVec_i.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Civ6/Src/GameCore/Shared/GameAttribute.parts/TrackedValue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.parts/Tactical.auto.inl"
#include <EASTL/sort.h>
#include <cstdio>
#include <cstring>
#include <EASTL/vector.h>

// Tactical.cpp:3047 calls begin() without an unwind edge at 0x219ddf1.
using TacticalUnitPtr = const GameCore::Unit::Instance*;
// (conversion instantiation removed)
template const TacticalUnitPtr*
::Types::Vector<TacticalUnitPtr, ::Types::LinearAlloc::Default<1, 0>>::begin() const;

// The second local vector in PlanCombatMoves can unwind through the first.
// PlotInfo releases its attack vector through the separately compiled default heap.

// Tactical.cpp:755 sees the archived target list read before copying the filter.
template const GameCore::AI::TargetList& FAutoVariable<GameCore::AI::TargetList, GameCore::AI::Targets>::get() const;

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_SETTLER;
}

namespace GameCore::AI {
extern MoveType MOVE_ATTACK_CAMP;
extern MoveType MOVE_ATTACK_CIVILIANS;
extern MoveType MOVE_ATTACK_HIGH_PRIORITY;
extern MoveType MOVE_ATTACK_MEDIUM_PRIORITY;
extern MoveType MOVE_ATTACK_LOW_PRIORITY;
extern MoveType MOVE_CHASE_TARGET;
extern MoveType MOVE_COASTAL_RAID;
extern MoveType MOVE_DEFEND_CAMP;
extern MoveType MOVE_GATHER_GOODY_HUT;
extern MoveType MOVE_HEAL;
extern MoveType MOVE_MAKE_MILITARY_FORMATION;
extern MoveType MOVE_PILLAGE_IMPROVEMENT;
extern MoveType MOVE_PILLAGE_DISTRICT;
extern MoveType MOVE_PLUNDER_TRADER;
extern MoveType MOVE_PROMOTE_UNIT;
extern MoveType MOVE_TO_SAFETY;
extern MoveType MOVE_WANDER;
extern MoveType MOVE_WANDER_NEAR_CAMP;
extern MoveType MOVE_WANDER_NEAR_CITY;
extern MoveType MOVE_ATTACK_ENEMY_DISTRICT;
extern MoveType MOVE_AIR_ASSAULT;
extern MoveType MOVE_AIR_DEPLOY;
extern MoveType MOVE_AIR_REBASE;
extern MoveType MOVE_ATTACK_LEADER_FORMATION;
extern MoveType MOVE_ATTACK_SUPPORT_FORMATION;
extern MoveType MOVE_BARBARIAN_RAMPAGE;
extern MoveType MOVE_ZOMBIE_HORDE;
extern AiTargetType TARGET_BARBARIAN_CAMP;
extern AiTargetType TARGET_GOODY_HUT;
extern AiTargetType TARGET_TRADER;
extern AiTargetType TARGET_CIVILIAN;
extern AiTargetType TARGET_RELIGIOUS_UNIT;
extern AiTargetType TARGET_ENEMY_IMPROVEMENT;
extern AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT;
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
extern AiTargetType TARGET_MEDIUM_PRIORITY_UNIT;
extern AiTargetType TARGET_LOW_PRIORITY_UNIT;
extern AiTargetType TARGET_AIR_UNIT;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2195f90
void Tactical::DoTurnEnd(Control::ControlPriority) {
    IdList myUnits;
    m_pPlayer->GetAiControlManager().GetMyUnits(m_controlId.get(), myUnits);
    for (IdList::iterator it = myUnits.begin(); it != myUnits.end(); ++it) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(*it);
        if (unit) unit->SetAiController(UINT32_MAX);
    }
}

// Linux XP2 RVA 0x2196060
void Tactical::OnTurnDeactivate(GameCore::AI::Control::ControlPriority) {
    if (m_pPlayer->IsHuman()) return;

    ::Types::Vector<Unit::Instance*, ::Types::LinearAlloc::Default<1, 0>> stranded;
    stranded.reserve(m_pPlayer->GetUnits().GetCount());
    for (Unit::Instance& unit : m_pPlayer->EditUnits()) {
        if (unit.GetDefinition()->IsSpy() || unit.GetDefinition()->IsMakeTradeRoute() ||
            unit.IsDelayedDeath() || !unit.GetPlot()) continue;

        const Map::ComponentIDFixedVector& plotUnits =
            Context::Globals::GetMap()->GetUnits().GetUnits(unit.GetLayeredLocation());
        if (Unit::Placement::GetFriendlyUnitsOfTypeCount(&unit, plotUnits, false) <= 1) continue;

        const Map::Plot::Instance* alternate = Unit::Placement::FindAlternateLocation(
            &unit, unit.GetLocation(), 10, true, {});
        if (alternate) {
            Unit::Placement::Set(unit.EditFormation(), alternate->GetLocation(), 1, 0);
        } else {
            stranded.push_back(&unit);
        }
    }

    for (Unit::Instance* const& unit : stranded) {
        Unit::Commands::Request request;
        request.eCommand = Unit::Commands::Delete::GetCommandType();
        Unit::Commands::Manager::Edit().Start(unit, request);
    }
}

// Linux XP2 RVA 0x21a0970
void Tactical::RemoveUnitFromTurnList(GameCore::IDType unit) {
    if (std::find(m_CurrentTurnUnits.begin(), m_CurrentTurnUnits.end(), unit) != m_CurrentTurnUnits.end())
        m_usedUnits.push_back(unit);
}

// Linux XP2 RVA 0x2196310
void Tactical::AddPlayerAgenda(GameCore::AgendaTypes agenda) {
    m_prioritizedMoves.edit().Modify(agenda, MoveListType::TACTICAL_MOVE_LIST,
                                    m_pPlayer->GetHandicap());
    m_prioritizedMoves.edit().Update();
}

// Linux XP2 RVA 0x2195f40
void Tactical::DoTurnActivate(Control::ControlPriority priority, bool firstActivation) {
    if (priority == m_controlPriority.get() && firstActivation) EstablishPriorities();
}

// Linux XP2 RVA 0x2195f60
bool Tactical::DoTurn(Control::ControlPriority priority) {
    if (priority == m_controlPriority.get() && !m_pPlayer->IsHuman()) {
        RecruitUnits();
        AssignMoves();
    }
    return true;
}

// Linux XP2 RVA 0x2196490
void Tactical::RecruitUnits() {
    m_CurrentTurnUnits.clear();
    TacticalAiRecruiter evaluator;
    m_pPlayer->GetAiControlManager().RecruitUnits(static_cast<Control::ControlPriority>(3),
                                                  m_controlId.get(), &evaluator, 0, false);
    m_pPlayer->GetAiControlManager().GetMyUnits(m_controlId.get(), m_CurrentTurnUnits);
}

// Linux XP2 RVA 0x2196510
void Tactical::AssignMoves() {
    const MoveList& moves = m_prioritizedMoves.get();
    for (auto it = moves.begin(); it != moves.end(); ++it) {
        m_UnitsForMove.clear();
        m_usedUnits.clear();
        const MoveType currentMove = it->GetType();
        if (currentMove == MOVE_ATTACK_CAMP) PlotBarbarianCampMoves();
        else if (currentMove == MOVE_ATTACK_CIVILIANS) PlotCivilianAttackMoves();
        else if (currentMove == MOVE_ATTACK_HIGH_PRIORITY) PlotAttackUnitMoves(TARGET_HIGH_PRIORITY_UNIT, true);
        else if (currentMove == MOVE_ATTACK_MEDIUM_PRIORITY) PlotAttackUnitMoves(TARGET_MEDIUM_PRIORITY_UNIT, false);
        else if (currentMove == MOVE_ATTACK_LOW_PRIORITY) PlotAttackUnitMoves(TARGET_LOW_PRIORITY_UNIT, false);
        else if (currentMove == MOVE_CHASE_TARGET) PlotChaseTargetMoves();
        else if (currentMove == MOVE_COASTAL_RAID) PlotCoastalRaids();
        else if (currentMove == MOVE_DEFEND_CAMP) PlotCampDefenseMoves();
        else if (currentMove == MOVE_GATHER_GOODY_HUT) PlotGoodyHutMoves();
        else if (currentMove == MOVE_HEAL) PlotHealMoves();
        else if (currentMove == MOVE_MAKE_MILITARY_FORMATION) PlotMakeFormationMoves();
        else if (currentMove == MOVE_PILLAGE_IMPROVEMENT) PlotPillageMoves(TARGET_ENEMY_IMPROVEMENT);
        else if (currentMove == MOVE_PILLAGE_DISTRICT) PlotPillageMoves(TARGET_ENEMY_PASSIVE_DISTRICT);
        else if (currentMove == MOVE_PLUNDER_TRADER) PlotPlunderTrader();
        else if (currentMove == MOVE_PROMOTE_UNIT) PlotPromotionMoves();
        else if (currentMove == MOVE_TO_SAFETY) PlotMoveToSafety();
        else if (currentMove == MOVE_WANDER) PlotWanderMoves();
        else if (currentMove == MOVE_WANDER_NEAR_CAMP) PlotWanderNearCampMoves();
        else if (currentMove == MOVE_WANDER_NEAR_CITY) PlotWanderNearCityMoves();
        else if (currentMove == MOVE_ATTACK_ENEMY_DISTRICT) PlotAttackDistrictMoves();
        else if (currentMove == MOVE_AIR_ASSAULT) PlotAirAssaultMoves();
        else if (currentMove == MOVE_AIR_DEPLOY) PlotAirDeployMoves();
        else if (currentMove == MOVE_AIR_REBASE) PlotAirRebaseMoves();
        else if (currentMove == MOVE_ATTACK_LEADER_FORMATION) PlotLeaderFormationMoves();
        else if (currentMove == MOVE_ATTACK_SUPPORT_FORMATION) PlotSupportFormationMoves();
        else if (currentMove == MOVE_BARBARIAN_RAMPAGE) PlotBarbarianRampageMoves();
        else if (currentMove == MOVE_ZOMBIE_HORDE) PlotZombieHordeMoves();
        for (const unsigned int id : m_usedUnits) {
            const auto found = std::find(m_CurrentTurnUnits.begin(), m_CurrentTurnUnits.end(), id);
            if (found != m_CurrentTurnUnits.end()) m_CurrentTurnUnits.erase(found);
        }
    }
}

// Linux XP2 RVA 0x21975e0
void Tactical::PlotCampDefenseMoves() {
    GameCore::Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_BARBARIAN_CAMP) continue;
        const Map::Plot::Instance* plot = Context::Globals::GetMap()->GetPlot(it->Location);
        if (!FindClosestUnit(plot, 3, static_cast<UnitAITypes>(4))) continue;
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, %s, , %s (%d), AT: %d %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Barb. Camp Defense", Targets::TargetName(TARGET_BARBARIAN_CAMP),
                         Definitions::GetUnitDefinitions().At(uint(m_UnitsForMove[0].GetUnitType()))
                             ->GetUnitType(),
                         m_UnitsForMove[0].GetID(), plot->GetLocation().x,
                         plot->GetLocation().y);
        }
        ExecuteCampDefense(plot->GetLocation());
    }
}

// Linux XP2 RVA 0x2198100
void Tactical::PlotPlunderTrader() {
    const int TURNS_TO_PILLAGE = 1;
    const Map::Instance* map = Context::Globals::GetMap();
    GameCore::Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    m_UnitsForMove.clear();
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_TRADER) continue;
        const PlotCoord& location = it->Location;
        const Map::Plot::Instance* plot = map->GetPlot(location);
        if (!FindUnitsInStrikingDistance(plot, TURNS_TO_PILLAGE, false, false, static_cast<UnitAITypes>(-1)))
            continue;
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, %s, %s, %s (%d), Available Units: %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Plunder Trader", Targets::TargetName(TARGET_TRADER), "?",
                         Definitions::GetUnitDefinitions()
                             .At(uint(m_UnitsForMove[0].GetUnitType()))->GetUnitType(),
                         m_UnitsForMove[0].GetID(), m_UnitsForMove.size());
        }
        ExecutePlunder(*it);
    }
}

// Linux XP2 RVA 0x219b860
void Tactical::PlotBarbarianRampageMoves() {
    GameCore::Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    const Map::Instance* const map = Context::Globals::GetMap();
    const Barbarian::Manager& barbarianManager = Barbarian::Manager::Get();
    const Player::Units& unitList = m_pPlayer->GetUnits();
    ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0> > rampagingTribes;
    barbarianManager.GetRampagingTribes(rampagingTribes);

    for (const unsigned int& unitId : m_CurrentTurnUnits) {
        Unit::Instance* unit = unitList.Find(unitId);
        if (!unit || unit->IsDelayedDeath() || unit->GetBarbarianTribeIndex() < 0 ||
            std::find(rampagingTribes.begin(), rampagingTribes.end(),
                      unit->GetBarbarianTribeIndex()) == rampagingTribes.end()) continue;
        PlayerTypes rampageTarget =
            barbarianManager.GetRampageTarget(unit->GetBarbarianTribeIndex());
        if (rampageTarget == static_cast<PlayerTypes>(-1)) continue;

        const AiTarget* bestTarget = nullptr;
        int closestDistance = 0;
        bool bestTargetHasNoAttack = true;
        for (const AiTarget& target : m_pPlayer->GetTargets()) {
            if (target.TargetId.GetOwner() == rampageTarget &&
                (bestTarget == nullptr || bestTargetHasNoAttack ||
                 closestDistance > map->GetPlotDistance(target.Location, unit->GetLocation()))) {
                const auto* const targetInfo =
                    unit->GetAiPlanner()->TargetInfo(target.TargetId, target.TargetType);
                if (!targetInfo) continue;
                if (targetInfo->NumAttackPositions > 0) {
                    closestDistance = map->GetPlotDistance(target.Location, unit->GetLocation());
                    bestTargetHasNoAttack = false;
                    bestTarget = &target;
                } else if (bestTarget == nullptr || (bestTargetHasNoAttack &&
                           closestDistance > map->GetPlotDistance(target.Location, unit->GetLocation()))) {
                    closestDistance = map->GetPlotDistance(target.Location, unit->GetLocation());
                    bestTarget = &target;
                }
            }
        }

        if (bestTarget) {
            TacticalUnit tacticalUnit;
            tacticalUnit.SetID(static_cast<int>(unit->GetID()));
            tacticalUnit.SetUnitType(unit->GetType());
            tacticalUnit.SetTarget(map->GetPlot(bestTarget->Location));
            m_UnitsForMove.push_back(tacticalUnit);
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, %s, %s, %s (%d), %d:%d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                             "Barbarian Rampage", Targets::TargetName(bestTarget->TargetType), "?",
                             Definitions::GetUnitDefinitions().At(uint(unit->GetType()))->GetUnitType(),
                             unit->GetID(), bestTarget->Location.x, bestTarget->Location.y);
            }
            ExecuteAttack(*bestTarget, map->GetPlot(bestTarget->Location), false, false);
            continue;
        }

        if (!barbarianManager.GetClansManager().IsActive()) continue;
        const Barbarian::Instance* source =
            barbarianManager.GetTribe(unit->GetBarbarianTribeIndex());
        if (!source) continue;
        if (source->GetNearestPlayerCity(16, rampageTarget)) MoveToEmptySpaceNearTarget(unit, source->GetNearestPlayerCity(16, rampageTarget)->GetLocation(), false);
    }
}

// Linux XP2 RVA 0x2198bd0
void Tactical::PlotWanderNearCampMoves() {
    const int BARBARIAN_WANDER_RANGE = 5;
    const Map::Instance* const& map = Context::Globals::GetMap();
    const Player::Units& unitList = m_pPlayer->GetUnits();
    const InfluenceMap& influenceMap = m_pPlayer->GetInfluenceMap();
    const Map::Player::Visibility::Instance& visibility =
        Context::Globals::GetPlayerVisibility(m_pPlayer->GetID());
    GameCore::Random::RandomNumberDelegate fcn =
        fastdelegate::MakeDelegate(Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    GameCore::Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);

    for (unsigned int& unitId : m_CurrentTurnUnits) {
        Unit::Instance* unit = unitList.Find(unitId);
        if (unit && unit->GetAIType() >= static_cast<UnitAITypes>(3) &&
            unit->GetBarbarianTribeIndex() >= 0 && unit->GetMovesRemaining() > FixedPoint(0)) {
            PlotCoord campLocation = m_pPlayer->GetSignals().RequestCampLocation.Dispatch(
                PlayerTypes(m_pPlayer->GetID()), unit->GetBarbarianTribeIndex());
            if (!campLocation.IsValid()) continue;
            const IDType cityId =
                map->GetPlot(campLocation)->GetCityAttributes().GetOwningCity().GetID();
            Utilities::WeightedVector<PlotCoord, 1> kTargetList;
            const Planning::Instance* planning = unit->GetAiPlanner();
            const uint uiLayerID = unit->GetLocationLayer();
            for (const Planning::Instance::MoveInformation& goal : *planning) {
                const Map::ComponentIDFixedVector& plotUnits = Context::Globals::GetMap()
                    ->GetUnits().GetUnits(goal.ReachablePosition, uiLayerID);
                if (Unit::Placement::HasVisibleEnemyUnit(m_pPlayer->GetID(), plotUnits) ||
                    Unit::Placement::GetFriendlyUnitsOfTypeCount(unit->GetFormation(), plotUnits, false))
                    continue;
                if (goal.NumTurns != 1 ||
                    map->GetPlotDistance(campLocation, goal.ReachablePosition) > BARBARIAN_WANDER_RANGE)
                    continue;
                if (cityId != IDType(-1) &&
                    map->GetPlot(goal.ReachablePosition)->GetCityAttributes().GetOwningCity().GetID() != cityId)
                    continue;
                int weight = 1;
                if (influenceMap.GetInfluence(goal.ReachablePosition) == 0) ++weight;
                if (!visibility.IsRevealed(goal.ReachablePosition)) weight *= 2;
                kTargetList.push_back(goal.ReachablePosition, weight);
            }

            if (kTargetList.size() > 0) {
                PlotCoord target = kTargetList.ChooseAtRandom(&fcn, "Random Direction");
                Unit::Operations::Manager::Edit().Add(
                    unit, Unit::Operations::MoveTo::MakeRequest(target.x, target.y, 0),
                    Unit::Operations::USE_REQUEST);
                if (log && log->IsEnabled()) {
                    log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                                 "Wander", Definitions::GetUnitDefinitions().At(uint(unit->GetType()))->GetUnitType(),
                                 unit->GetID(), target.x, target.y);
                }
            } else {
                Unit::Operations::Manager::Edit().Add(
                    unit, Unit::Operations::MoveTo::MakeRequest(campLocation.x, campLocation.y, 0x1000),
                    Unit::Operations::USE_REQUEST);
                if (log && log->IsEnabled()) {
                    log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                                 "Wander Back to Camp", Definitions::GetUnitDefinitions().At(uint(unit->GetType()))->GetUnitType(),
                                 unit->GetID(),
                                 campLocation.x, campLocation.y);
                }
            }
            unit->FinishMoves();
            unit->SetProcessedTurn(true);
        }
    }
}

// Linux XP2 RVA 0x219db00
void Tactical::PlanCombatMoves(const UnitList& units, const TargetList& targets,
                               CombatOrderVector& orders, bool mustBeEqualAttack,
                               bool maximizeSurvival) {
    if (!units.size()) return;
    orders.clear();
    orders.resize(units.size());

    struct TargetDamageInfo {
        Player::ComponentID id;
        PlotCoord location;
        int threshold;
        int damage;
        int garrisonHeal;
        bool outerDefense;
        bool capture;
        bool religious;
        bool barbarian;
        bool plunder;
        ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>> assigned;

        TargetDamageInfo()
            : location(PlotCoord()), threshold(0), damage(0), garrisonHeal(0),
              outerDefense(false), capture(false), religious(false), barbarian(false),
              plunder(false) {}
    };
    struct AttackInfo {
        int unit;
        int target;
        int damage;
        int turn;
        int profit;

        AttackInfo(int iUnit, int iTarget, int iDamage, int iTurn)
            : unit(iUnit), target(iTarget), damage(iDamage), turn(iTurn), profit(0) {}
    };
    struct PlotInfo {
        PlotCoord location;
        ::Types::Vector<AttackInfo, ::Types::LinearAlloc::Default<1, 0>> attacks;
        int assignedUnit;
        int assignedTarget;

        PlotInfo() : location(PlotCoord()), assignedUnit(-1), assignedTarget(-1) {}
    };

    const FixedPoint excessDamageFraction(1.1f);
    ::Types::Vector<TargetDamageInfo, ::Types::LinearAlloc::Default<1, 0>> targetDamageInfo;
    targetDamageInfo.reserve(targets.size());
    ::Types::Vector<PlotInfo, ::Types::LinearAlloc::Default<1, 0>> potentialAttacks;
    for (const AiTarget& target : targets) {
        TargetDamageInfo& current = targetDamageInfo.emplace_back();
        current.id = target.TargetId;
        const uint targetIndex = static_cast<uint>(&target - targets.begin());

        if (current.id.GetType() == 1) {
            const Unit::Instance* targetUnit = Unit::CManager::GetUnit(current.id);
            if (targetUnit) {
                current.threshold = (excessDamageFraction * FixedPoint(targetUnit->GetMaxDamage())).AsInt() -
                                    targetUnit->GetDamage();
                current.location = targetUnit->GetLocation();
                current.capture = target.TargetType == TARGET_CIVILIAN || target.TargetType == TARGET_TRADER;
                current.religious = target.TargetType == TARGET_RELIGIOUS_UNIT;
                current.barbarian = targetUnit->IsBarbarian();
                current.plunder = target.TargetType == TARGET_TRADER;
            }
        } else if (current.id.GetType() == 3) {
            const District::Instance* district = City::CManager::GetDistrict(current.id);
            if (!district || (!district->CanAttack() && !district->IsCityCenter())) continue;
            current.threshold =
                (excessDamageFraction * FixedPoint(
                    district->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON))).AsInt() -
                district->GetDamage(DefenseTypes::DISTRICT_DEFENSE_GARRISON);
            current.location = district->GetLocation();
            current.garrisonHeal = Context::Globals::GetParameters()->COMBAT_HEAL_CITY_GARRISON();
            current.outerDefense = district->GetMaxDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER) >
                                   district->GetDamage(DefenseTypes::DISTRICT_DEFENSE_OUTER);
        } else {
            continue;
        }

        uint source = 0;
        const Map::UnitContainer& mapUnits = Context::Globals::GetMap()->GetUnits();
        for (const Unit::Instance* unit : units) {
            if (unit->GetMovesRemaining() > FixedPoint(0)) {
                const bool unitHasMoved = unit->HasMoved();
                if (!unit->GetAiPlanner()) continue;
                const Planning::Instance::TargetInformation* const& attackInfo =
                    unit->GetAiPlanner()->TargetInfo(current.id, static_cast<AiTargetType>(-1));
                if (!attackInfo) {
                    ++source;
                    continue;
                }

                const bool retreatingCombatUnit = unit->GetDefinition()->IsUseMaxMeleeTrainedStrength();
                const uint layer = unit->GetLocationLayer();
                for (int attack = 0; attack < attackInfo->NumAttackPositions; ++attack) {
                    const bool satisfyEqualAttack = !mustBeEqualAttack ||
                        target.TargetType == TARGET_HIGH_PRIORITY_UNIT || retreatingCombatUnit ||
                        attackInfo->ExpectedSelfDamage[attack] + attackInfo->ExpectedReturnDamage[attack] <=
                        attackInfo->ExpectedDamage[attack] + attackInfo->ExpectedTargetReturnDamage[attack];
                    const bool allowSurvival = !maximizeSurvival ||
                        target.TargetType == TARGET_HIGH_PRIORITY_UNIT || retreatingCombatUnit ||
                        attackInfo->ExpectedSelfDamage[attack] + attackInfo->ExpectedReturnDamage[attack] <=
                        unit->GetMaxDamage() - unit->GetDamage();
                    const PlotCoord& position = attackInfo->AttackPositions[attack];
                    const int turn = attackInfo->AttackTurn[attack];
                    if (satisfyEqualAttack && allowSurvival) {
                        if (unit->GetAIType() == static_cast<UnitAITypes>(4) && position != unit->GetLocation()) continue;
                        if (turn == 1 && unitHasMoved && position != unit->GetLocation()) continue;

                        const Map::ComponentIDFixedVector& plotUnits = mapUnits.GetUnits(position, layer);
                        if (plotUnits.size()) {
                            bool validLocation = true;
                            for (const Player::ComponentID& unitId : plotUnits) {
                                const Unit::Instance* plotUnit = Unit::CManager::GetUnit(unitId);
                                if (plotUnit && !plotUnit->IsDelayedDeath() && unitId != target.TargetId &&
                                    (unitId.GetOwner() != unit->GetOwner() ||
                                     plotUnit->GetAiController() != unit->GetAiController() ||
                                     plotUnit->GetMovesRemaining() == FixedPoint(0))) {
                                    if (unit->GetFormationClass() == Unit::CManager::GetUnit(unitId)->GetFormationClass()) {
                                        validLocation = false;
                                        break;
                                    }
                                }
                            }
                            if (!validLocation) continue;
                        }

                        AttackInfo attackPotential(static_cast<int>(source), targetIndex,
                                                   attackInfo->ExpectedDamage[attack], turn);
                        auto positionInfo = std::find_if(
                            potentialAttacks.begin(), potentialAttacks.end(),
                            [position](const PlotInfo& plot) { return plot.location == position; });
                        if (positionInfo != potentialAttacks.end()) {
                            positionInfo->attacks.push_back(attackPotential);
                        } else {
                            PlotInfo& newPlot = potentialAttacks.emplace_back();
                            newPlot.location = position;
                            newPlot.attacks.push_back(attackPotential);
                        }
                    }
                }
            }
            ++source;
        }
    }

    using namespace GENERALIZEDASSIGNMENT_ALGORITHM;
    // Linux XP2 RVA 0x21a22c0
    const auto profit = [&](unsigned int unit, unsigned int plot, unsigned int) {
        int best = 0;
        auto& attacks = potentialAttacks[plot].attacks;
        auto attack = std::find_if(attacks.begin(), attacks.end(),
            [unit](const AttackInfo& info) { return info.unit == static_cast<int>(unit); });
        while (attack != attacks.end()) {
            const TargetDamageInfo& goal = targetDamageInfo[attack->target];
            if (std::find(goal.assigned.begin(), goal.assigned.end(), unit) != goal.assigned.end())
                return static_cast<unsigned int>((goal.damage >= goal.threshold ? 100 : 0) +
                                                 attack->damage / attack->turn);
            attack->profit = goal.damage < goal.threshold ? attack->damage / attack->turn
                                                         : 100 - goal.damage + goal.threshold;
            if (goal.barbarian) attack->profit = static_cast<int>(float(attack->profit) * 0.8f);
            best = std::max(best, attack->profit);
            attack = std::find_if(attack + 1, attacks.end(),
                [unit](const AttackInfo& info) { return info.unit == static_cast<int>(unit); });
        }
        return static_cast<unsigned int>(best);
    };
    const auto setup = [](IntVector&) {};
    const auto unitWeight = [](unsigned int, unsigned int) { return 1u; };
    const auto plotCapacity = [](unsigned int) { return 1u; };
    const auto assign = [&](unsigned int unit, int plot, int oldPlot, int) {
        [[maybe_unused]] const auto& existingUnit = units[unit];
        if (oldPlot >= 0) {
            PlotInfo& previous = potentialAttacks[oldPlot];
            auto attack = std::find_if(previous.attacks.begin(), previous.attacks.end(),
                [unit](const AttackInfo& info) { return info.unit == static_cast<int>(unit); });
            while (attack != previous.attacks.end()) {
                TargetDamageInfo& goal = targetDamageInfo[attack->target];
                auto assigned = std::find(goal.assigned.begin(), goal.assigned.end(), static_cast<int>(unit));
                if (assigned != goal.assigned.end()) {
                    goal.assigned.erase(std::remove(goal.assigned.begin(), goal.assigned.end(),
                                                    static_cast<int>(unit)), goal.assigned.end());
                    if (attack->turn == 1) goal.damage -= attack->damage;
                }
                attack = std::find_if(attack + 1, previous.attacks.end(),
                    [unit](const AttackInfo& info) { return info.unit == static_cast<int>(unit); });
            }
            previous.assignedUnit = -1;
            previous.assignedTarget = -1;
        }

        PlotInfo& destination = potentialAttacks[plot];
        const int displaced = destination.assignedUnit;
        if (displaced >= 0) {
            const int target = destination.assignedTarget;
            TargetDamageInfo& goal = targetDamageInfo[target];
            auto attack = std::find_if(destination.attacks.begin(), destination.attacks.end(),
                [displaced, target](const AttackInfo& info) {
                    return info.unit == displaced && info.target == target;
                });
            if (attack != destination.attacks.end()) {
                goal.assigned.erase(std::remove(goal.assigned.begin(), goal.assigned.end(), displaced),
                                    goal.assigned.end());
                if (attack->turn == 1) goal.damage -= attack->damage;
            }
        }
        const auto bestAttack = std::max_element(destination.attacks.begin(), destination.attacks.end(),
            [unit](const AttackInfo& left, const AttackInfo& right) {
                const bool leftOther = left.unit != static_cast<int>(unit);
                const bool rightOther = right.unit != static_cast<int>(unit);
                return leftOther != rightOther ? leftOther : left.profit < right.profit;
            });
        if (bestAttack != destination.attacks.end() && bestAttack->unit == static_cast<int>(unit)) {
            TargetDamageInfo& goal = targetDamageInfo[bestAttack->target];
            goal.assigned.push_back(static_cast<int>(unit));
            if (bestAttack->turn == 1) goal.damage += bestAttack->damage;
            destination.assignedUnit = static_cast<int>(unit);
            destination.assignedTarget = bestAttack->target;
        }
        return displaced;
    };
    // Linux XP2 RVA 0x21a2bd0
    const auto singleKnapsack = [](IntVector weights, IntVector profits, unsigned int capacity) {
        IntVector selected;
        selected.assign(weights.size(), 0);
        if (capacity) {
            const auto best = std::max_element(profits.begin(), profits.end());
            if (best != profits.end() && *best > 0) selected[best - profits.begin()] = 1;
        }
        return selected;
    };
    IntVector assignments = generalized_assignment(
        units.size(), potentialAttacks.size(), setup, profit, unitWeight, plotCapacity,
        assign, singleKnapsack, 1);

    for (uint i = 0; i < units.size(); ++i) {
        const auto& existingUnit = units[i];
        CombatOrders& order = orders[i];
        const int assignment = assignments[i];
        if (assignment < 0) continue;
        const PlotInfo& position = potentialAttacks[assignment];
        const AttackInfo* attack = std::find_if(position.attacks.begin(), position.attacks.end(),
            [i](const AttackInfo& info) { return info.unit == static_cast<int>(i); });
        while (attack != position.attacks.end()) {
            auto unitsAssigned = targetDamageInfo[attack->target].assigned;
            if (std::find(unitsAssigned.begin(), unitsAssigned.end(), i) != unitsAssigned.end()) break;
            attack = std::find_if(attack + 1, position.attacks.end(),
                [i](const AttackInfo& info) { return info.unit == static_cast<int>(i); });
        }
        if (attack == position.attacks.end()) continue;
        order.SourceUnit = existingUnit->GetComponentID();
        order.MovePosition = position.location;
        order.CurrentPosition = existingUnit->GetLocation();
        order.AttackPosition = attack->turn == 1 ? targetDamageInfo[attack->target].location : PlotCoord();
        order.MoveIndex = 1;
        order.MyDamage = existingUnit->GetDamage();
        order.TargetIsReligious = targetDamageInfo[attack->target].religious;
        order.TargetMustBeCaptured = targetDamageInfo[attack->target].capture;
        order.TargetMustBePlundered = targetDamageInfo[attack->target].plunder;
    }

    const Map::Instance* map = Context::Globals::GetMap();
    const auto orderSort = [map](const CombatOrders& left, const CombatOrders& right) {
        if (left.MovePosition.IsValid() != right.MovePosition.IsValid())
            return left.MovePosition.IsValid();
        if (left.CurrentPosition.IsValid() != right.CurrentPosition.IsValid())
            return !left.CurrentPosition.IsValid();
        if (left.MovePosition.IsValid() && left.MovePosition == right.CurrentPosition) return false;
        if (left.CurrentPosition.IsValid() && left.CurrentPosition == right.MovePosition) return true;
        const int leftDistance = map->GetPlotDistance(left.CurrentPosition, left.MovePosition);
        const int rightDistance = map->GetPlotDistance(right.CurrentPosition, right.MovePosition);
        if (leftDistance != rightDistance) return leftDistance < rightDistance;
        if (left.MyDamage != right.MyDamage) return left.MyDamage < right.MyDamage;
        return left.SourceUnit.GetID() < right.SourceUnit.GetID();
    };
    eastl::stable_sort(orders.begin(), orders.end(), orderSort);
}

// Linux XP2 RVA 0x219e910
void Tactical::ExecuteAttack(const CombatOrderVector& orders) {
    const Map::Instance* map = Context::Globals::GetMap();
    const Map::UnitContainer& mapUnits = map->GetUnits();
    const Player::Units& unitList = m_pPlayer->GetUnits();
    for (const CombatOrders& order : orders) {
        if (order.MoveIndex < 0) continue;
        Unit::Instance* unit = unitList.Find(order.SourceUnit.GetID());
        if (!unit || unit->IsDelayedDeath()) continue;
        if (unit->GetLocation() != order.MovePosition) {
            Unit::Operations::Manager::Edit().Add(
                unit, Unit::Operations::SwapUnits::MakeRequest(order.MovePosition.x, order.MovePosition.y, 0),
                Unit::Operations::USE_REQUEST);
            if (unit->GetLocation() != order.MovePosition) {
                const Map::ComponentIDFixedVector& plotUnits =
                    mapUnits.GetUnits(order.MovePosition, unit->GetLocationLayer());
                if (Unit::Placement::HasVisibleEnemyUnit(m_pPlayer->GetID(), plotUnits)) continue;
                if (Unit::Placement::GetFriendlyUnitsOfTypeCount(unit->GetFormation(), plotUnits, false)) continue;
                Unit::Operations::Request request =
                    Unit::Operations::MoveTo::MakeRequest(order.MovePosition.x, order.MovePosition.y, 0);
                Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
            }
        }
    }

    for (const CombatOrders& order : orders) {
        if (order.MoveIndex < 0 || order.TargetMustBeCaptured) continue;
        Unit::Instance* unit = unitList.Find(order.SourceUnit.GetID());
        if (!unit || unit->IsDelayedDeath() || !unit->CanMove() || unit->GetBombardCombat() <= 0) continue;
        if (order.AttackPosition.IsValid()) {
            Unit::Operations::Request request;
            Unit::Operations::RangeAttack::MakeRequest(order.AttackPosition, &request);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        }
        if (order.TargetMustBePlundered) {
            Unit::Commands::Request request = Unit::Commands::PlunderTradeRoute::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        if (order.TargetIsReligious) {
            Unit::Commands::Request request = Unit::Commands::CondemnHeretic::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
        RemoveUnitFromTurnList(unit->GetID());
    }

    for (const CombatOrders& order : orders) {
        if (order.MoveIndex < 0 || order.TargetMustBeCaptured) continue;
        Unit::Instance* unit = unitList.Find(order.SourceUnit.GetID());
        // Assigned orders retain their source unit until delayed destruction.
        const bool preferMelee = unit->GetCombat(false) > unit->GetRangedCombat() &&
            unit->GetAiPlanner() &&
            unit->GetAiPlanner()->CanReach(order.AttackPosition, 1, false, 0, nullptr);
        if (!unit || unit->IsDelayedDeath() || !unit->CanMove() || unit->GetRangedCombat() <= 0 || preferMelee)
            continue;
        if (order.AttackPosition.IsValid()) {
            Unit::Operations::Request request;
            Unit::Operations::RangeAttack::MakeRequest(order.AttackPosition, &request);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        }
        if (order.TargetMustBePlundered) {
            Unit::Commands::Request request = Unit::Commands::PlunderTradeRoute::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        if (order.TargetIsReligious) {
            Unit::Commands::Request request = Unit::Commands::CondemnHeretic::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
        RemoveUnitFromTurnList(unit->GetID());
    }

    for (const CombatOrders& order : orders) {
        if (order.MoveIndex < 0) continue;
        Unit::Instance* unit = unitList.Find(order.SourceUnit.GetID());
        if (!unit || unit->IsDelayedDeath()) continue;
        if (order.AttackPosition.IsValid()) {
            Unit::Operations::Request request;
            Unit::Operations::MoveTo::MakeRequest(order.AttackPosition, &request);
            request.pkParameters->SetModifiers(0x10);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        }
        if (order.TargetMustBePlundered) {
            Unit::Commands::Request request = Unit::Commands::PlunderTradeRoute::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        if (order.TargetIsReligious) {
            Unit::Commands::Request request = Unit::Commands::CondemnHeretic::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        }
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
        RemoveUnitFromTurnList(unit->GetID());
    }
}

// Linux XP2 RVA 0x2195e90
void Tactical::InitArchive() {
    m_syncArchive.SetID(m_pPlayer->IsParticipant()
        ? Player::ComponentID{m_pPlayer->GetID(), 0, Player::ComponentID::AI_TACTICAL}.GetBits()
        : UINT32_MAX);
    Context::Globals::GetLogging()->SetLogFileName(
        AI_TACTICAL_LOGGING, L"AI_Tactical.csv", 0,
        "Game Turn, Player, Category, Target Type, Target Info, Unit Info, Extra");
    Context::Globals::GetLogging()->SetTypeEnabled(
        AI_TACTICAL_LOGGING, Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

// Linux XP2 RVA 0x2196920
void Tactical::PlotBarbarianCampMoves() {
    Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_BARBARIAN_CAMP) continue;

        const Map::Instance* map = Context::Globals::GetMap();
        const Map::Plot::Instance* plot = map->GetPlot(it->Location);
        if (!plot) continue;
        if (!FindClosestUnit(plot, 2, static_cast<UnitAITypes>(-1))) continue;

        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, %s, , %s (%d), AT: %d %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(),
                         m_pPlayer->GetID(), "Barb. Camp Attack",
                         Targets::TargetName(TARGET_BARBARIAN_CAMP),
                         Definitions::GetUnitDefinitions()
                             .At(uint(m_UnitsForMove[0].GetUnitType()))
                             ->GetUnitType(),
                         m_UnitsForMove[0].GetID(), plot->GetLocation().x,
                         plot->GetLocation().y);
        }
        ExecuteMoveToPlot(it->Location, true);
    }
}

// Linux XP2 RVA 0x21977f0
void Tactical::PlotGoodyHutMoves() {
    Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_GOODY_HUT) continue;

        const Map::Instance* map = Context::Globals::GetMap();
        const Map::Plot::Instance* plot = map->GetPlot(it->Location);
        if (!FindUnitsInStrikingDistance(plot, 2, false, false, static_cast<UnitAITypes>(-1)))
            continue;

        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, %s, %s, %s (%d), Available Units: %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(),
                         m_pPlayer->GetID(), "Get Goody Hut",
                         Targets::TargetName(TARGET_GOODY_HUT), "Goody Hut",
                         Definitions::GetUnitDefinitions()
                             .At(uint(m_UnitsForMove[0].GetUnitType()))
                             ->GetUnitType(),
                         m_UnitsForMove[0].GetID(), m_UnitsForMove.size());
        }
        ExecuteMoveToPlot(it->Location, false);
    }
}

// Linux XP2 RVA 0x21987b0
void Tactical::PlotWanderMoves() {
    const Map::Instance* pMap = Context::Globals::GetMap();
    Player::Units& kUnitList = m_pPlayer->EditUnits();
    const ImprovementTypes eCamp =
        pMap->GetImprovementBuilder().GetBarbarianCampImprovement();
    (void)eCamp;
    const InfluenceMap& influenceMap = m_pPlayer->GetInfluenceMap();
    const Map::Player::Visibility::Instance& visibility =
        Context::Globals::GetPlayerVisibility(m_pPlayer->GetID());
    Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);

    IdList::const_iterator it;
    for (it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end(); ++it) {
        Unit::Instance* pUnit = kUnitList.Find(*it);
        if (pUnit && static_cast<int>(pUnit->GetAIType()) >= 3 &&
            !pUnit->HasProcessedTurn()) {
            Utilities::WeightedVector<PlotCoord, 1> kTargetList;
            const Planning::Instance* planning = pUnit->GetAiPlanner();
            if (!planning) continue;

            const uint uiLayerID = pUnit->GetLocationLayer();
            for (const Planning::Instance::MoveInformation& goal : *planning) {
                const Map::ComponentIDFixedVector& plotUnits =
                    Context::Globals::GetMap()->GetUnits().GetUnits(goal.ReachablePosition, uiLayerID);
                if (Unit::Placement::HasVisibleEnemyUnit(m_pPlayer->GetID(), plotUnits))
                    continue;
                if (Unit::Placement::GetFriendlyUnitsOfTypeCount(
                        pUnit->GetFormation(), plotUnits, false) != 0)
                    continue;

                if (goal.NumTurns != 1) continue;
                int weight = 2;
                if (influenceMap.GetInfluence(goal.ReachablePosition) != 0)
                    weight = plotUnits.size() == 0 ? 1 : 4;
                if (!visibility.IsRevealed(goal.ReachablePosition) ||
                    plotUnits.size() != 0)
                    weight *= 2;
                kTargetList.push_back(goal.ReachablePosition, weight);
            }

            if (kTargetList.size() > 0) {
                auto random = fastdelegate::MakeDelegate(
                    Context::Globals::GetGame(), &Game::Instance::GetRandNum);
                const PlotCoord kTarget = kTargetList.ChooseAtRandom(&random, "Random Direction");
                Unit::Operations::Manager::Edit().Add(
                    pUnit,
                    Unit::Operations::MoveTo::MakeRequest(kTarget.x, kTarget.y, 0),
                    Unit::Operations::USE_REQUEST);
                if (log && log->IsEnabled()) {
                    log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(),
                                 m_pPlayer->GetID(), "Wander",
                                 Definitions::GetUnitDefinitions()
                                     .At(uint(pUnit->GetType()))
                                     ->GetUnitType(),
                                 pUnit->GetID(), kTarget.x, kTarget.y);
                }
            }
            pUnit->FinishMoves();
            pUnit->SetProcessedTurn(true);
        }
    }
}

// Linux XP2 RVA 0x21998f0
void Tactical::PlotAttackDistrictMoves() {
    Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_ENEMY_COMBAT_DISTRICT) continue;
        const District::Instance* enemy = City::CManager::GetDistrict(it->TargetId);
        if (!enemy) continue;
        if (!FindUnitsInStrikingDistance(enemy->GetPlot(), 2, true, true,
                                         static_cast<UnitAITypes>(-1)))
            continue;

        UnitList units;
        units.reserve(m_UnitsForMove.size());
        for (TacticalUnit& tacUnit : m_UnitsForMove) {
            const Player::Units& unitList = m_pPlayer->GetUnits();
            units.push_back(unitList.Find(tacUnit.GetID()));
        }

        CombatOrderVector orders;
        const Map::Instance* map = Context::Globals::GetMap();
        const PlotCoord& enemyLocation = enemy->GetLocation();
        PlanCombatMoves(
            units,
            m_pPlayer->GetTargets().GetTargetList().Filter(
                // Linux XP2 RVA 0x21a12c0
                [map, enemyLocation](const AiTarget& candidate) {
                    return candidate.TargetType == TARGET_ENEMY_COMBAT_DISTRICT &&
                           map->GetPlotDistance(enemyLocation, candidate.Location) < 6;
                }),
            orders, false, true);

        if (log && log->IsEnabled()) {
            for (CombatOrders& order : orders) {
                if (order.MoveIndex < 0) continue;
                const Player::Units& unitList = m_pPlayer->GetUnits();
                const Unit::Instance* tacUnit = unitList.Find(order.SourceUnit.GetID());
                log->Message(
                    "%d, %d, %s, %s, %s (%d), %s (%d), Expected Damage: %d",
                    Context::Globals::GetGame()->GetCurrentGameTurn(),
                    m_pPlayer->GetID(), "Attack City District",
                    Targets::TargetName(TARGET_ENEMY_COMBAT_DISTRICT),
                    Definitions::GetDistrictDefinitions()
                        .At(uint(enemy->GetType()))
                        ->GetDistrictType(),
                    enemy->GetID(),
                    Definitions::GetUnitDefinitions()
                        .At(uint(tacUnit->GetType()))
                        ->GetUnitType(),
                    tacUnit->GetID(), order.ExpectedDamage);
            }
        }
        ExecuteAttack(orders);
    }
}

// Linux XP2 RVA 0x2199cf0
void Tactical::PlotAirAssaultMoves() {
    const Player::Units& unitList = m_pPlayer->GetUnits();
    const Targets& targets = m_pPlayer->GetTargets();
    const Map::Instance* map = Context::Globals::GetMap();
    Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);

    for (uint& tacUnit : m_CurrentTurnUnits) {
        Unit::Instance* unit = unitList.Find(tacUnit);
        if (!unit || unit->IsDelayedDeath() ||
            !(unit->GetMovesRemaining() > FixedPointT<8u>(0)) ||
            unit->GetDomain() != static_cast<DomainTypes>(1))
            continue;

        int bestPriority = 0;
        int bestDistance = -1;
        PlotCoord attackAt;
        for (const AiTarget& target : targets) {
            const int distance = map->GetPlotDistance(target.Location, unit->GetLocation());
            if (distance > unit->GetRange()) continue;

            if (target.TargetType == TARGET_ENEMY_COMBAT_DISTRICT ||
                target.TargetType == TARGET_ENEMY_PASSIVE_DISTRICT) {
                if (target.IsCurrentlyVisible &&
                    (bestPriority < 4 ||
                     (bestPriority == 4 && (bestDistance < 0 || bestDistance > distance))) &&
                    unit->GetBombardCombat() > unit->GetRangedCombat()) {
                    bestPriority = 4;
                    bestDistance = distance;
                    attackAt = target.Location;
                }
            } else if (target.TargetType == TARGET_ENEMY_IMPROVEMENT) {
                if (target.IsCurrentlyVisible &&
                    (bestPriority < 3 ||
                     (bestPriority == 3 && (bestDistance < 0 || bestDistance > distance))) &&
                    unit->GetBombardCombat() > unit->GetRangedCombat()) {
                    bestPriority = 3;
                    bestDistance = distance;
                    attackAt = target.Location;
                }
            } else if (target.TargetType == TARGET_AIR_UNIT) {
                if ((bestPriority < 2 ||
                     (bestPriority == 2 && (bestDistance < 0 || bestDistance > distance))) &&
                    unit->GetBombardCombat() <= unit->GetRangedCombat()) {
                    bestPriority = 2;
                    bestDistance = distance;
                    attackAt = target.Location;
                }
            } else if (target.TargetType >= TARGET_LOW_PRIORITY_UNIT &&
                       target.TargetType <= TARGET_HIGH_PRIORITY_UNIT) {
                if (bestPriority < 1 ||
                    (bestPriority == 1 && (bestDistance < 0 || bestDistance > distance))) {
                    bestPriority = 1;
                    bestDistance = distance;
                    attackAt = target.Location;
                }
            }
        }

        if (attackAt.IsValid()) {
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, , , %s (%d), Air Assault at: %d %d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(),
                             m_pPlayer->GetID(), "AIR: Deploy",
                             Definitions::GetUnitDefinitions()
                                 .At(uint(unit->GetType()))
                                 ->GetUnitType(),
                             unit->GetID(), attackAt.x, attackAt.y);
            }
            Unit::Operations::Request req;
            Unit::Operations::AirAttack::MakeRequest(attackAt, &req);
            Unit::Operations::Manager::Edit().Add(
                unit, req, Unit::Operations::USE_REQUEST);
            unit->FinishMoves();
            unit->SetProcessedTurn(true);
        }
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
    }
}

// Linux XP2 RVA 0x219a1e0
void Tactical::PlotAirDeployMoves() {
    const Player::Units& unitList = m_pPlayer->GetUnits();
    const Map::Instance* map = Context::Globals::GetMap();
    Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);

    IdList::const_iterator it = m_CurrentTurnUnits.begin();
    const IdList::const_iterator turnEnd = m_CurrentTurnUnits.end();
    for (; it != turnEnd; ++it) {
        Unit::Instance* unit = unitList.Find(*it);
        if (!unit || unit->IsDelayedDeath() ||
            !(unit->GetMovesRemaining() > FixedPointT<8u>(0)) ||
            unit->GetDamage() != 0 || unit->GetDomain() != static_cast<DomainTypes>(1))
            continue;

        if (ObjectPairing::Manager::GetInstance().GetParent(unit->GetComponentID()).IsInvalid()) continue;
        if (std::strcmp(unit->GetDefinition()->GetPromotionClass(),
                        "PROMOTION_CLASS_AIR_BOMBER") == 0)
            continue;

        const PlayerTypes owner = m_pPlayer->GetID();
        PlotCoord defenseLocation;
        const uint range = unit->GetRange();
        auto undefendedDistrict =
            // Linux XP2 RVA 0x21a1560
            [owner, &defenseLocation](const Map::Plot::Instance* mapPlot) {
                if (defenseLocation.IsValid()) return;
                if (mapPlot->GetCityAttributes().GetDistrictType() ==
                    static_cast<DistrictTypes>(-1))
                    return;
                if (Combat::Manager::GetBestInterceptor(
                        mapPlot->GetLocation(), nullptr, owner, static_cast<PlayerTypes>(-1), nullptr, 0))
                    return;
                defenseLocation = mapPlot->GetLocation();
            };
        map->IterateNeighbors(unit->GetPlot(), range, undefendedDistrict);
        if (!defenseLocation.IsValid()) continue;

        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(),
                         m_pPlayer->GetID(), "AIR: Deploy",
                         Definitions::GetUnitDefinitions()
                             .At(uint(unit->GetType()))
                             ->GetUnitType(),
                         unit->GetID(), defenseLocation.x,
                         defenseLocation.y);
        }
        Unit::Operations::Request req;
        Unit::Operations::Deploy::MakeRequest(defenseLocation, &req);
        Unit::Operations::Manager::Edit().Add(
            unit, req, Unit::Operations::USE_REQUEST);
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
    }
}

// Linux XP2 RVA 0x219a540
void Tactical::PlotAirRebaseMoves() {
    const Map::Instance* const map = Context::Globals::GetMap();
    Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);

    for (uint& tacUnit : m_CurrentTurnUnits) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(tacUnit);
        if (unit && !unit->IsDelayedDeath() && unit->GetDomain() == DomainTypes::DOMAIN_AIR &&
            unit->GetMovesRemaining() > FixedPointT<8u>(0)) {
            bool mustRebase = false;
            PlotCoord preferredRebase;
            if (unit->GetDamage() >= unit->GetMaxDamage() * 0.5f) {
                mustRebase = true;
            }
            eastl::vector<uint, eastl::allocator> targetPlots;
            targetPlots.reserve(0x40);
            Rules::Movement::Get().GetReBaseLocations(unit, unit->GetPlot(),
                                                      targetPlots);

            int minDistance = -1;
            for (uint& plotIndex : targetPlots) {
                const Map::Plot::Instance* const& mapPlot = map->GetPlot(plotIndex);
                const Player::CityID cityId =
                    mapPlot->GetCityAttributes().GetOwningCity();
                if (!cityId.IsValid()) continue;
                const City::Instance* const city = City::CManager::GetCity(cityId);
                if (!city) continue;

                bool cityHasAircraft = false;
                for (const uint& district : city->GetDistricts()) {
                    ObjectPairing::Manager& kPairingMgr =
                        ObjectPairing::Manager::GetInstance();
                    for (const Player::ComponentID& districtChild : kPairingMgr.GetChildren(
                             Player::ComponentID(city->GetOwner(), district, Player::ComponentID::DISTRICT))) {
                        if (districtChild.GetType() != Player::ComponentID::UNIT)
                            continue;
                        const Unit::Instance* const childUnit =
                            Unit::CManager::GetUnit(districtChild);
                        if (childUnit && childUnit->GetDomain() == DomainTypes::DOMAIN_AIR) {
                            cityHasAircraft = true;
                            break;
                        }
                    }
                }

                int numCitiesUnderThreat = 0;
                const UnitPromotionClassTypes fighterClass =
                    GameCore::Types::GetIndex(static_cast<UnitPromotionClassTypes>(
                        Utilities::MakeHash("PROMOTION_CLASS_AIR_FIGHTER")));
                const int numFighters =
                    m_pPlayer->GetStats().GetNumUnitsOfPromotionClass(fighterClass);
                for (const City::Instance& playerCity : m_pPlayer->GetCities()) {
                    if (playerCity.GetCityBuildAI().IsUnderThreat())
                        ++numCitiesUnderThreat;
                }

                if (city->GetCityBuildAI().IsUnderThreat() && !cityHasAircraft &&
                    numFighters >= numCitiesUnderThreat &&
                    unit->GetPlot()->GetCityAttributes().GetOwningCity() != cityId) {
                    mustRebase = true;
                    preferredRebase = mapPlot->GetLocation();
                    break;
                } else if (minDistance < 0 ||
                           map->GetPlotDistance(plotIndex, unit->GetPlot()->GetIndex()) < minDistance) {
                    preferredRebase = mapPlot->GetLocation();
                    minDistance = map->GetPlotDistance(plotIndex, unit->GetPlot()->GetIndex());
                }
            }

            if (!mustRebase || !preferredRebase.IsValid()) continue;
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(),
                             m_pPlayer->GetID(), "AIR: Rebase",
                             Definitions::GetUnitDefinitions()
                                 .At(uint(unit->GetType()))
                                 ->GetUnitType(),
                             unit->GetID(), preferredRebase.x,
                             preferredRebase.y);
            }
            Unit::Operations::Request req;
            Unit::Operations::ReBase::MakeRequest(preferredRebase, &req);
            Unit::Operations::Manager::Edit().Add(
                unit, req, Unit::Operations::USE_REQUEST);
            unit->FinishMoves();
            unit->SetProcessedTurn(true);

        }
    }
}

// Linux XP2 RVA 0x219aba0
void Tactical::PlotLeaderFormationMoves() {
    m_UnitsForMove.clear();
    Interfaces::ILogFile1* log =
        Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    IdList::iterator it = m_CurrentTurnUnits.begin();
    for (; it != m_CurrentTurnUnits.end(); ++it) {
        const Player::Units& unitList = m_pPlayer->GetUnits();
        const Unit::Instance* unit = unitList.Find(*it);
        if (unit && !unit->IsDelayedDeath()) {
            if (unit->GetGreatPerson().IsGreatPerson() && unit->GetFormation()->GetUnits().size() == 1) {
                const Planning::Instance* const& aiPlanner = unit->GetAiPlanner();
                if (!aiPlanner) continue;

                const Unit::Instance* bestUnit = nullptr;
                const Map::Plot::Instance* bestPlot = nullptr;
                int bestCombatValue = 0;
                int bestDistance = 0;
                for (const Unit::Instance& combatUnit : m_pPlayer->GetUnits()) {
                    if (combatUnit.IsDelayedDeath() ||
                        !combatUnit.GetLocation().IsValid())
                        continue;
                    if ((combatUnit.GetAiController() == UINT32_MAX ||
                         combatUnit.GetAiController() == m_controlId.get()) &&
                        combatUnit.GetDomain() == unit->GetDomain() &&
                        combatUnit.GetCombat(false) > 0 &&
                        !combatUnit.GetFormation()->IncludesUnitOfClass(unit->GetFormationClass())) {
                        if (aiPlanner->CanReach(combatUnit.GetLocation(), 2, false, 0,
                                                nullptr)) {
                            if (bestUnit == nullptr || combatUnit.GetCombat(false) > bestCombatValue) {
                                bestCombatValue = combatUnit.GetCombat(false);
                                bestUnit = &combatUnit;
                                bestPlot = combatUnit.GetPlot();
                            }
                        } else if (bestCombatValue == 0 || !bestUnit) {
                            const int distance = Context::Globals::GetMap()->GetPlotDistance(
                                combatUnit.GetLocation(), unit->GetLocation());
                            if (bestUnit == nullptr || distance < bestDistance) {
                                bestDistance = distance;
                                bestUnit = &combatUnit;
                                bestPlot = combatUnit.GetPlot();
                            }
                        }
                    }
                }

                if (bestUnit) {
                    TacticalUnit tacUnit;
                    tacUnit.SetID(unit->GetID());
                    tacUnit.SetUnitType(unit->GetType());
                    tacUnit.SetAuxIntData(bestUnit->GetID());
                    tacUnit.SetTarget(bestPlot);
                    m_UnitsForMove.push_back(tacUnit);
                }
                if (log && log->IsEnabled() && bestUnit) {
                    log->Message("%d, %d, %s, , , %s (%d), %d %d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(),
                                 m_pPlayer->GetID(), "Leader Formation",
                                 Definitions::GetUnitDefinitions()
                                     .At(uint(unit->GetType()))
                                     ->GetUnitType(),
                                 unit->GetID(), bestPlot->GetX(),
                                 bestPlot->GetY());
                }
            }
        }
    }
    if (m_UnitsForMove.size()) ExecuteLeaderFormationMoves();
}

// Linux XP2 RVA 0x21a0590
void Tactical::ExecutePromotions() {
    auto it = m_UnitsForMove.begin();
    if (it == m_UnitsForMove.end()) return;
    do {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(it->GetID());
        if (unit) {
            GameEffects::DatabaseUtility& databaseUtility =
                Context::Globals::GetGame()->GetGameEffects()->GetDatabaseUtility();
            const char* const modifierQuery = GameEffects::DatabaseUtility::GetUnitPromotionModifiersSql();
            const Unit::Experience& experience = unit->GetExperience();
            UnitPromotionTypes bestPromotion = static_cast<UnitPromotionTypes>(-1);
            FixedPoint bestValue(0);
            const FixedPoint discount = m_pPlayer->GetGrandStrategicAI().GetPlayerDiscount();
            for (const auto& promotion : Definitions::GetUnitPromotionDefinitions()) {
                const UnitPromotionTypes promotionType =
                    static_cast<UnitPromotionTypes>(promotion->GetCollectionIndex());
                if (experience.CanEarnPromotion(promotionType, false)) {
                    GameEffects::ModifierDefinitionReferenceList modifiers =
                        databaseUtility.GetModifierDefinitions(modifierQuery, promotion->GetUnitPromotionType());
                    ::Types::Vector<ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0>> modifierList;
                    modifierList.reserve(static_cast<unsigned>(modifiers.size()));
                    for (auto& mod : modifiers) {
                        ModifierAnalyzer& analyzer = modifierList.emplace_back();
                        Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer()
                            .InitializeModifierAnalysis(mod, analyzer);
                    }

                    const FixedPoint value = ValueManager::Value(promotionType, discount, 0,
                        Context::Globals::GetGame()->GetGlobalAi().GetHorizon(ValueHorizon::SHORT),
                        *unit, &modifierList);
                    if (value > bestValue) {
                        bestValue = value;
                        bestPromotion = promotionType;
                    }
                }
            }

            if (bestPromotion != static_cast<UnitPromotionTypes>(-1)) {
                Unit::Operations::Manager::Edit().GetQueue(unit).Clear();
                Unit::Commands::Request request;
                Unit::Commands::Promote::MakeRequests(bestPromotion, &request);
                if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                    Unit::Commands::Manager::Edit().Start(unit, request);
                unit->SetProcessedTurn(true);
                RemoveUnitFromTurnList(unit->GetID());
            }
        }
    } while (++it != m_UnitsForMove.end());
}

// Linux XP2 RVA 0x219d470
void Tactical::ExecuteCampDefense(const PlotCoord& campLocation) {
    const Player::Units& units = m_pPlayer->GetUnits();

    for (TacticalUnit tacticalUnit : m_UnitsForMove) {
        Unit::Instance* unit = units.Find(tacticalUnit.GetID());
        // FindClosestUnit has already resolved this camp defender.
        const bool isRanged = unit->GetRange() > 0;
        if (!unit || unit->IsDelayedDeath()) continue;

        Unit::Instance* victim = nullptr;
        int bestDamage = 0;
        PlotCoord position;
        bool plunder = false;
        bool condemn = false;
        const Planning::Instance* planner = unit->GetAiPlanner();
        const auto highPriorityThreats = std::count_if(
            planner->GetPotentialTargets().begin(), planner->GetPotentialTargets().end(),
            [](const Planning::Instance::TargetInformation& target) {
                return target.TargetType == TARGET_HIGH_PRIORITY_UNIT && target.NumAttackPositions > 0;
            });
        bool bestAttackNeedsMove = std::find_if(
            planner->GetPotentialTargets().begin(), planner->GetPotentialTargets().end(),
            [](const Planning::Instance::TargetInformation& target) {
                return target.NumAttackPositions > 0 && target.ExpectedTargetReturnDamage[0] == 0;
            }) != planner->GetPotentialTargets().end();

        for (const auto& target : planner->GetPotentialTargets()) {
            if ((!highPriorityThreats || !victim) &&
                (target.TargetType == TARGET_TRADER || target.TargetType == TARGET_RELIGIOUS_UNIT) &&
                unit->GetLocation() == target.TargetLocation) {
                victim = Unit::CManager::EditUnit(target.TargetId);
                position = unit->GetLocation();
                plunder = target.TargetType == TARGET_TRADER;
                condemn = target.TargetType == TARGET_RELIGIOUS_UNIT;
                continue;
            }
            if (target.TargetType != TARGET_HIGH_PRIORITY_UNIT) continue;

            for (int index = 0; index < target.NumAttackPositions; ++index) {
                if (target.AttackTurn[index] > 2) continue;
                const int expectedLoss = target.ExpectedSelfDamage[index] + target.ExpectedReturnDamage[index];
                if (expectedLoss >= unit->GetMaxDamage() - unit->GetDamage()) continue;
                if (victim && target.ExpectedDamage[index] <= bestDamage &&
                    !(bestAttackNeedsMove && target.AttackPositions[index] == campLocation)) continue;

                const bool eliminatesLastThreat = highPriorityThreats == 1 &&
                    target.IsKillAttack[index] && target.AttackTurn[index] == 1;
                if (!eliminatesLastThreat) {
                    if (isRanged) {
                        if (!(target.AttackPositions[index] == campLocation)) continue;
                    } else {
                        if (!bestAttackNeedsMove && !(target.AttackPositions[index] == campLocation)) continue;
                        if (target.ExpectedTargetReturnDamage[index] &&
                            target.ExpectedSelfDamage[index] > target.ExpectedReturnDamage[index]) continue;
                    }
                }

                // The planner records attack positions for live enemy units.
                Unit::Instance* candidate = Unit::CManager::EditUnit(target.TargetId);
                if (candidate->IsDelayedDeath() || !candidate->GetLocation().IsValid()) continue;
                victim = candidate;
                bestAttackNeedsMove = target.AttackPositions[index] != campLocation;
                bestDamage = target.ExpectedDamage[index];
                position = target.AttackPositions[index];
                plunder = false;
                condemn = false;
            }
        }

        if (!victim) {
            ExecuteMoveToPlot(tacticalUnit.GetID(), campLocation, false);
            continue;
        }
        if (unit->GetLocation() != position) ExecuteMoveToPlot(tacticalUnit.GetID(), position, true);
        if (plunder) {
            Unit::Commands::Request request = Unit::Commands::PlunderTradeRoute::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        } else if (condemn) {
            Unit::Commands::Request request = Unit::Commands::CondemnHeretic::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                Unit::Commands::Manager::Edit().Start(unit, request);
        } else if (isRanged) {
            Unit::Operations::Request request;
            Unit::Operations::RangeAttack::MakeRequest(victim->GetLocation(), &request);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        } else {
            Unit::Operations::Request request;
            Unit::Operations::MoveTo::MakeRequest(victim->GetLocation(), &request);
            request.pkParameters->SetModifiers(0x10);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        }
    }
}

// Linux XP2 RVA 0x21991a0
void Tactical::PlotWanderNearCityMoves() {
    const Map::Instance* const& map = Context::Globals::GetMap();
    const Player::Units& units = m_pPlayer->GetUnits();
    const Map::Player::Visibility::Instance& visibility =
        Context::Globals::GetPlayerVisibility(m_pPlayer->GetID());
    Random::RandomNumberDelegate random = fastdelegate::MakeDelegate(
        Context::Globals::GetGame(), &Game::Instance::GetRandNum);
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    if (!m_pPlayer->GetCities().GetList().Size()) return;

    const bool major = m_pPlayer->IsMajor();
    bool wantsGarrison = false;
    const PlotCoord& baseCityLocation = m_pPlayer->GetCities().begin()->GetLocation();
    for (unsigned int& unitId : m_CurrentTurnUnits) {
        Unit::Instance* unit = units.Find(unitId);
        if (unit && int(unit->GetAIType()) >= 2 && unit->GetMovesRemaining() > FixedPoint(0) &&
            (!major || int(unit->GetAIType()) == 4)) {
            Utilities::WeightedVector<PlotCoord, 1> targets;
            const Planning::Instance* planner = unit->GetAiPlanner();
            PlotCoord cityLocation = baseCityLocation;
            if (major) {
                City::Instance* city = m_pPlayer->GetCities().Find(unit->GetBarbarianTribeIndex());
                if (!city) continue;
                cityLocation = city->GetLocation();
                wantsGarrison = city->GetCityBuildAI().DesiresGarrison(unit);
                if (wantsGarrison) targets.push_back(cityLocation, 1);
            }

            if (planner && !wantsGarrison) {
                const unsigned layer = unit->GetLocationLayer();
                const Map::UnitContainer& mapUnits = Map::GetInstance().GetUnits();
                for (const auto& move : *planner) {
                    if (move.NumTurns == 1 && map->GetPlotDistance(cityLocation, move.ReachablePosition) <= 5) {
                        const Map::ComponentIDFixedVector& plotUnits =
                            mapUnits.GetUnits(move.ReachablePosition, layer);
                        if (Unit::Placement::HasVisibleEnemyUnit(m_pPlayer->GetID(), plotUnits)) continue;
                        if (Unit::Placement::GetFriendlyUnitsOfTypeCount(unit->GetFormation(), plotUnits, false))
                            continue;

                        int weight = m_pPlayer->GetInfluenceMap().GetInfluence(move.ReachablePosition) == 0 ? 2 : 1;
                        if (plotUnits.size()) weight += 3;
                        if (!visibility.IsRevealed(move.ReachablePosition) || plotUnits.size()) weight *= 2;
                        targets.push_back(move.ReachablePosition, weight);
                    }
                }
            }

            if (targets.size() > 0) {
                PlotCoord destination = targets.ChooseAtRandom(&random, "Random Direction");
                Unit::Operations::Manager::Edit().Add(
                    unit, Unit::Operations::MoveTo::MakeRequest(destination.x, destination.y, 0),
                    Unit::Operations::USE_REQUEST);
                if (log && log->IsEnabled())
                    log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                                 wantsGarrison ? "Garrison" : "Wander",
                                 Definitions::GetUnitDefinitions().At(uint(unit->GetType()))->GetUnitType(),
                                 unit->GetID(), destination.x, destination.y);
            } else {
                const Map::Plot::Instance* alternate =
                    Unit::Placement::FindAlternateLocation(unit, cityLocation, 3, false, {});
                if (alternate) {
                    Unit::Operations::Manager::Edit().Add(
                        unit, Unit::Operations::MoveTo::MakeRequest(alternate->GetX(), alternate->GetY(), 0x1000),
                        Unit::Operations::USE_REQUEST);
                } else {
                    Unit::Operations::Manager::Edit().Add(
                        unit, Unit::Operations::Fortify::MakeRequest(), Unit::Operations::USE_REQUEST);
                }
                if (log && log->IsEnabled())
                    log->Message("%d, %d, %s, , , %s (%d), Move To: %d %d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                                 "Wander Back to City",
                                 Definitions::GetUnitDefinitions().At(uint(unit->GetType()))->GetUnitType(),
                                 unit->GetID(), cityLocation.x, cityLocation.y);
            }
            unit->FinishMoves();
            unit->SetProcessedTurn(true);
        }
    }
}

// Linux XP2 RVA 0x219ca30
void Tactical::ExecuteAttack(const AiTarget& target, const Map::Plot::Instance* plot,
                             bool mustBeEqualAttack, bool mustSurvive) {
    const Map::Instance* map = Context::Globals::GetMap();
    const Player::Units& units = m_pPlayer->GetUnits();
    ::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0>>::const_iterator it;
    const bool defended = Combat::Manager::GetBestDefender(
        plot->GetLocation(), static_cast<PlayerTypes>(-1), m_pPlayer->GetID(), nullptr, 0) != nullptr ||
        target.TargetType == TARGET_ENEMY_COMBAT_DISTRICT;

    for (it = m_UnitsForMove.begin(); it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = units.Find(it->GetID());
        if (!unit || !unit->CanMove()) continue;
        if ((target.TargetType == TARGET_CIVILIAN || target.TargetType == TARGET_TRADER ||
             target.TargetType == TARGET_RELIGIOUS_UNIT) && unit->GetLocation() != target.Location) {
            Unit::Operations::Request request;
            Unit::Operations::MoveTo::MakeRequest(target.Location, &request);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        }
        if (unit->GetLocation() == target.Location) {
            if (target.TargetType == TARGET_TRADER) {
                Unit::Commands::Request request = Unit::Commands::PlunderTradeRoute::MakeRequest();
                if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                    Unit::Commands::Manager::Edit().Start(unit, request);
            } else if (target.TargetType == TARGET_RELIGIOUS_UNIT) {
                Unit::Commands::Request request = Unit::Commands::CondemnHeretic::MakeRequest();
                if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                    Unit::Commands::Manager::Edit().Start(unit, request);
            }
        }
    }

    if (defended) {
        for (it = m_UnitsForMove.begin(); it != m_UnitsForMove.end(); ++it) {
            Unit::Instance* unit = units.Find(it->GetID());
            if (!unit || !unit->CanMove()) continue;
            if (mustSurvive && it->GetExpectedSelfDamage() * 2 + unit->GetDamage() >= unit->GetMaxDamage())
                continue;
            if (mustBeEqualAttack && it->GetExpectedSelfDamage() > it->GetExpectedTargetDamage()) continue;
            if (unit->GetRangedCombat() <= 0 && unit->GetBombardCombat() <= 0) continue;

            if (map->GetPlotDistance(unit->GetLocation(), plot->GetLocation()) > unit->GetRange()) {
                const Planning::Instance* planner = unit->GetAiPlanner();
                const Map::UnitContainer& mapUnits = Map::GetInstance().GetUnits();
                const unsigned layer = unit->GetLocationLayer();
                PlotCoord position;
                if (planner) {
                    for (const auto& move : *planner) {
                        if (move.NumTurns != 1 || !(move.MovesRemaining > FixedPoint(0)) ||
                            map->GetPlotDistance(move.ReachablePosition, plot->GetLocation()) > unit->GetRange())
                            continue;
                        const Map::ComponentIDFixedVector& occupants =
                            mapUnits.GetUnits(move.ReachablePosition, layer);
                        if (Unit::Placement::GetFriendlyUnitsOfTypeCount(unit->GetFormation(), occupants, false) !=
                            static_cast<uint>(move.ReachablePosition == unit->GetLocation())) continue;
                        position = move.ReachablePosition;
                        break;
                    }
                    if (!position.IsValid()) {
                        const Formation::Instance* formation = unit->GetFormation();
                        auto testForValidPoint = [&position, formation](const Map::Plot::Instance* ringPlot) {
                            if (!position.IsValid() && Formation::Movement::TestMoveTo(
                                    formation, ringPlot->GetLocation(), 0))
                                position = ringPlot->GetLocation();
                        };
                        map->IterateRing(plot, std::max(1, unit->GetRange()), testForValidPoint);
                    }
                    if (position.IsValid()) {
                        Unit::Operations::Request request;
                        Unit::Operations::MoveTo::MakeRequest(position, &request);
                        Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
                        unit->SetProcessedTurn(true);
                    }
                }
            }

            if (map->GetPlotDistance(unit->GetLocation(), plot->GetLocation()) > unit->GetRange()) continue;
            Unit::Operations::Request request;
            Unit::Operations::RangeAttack::MakeRequest(plot->GetLocation(), &request);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
            unit->FinishMoves();
            unit->SetProcessedTurn(true);
            RemoveUnitFromTurnList(unit->GetID());
        }
    }

    for (it = m_UnitsForMove.begin(); it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = units.Find(it->GetID());
        if (!unit || !unit->CanMove()) continue;
        if (mustSurvive && it->GetExpectedSelfDamage() + unit->GetDamage() >= unit->GetMaxDamage()) continue;
        if (mustBeEqualAttack && it->GetExpectedSelfDamage() > it->GetExpectedTargetDamage()) continue;
        if (defended && (unit->GetRangedCombat() != 0 || unit->GetBombardCombat() != 0)) continue;

        Unit::Operations::Request request =
            Unit::Operations::MoveTo::MakeRequest(plot->GetLocation().x, plot->GetLocation().y, 0);
        request.pkParameters->SetModifiers(0x10);
        Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
        unit->FinishMoves();
        unit->SetProcessedTurn(true);
        RemoveUnitFromTurnList(unit->GetID());
    }
}

// Linux XP2 RVA 0x2195820
Tactical::Tactical()
    : m_syncArchive(*this, "AI::Tactical", AutoVariable::GetSyncManager()),
      m_Initialized(false), m_pPlayer(nullptr),
      m_prioritizedMoves("m_prioritizedMoves", m_syncArchive),
      m_controlId("m_controlId", m_syncArchive, GameCore::INVALID_ID, false),
      m_callbacks(this),
      m_controlPriority("m_controlPriority", m_syncArchive, static_cast<Control::ControlPriority>(1), false) {}

// Linux XP2 RVA 0x2195b70
bool Tactical::Initialize(GameCore::Player::Instance* pPlayer) {
    if (!m_Initialized) {
        m_pPlayer = pPlayer;
        InitArchive();
        m_zombieType = static_cast<UnitAITypes>(Definitions::GetUnitAiTypeDefinitions().FindIndex(0x1b7a9571));
        if (GlobalAi::HasAiPersonality(pPlayer)) {
            const LeaderTypes type = GlobalAi::GetLeaderType(pPlayer);
            if (type != static_cast<LeaderTypes>(-1)) {
                const Definition::Leader* leader =
                    Definitions::GetLeaderDefinitions().At(uint(type));
                const char* leaderName = leader->GetLeaderType();
                m_prioritizedMoves.edit().Initialize(
                    leaderName, pPlayer->GetCivilizationType(),
                    MoveListType::TACTICAL_MOVE_LIST, pPlayer->GetHandicap());
            }
            m_prioritizedMoves.edit().Update();
        }
        Control::Instance* controller =
            m_pPlayer->GetAiControlManager().CreateController(&m_callbacks);
        if (controller) {
            controller->SetRunPriority(static_cast<Control::ControlPriority>(1));
            m_controlId = controller->GetID();
        }
        m_turnActivateSignal = m_pPlayer->GetSignals().OnTurnActivate.Subscribe(
            Message::Slot<Tactical, void, Control::ControlPriority, bool>(
                this, &Tactical::DoTurnActivate));
        m_turnSignal = m_pPlayer->GetSignals().OnDoTurn.Subscribe(
            Message::Slot<Tactical, bool, Control::ControlPriority>(this, &Tactical::DoTurn));
        m_turnEndSignal = m_pPlayer->GetSignals().OnDoTurnEnd.Subscribe(
            Message::Slot<Tactical, void, Control::ControlPriority>(this, &Tactical::DoTurnEnd));
        m_turnDeactivatedSignal = m_pPlayer->GetSignals().OnDoTurnDeactivate.Subscribe(
            Message::Slot<Tactical, void, Control::ControlPriority>(
                this, &Tactical::OnTurnDeactivate));
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x2195510
void Tactical::Read(Serialization::IStream& stream) {
    uint version;
    int owner;
    stream >> version;
    stream >> owner;
    m_pPlayer = &Context::Globals::GetPlayer(static_cast<PlayerTypes>(owner));
    stream >> m_controlId;
    if (m_controlId != GameCore::INVALID_ID) {
        Control::Instance* controller =
            m_pPlayer->GetAiControlManager().Find(m_controlId.get());
        controller->Initialize(m_controlId.get(), &m_callbacks);
    }
    m_turnSignal = m_pPlayer->GetSignals().OnDoTurn.Subscribe(
        Message::Slot<Tactical, bool, Control::ControlPriority>(this, &Tactical::DoTurn));
    m_turnEndSignal = m_pPlayer->GetSignals().OnDoTurnEnd.Subscribe(
        Message::Slot<Tactical, void, Control::ControlPriority>(this, &Tactical::DoTurnEnd));
    m_turnDeactivatedSignal = m_pPlayer->GetSignals().OnDoTurnDeactivate.Subscribe(
        Message::Slot<Tactical, void, Control::ControlPriority>(this, &Tactical::OnTurnDeactivate));
    m_turnActivateSignal = m_pPlayer->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot<Tactical, void, Control::ControlPriority, bool>(
            this, &Tactical::DoTurnActivate));
    stream >> m_prioritizedMoves;
    Serialization::ReadVersioned(stream, m_zombieType, version, 2, static_cast<UnitAITypes>(-1));
    m_zombieType = static_cast<UnitAITypes>(Definitions::GetUnitAiTypeDefinitions().FindIndex(0x1b7a9571));
    InitArchive();
}

// Linux XP2 RVA 0x219c3c0
bool Tactical::FindUnitsInStrikingDistance(const Map::Plot::Instance* plot, int numTurns,
                                           bool allowRangeFire,
                                           bool ignoreMeleeInCombatDistrict,
                                           UnitAITypes excludedUnits) {
    m_UnitsForMove.clear();
    Player::Units& unitList = m_pPlayer->EditUnits();
    const Map::Instance* map = Context::Globals::GetMap();
    Unit::Instance* deferredDefender = nullptr;
    for (IdList::const_iterator it = m_CurrentTurnUnits.begin();
         it != m_CurrentTurnUnits.end(); ++it) {
        Unit::Instance* unit = unitList.Find(*it);
        if (!unit || unit->IsDelayedDeath()) continue;
        if (excludedUnits != static_cast<UnitAITypes>(-1) &&
            UnitProduction::HasUnitAiType(unit->GetType(), m_zombieType)) continue;
        if (!unit->IsCombat()) continue;
        if (ignoreMeleeInCombatDistrict && unit->GetRange() == 0 &&
            unit->GetBombardCombat() == 0) {
            const Map::Plot::Instance* unitPlot = unit->GetPlot();
            DistrictTypes districtType = unitPlot->GetCityAttributes().GetDistrictType();
            if (districtType != static_cast<DistrictTypes>(-1)) {
                if (Definitions::GetDistrictDefinitions().At(uint(districtType))
                        ->GetHitPoints().IsValid() &&
                    Definitions::GetDistrictDefinitions().At(uint(districtType))
                        ->GetHitPoints().Get() > 0) continue;
            }
        }
        const Planning::Instance* planning = unit->GetAiPlanner();
        if (!planning || !planning->CanReach(
                plot->GetLocation(), uint(numTurns), allowRangeFire && unit->GetRangedCombat() > 0,
                allowRangeFire ? uint(unit->GetRange()) : 0, nullptr)) continue;
        if (unit->GetAIType() == static_cast<UnitAITypes>(4) && !m_UnitsForMove.size()) {
            deferredDefender = unit;
            continue;
        }
        if (deferredDefender) {
            TacticalUnit candidate;
            candidate.SetID(deferredDefender->GetID());
            candidate.SetUnitType(deferredDefender->GetType());
            candidate.SetAuxIntData(deferredDefender->GetRangedCombat());
            candidate.SetTarget(plot);
            m_UnitsForMove.push_back(candidate);
            deferredDefender = nullptr;
        }
        TacticalUnit candidate;
        candidate.SetID(unit->GetID());
        candidate.SetUnitType(unit->GetType());
        candidate.SetAuxIntData(unit->GetRangedCombat());
        candidate.SetTarget(plot);
        m_UnitsForMove.push_back(candidate);
    }
    eastl::stable_sort(m_UnitsForMove.begin(), m_UnitsForMove.end());
    return m_UnitsForMove.size() != 0;
}

// Linux XP2 RVA 0x219c720
bool Tactical::FindClosestUnit(const Map::Plot::Instance* pPlot, int iNumTurnsAway,
                               UnitAITypes requiredType) {
    const Map::Instance* map = Context::Globals::GetMap();
    m_UnitsForMove.clear();
    for (IdList::const_iterator it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end();
         ++it) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(*it);
        if (!unit || unit->HasProcessedTurn()) continue;
        if (requiredType != static_cast<UnitAITypes>(-1) && unit->GetAIType() != requiredType &&
            !UnitProduction::HasUnitAiType(unit->GetType(), requiredType)) continue;
        if (unit->GetAiPlanner()) {
            const Planning::Instance* planning = unit->GetAiPlanner();
            if (!planning->CanReach(pPlot->GetLocation(), uint(iNumTurnsAway), false, 0, nullptr))
                continue;
            m_UnitsForMove.clear();
            TacticalUnit tacticalUnit;
            tacticalUnit.SetID(unit->GetID());
            tacticalUnit.SetUnitType(unit->GetType());
            tacticalUnit.SetMovesToTarget(0);
            tacticalUnit.SetAuxIntData(unit->GetCombat(false));
            m_UnitsForMove.push_back(tacticalUnit);
            return true;
        }
        const int turns = Formation::Movement::TestMoveTo(unit->EditFormation(), pPlot, 1);
        if (!turns || turns > iNumTurnsAway) continue;
        if (requiredType != static_cast<UnitAITypes>(-1)) unit->SetAIType(requiredType);
        TacticalUnit candidate;
        candidate.SetID(unit->GetID());
        candidate.SetUnitType(unit->GetType());
        candidate.SetMovesToTarget(map->GetPlotDistance(unit->GetLocation(), pPlot->GetLocation()));
        candidate.SetAuxIntData(unit->GetCombat(false));
        m_UnitsForMove.push_back(candidate);
    }
    eastl::stable_sort(m_UnitsForMove.begin(), m_UnitsForMove.end());
    return m_UnitsForMove.size() > 0;
}

// Linux XP2 RVA 0x2197290
void Tactical::PlotCoastalRaids() {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != TARGET_ENEMY_IMPROVEMENT &&
            it->TargetType != TARGET_ENEMY_PASSIVE_DISTRICT) continue;
        const Map::Plot::Instance* targetPlot = Context::Globals::GetMap()->GetPlot(it->Location);
        if (!targetPlot->IsCoastalLand(-1)) continue;
        Player::Units& unitList = m_pPlayer->EditUnits();
        for (const auto& unitId : m_CurrentTurnUnits) {
            Unit::Instance* unit = unitList.Find(unitId);
            if (unit && !unit->IsDelayedDeath() && unit->GetDomain() == static_cast<DomainTypes>(0)) {
                if (!unit->GetCombatModifiers().CanConductRaid()) continue;
                PlotCoord validLocation;
                if (!unit->GetAiPlanner() || !unit->GetAiPlanner()->CanReach(targetPlot->GetLocation(), 2, false, 1,
                                                      &validLocation)) continue;
                TacticalUnit tacticalUnit;
                tacticalUnit.SetID(unit->GetID());
                tacticalUnit.SetUnitType(unit->GetType());
                tacticalUnit.SetIntermediateLocation(validLocation);
                tacticalUnit.SetTarget(targetPlot);
                m_UnitsForMove.push_back(tacticalUnit);
                if (log && log->IsEnabled()) {
                    log->Message("%d, %d, %s, %s, %s, %s (%d), %d:%d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                                 "Coastal Raid", Targets::TargetName(it->TargetType), "?",
                                 Definitions::GetUnitDefinitions().At(uint(unit->GetType()))
                                     ->GetUnitType(),
                                 unit->GetID(), targetPlot->GetX(), targetPlot->GetY());
                }
            }
        }
    }
    ExecuteCoastalRaids();
}

// Linux XP2 RVA 0x2197c00
void Tactical::PlotMakeFormationMoves() {
    m_UnitsForMove.clear();
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (IdList::iterator it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end(); ++it) {
        const Unit::Instance* unit = m_pPlayer->GetUnits().Find(*it);
        if (!unit || unit->IsDelayedDeath() || !unit->GetPlot() || !unit->IsCombat()) continue;
        if (unit->GetMilitaryFormation() == static_cast<MilitaryFormationTypes>(2)) continue;
        const MilitaryFormationTypes formationToMake =
            unit->GetMilitaryFormation() == static_cast<MilitaryFormationTypes>(0)
                ? static_cast<MilitaryFormationTypes>(1) : static_cast<MilitaryFormationTypes>(2);
        if (!Rules::Units::Get().CanFormMilitaryFormation(
                m_pPlayer->GetID(), unit->GetDomain(), formationToMake, nullptr)) continue;
        const UnitTypes unitType = unit->GetType();
        const PlayerTypes owner = unit->GetOwner();
        const uint layer = unit->GetLocationLayer();
        const Map::UnitContainer& mapUnits = Context::Globals::GetMap()->GetUnits();
        uint targetId = UINT32_MAX;
        auto checkNeighbors = [unitType, owner, &mapUnits, &targetId, layer](
                                  const Map::Plot::Instance* neighbor) {
            for (const Player::ComponentID& component : mapUnits.GetUnits(neighbor->GetLocation(), layer)) {
                const Unit::Instance* other = Unit::CManager::GetUnit(component);
                if (other && targetId == UINT32_MAX && other->GetOwner() == owner &&
                    other->GetType() == unitType &&
                    other->GetMilitaryFormation() == static_cast<MilitaryFormationTypes>(0))
                    targetId = other->GetID();
            }
        };
        Context::Globals::GetMap()->IterateRing(unit->GetPlot(), 1, checkNeighbors);
        if (targetId != UINT32_MAX) {
            TacticalUnit tacticalUnit;
            tacticalUnit.SetID(unit->GetID());
            tacticalUnit.SetUnitType(unit->GetType());
            tacticalUnit.SetAuxIntData(int(targetId));
            m_UnitsForMove.push_back(tacticalUnit);
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, , , %s (%d), ",
                             Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                             "Heal",
                             Definitions::GetUnitDefinitions().At(uint(unit->GetType()))->GetUnitType(),
                             unit->GetID());
            }
        }
    }
    if (m_UnitsForMove.size()) ExecuteMakeFormationMoves();
}

// Linux XP2 RVA 0x219bdc0
void Tactical::PlotZombieHordeMoves() {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    const Map::Instance* map = Context::Globals::GetMap();
    if (m_zombieType == static_cast<UnitAITypes>(-1)) return;
    const Player::Units& unitList = m_pPlayer->GetUnits();
    for (const auto& unitId : m_CurrentTurnUnits) {
        Unit::Instance* unit = unitList.Find(unitId);
        // XP2 filters the current turn roster by type before checking delayed death.
        if (m_zombieType != static_cast<UnitAITypes>(-1) &&
            !UnitProduction::HasUnitAiType(unit->GetType(), m_zombieType)) continue;
        if (!unit || unit->IsDelayedDeath()) continue;
        const AiTarget* bestTarget = nullptr;
        int closestDistance = 0;
        bool bestTargetHasNoAttack = true;
        bool bestTargetHasPlan = false;
        for (const AiTarget& target : m_pPlayer->GetTargets()) {
            if (target.TargetType != TARGET_ENEMY_COMBAT_DISTRICT &&
                (target.TargetType < TARGET_RELIGIOUS_UNIT ||
                 target.TargetType > TARGET_HIGH_PRIORITY_UNIT)) continue;
            if (bestTarget && !bestTargetHasNoAttack &&
                closestDistance <= map->GetPlotDistance(target.Location, unit->GetLocation()))
                continue;

            const PlayerTypes owningPlayer = target.TargetId.GetPlayer();
            const Unit::Instance* targetUnit = Player::Manager::GetInstance().GetPlayer(owningPlayer)
                .GetUnits().Find(target.TargetId.GetID());
            if (targetUnit && int(targetUnit->GetType()) == int(m_zombieType)) continue;
            const Planning::Instance::TargetInformation* targetInfo =
                unit->GetAiPlanner()->TargetInfo(target.TargetId, target.TargetType);
            if (targetInfo) {
                if (targetInfo->NumAttackPositions > 0 || !bestTargetHasPlan) {
                    closestDistance = map->GetPlotDistance(target.Location, unit->GetLocation());
                    bestTargetHasNoAttack = false;
                    bestTarget = &target;
                } else if (!bestTarget || (bestTargetHasNoAttack &&
                           closestDistance > map->GetPlotDistance(target.Location, unit->GetLocation()))) {
                    closestDistance = map->GetPlotDistance(target.Location, unit->GetLocation());
                    bestTarget = &target;
                }
                bestTargetHasPlan = true;
            } else if (!bestTarget || (!bestTargetHasPlan &&
                       closestDistance > map->GetPlotDistance(target.Location, unit->GetLocation()))) {
                closestDistance = map->GetPlotDistance(target.Location, unit->GetLocation());
                bestTarget = &target;
            }
        }
        if (bestTarget) {
            TacticalUnit tacticalUnit;
            tacticalUnit.SetID(unit->GetID());
            tacticalUnit.SetUnitType(unit->GetType());
            tacticalUnit.SetTarget(map->GetPlot(bestTarget->Location));
            m_UnitsForMove.push_back(tacticalUnit);
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, %s, %s, %s (%d), %d:%d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                             "Zombie Attack", Targets::TargetName(bestTarget->TargetType), "?",
                             Definitions::GetUnitDefinitions().At(uint(unit->GetType()))
                                 ->GetUnitType(),
                             unit->GetID(), bestTarget->Location.x, bestTarget->Location.y);
            }
            ExecuteAttack(*bestTarget, map->GetPlot(bestTarget->Location), false, false);
        }
        unit->SetProcessedTurn(true);
    }
}

// Linux XP2 RVA 0x219b040
void Tactical::PlotSupportFormationMoves() {
    m_UnitsForMove.clear();
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    for (IdList::const_iterator it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end(); ++it) {
        const Unit::Instance* unit = m_pPlayer->GetUnits().Find(*it);
        if (!unit || unit->IsDelayedDeath()) continue;
        const bool support = unit->GetFormationClass() == static_cast<FormationClassTypes>(1) &&
                             unit->GetFormation()->GetUnits().size() == 1;
        if (support) {
            const Planning::Instance* planning = unit->GetAiPlanner();
            if (!planning) continue;
            const Unit::Instance* bestUnit = nullptr;
            const Map::Plot::Instance* bestPlot = nullptr;
            int bestCombatValue = 0;
            int bestDistance = 0;
            for (const Unit::Instance& other : m_pPlayer->GetUnits()) {
                if (other.IsDelayedDeath() || !other.GetLocation().IsValid()) continue;
                if (other.GetAiController() != UINT32_MAX && other.GetAiController() != m_controlId.get()) continue;
                if (other.GetDomain() != unit->GetDomain() || other.GetCombat(false) <= 0) continue;
                if (other.GetFormation()->IncludesUnitOfClass(unit->GetFormationClass())) continue;
                if (planning->CanReach(other.GetLocation(), 2, false, 0, nullptr)) {
                    if (bestUnit && other.GetCombat(false) <= bestCombatValue) continue;
                    bestCombatValue = other.GetCombat(false);
                    bestUnit = &other;
                    bestPlot = other.GetPlot();
                } else {
                    if (bestUnit && bestCombatValue != 0) continue;
                    const int distance = Context::Globals::GetMap()->GetPlotDistance(
                        other.GetLocation(), unit->GetLocation());
                    if (distance >= bestDistance && bestUnit) continue;
                    bestDistance = distance;
                    bestUnit = &other;
                    bestPlot = other.GetPlot();
                }
            }
            if (bestUnit) {
                TacticalUnit tacticalUnit;
                tacticalUnit.SetID(unit->GetID());
                tacticalUnit.SetUnitType(unit->GetType());
                tacticalUnit.SetAuxIntData(bestUnit->GetID());
                tacticalUnit.SetTarget(bestPlot);
                m_UnitsForMove.push_back(tacticalUnit);
            }
            if (log && log->IsEnabled() && bestUnit)
                log->Message("%d, %d, %s, , , %s (%d), %d %d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                             "Support Formation",
                             Definitions::GetUnitDefinitions().At(uint(unit->GetType()))
                                 ->GetUnitType(),
                             unit->GetID(), bestPlot->GetX(), bestPlot->GetY());
            continue;
        }

        if (unit->GetDomain() != static_cast<DomainTypes>(2)) continue;
        const Planning::Instance* planning = unit->GetAiPlanner();
        if (!planning) continue;
        const Unit::Instance* bestUnit = nullptr;
        const Map::Plot::Instance* bestPlot = nullptr;
        int bestCombatValue = 0;
        int bestDistance = 0;
        for (const Unit::Instance& other : m_pPlayer->GetUnits()) {
            if (other.IsDelayedDeath() || !other.GetLocation().IsValid() ||
                other.GetAiController() != UINT32_MAX ||
                other.GetFormation()->GetUnitCount() != 1) continue;
            if (!other.GetDefinition()->GetPseudoYieldReference() ||
                static_cast<PseudoYieldTypes>(other.GetDefinition()->GetPseudoYieldReference()
                    ->GetCollectionIndex()) != PSEUDOYIELD_UNIT_SETTLER) continue;
            if (planning->CanReach(other.GetLocation(), 2, false, 0, nullptr)) {
                if (bestUnit && other.GetCombat(false) <= bestCombatValue) continue;
                bestCombatValue = other.GetCombat(false);
                bestUnit = &other;
                bestPlot = other.GetPlot();
            } else {
                if (bestUnit && bestCombatValue != 0) continue;
                const int distance = Context::Globals::GetMap()->GetPlotDistance(
                    other.GetLocation(), unit->GetLocation());
                if (distance >= bestDistance && bestUnit) continue;
                bestDistance = distance;
                bestUnit = &other;
                bestPlot = other.GetPlot();
            }
        }
        if (bestUnit) {
            TacticalUnit tacticalUnit;
            tacticalUnit.SetID(unit->GetID());
            tacticalUnit.SetUnitType(unit->GetType());
            tacticalUnit.SetAuxIntData(bestUnit->GetID());
            tacticalUnit.SetTarget(bestPlot);
            m_UnitsForMove.push_back(tacticalUnit);
        }
        if (log && log->IsEnabled() && bestUnit)
            log->Message("%d, %d, %s, , , %s (%d), %d %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Support Formation",
                         Definitions::GetUnitDefinitions().At(uint(unit->GetType()))->GetUnitType(),
                         unit->GetID(), bestPlot->GetX(), bestPlot->GetY());
    }
    if (m_UnitsForMove.size()) ExecuteLeaderFormationMoves();
}

// Linux XP2 RVA 0x219f0f0
void Tactical::ExecuteChaseTargetMoves() {
    PlotCoord targetLocation;
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    auto it = m_UnitsForMove.begin();
    if (it == m_UnitsForMove.end()) return;
    do {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(it->GetID());
        if (unit && unit->GetDomain() == static_cast<DomainTypes>(2)) {
            targetLocation = FindNearbyTarget(unit, 8, TARGET_LOW_PRIORITY_UNIT);
            if (!targetLocation.IsValid() ||
                !MoveToEmptySpaceNearTarget(unit, targetLocation, false)) continue;
            if (log && log->IsEnabled()) {
                log->Message("%d, %d, %s, %s, , %s (%d), Move To: %d %d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                             "Chase Target", Targets::TargetName(TARGET_LOW_PRIORITY_UNIT),
                             Definitions::GetUnitDefinitions().At(uint(unit->GetType()))->GetUnitType(),
                             unit->GetID(), targetLocation.x, targetLocation.y);
            }
            unit->FinishMoves();
            unit->SetProcessedTurn(true);
            RemoveUnitFromTurnList(unit->GetID());
        }
    } while (++it != m_UnitsForMove.end());
}

// Linux XP2 RVA 0x219fa50
void Tactical::ExecuteLeaderFormationMoves() {
    ::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0> >::const_iterator it;
    for (it = m_UnitsForMove.begin(); it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(it->GetID());
        if (unit) {
            Unit::Operations::Manager::Edit().Add(
                unit, Unit::Operations::MoveTo::MakeRequest(
                    it->GetTarget()->GetLocation().x, it->GetTarget()->GetLocation().y, 0),
                Unit::Operations::USE_REQUEST);
            if (unit->GetPlot() == it->GetTarget()) {
                Unit::Commands::Request request;
                Unit::Commands::EnterFormation::MakeRequests(
                    Player::UnitID(m_pPlayer->GetID(), it->GetAuxIntData()), &request);
                if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr)) {
                    Unit::Commands::Manager::Edit().Start(unit, request);
                    Unit::Instance* otherUnit = m_pPlayer->GetUnits().Find(it->GetAuxIntData());
                    if (otherUnit) {
                        otherUnit->SetProcessedTurn(true);
                    }
                }
            }
            unit->SetProcessedTurn(true);
            RemoveUnitFromTurnList(unit->GetID());
        }
    }
}

// Linux XP2 RVA 0x219f320
void Tactical::ExecuteCivilianAttack(const AiTarget& target) {
    const Map::Instance* map = Context::Globals::GetMap();
    const Player::Units& unitList = m_pPlayer->GetUnits();
    ::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0>>::const_iterator it;
    for (it =
             m_UnitsForMove.begin();
         it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = unitList.Find(it->GetID());
        if (unit && unit->CanMove()) {
            Unit::Operations::Request request;
            Unit::Operations::MoveTo::MakeRequest(target.Location, &request);
            request.pkParameters->SetModifiers(0x10);
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
            if (unit->GetRangedCombat() == 0 && unit->GetBombardCombat() == 0) {
                unit->FinishMoves();
                unit->SetProcessedTurn(true);
                RemoveUnitFromTurnList(unit->GetID());
            }
            const Unit::Instance* targetUnit = Unit::CManager::GetUnit(target.TargetId);
            if (!targetUnit || targetUnit->IsDelayedDeath()) return;
        }
    }
    for (it =
             m_UnitsForMove.begin();
         it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = unitList.Find(it->GetID());
        if (unit && unit->CanMove()) {
            if (unit->GetRangedCombat() > 0 || unit->GetBombardCombat() > 0) {
                if (map->GetPlotDistance(unit->GetLocation(), target.Location) <= unit->GetRange()) {
                    Unit::Operations::Request request;
                    Unit::Operations::RangeAttack::MakeRequest(target.Location, &request);
                    Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
                    unit->FinishMoves();
                    unit->SetProcessedTurn(true);
                    RemoveUnitFromTurnList(unit->GetID());
                }
            }
        }
    }
}

// Linux XP2 RVA 0x219f750
void Tactical::ExecuteHealMoves() {
    for (::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0>>::iterator it =
             m_UnitsForMove.begin();
         it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(it->GetID());
        if (unit) {
            Unit::Operations::Request request;
            if (unit->GetDomain() == static_cast<DomainTypes>(0) &&
                unit->GetPlot()->GetOwner() != unit->GetOwner()) {
                PlotCoord nearestCityLocation;
                int nearestCityDistance = -1;
                const Map::Instance* map = Context::Globals::GetMap();
                for (const City::Instance& playerCity : m_pPlayer->GetCities()) {
                    if (map->GetPlotDistance(unit->GetLocation(), playerCity.GetLocation()) <
                            nearestCityDistance || nearestCityDistance < 0) {
                        nearestCityLocation = playerCity.GetLocation();
                        nearestCityDistance =
                            map->GetPlotDistance(unit->GetLocation(), playerCity.GetLocation());
                    }
                }
                if (nearestCityLocation.IsValid() &&
                    static_cast<int>(Unit::Placement::IsValidLocation(
                        unit, nearestCityLocation, 0x10, &nearestCityLocation, INT32_MAX, {})) == 0) {
                    request = Unit::Operations::MoveTo::MakeRequest(
                        nearestCityLocation.x, nearestCityLocation.y, 0);
                }
            } else if (unit->IsFortifyable()) {
                request = Unit::Operations::Fortify::MakeRequest();
            } else {
                request = Unit::Operations::SkipTurn::MakeRequest();
            }
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
            unit->SetProcessedTurn(true);
            RemoveUnitFromTurnList(unit->GetID());
        }
    }
}

// Linux XP2 RVA 0x219fff0
void Tactical::ExecutePillage(const AiTarget& target) {
    const Map::Instance* map = Context::Globals::GetMap();
    const Player::Units& unitList = m_pPlayer->GetUnits();
    for (::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0>>::iterator it =
             m_UnitsForMove.begin();
         it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = unitList.Find(it->GetID());
        if (!unit || unit->IsDelayedDeath() || unit->IsDead() || !unit->GetLocation().IsValid())
            continue;
        if (unit->GetLocation() != target.Location) {
            if (unit->GetPlot()->GetImprovementType() != static_cast<ImprovementTypes>(-1) &&
                target.TargetType == TARGET_ENEMY_IMPROVEMENT) continue;
            if (unit->GetPlot()->GetCityAttributes().GetDistrictType() != static_cast<DistrictTypes>(-1) &&
                target.TargetType == TARGET_ENEMY_PASSIVE_DISTRICT) continue;
        }
        if (unit->CanMove() &&
            static_cast<int>(Unit::Placement::IsValidLocation(
                unit->GetFormation(), target.Location, 0, nullptr, INT32_MAX, {})) != 0) {
            if (unit->GetLocation() != target.Location)
                ExecuteMoveToPlot(it->GetID(), target.Location, true);
            if (unit->GetLocation().IsValid() && !unit->IsDelayedDeath()) {
                Unit::Operations::Manager::Edit().Add(
                    unit, Unit::Operations::Pillage::MakeRequest(), Unit::Operations::USE_REQUEST);
                Unit::Operations::Manager::Edit().Add(
                    unit, Unit::Operations::SkipTurn::MakeRequest(), Unit::Operations::USE_REQUEST);
            }
            RemoveUnitFromTurnList(unit->GetID());
            unit->SetProcessedTurn(true);
        }
        if (unit->GetLocation() == target.Location) break;
    }
}

// Linux XP2 RVA 0x21a0300
void Tactical::ExecutePlunder(const AiTarget& target) {
    const Map::Instance* map = Context::Globals::GetMap();
    const Player::Units& unitList = m_pPlayer->GetUnits();
    for (::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0>>::iterator it =
             m_UnitsForMove.begin();
         it != m_UnitsForMove.end(); ++it) {
        Unit::Instance* unit = unitList.Find(it->GetID());
        if (!unit || unit->IsDelayedDeath() || unit->IsDead() || !unit->GetLocation().IsValid())
            continue;
        if (unit->CanMove() &&
            static_cast<int>(Unit::Placement::IsValidLocation(
                unit->GetFormation(), target.Location, 0, nullptr, INT32_MAX, {})) != 0) {
            if (unit->GetLocation() != target.Location)
                ExecuteMoveToPlot(it->GetID(), target.Location, true);
            if (unit->GetLocation().IsValid() && !unit->IsDelayedDeath() &&
                Unit::Commands::Manager::Edit().CanStart(
                    unit, Unit::Commands::PlunderTradeRoute::MakeRequest(), false, nullptr)) {
                Unit::Commands::Manager::Edit().Start(
                    unit, Unit::Commands::PlunderTradeRoute::MakeRequest());
            }
            RemoveUnitFromTurnList(unit->GetID());
            unit->SetProcessedTurn(true);
        }
        if (unit->GetLocation() == target.Location) break;
    }
}

// Linux XP2 RVA 0x2196b40
void Tactical::PlotCivilianAttackMoves() {
    const int TURNS_TO_ATTACK = 2;
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    auto&& r_ = m_pPlayer->GetTargets();
    auto it = r_.begin();
    for (; it != r_.end(); ++it) {
        if (it->TargetType != TARGET_CIVILIAN) continue;
        Unit::Instance* enemyCivilian = Unit::CManager::EditUnit(it->TargetId);
        if (!enemyCivilian || enemyCivilian->IsDelayedDeath()) continue;
        const int maxDamage = enemyCivilian->GetMaxDamage();
        const int enemyHP = maxDamage - enemyCivilian->GetDamage();
        (void)enemyHP;
        if (!FindUnitsInStrikingDistance(enemyCivilian->GetPlot(), TURNS_TO_ATTACK,
                                         false, false, static_cast<UnitAITypes>(-1))) continue;
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, %s, %s (%d), %s (%d), Available Units: %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Attack Civilian", Targets::TargetName(TARGET_CIVILIAN),
                         Definitions::GetUnitDefinitions().At(uint(enemyCivilian->GetType()))
                             ->GetUnitType(), enemyCivilian->GetID(),
                         Definitions::GetUnitDefinitions()
                             .At(uint(m_UnitsForMove[0].GetUnitType()))->GetUnitType(),
                         m_UnitsForMove[0].GetID(), m_UnitsForMove.size());
        }
        ExecuteCivilianAttack(*it);
    }
}

// Linux XP2 RVA 0x2196d80
void Tactical::PlotAttackUnitMoves(AiTargetType targetType, bool allowPoorOdds) {
    const int TURNS_TO_ATTACK = 2;
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType == targetType ||
            (targetType == TARGET_LOW_PRIORITY_UNIT && it->TargetType == TARGET_RELIGIOUS_UNIT)) {
            if (it->TargetType == TARGET_RELIGIOUS_UNIT &&
                !m_pPlayer->GetDiplomacy().IsAtWarWith(it->TargetId.GetOwner()))
                continue;
            const Unit::Instance* enemy = Unit::CManager::GetUnit(it->TargetId);
            if (enemy && !enemy->IsDelayedDeath()) {
                const int enemyHP = enemy->GetMaxDamage() - enemy->GetDamage();
                (void)enemyHP;
                if (!FindUnitsInStrikingDistance(enemy->GetPlot(), TURNS_TO_ATTACK, true,
                                                 targetType != TARGET_HIGH_PRIORITY_UNIT,
                                                 static_cast<UnitAITypes>(-1))) continue;

                UnitList units;
                units.reserve(m_UnitsForMove.size());
                for (TacticalUnit& tacticalUnit : m_UnitsForMove)
                    units.push_back(m_pPlayer->GetUnits().Find(tacticalUnit.GetID()));

                CombatOrderVector orders;
                const Map::Instance* map = Context::Globals::GetMap();
                const PlotCoord & enemyLocation = enemy->GetLocation();
                const AiTargetType curTargetType = it->TargetType;
                PlanCombatMoves(
                    units,
                    m_pPlayer->GetTargets().GetTargetList().Filter(
                        [curTargetType, map, enemyLocation](const AiTarget& candidate) {
                            return candidate.TargetType == curTargetType &&
                                   map->GetPlotDistance(enemyLocation, candidate.Location) < 6;
                        }),
                    orders, !allowPoorOdds, !allowPoorOdds);
                if (log && log->IsEnabled()) {
                    for (CombatOrders & order : orders) {
                        if (order.MoveIndex < 0) continue;
                        const Unit::Instance* attacker = m_pPlayer->GetUnits().Find(order.SourceUnit.GetID());
                        log->Message(
                            "%d, %d, %s, %s, %s (%d), %s (%d), Expected Damage: %d, Move %d %d Attack %d %d",
                            Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(), "Attack Units",
                            Targets::TargetName(targetType),
                            Definitions::GetUnitDefinitions().At(uint(enemy->GetType()))->GetUnitType(), enemy->GetID(),
                            Definitions::GetUnitDefinitions().At(uint(attacker->GetType()))->GetUnitType(), attacker->GetID(),
                            order.ExpectedDamage, order.MovePosition.x, order.MovePosition.y,
                            order.AttackPosition.x, order.AttackPosition.y);
                    }
                }
                ExecuteAttack(orders);
            }
        }
    }
}

// Linux XP2 RVA 0x21984a0
void Tactical::PlotMoveToSafety() {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    m_UnitsForMove.clear();
    for (IdList::iterator it = m_CurrentTurnUnits.begin(); it != m_CurrentTurnUnits.end(); ++it) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(*it);
        if (!unit || unit->HasProcessedTurn() || unit->IsDelayedDeath()) continue;
        if (!unit->GetPlot()) continue;
        const int dangerLevel = m_pPlayer->GetInfluenceMap().GetInfluence(unit->GetPlot()->GetIndex());
        if (dangerLevel <= 0) continue;
        bool shouldFlee = false;
        if (!unit->IsCombat() || unit->IsEmbarked()) {
            shouldFlee = true;
        } else if (unit->GetDamage() > 0) {
            if (unit->IsBarbarian() && unit->GetDomain() == static_cast<DomainTypes>(0)) {
                shouldFlee = true;
            } else {
                shouldFlee = unit->GetDamage() * 2 >= unit->GetMaxDamage() &&
                    (!unit->GetAiPlanner() || !unit->GetAiPlanner()->HasPotentialKill());
            }
        } else if (!unit->IsBarbarian()) {
            const int acceptableDanger = (unit->GetCombat(false) > unit->GetRangedCombat()
                ? unit->GetCombat(false) : unit->GetRangedCombat()) + 20;
            shouldFlee = dangerLevel > acceptableDanger;
        }
        if (!shouldFlee) continue;
        TacticalUnit tacticalUnit;
        tacticalUnit.SetID(unit->GetID());
        tacticalUnit.SetUnitType(unit->GetType());
        tacticalUnit.SetAuxIntData(unit->GetCombat(false));
        m_UnitsForMove.push_back(tacticalUnit);
        if (log && log->IsEnabled())
            log->Message("%d, %d, %s, , , %s (%d), Current Danger: %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Move to safety",
                         Definitions::GetUnitDefinitions().At(uint(unit->GetType()))->GetUnitType(),
                         unit->GetID(), dangerLevel);
    }
    ExecuteMovesToSafety();
}

// Linux XP2 RVA 0x2195480
void Tactical::Write(Serialization::OStream& stream) const {
    uint version = 2;
    stream << version;
    stream << m_pPlayer->GetID();
    stream << m_controlId;
    stream << m_prioritizedMoves;
    stream << m_zombieType;
}

// Linux XP2 RVA 0x2196380
void Tactical::Uninitialize() {
    m_Initialized = false;
    m_syncArchive.SetID(UINT32_MAX);
    if (m_controlId != GameCore::INVALID_ID) {
        m_pPlayer->GetAiControlManager().DestroyController(m_controlId.get());
        m_controlId = GameCore::INVALID_ID;
    }
    if (m_pPlayer) {
        m_pPlayer->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivateSignal);
        m_pPlayer->GetSignals().OnDoTurn.Unsubscribe(m_turnSignal);
        m_pPlayer->GetSignals().OnDoTurnEnd.Unsubscribe(m_turnEndSignal);
        m_pPlayer->GetSignals().OnDoTurnDeactivate.Unsubscribe(m_turnDeactivatedSignal);
    }
}

// Linux XP2 RVA 0x219c2d0
void Tactical::GatherUnitMoveList() {
    const Player::Units& kUnitList = m_pPlayer->EditUnits();
    m_UnitsForMove.clear();
    IdList::const_iterator it = m_CurrentTurnUnits.begin();
    for (; it != m_CurrentTurnUnits.end(); ++it) {
        Unit::Instance* pUnit = kUnitList.Find(*it);
        if (pUnit && !pUnit->HasProcessedTurn()) {
            TacticalUnit unit;
            unit.SetID(pUnit->GetID());
            unit.SetUnitType(pUnit->GetType());
            unit.SetAuxIntData(pUnit->GetCombat(false));
            m_UnitsForMove.push_back(unit);
        }
    }
}

// Linux XP2 RVA 0x21a09f0
void Tactical::ExecuteMoveToPlot(IDType id, PlotCoord kLocation, bool bSaveMoves) {
    Unit::Instance* pUnit = m_pPlayer->GetUnits().Find(id);
    if (!pUnit) return;

    if (kLocation == pUnit->GetLocation()) {
        if (pUnit->IsFortifyable()) {
            Unit::Operations::Manager::Edit().Add(
                pUnit, Unit::Operations::Fortify::MakeRequest(), Unit::Operations::USE_REQUEST);
        }
    } else {
        Unit::Operations::Manager::Edit().Add(
            pUnit, Unit::Operations::MoveTo::MakeRequest(kLocation.x, kLocation.y, 0x10),
            Unit::Operations::USE_REQUEST);
    }

    if (!bSaveMoves) pUnit->FinishMoves();
    if (pUnit->GetMovesRemaining() == FixedPointT<8u>(0))
        RemoveUnitFromTurnList(pUnit->GetID());
    pUnit->SetProcessedTurn(true);
}

// Linux XP2 RVA 0x219f5d0
void Tactical::ExecuteCoastalRaids() {
    const Player::Units& unitList = m_pPlayer->GetUnits();
    for (const TacticalUnit& tacUnit : m_UnitsForMove) {
        Unit::Instance* unit = unitList.Find(tacUnit.GetID());
        if (!unit || !unit->CanMove()) continue;

        if (tacUnit.GetIntermediateLocation().IsValid()) {
            Unit::Operations::Request request;
            Unit::Operations::MoveTo::MakeRequest(tacUnit.GetIntermediateLocation(), &request);
            request.pkParameters->SetModifiers(0x10);
            Unit::Operations::Manager::Edit().Add(
                unit, request, Unit::Operations::USE_REQUEST);
        }

        if (Unit::Operations::CoastalRaid::CanRaidPlot(unit, tacUnit.GetTarget())) {
            Unit::Operations::Request request;
            Unit::Operations::CoastalRaid::MakeRequest(
                tacUnit.GetTarget()->GetLocation(), &request);
            Unit::Operations::Manager::Edit().Add(
                unit, request, Unit::Operations::USE_REQUEST);
        }
    }
}

// Linux XP2 RVA 0x219fe60
void Tactical::ExecuteMovesToSafety() {
    ::Types::Vector<TacticalUnit, ::Types::LinearAlloc::Default<1, 0> >::const_iterator it;
    const InfluenceMap& influenceMap = m_pPlayer->GetInfluenceMap();
    ::Types::Vector<PlotCoord, ::Types::LinearAlloc::Default<1, 0> > usedSafetyPoints;
    usedSafetyPoints.reserve(m_UnitsForMove.size());
    for (it = m_UnitsForMove.begin(); it != m_UnitsForMove.end(); ++it) {
        if (Unit::Instance* unit = m_pPlayer->GetUnits().Find(it->GetID())) {
            if (const Map::Plot::Instance* bestPlot = influenceMap.GetSafestMovePlotFor(
                unit, unit->GetFormation()->GetMovesRemaining(), &usedSafetyPoints, false, PlotCoord(), 0)) {
                usedSafetyPoints.push_back(bestPlot->GetLocation());
                ExecuteMoveToPlot(unit->GetID(), bestPlot->GetLocation(), false);
            }
        }
    }
}

// Linux XP2 RVA 0x219fcb0
void Tactical::ExecuteMakeFormationMoves() {
    for (const TacticalUnit& tacUnit : m_UnitsForMove) {
        Unit::Instance* unit = m_pPlayer->GetUnits().Find(tacUnit.GetID());
        Unit::Instance* pairUnit = m_pPlayer->GetUnits().Find(tacUnit.GetAuxIntData());
        if (unit && pairUnit && !unit->IsDelayedDeath() && !pairUnit->IsDelayedDeath()) {
            Unit::Commands::Request request;
            if (unit->GetMilitaryFormation() == static_cast<GameCore::MilitaryFormationTypes>(0)) {
                Unit::Commands::FormCorps::MakeRequests(
                    m_pPlayer->GetID(), tacUnit.GetAuxIntData(), &request);
            } else {
                Unit::Commands::FormArmy::MakeRequests(
                    m_pPlayer->GetID(), tacUnit.GetAuxIntData(), &request);
            }
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr)) {
                Unit::Commands::Manager::Edit().Start(unit, request);
                unit->SetProcessedTurn(true);
                RemoveUnitFromTurnList(unit->GetID());
            }
        }
    }
}

// Linux XP2 RVA 0x21a0b40
PlotCoord Tactical::FindNearbyTarget(Unit::Instance* pUnit, int iRange, AiTargetType eType) {
    const Map::Instance* pMap = Context::Globals::GetMap();
    PlotCoord kBestTarget;
    const Planning::Instance* const& reachblePoints = pUnit->GetAiPlanner();
    int iBestValue = INT_MAX;
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        bool bTypeMatch;
        if (eType == static_cast<AiTargetType>(-1)) {
            bTypeMatch = it->TargetType == TARGET_HIGH_PRIORITY_UNIT ||
                         it->TargetType == TARGET_MEDIUM_PRIORITY_UNIT ||
                         it->TargetType == TARGET_LOW_PRIORITY_UNIT;
        } else {
            bTypeMatch = it->TargetType == eType;
        }
        if (!bTypeMatch) continue;

        PlotCoord kLocation = it->Location;
        const int iDistance = pMap->GetPlotDistance(pUnit->GetLocation(), kLocation);
        if (iDistance == 0) return kLocation;
        if (iDistance >= iRange) continue;
        if (iBestValue >= 2) {
            if (reachblePoints->CanReach(kLocation, 2, false, 0, nullptr)) {
                kBestTarget = kLocation;
                iBestValue = 2;
            }
        } else if (iBestValue == 1) {
            iBestValue = 1;
            if (reachblePoints->CanReach(kLocation, 1, false, 0, nullptr))
                kBestTarget = kLocation;
        }
    }
    return kBestTarget;
}

// Linux XP2 RVA 0x2197f40
void Tactical::PlotPillageMoves(AiTargetType targetType) {
    const Map::Instance* map = Context::Globals::GetMap();
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    m_UnitsForMove.clear();
    auto it = m_pPlayer->GetTargets().begin();
    for (; it != m_pPlayer->GetTargets().end(); ++it) {
        if (it->TargetType != targetType) continue;
        const PlotCoord& location = it->Location;
        const Map::Plot::Instance* plot = map->GetPlot(location);
        if (!FindUnitsInStrikingDistance(plot, 1, false, false, m_zombieType)) continue;
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, %s, %s, %s (%d), Available Units: %d",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Pillage Improvement", Targets::TargetName(targetType), "?",
                         Definitions::GetUnitDefinitions()
                             .At(uint(m_UnitsForMove[0].GetUnitType()))->GetUnitType(),
                         m_UnitsForMove[0].GetID(), m_UnitsForMove.size());
        }
        ExecutePillage(*it);
    }
}

// Linux XP2 RVA 0x21982e0
void Tactical::PlotPromotionMoves() {
    m_UnitsForMove.clear();
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    IdList::iterator it = m_CurrentTurnUnits.begin();
    for (; it != m_CurrentTurnUnits.end(); ++it) {
        Unit::Instance* pUnit = m_pPlayer->GetUnits().Find(*it);
        if (!pUnit || pUnit->IsDelayedDeath() || !pUnit->GetExperience().CanPromote()) continue;
        TacticalUnit tacUnit;
        tacUnit.SetID(pUnit->GetID());
        tacUnit.SetUnitType(pUnit->GetType());
        tacUnit.SetAuxIntData(pUnit->GetCombat(false));
        m_UnitsForMove.push_back(tacUnit);
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d), ",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Promote", Definitions::GetUnitDefinitions()
                             .At(uint(pUnit->GetType()))->GetUnitType(), pUnit->GetID());
        }
    }
    if (m_UnitsForMove.size() > 0) ExecutePromotions();
}

// Linux XP2 RVA 0x2197a00
void Tactical::PlotHealMoves() {
    m_UnitsForMove.clear();
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(AI_TACTICAL_LOGGING);
    IdList::iterator it = m_CurrentTurnUnits.begin();
    for (; it != m_CurrentTurnUnits.end(); ++it) {
        Unit::Instance* pUnit = m_pPlayer->GetUnits().Find(*it);
        if (!pUnit || pUnit->IsDelayedDeath() || pUnit->GetDamage() <= 0 || pUnit->IsEmbarked())
            continue;
        const InfluenceMap& influenceMap = m_pPlayer->GetInfluenceMap();
        const Map::Plot::Instance* plot = pUnit->GetPlot();
        if (influenceMap.GetInfluence(plot->GetIndex()) > 0) continue;
        TacticalUnit tacUnit;
        tacUnit.SetID(pUnit->GetID());
        tacUnit.SetUnitType(pUnit->GetType());
        tacUnit.SetAuxIntData(pUnit->GetCombat(false));
        m_UnitsForMove.push_back(tacUnit);
        if (log && log->IsEnabled()) {
            log->Message("%d, %d, %s, , , %s (%d), ",
                         Context::Globals::GetGame()->GetCurrentGameTurn(), m_pPlayer->GetID(),
                         "Heal", Definitions::GetUnitDefinitions()
                             .At(uint(pUnit->GetType()))->GetUnitType(), pUnit->GetID());
        }
    }
    if (m_UnitsForMove.size() > 0) ExecuteHealMoves();
}

// Linux XP2 RVA 0x219d260
bool Tactical::MoveToEmptySpaceNearTarget(Unit::Instance* pUnit, PlotCoord kTarget, bool) {
    PlotCoord kBestDest;
    const Map::Plot::Instance* plot = Context::Globals::GetMap()->GetPlot(kTarget);
    if (plot) {
        const int range = pUnit->GetRange() < 2 ? 1 : pUnit->GetRange();
        const Planning::Instance* unitPlanning = pUnit->GetAiPlanner();
        if (unitPlanning) {
            const uint uiLayerID = pUnit->GetLocationLayer();
            const Map::UnitContainer& mapUnits = Context::Globals::GetMap()->GetUnits();
            for (const Planning::Instance::MoveInformation& movePlot : *unitPlanning) {
                if (movePlot.NumTurns != 1) continue;
                if (Context::Globals::GetMap()->GetPlotDistance(plot->GetLocation(), movePlot.ReachablePosition) > range)
                    continue;
                const Map::ComponentIDFixedVector& plotUnits =
                    mapUnits.GetUnits(movePlot.ReachablePosition, uiLayerID);
                if (Unit::Placement::GetFriendlyUnitsOfTypeCount(
                    pUnit->GetFormation(), plotUnits, false) != static_cast<int>(movePlot.ReachablePosition == pUnit->GetLocation()))
                    continue;
                kBestDest = movePlot.ReachablePosition;
                break;
            }
        }
    }
    if (!kBestDest.IsValid()) return false;

    ExecuteMoveToPlot(pUnit->GetID(), kBestDest, false);
    ::fprintf(stdout,
              "Chasing target at: %d, %d. Moving Unit ID: %d. Adjacent hex is: %d, %d. Distance: %d",
              kTarget.x, kTarget.y, pUnit->GetID(), kBestDest.x, kBestDest.y, 0x7fffffff);
    return true;
}

} // namespace GameCore::AI

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI {
Tactical::~Tactical() {}
}

#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"

namespace GameCore {
extern PseudoYieldTypes PSEUDOYIELD_UNIT_EXPLORER;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x21a3d10
bool TacticalAiRecruiter::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *,
                    ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    // XP2 backs up before erase so the loop increment revisits the shifted unit.
    // Removing the first entry temporarily forms an iterator before begin().
    for (auto it = availableUnits.begin(); it != availableUnits.end(); ++it) {
        if ((*it)->GetGreatPerson().IsGreatPerson() && !(*it)->IsDelayedDeath()) {
            continue;
        } else if ((*it)->GetAIType() < GameCore::UnitAITypes::UNITAI_EXPLORE ||
            (*it)->IsDelayedDeath() || !(*it)->GetLocation().IsValid() ||
            (*it)->GetActionCharges() > 0) {
            availableUnits.erase(it--);
        } else if ((*it)->GetAIType() == GameCore::UnitAITypes::UNITAI_EXPLORE &&
            (*it)->GetDefinition()->GetPseudoYieldReference() != nullptr &&
            (*it)->GetDefinition()->GetPseudoYieldReference()->GetCollectionIndex() ==
                static_cast<uint32>(GameCore::PSEUDOYIELD_UNIT_EXPLORER)) {
            if ((*it)->GetBarbarianTribeIndex() >= 0 &&
                GameCore::Barbarian::Manager::Get().GetRampageTarget(
                    (*it)->GetBarbarianTribeIndex()) != GameCore::PlayerTypes::NO_PLAYER) {
                continue;
            }

            availableUnits.erase(it--);
        } else if ((*it)->GetParkCharges() > 0) {
            const GameCore::Player::Instance & playerOwner =
                GameCore::Player::Manager::GetInstance().GetPlayer((*it)->GetOwner());
            if (playerOwner.GetCultureAI().GetBestParkSpot() >= 0) {
                availableUnits.erase(it--);
            }
        } else if (!((*it)->GetDefinition()->IsSpy())) continue;
        availableUnits.erase(it--);

    }

    return availableUnits.size() > 0;
}

} // namespace GameCore::AI

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x2195460
OStream& operator<<(OStream& stream, const GameCore::AI::Tactical& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x21954f0
IStream& operator>>(IStream& stream, GameCore::AI::Tactical& value) {
    value.Read(stream);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {

// Linux XP2 RVA 0x2195b40
TacticalAiControlCallbacks::TacticalAiControlCallbacks(GameCore::AI::Tactical * ai) {
    m_parent = ai;
}

} // namespace GameCore::AI

// Linux XP2 RVA 0x2196370
bool GameCore::AI::Tactical::IsInitialized() const {
    return m_Initialized;
}

namespace GameCore::AI {

// Linux XP2 RVA 0x2196470
void Tactical::EstablishPriorities() {
    m_prioritizedMoves.edit().Update();
}

// Linux XP2 RVA 0x2197260
void Tactical::PlotChaseTargetMoves() {
    GatherUnitMoveList();
    if (m_UnitsForMove.size()) ExecuteChaseTargetMoves();
}

} // namespace GameCore::AI
