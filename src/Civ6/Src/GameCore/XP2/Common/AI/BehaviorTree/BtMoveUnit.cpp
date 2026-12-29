#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtMoveUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SwapUnits.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/MovementAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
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
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/Movement.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Formation.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Request.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d8180
ACTION_STATE MoveUnitNode::Update(NodeData & data, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    MoveUnitData & myData = data.MoveUnit;
    const int requiredRange = myData.Range.Get() ? *myData.Range.Get() : 0;
    GameCore::IdList myUnits;

    if (!myData.Location.Get() && myData.UnitList.Get()) {
        myData.ChosenUnit = UINT32_MAX;
        if (!myData.Release.Get() || *myData.Release.Get()) {
            if (myData.UnitList.Get()) {
                for (auto it = myData.UnitList.Get()->begin(); it != myData.UnitList.Get()->end(); ++it) {
                    GameCore::Unit::Instance * unit = owner.GetUnits().Find(it->Item);
                    if (unit) unit->SetAiController(UINT32_MAX);
                }
            }
        }
        return ACTION_STATE::BT_SUCCESS;
    }
    if (!myData.UnitList.Get()) {
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    } else {
        for (auto it = myData.UnitList.Get()->begin(); it != myData.UnitList.Get()->end(); ++it) {
            myUnits.push_back(it->Item);
        }
    }
    if (myUnits.size() == 0) {
        myData.ChosenUnit = UINT32_MAX;
        return ACTION_STATE::BT_SUCCESS;
    }

    const GameCore::PlotCoord goal = myData.Location.Get() ? *myData.Location.Get() : GameCore::PlotCoord();
    bool allowDanger = myData.AllowDanger.Get() ? *myData.AllowDanger.Get() : true;
    bool allowMoveToGoal = !goal.IsValid() || allowDanger || owner.GetInfluenceMap().GetInfluence(goal) == 0;

    if (myData.ChosenUnit != UINT32_MAX && myData.ChosenUnit != 0) {
        GameCore::Unit::Instance * unit = owner.GetUnits().Find(myData.ChosenUnit);
        if (!unit || unit->IsDelayedDeath()) {
            myData.ChosenUnit = UINT32_MAX;
        } else {
            const GameCore::AI::Planning::Instance * moveInfo = unit->GetAiPlanner();
            if (!moveInfo) return ACTION_STATE::BT_FAILURE;
            if (moveInfo->CanReach(goal, 1, false, requiredRange, nullptr)) {
                if (!allowMoveToGoal) myData.ChosenUnit = UINT32_MAX;
                return ACTION_STATE::BT_SUCCESS;
            }
            return ACTION_STATE::BT_RUNNING;
        }
    }

    myData.ChosenUnit = UINT32_MAX;
    GameCore::Unit::Instance * bestUnit = nullptr;
    int bestTurnsToGoal = 0;
    bool canReachAndAct = false;
    bool checkRelease = false;
    if (goal.IsValid()) {
        for (GameCore::IdList::const_iterator it = myUnits.begin(); it != myUnits.end(); ++it) {
            GameCore::Unit::Instance * testUnit = owner.GetUnits().Find(*it);
            if (testUnit && !testUnit->IsDelayedDeath()) {
                const auto * const unitPlanning = testUnit->GetAiPlanner();
                if (unitPlanning && unitPlanning->CanReach(goal, 1, false, 0, nullptr)) {
                    bestTurnsToGoal = 1;
                    checkRelease = true;
                    if (!canReachAndAct && unitPlanning->CanReach(goal, 1, true, 0, nullptr)) {
                        bestUnit = testUnit;
                        canReachAndAct = true;
                    } else if (bestUnit == nullptr || bestTurnsToGoal > 1) {
                        bestUnit = testUnit;
                    }
                } else if (allowMoveToGoal && (bestUnit == nullptr || bestTurnsToGoal > 1)) {
                    const int turnsToGoal = GameCore::Formation::Movement::TestMoveTo(testUnit->GetFormation(), goal, 0x1000);
                    if (turnsToGoal > 0 && (bestUnit == nullptr || turnsToGoal < bestTurnsToGoal)) {
                        bestUnit = testUnit;
                        bestTurnsToGoal = turnsToGoal;
                    }
                }
            }
        }
    } else {
        for (unsigned int unitId : myUnits) {
            GameCore::Unit::Instance * testUnit = owner.GetUnits().Find(unitId);
            if (testUnit && testUnit->GetAiGoal().IsValid() &&
                (!testUnit->GetAiPlanner() || !testUnit->GetAiPlanner()->CanReach(testUnit->GetAiGoal(), 1, false, 0, nullptr) ||
                 allowDanger || owner.GetInfluenceMap().GetInfluence(testUnit->GetAiGoal()) == 0)) {
                if (!testUnit->GetAiPlanner() || !testUnit->GetAiPlanner()->CanReach(testUnit->GetAiGoal(), 1, true, 0, nullptr)) {
                    return ACTION_STATE::BT_RUNNING;
                }
            }
        }
        return ACTION_STATE::BT_SUCCESS;
    }

    if (bestUnit) {
        myData.ChosenUnit = bestUnit->GetID();
        if (checkRelease && canReachAndAct) {
            if (!myData.Release.Get() || *myData.Release.Get()) bestUnit->SetAiController(UINT32_MAX);
        }
        return canReachAndAct ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_RUNNING;
    }
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26d8880
void MoveUnitNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    MoveUnitData & myData = data.MoveUnit;
    const bool allowDanger = myData.AllowDanger.Get() ? *myData.AllowDanger.Get() : true;
    const int requiredRange = myData.Range.Get() ? *myData.Range.Get() : 0;
    int flags = 0x1000;
    if (!allowDanger) flags |= 0xa;

    if (player.IsHuman()) return;
    if (myData.ChosenUnit != UINT32_MAX) {
        GameCore::Unit::Instance * unit = player.GetUnits().Find(myData.ChosenUnit);
        if (unit && !unit->IsDelayedDeath() && myData.Location.Get()) {
            GameCore::PlotCoord goal = *myData.Location.Get();
            if (unit->GetAiPlanner()) unit->GetAiPlanner()->CanReach(goal, 1, false, requiredRange, &goal);
            unit->SetProcessedTurn(true);
            if ((allowDanger || player.GetInfluenceMap().GetInfluence(goal) == 0) && unit->GetLocation() != goal) {
                GameCore::Unit::Operations::Manager::Edit().Add(unit,
                    GameCore::Unit::Operations::SwapUnits::MakeRequest(goal.x, goal.y, flags),
                    GameCore::Unit::Operations::USE_REQUEST);
                GameCore::Unit::Operations::Manager::Edit().Add(unit,
                    GameCore::Unit::Operations::MoveTo::MakeRequest(goal.x, goal.y, flags),
                    GameCore::Unit::Operations::USE_REQUEST);
            }
        }
    } else {
        GameCore::IdList myUnits;
        player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
        for (unsigned int unitId : myUnits) {
            GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (unit && unit->GetAiGoal().IsValid() && unit->GetLocation() != unit->GetAiGoal()) {
                unit->SetProcessedTurn(true);
                GameCore::PlotCoord goal = unit->GetAiGoal();
                if (unit->GetLocation() != goal) {
                    if (allowDanger || player.GetInfluenceMap().GetInfluence(goal) == 0 ||
                        (unit->GetAiPlanner() && unit->GetAiPlanner()->CanReach(goal, 1, true, 0, nullptr))) {
                        GameCore::Unit::Operations::Manager::Edit().Add(unit,
                            GameCore::Unit::Operations::SwapUnits::MakeRequest(goal.x, goal.y, flags),
                            GameCore::Unit::Operations::USE_REQUEST);
                        GameCore::Unit::Operations::Manager::Edit().Add(unit,
                            GameCore::Unit::Operations::MoveTo::MakeRequest(goal.x, goal.y, flags),
                            GameCore::Unit::Operations::USE_REQUEST);
                    }
                }
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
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
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d8cd0
ACTION_STATE ProtectUnitNode::Update(NodeData & data, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    ProtectUnitData & myData = data.ProtectUnit;
    GameCore::IdList myUnits;
    if (myData.UnitList.Get()) {
        auto it = myData.UnitList.Get()->begin();
        while (it != myData.UnitList.Get()->end()) {
            myUnits.push_back(it->Item);
            ++it;
        }
    } else {
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    }

    const FixedPoint healthPercent = myData.DamagePercentage.Get() ? *myData.DamagePercentage.Get() : FixedPoint(0.0f);
    myData.NumUnitsToProtect = 0;
    if (myUnits.size() == 0) return ACTION_STATE::BT_FAILURE;

    const GameCore::AI::InfluenceMap & influenceMap = owner.GetInfluenceMap();
    for (unsigned int & unitId : myUnits) {
        const GameCore::Unit::Instance * unit = owner.GetUnits().Find(unitId);
        if (unit->GetPlot() && unit->GetDamage() >= healthPercent.AsFloat() * unit->GetMaxDamage() &&
            influenceMap.GetInfluence(unit->GetPlot()->GetIndex()) > 0) {
            ++myData.NumUnitsToProtect;
        }
    }
    if (myData.NumUnitsToProtect > 0) return ACTION_STATE::BT_RUNNING;
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26d8f30
void ProtectUnitNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    ProtectUnitData & myData = data.ProtectUnit;
    if (!player.IsHuman() && myData.NumUnitsToProtect > 0) {
        GameCore::IdList myUnits;
        if (myData.UnitList.Get()) {
            auto it = myData.UnitList.Get()->begin();
            while (it != myData.UnitList.Get()->end()) {
                myUnits.push_back(it->Item);
                ++it;
            }
        } else {
            player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
        }

        FixedPoint healthPercent = myData.DamagePercentage.Get() ? *myData.DamagePercentage.Get() : FixedPoint(0.0f);
        const GameCore::AI::InfluenceMap & influenceMap = player.GetInfluenceMap();
        for (unsigned int & unitId : myUnits) {
            GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (unit->GetDamage() >= healthPercent.AsFloat() * unit->GetMaxDamage() &&
                unit->GetLocation().IsValid() && influenceMap.GetInfluence(unit->GetPlot()->GetIndex()) > 0) {
                const GameCore::Map::Plot::Instance * safePlot = influenceMap.GetSafestMovePlotFor(
                    unit, unit->GetFormation()->GetMovesRemaining(), nullptr, false, GameCore::PlotCoord(), 0);
                if (safePlot && safePlot->GetLocation() != unit->GetLocation()) {
                    unit->SetProcessedTurn(true);
                    GameCore::Unit::Operations::Manager::Edit().Add(
                        unit,
                        GameCore::Unit::Operations::MoveTo::MakeRequest(
                            safePlot->GetLocation().x, safePlot->GetLocation().y, 0),
                        GameCore::Unit::Operations::USE_REQUEST);
                    if (unit->IsFortifyable()) {
                        GameCore::Unit::Operations::Manager::Edit().Add(
                            unit, GameCore::Unit::Operations::Fortify::MakeRequest(), GameCore::Unit::Operations::USE_REQUEST);
                    }
                    unit->FinishMoves();
                }
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Disasters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundCity.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_CauseDisaster.h"
#include "Civ6/Src/GameCore/Shared/XP2/UnitOperations/Unit_Operations_SacrificeUnit.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Resources.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d9280
ACTION_STATE SettleActionNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    SettleActionData & myData = data.SettleAction;
    const Operation::Operation * op = currentTree.GetOperation();
    const IdPriorityList * settlers = myData.SettlerUnit.Get();
    myData.ChosenSettler = UINT32_MAX;

    IdList myUnits;
    if (settlers && settlers->size() > 0) {
        for (auto settler = settlers->begin(); settler != settlers->end(); ++settler) myUnits.push_back(settler->Item);
    } else {
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    }

    const auto & unitDefinitions = Definitions::GetUnitDefinitions();
    for (auto it = myUnits.begin(); it != myUnits.end(); ++it) {
        const Unit::Instance * unit = owner.GetUnits().Find(*it);
        if (!unit || unit->IsDelayedDeath()) continue;
        const Definition::Unit_XP2 * expansionDefinition =
            Definitions::GetUnit_XP2Definitions().Find(unit->GetDefinition()->GetTypeHash());
        if (op && unit->GetAiPlanner() &&
            !unit->GetAiPlanner()->CanReach(op->GetTargetPoint(), 1, true, 0, nullptr)) continue;

        if (unitDefinitions.At(static_cast<unsigned int>(unit->GetType()))->IsFoundCity()) {
            myData.ChosenSettler = unit->GetID();
            return ACTION_STATE::BT_SUCCESS;
        }
        if (expansionDefinition && expansionDefinition->IsCanCauseDisasters() && op) {
            if (op->GetEnemyPlayer() != PlayerTypes::NO_PLAYER) {
                myData.ChosenSettler = unit->GetID();
                return ACTION_STATE::BT_SUCCESS;
            }
            if (unit->IsOperationDisabled(Unit::Operations::XP3::SacrificeUnit::GetOperationType()))
                return ACTION_STATE::BT_FAILURE;
            if (myUnits.size() < 2) return ACTION_STATE::BT_FAILURE;
            for (auto otherIt = myUnits.begin(); otherIt != myUnits.end(); ++otherIt) {
                if (it == otherIt) continue;
                const Unit::Instance * other = owner.GetUnits().Find(*otherIt);
                if (other && !other->IsDelayedDeath() && other->IsCombat() &&
                    Context::Globals::GetMap()->GetPlotDistance(other->GetLocation(), unit->GetLocation()) <= 1) {
                    myData.ChosenSettler = unit->GetID();
                    return ACTION_STATE::BT_SUCCESS;
                }
            }
            return ACTION_STATE::BT_RUNNING;
        }
    }
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26d9620
void SettleActionNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    SettleActionData & myData = data.SettleAction;
    const Operation::Operation * op = currentTree.GetOperation();
    if (player.IsHuman()) return;
    if (myData.ChosenSettler == UINT32_MAX) return;
    Unit::Instance * settler = player.GetUnits().Find(myData.ChosenSettler);
    if (!settler || settler->IsDelayedDeath()) return;

    if (settler->GetDefinition()->IsFoundCity()) {
        Unit::Operations::Request request;
        Unit::Operations::FoundCity::MakeRequest(settler->GetComponentID(), &request);
        Unit::Operations::Manager::Edit().Add(settler, request, Unit::Operations::USE_REQUEST);
    } else if (op->GetEnemyPlayer() != PlayerTypes::NO_PLAYER) {
        Unit::Operations::Request request;
        Unit::Operations::XP3::CauseDisaster::MakeRequest(settler->GetComponentID(), &request);
        Unit::Operations::Manager::Edit().Add(settler, request, Unit::Operations::USE_REQUEST);
    } else {
        IdList myUnits;
        player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
        const Map::Instance * map = Context::Globals::GetMap();
        for (auto it = myUnits.begin(); it != myUnits.end(); ++it) {
            if (*it == myData.ChosenSettler) continue;
            const Unit::Instance * unit = player.GetUnits().Find(*it);
            if (unit && !unit->IsDelayedDeath() && unit->IsCombat() &&
                map->GetPlotDistance(unit->GetLocation(), settler->GetLocation()) <= 1) {
                Unit::Operations::Request request;
                Unit::Operations::XP3::SacrificeUnit::MakeRequest(unit->GetLocation(), &request);
                Unit::Operations::Manager::Edit().Add(settler, request, Unit::Operations::USE_REQUEST);
                break;
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Delete.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.parts/CityAttributes.auto.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d98a0
ACTION_STATE UpgradeUnitsNode::Update(
    NodeData &, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    GameCore::IdList unitIds;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), unitIds);
    if (unitIds.size() > 0) return ACTION_STATE::BT_SUCCESS;
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26d9930
void UpgradeUnitsNode::Execute(
    NodeData & data, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    const UpgradeUnitsData & myData = data.UpgradeUnits;
    const bool canDelete = !myData.CanDelete.Get() || *myData.CanDelete.Get();
    if (player.IsHuman()) return;

    GameCore::IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    for (unsigned int unitId : myUnits) {
        GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
        if (!unit) continue;

        if (GameCore::Unit::Upgrade::Manager::Get().CanUpgrade(unit, false, nullptr)) {
            if (player.GetEconomicAI().TryUpgradeUnit(unit) || !canDelete) continue;

            if (GameCore::Unit::Upgrade::Manager::Get().ResourceForUpgrade(unit) !=
                    static_cast<GameCore::ResourceTypes>(-1)) {
                if (unit->GetExperience().GetLevel() > 1) continue;
                if (player.GetUnits().GetNumUnitsOfType(unit->GetType()) < 11) continue;
            }

            GameCore::Unit::Commands::Request req =
                GameCore::Unit::Commands::Delete::MakeRequest();
            if (GameCore::Unit::Commands::Manager::Edit().CanStart(unit, req, false, nullptr)) {
                GameCore::Unit::Commands::Manager::Edit().Start(unit, req);
            }
        } else if (!GameCore::Unit::Upgrade::Manager::Get().CanUpgrade(unit, true, nullptr)) {
            unit->SetAiController(0xffffffffu);
            unit->SetProcessedTurn(true);
            if (!canDelete) continue;

            GameCore::Unit::Commands::Request req =
                GameCore::Unit::Commands::Delete::MakeRequest();
            if (GameCore::Unit::Commands::Manager::Edit().CanStart(unit, req, false, nullptr)) {
                GameCore::Unit::Commands::Manager::Edit().Start(unit, req);
            }
        } else {
            if (!canDelete) continue;
            if (!unit->GetPlot()) continue;
            if (unit->GetPlot()->GetOwner() != unit->GetOwner()) continue;
            if (GameCore::Unit::Upgrade::Manager::Get().ResourceForUpgrade(unit) !=
                    static_cast<GameCore::ResourceTypes>(-1)) continue;

            GameCore::Unit::Commands::Request req =
                GameCore::Unit::Commands::Delete::MakeRequest();
            if (GameCore::Unit::Commands::Manager::Edit().CanStart(unit, req, false, nullptr)) {
                GameCore::Unit::Commands::Manager::Edit().Start(unit, req);
            }
        }
    }
}

// Linux XP2 RVA 0x26d9c50
ACTION_STATE MakeFormationNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    MakeFormationData & myData = data.MakeFormation;
    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    Operation::Operation * const op = currentTree.EditOperation();
    if (!op) return ACTION_STATE::BT_ERROR;

    bool destroyFormation = false;
    if (myData.DestroyFormation.Get()) destroyFormation = *myData.DestroyFormation.Get();
    if (destroyFormation) return ACTION_STATE::BT_SUCCESS;

    uint combatTag = UINT32_MAX;
    if (myData.CombatUnitTag.Get()) {
        combatTag = Utilities::MakeHash(myData.CombatUnitTag.Get()->c_str());
    }
    uint civilianTag = UINT32_MAX;
    if (myData.CivilianUnitTag.Get()) {
        civilianTag = Utilities::MakeHash(myData.CivilianUnitTag.Get()->c_str());
    }
    uint supportTag = UINT32_MAX;
    if (myData.SupportUnitTag.Get()) {
        supportTag = Utilities::MakeHash(myData.SupportUnitTag.Get()->c_str());
    }
    uint navalTag = UINT32_MAX;
    if (myData.NavalUnitTag.Get()) {
        navalTag = Utilities::MakeHash(myData.NavalUnitTag.Get()->c_str());
    }

    return op->MatchUnitsForFormation(-1, combatTag, civilianTag, supportTag, navalTag)
        ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26d9e20
void MakeFormationNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    MakeFormationData & myData = data.MakeFormation;
    Operation::Operation * op = currentTree.EditOperation();
    if (player.IsHuman()) return;

    IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);

    bool destroyFormation = myData.DestroyFormation.Get() ? *myData.DestroyFormation.Get() : false;
    if (destroyFormation) {
        Unit::Commands::Request exitFormation;
        Unit::Commands::ExitFormation::MakeRequests(&exitFormation);
        for (unsigned int unitId : myUnits) {
            Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (unit->GetFormation()->GetUnitCount() > 1 &&
                Unit::Commands::Manager::Edit().CanStart(unit, exitFormation, false, nullptr)) {
                Unit::Commands::Manager::Edit().Start(unit, exitFormation);
            }
        }
    } else {
        IDType unitPair = UINT32_MAX;
        PlotCoord formationLocation;
        for (unsigned int unitId : myUnits) {
            if (op->DoesUnitNeedFormation(unitId, unitPair, formationLocation)) {
                Unit::Instance * unit = player.GetUnits().Find(unitId);
                if (unit->GetLocation() != formationLocation) {
                    unit->SetProcessedTurn(true);
                    Unit::Operations::Manager::Edit().Add(
                        unit, Unit::Operations::MoveTo::MakeRequest(
                            formationLocation.x, formationLocation.y, 0), Unit::Operations::USE_REQUEST);
                }

                Unit::Instance * partner = player.GetUnits().Find(unitPair);
                if (partner->GetLocation() != unit->GetLocation()) {
                    partner->SetProcessedTurn(true);
                    PlotCoord unitLocation(unit->GetLocation());
                    Unit::Operations::Manager::Edit().Add(
                        partner, Unit::Operations::SwapUnits::MakeRequest(
                            unitLocation.x, unitLocation.y, 0), Unit::Operations::USE_REQUEST);
                    Unit::Operations::Manager::Edit().Add(
                        partner, Unit::Operations::MoveTo::MakeRequest(
                            unitLocation.x, unitLocation.y, 0), Unit::Operations::USE_REQUEST);
                }

                if (unit->GetLocation() == partner->GetLocation()) {
                    Unit::Commands::Request enterFormation;
                    if (Unit::Commands::EnterFormation::MakeRequests(
                            player.GetID(), unitPair, &enterFormation) &&
                        Unit::Commands::Manager::Edit().CanStart(unit, enterFormation, false, nullptr)) {
                        Unit::Commands::Manager::Edit().Start(unit, enterFormation);
                    }
                }
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d8810
const char* MoveUnitNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.MoveUnit;
    output = "";
    if (result != ACTION_STATE::BT_READY && result != ACTION_STATE::BT_FAILURE &&
        myData.ChosenUnit != IDType(-1) && myData.Location.Get()) {
        const auto* location = myData.Location.Get();
        output.Format("Moving unit to %d %d", location->x, location->y);
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26d8ee0
const char* ProtectUnitNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    output = "";
    if (result != ACTION_STATE::BT_FAILURE && result != ACTION_STATE::BT_READY)
        output.Format("Protecting %d units", data.ProtectUnit.NumUnitsToProtect);
    return output.c_str();
}

// Linux XP2 RVA 0x26d95d0
const char* SettleActionNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    output = "";
    if (result != ACTION_STATE::BT_FAILURE && data.SettleAction.ChosenSettler != IDType(-1))
        output = "Settling unit to make new city";
    return output.c_str();
}

// Linux XP2 RVA 0x26d9920
const char* UpgradeUnitsNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26d9e00
const char* MakeFormationNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    output = "";
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree
