#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Tactical.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "CivTech/Libs/Math/Common/Math_Hex.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_BlockAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Moves.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Plot_Reflection.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include <algorithm>
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_DisperseClan.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MoveTo.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_RangeAttack.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCommand.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Builder.h"
#include "Reconstruction/inc/GameCore/Reporting/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCore_UnitCommands.h"
#include "Reconstruction/inc/Localization/String.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_Promote.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Pillage.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SkipTurn.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SwapUnits.h"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_DatabaseUtility.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/VictoryStrategy.h"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_MetaDataProvider.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TextProvider.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"

namespace GameCore::AI {
extern AiTargetType TARGET_CIVILIAN;
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f11b0
GameCore::AI::BehaviorTree::ACTION_STATE OperationAttackUnits::Update(
    GameCore::AI::BehaviorTree::NodeData & data,
    const GameCore::Player::Instance & owner,
    GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    const auto * op = currentTree.GetOperation();
    if (!op) return ACTION_STATE::BT_FAILURE;
    if (op->IsFinished()) return ACTION_STATE::BT_SUCCESS;

    auto & myData = data.OperationAttackUnits;
    myData.EnemiesNear = false;
    for (const auto & it : *op) {
        if (it.HasEnemiesInArea()) myData.EnemiesNear = true;
    }

    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);

    GameCore::AI::BehaviorTree::ACTION_STATE successValue = ACTION_STATE::BT_SUCCESS;
    if (myData.AlwaysRunning.Get()) {
        successValue = *myData.AlwaysRunning.Get()
            ? ACTION_STATE::BT_RUNNING : ACTION_STATE::BT_SUCCESS;
    }
    if (myData.EnemiesNear && myUnits.size() == 0) {
        successValue = ACTION_STATE::BT_FAILURE;
    }
    return successValue;
}

// Linux XP2 RVA 0x26f1300
void OperationAttackUnits::Execute(
    GameCore::AI::BehaviorTree::NodeData & data,
    GameCore::AI::BehaviorTree::BehaviorTree & currentTree,
    GameCore::AI::BehaviorTree::Manager &,
    GameCore::Player::Instance & player) {
    auto & myData = data.OperationAttackUnits;
    const auto teamPoint = GameCore::AI::Operation::OP_BATTLE_POSITION;
    const auto movePoint = GameCore::AI::Operation::OP_TARGET_POSITION;
    bool allowUnequalAttacks = myData.AllowUnequalAttacks.Get()
        ? *myData.AllowUnequalAttacks.Get() : false;

    const auto * op = currentTree.GetOperation();
    const auto * map = GameCore::Context::Globals::GetMap();
    const GameCore::PlayerTypes enemyPlayer = op->GetEnemyPlayer();
    if (player.IsHuman()) return;

    const GameCore::PlotCoord targetPoint = op->GetTargetPoint();
    bool targetIsFriendlyCity = false;
    if (targetPoint.IsValid() && map->GetPlot(targetPoint)) {
        const auto cityAttr = map->GetPlot(targetPoint)->GetCityAttributes();
        targetIsFriendlyCity = cityAttr.IsCity() && cityAttr.GetPlayer() == player.GetID();
    }

    auto * log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);
    for (const auto & team : *op) {
        if (!team.HasEnemiesInArea() && team.GetNewUnits().size() == 0) continue;

        const HEXVec_i moveTo(
            GameCore::Map::Hexspace::PlotXToX(team.GetOpPosition(movePoint)),
            team.GetOpPosition(movePoint).y);
        const HEXVec_i current(
            GameCore::Map::Hexspace::PlotXToX(team.GetOpPosition(teamPoint)),
            team.GetOpPosition(teamPoint).y);
        const HEXVec_i direction = moveTo - current;
        const GameCore::PlotCoord targetPosition =
            team.GetOpPosition(movePoint);

        ::Types::Vector<const GameCore::Unit::Instance *,
            ::Types::LinearAlloc::Default<1, 0>> teamUnits;
        teamUnits.reserve(team.size());
        for (const auto & unitId : team) {
            auto * unit = player.GetUnits().Find(unitId);
            if (unit && !unit->IsDelayedDeath() && unit->CanMove() &&
                unit->GetFormation()->GetUnitCount() == 1 &&
                (!unit->GetBombardCombat() || targetIsFriendlyCity ||
                 unit->GetAIType() == GameCore::UnitAITypes(4))) {
                teamUnits.push_back(unit);
            }
        }

        const GameCore::PlayerTypes owner = player.GetID();
        const GameCore::Player::Diplomacy & playerDiplo = player.GetDiplomacy();
        // Linux XP2 RVA 0x26f4810
        auto takeAllFunc = [](const GameCore::AI::AiTarget & target) {
            return target.TargetType >= GameCore::AI::TARGET_CIVILIAN &&
                   target.TargetType <= GameCore::AI::TARGET_HIGH_PRIORITY_UNIT;
        };
        // Linux XP2 RVA 0x26f4830
        auto closeUnitsFunc = [&teamUnits, &map, &playerDiplo, owner, enemyPlayer](
            const GameCore::AI::AiTarget & target) {
            if (target.TargetId.GetOwner() == owner) return false;
            if (!playerDiplo.IsAtWarWith(target.TargetId.GetOwner()) &&
                enemyPlayer == GameCore::PlayerTypes(-1)) {
                return false;
            }
            if (enemyPlayer != GameCore::PlayerTypes(-1) &&
                target.TargetId.GetOwner() != enemyPlayer &&
                target.TargetType != GameCore::AI::TARGET_CIVILIAN) {
                return false;
            }
            for (const auto * unit : teamUnits) {
                const int distance = map->GetPlotDistance(target.Location, unit->GetLocation());
                if (distance <= (unit->GetMovesRemaining().AsInt() < 2
                        ? 2 : unit->GetMovesRemaining().AsInt())) return true;
            }
            return false;
        };
        // Linux XP2 RVA 0x26f4960
        auto alongMarchFunc = [&direction, &current, owner](
            const GameCore::AI::AiTarget & target) {
            if (target.TargetId.GetOwner() == owner) return false;
            const HEXVec_i & marchDirection = direction;
            const HEXVec_i delta =
                HEXVec_i(GameCore::Map::Hexspace::PlotXToX(target.Location), target.Location.y) - current;
            return marchDirection.i * delta.i + marchDirection.j * delta.j +
                   marchDirection.k * delta.k > 0;
        };
        auto eitherFunc = [](const GameCore::AI::AiTarget &) { return true; };

        int targetNearRange = 3;
        // Linux XP2 RVA 0x26f49f0
        auto nearTargetPos = [owner, targetNearRange, targetPosition, &playerDiplo, &map](
            const GameCore::AI::AiTarget & target) {
            if (target.TargetId.GetOwner() != owner &&
                playerDiplo.IsAtWarWith(target.TargetId.GetOwner()) &&
                map->GetPlotDistance(target.Location, targetPosition) <= targetNearRange + target.TargetRange)
                return true;
            return false;
        };

        GameCore::AI::TargetList targets;
        targets = player.GetTargets().GetTargetList().Filter(takeAllFunc);
        if (!myData.NearbyUnits.Get() || *myData.NearbyUnits.Get()) {
            targets = targets.Filter(closeUnitsFunc);
        } else if (!myData.LineOfMarch.Get() || *myData.LineOfMarch.Get()) {
            targets = targets.Filter(alongMarchFunc);
        } else if (myData.NearTarget.Get() && *myData.NearTarget.Get()) {
            targets = targets.Filter(nearTargetPos);
        } else {
            targets = targets.Filter(eitherFunc);
        }

        const int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
        if (targets.size() > 0 && log && log->IsEnabled()) {
            for (uint i = 0; i < targets.size(); ++i) {
                const auto * const targetUnit = GameCore::Unit::CManager::GetUnit(targets[i].TargetId);
                if (targetUnit) {
                    log->Message(
                        "%d, %d, %s, Op Attack Units Targets, Target %d, Owner %d, %s, %d:%d",
                        gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(), i,
                        targetUnit->GetOwner(), targetUnit->GetDefinition()->GetUnitType(),
                        targetUnit->GetLocation().x, targetUnit->GetLocation().y);
                } else {
                    log->Message(
                        "%d, %d, %s, Op Attack Units Targets, Target %d, NULL TARGET",
                        gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(), i);
                }
            }
        }

        GameCore::AI::CombatOrderVector orders;
        player.GetTacticalAI().PlanCombatMoves(
            teamUnits, targets, orders,
            !allowUnequalAttacks && teamUnits.size() == 1, true);

        for (const auto & order : orders) {
            if (order.MoveIndex >= 0 && log) {
                auto * const unit = player.GetUnits().Find(order.SourceUnit.GetID());
                if (unit) {
                    log->Message(
                        "%d, %d, %s, Operation Attack Units, %s, At %d:%d, Move %d:%d, Attack %d:%d",
                        gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                        unit->GetDefinition()->GetUnitType(),
                        unit->GetLocation().x, unit->GetLocation().y,
                        order.MovePosition.x, order.MovePosition.y,
                        order.AttackPosition.x, order.AttackPosition.y);
                }
            }
        }
        player.GetTacticalAI().ExecuteAttack(orders);
    }
}

// Linux XP2 RVA 0x26f2060
GameCore::AI::BehaviorTree::ACTION_STATE OperationAttackTarget::Update(
    GameCore::AI::BehaviorTree::NodeData &,
    const GameCore::Player::Instance & owner,
    GameCore::AI::BehaviorTree::BehaviorTree & currentTree) {
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    if (op->IsFinished()) return ACTION_STATE::BT_SUCCESS;

    GameCore::IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    return myUnits.size() <= 0 ? ACTION_STATE::BT_FAILURE : ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x26f2100
const char * OperationAttackTarget::Log(
    const GameCore::AI::BehaviorTree::NodeData &,
    GameCore::AI::BehaviorTree::ACTION_STATE,
    const GameCore::AI::BehaviorTree::BehaviorTree &,
    ::String::Basic & output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26f2110
void OperationAttackTarget::Execute(
    GameCore::AI::BehaviorTree::NodeData &,
    GameCore::AI::BehaviorTree::BehaviorTree & currentTree,
    GameCore::AI::BehaviorTree::Manager &,
    GameCore::Player::Instance & player) {
    GameCore::AI::Operation::OPERATION_POINTS movePoint =
        GameCore::AI::Operation::OP_TARGET_POSITION;
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
    GameCore::Interfaces::ILogFile1 * log =
        GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);
    int gameTurn = GameCore::Context::Globals::GetGame()->GetCurrentGameTurn();
    if (player.IsHuman()) return;

    for (const GameCore::AI::Operation::OperationTeam & team : *op) {
        const GameCore::PlotCoord & target =
            team.GetOpPosition(movePoint);
        if (!target.IsValid()) return;

        for (unsigned int unitId : team) {
            GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (!unit) continue;
            if (unit->IsDelayedDeath()) continue;
            if (!(unit->GetMovesRemaining() > GameCore::FixedPoint(0))) continue;

            int unitRange = std::max(1, unit->GetRange());
            if (map->GetPlotDistance(unit->GetLocation(), target) > unitRange) {
                GameCore::PlotCoord unitGoal;
                if (unit->GetAiPlanner() &&
                    unit->GetAiPlanner()->CanReach(target, 2, false, unitRange, &unitGoal)) {
                    GameCore::PlotCoord startPos = unit->GetLocation();
                    GameCore::Unit::Operations::Manager::Edit().Add(
                        unit,
                        GameCore::Unit::Operations::MoveTo::MakeRequest(
                            unitGoal.x, unitGoal.y, 0x10),
                        GameCore::Unit::Operations::USE_REQUEST);
                    if (log) {
                        log->Message(
                            "%d, %d, %s, Attack Target Move, %s, At %d:%d, Move %d:%d, Arrive %d:%d",
                            gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                            unit->GetDefinition()->GetUnitType(),
                            startPos.x, startPos.y, unitGoal.x, unitGoal.y,
                            unit->GetLocation().x, unit->GetLocation().y);
                    }
                } else {
                    GameCore::PlotCoord startPos = unit->GetLocation();
                    GameCore::Unit::Operations::Manager::Edit().Add(
                        unit,
                        GameCore::Unit::Operations::MoveTo::MakeRequest(
                            target.x, target.y, 0x10),
                        GameCore::Unit::Operations::USE_REQUEST);
                    if (log) {
                        log->Message(
                            "%d, %d, %s, Attack Target Move Direct, %s, At %d:%d, Move %d:%d, Arrive %d:%d",
                            gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                            unit->GetDefinition()->GetUnitType(),
                            startPos.x, startPos.y, unitGoal.x, unitGoal.y,
                            unit->GetLocation().x, unit->GetLocation().y);
                    }
                }
            } else if (map->GetPlotDistance(unit->GetLocation(), target) == 0) {
                GameCore::Unit::Commands::Request request =
                    GameCore::Unit::Commands::DisperseClan::MakeRequest();
                if (GameCore::Unit::Commands::Manager::Edit().CanStart(
                        unit, request, false, nullptr)) {
                    GameCore::Unit::Commands::Manager::Edit().Start(unit, request);
                }
            }
            unit->SetProcessedTurn(true);
        }
        for (unsigned int unitId : team) {
            GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (!unit) continue;
            if (unit->IsDelayedDeath()) continue;
            if (!(unit->GetMovesRemaining() > GameCore::FixedPoint(0))) continue;

            const GameCore::AI::Planning::Instance * const & aiPlanner =
                unit->GetAiPlanner();
            if (aiPlanner) {
                GameCore::PlotCoord bestPosition;
                int bestTurnsToAttack = 0;
                for (const GameCore::AI::Planning::Instance::TargetInformation & targetInfo :
                        aiPlanner->GetPotentialTargets()) {
                    if (!(targetInfo.TargetLocation == target)) continue;

                    for (int i = 0; i < targetInfo.NumAttackPositions; ++i) {
                        if (bestPosition.IsValid() &&
                            targetInfo.AttackTurn[i] >= bestTurnsToAttack) continue;
                        bestTurnsToAttack = targetInfo.AttackTurn[i];
                        bestPosition = targetInfo.AttackPositions[i];
                        if (bestPosition == unit->GetLocation()) {
                            bestTurnsToAttack = 0;
                            break;
                        }
                    }
                }

                if (bestPosition.IsValid() && bestTurnsToAttack) {
                    unit->SetProcessedTurn(true);
                    GameCore::PlotCoord startPos = unit->GetLocation();
                    GameCore::Unit::Operations::Manager::Edit().Add(
                        unit,
                        GameCore::Unit::Operations::MoveTo::MakeRequest(
                            bestPosition.x, bestPosition.y, 0),
                        GameCore::Unit::Operations::USE_REQUEST);
                    if (log) {
                        log->Message(
                            "%d, %d, %s, Attack Target Move Melee, %s, At %d:%d, Move %d:%d, Arrive %d:%d",
                            gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                            unit->GetDefinition()->GetUnitType(),
                            startPos.x, startPos.y, bestPosition.x, bestPosition.y,
                            unit->GetLocation().x, unit->GetLocation().y);
                    }
                }
            } else {
                int distToTarget =
                    map->GetPlotDistance(unit->GetLocation(), target);
                if (!((unit->GetRange() == 0 && distToTarget >= 2) ||
                      (unit->GetRange() > 0 && distToTarget > unit->GetRange()))) continue;

                unit->SetProcessedTurn(true);
                GameCore::PlotCoord startPos = unit->GetLocation();
                GameCore::Unit::Operations::Manager::Edit().Add(
                    unit,
                    GameCore::Unit::Operations::MoveTo::MakeRequest(
                        target.x, target.y, 0),
                    GameCore::Unit::Operations::USE_REQUEST);
                if (log) {
                    log->Message(
                        "%d, %d, %s, Attack Target Move Melee, %s, At %d:%d, Move %d:%d, Arrive %d:%d",
                        gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                        unit->GetDefinition()->GetUnitType(),
                        startPos.x, startPos.y, target.x, target.y,
                        unit->GetLocation().x, unit->GetLocation().y);
                }
            }
        }
    }

    for (const GameCore::AI::Operation::OperationTeam & team : *op) {
        const GameCore::PlotCoord & target =
            team.GetOpPosition(movePoint);
        bool isTargetGuarded =
            GameCore::Context::Globals::GetMap()->GetPlot(target)->GetUnitCount() > 0;
        if (!isTargetGuarded) continue;

        for (unsigned int unitId : team) {
            GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (!unit) continue;
            if (unit->IsDelayedDeath()) continue;
            if (!unit->CanMove()) continue;
            if (unit->GetRange() <= 0) continue;
            if (!(unit->GetMovesRemaining() > GameCore::FixedPoint(0))) continue;

            GameCore::Unit::Operations::Request request;
            GameCore::Unit::Operations::RangeAttack::MakeRequest(target, &request);
            GameCore::Unit::Operations::Manager::Edit().Add(
                unit, request, GameCore::Unit::Operations::USE_REQUEST);
            unit->FinishMoves();
            unit->SetProcessedTurn(true);
            if (log) {
                log->Message(
                    "%d, %d, %s, Attack Target Range Attack, %s, At %d:%d",
                    gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                    unit->GetDefinition()->GetUnitType(),
                    unit->GetLocation().x, unit->GetLocation().y);
            }
        }
    }

    for (const GameCore::AI::Operation::OperationTeam & team : *op) {
        const GameCore::PlotCoord & target =
            team.GetOpPosition(movePoint);
        for (unsigned int unitId : team) {
            GameCore::Unit::Instance * unit = player.GetUnits().Find(unitId);
            if (!unit) continue;
            if (unit->IsDelayedDeath()) continue;
            if (!unit->CanMove()) continue;
            if (!(unit->GetMovesRemaining() > GameCore::FixedPoint(0))) continue;

            unit->SetProcessedTurn(true);
            GameCore::Unit::Operations::Manager::Edit().Add(
                unit,
                GameCore::Unit::Operations::MoveTo::MakeRequest(
                    target.x, target.y, 0x10),
                GameCore::Unit::Operations::USE_REQUEST);
            if (log) {
                log->Message(
                    "%d, %d, %s, Attack Target Melee Attack, %s, At %d:%d",
                    gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(),
                    unit->GetDefinition()->GetUnitType(),
                    unit->GetLocation().x, unit->GetLocation().y);
            }
            unit->FinishMoves();
        }
    }
}

} // namespace GameCore::AI::BehaviorTree

// OperationAttack.cpp reads the archived target before copying the
// destination at 0x26f3bdb. GetTargetPoint has no cleanup edge there.
template const GameCore::AI::Operation::OperationTarget&
FAutoVariable<GameCore::AI::Operation::OperationTarget, GameCore::AI::Operation::Operation>::get() const;

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f2f30
ACTION_STATE OperationProtectUnits::Update(NodeData & data, const GameCore::Player::Instance & owner, BehaviorTree & currentTree) {
    OperationProtectUnitsData & myData = data.OperationProtectUnits;
    const GameCore::AI::Operation::Operation * op = currentTree.GetOperation();
    if (!op) return ACTION_STATE::BT_FAILURE;

    const int * protectPercent = myData.ProtectPercent.Get();
    float damageFraction;
    if (protectPercent) {
        damageFraction = static_cast<float>(*myData.ProtectPercent.Get()) * 0.01f;
    } else {
        damageFraction = 33 * 0.01f;
    }
    myData.EndangeredUnits = false;
    const GameCore::AI::InfluenceMap & influenceMap = owner.GetInfluenceMap();
    for (const GameCore::AI::Operation::OperationTeam & it : *op) {
        if (it.GetEndangeredMembers().size()) {
            myData.EndangeredUnits = true;
            continue;
        }
        for (const unsigned int & unitId : it) {
            GameCore::Unit::Instance * unit = owner.GetUnits().Find(unitId);
            if (!unit) continue;
            if (unit->IsDelayedDeath()) continue;
            if (!unit->GetLocation().IsValid()) continue;

            const float damage = static_cast<float>(unit->GetDamage());
            const float damageNeeded = static_cast<float>(unit->GetMaxDamage()) * damageFraction;
            if (damage >= damageNeeded) {
                myData.EndangeredUnits = true;
                break;
            }

            if (unit->GetDomain() != static_cast<GameCore::DomainTypes>(2)) continue;
            if (unit->GetFormation()->IncludesUnitOfClass(static_cast<GameCore::FormationClassTypes>(3))) continue;
            const GameCore::Map::Plot::Instance * plot = unit->GetPlot();
            if (influenceMap.GetInfluence(plot->GetIndex()) <= 0) continue;
            myData.EndangeredUnits = true;
            break;
        }
    }
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26f3140
void OperationProtectUnits::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    OperationProtectUnitsData & myData = data.OperationProtectUnits;
    GameCore::AI::Operation::Operation * op = currentTree.EditOperation();
    const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
    const GameCore::AI::InfluenceMap & influenceMap = player.GetInfluenceMap();
    const GameCore::PlotCoord & opTarget = op->GetTargetPoint();
    GameCore::Interfaces::ILogFile1 * log = GameCore::Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);

    int damageNeededForProtection = myData.ProtectPercent.Get() ? *myData.ProtectPercent.Get() : 33;
    int minRangeNeeded = myData.ProtectOutsideRange.Get() ? *myData.ProtectOutsideRange.Get() : -1;
    if (!myData.EndangeredUnits) return;
    for (GameCore::AI::Operation::OperationTeam & team : *op) {
        int currentAdvantage = team.GetStrengthAdvantage();
        for (const unsigned int & endangeredUnit : team.GetEndangeredMembers()) {
            GameCore::Unit::Instance * unit = player.GetUnits().Find(endangeredUnit);
            if (!unit) continue;
            if (minRangeNeeded >= 0 && map->GetPlotDistance(opTarget, unit->GetLocation()) < minRangeNeeded) continue;
            if (unit->GetBombardCombat() > 0) continue;

            int retainMoves = 0;
            if (unit->GetExperience().CanPromote() && unit->GetDamage() >=
                    (damageNeededForProtection * 0.01f) * unit->GetMaxDamage()) {
                retainMoves = 1;
            }
            if (unit->GetDefinition()->IsFoundCity() && unit->GetLocation() == op->GetTargetPoint()) continue;
            if (unit->IsDelayedDeath() || !(unit->GetMovesRemaining() > GameCore::FixedPoint(0)) ||
                !unit->GetPlot() || unit->GetPlot()->GetCityAttributes().IsCity()) continue;

            bool allowSwap = unit->GetDefinition()->IsFoundCity();
            const GameCore::Map::Plot::Instance * bestPlot = influenceMap.GetSafestMovePlotFor(
                unit, unit->GetFormation()->GetMovesRemaining(), nullptr, allowSwap,
                op->GetTargetPoint(), retainMoves);
            unit->SetProcessedTurn(true);
            const uint uiLayerID = unit->GetLocationLayer();
            if (!bestPlot) continue;

            const GameCore::Map::ComponentIDFixedVector & plotUnits =
                map->GetUnits().GetUnits(bestPlot->GetLocation(), uiLayerID);
            if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
                    unit->GetFormation(), plotUnits, false)) {
                GameCore::Unit::Operations::Manager::Edit().Add(
                    unit, GameCore::Unit::Operations::SwapUnits::MakeRequest(
                        bestPlot->GetLocation().x, bestPlot->GetLocation().y, 0),
                    GameCore::Unit::Operations::USE_REQUEST);
            } else {
                GameCore::Unit::Operations::Manager::Edit().Add(
                    unit, GameCore::Unit::Operations::MoveTo::MakeRequest(
                        bestPlot->GetLocation().x, bestPlot->GetLocation().y, 0),
                    GameCore::Unit::Operations::USE_REQUEST);
            }

            if (unit->GetMovesRemaining() == GameCore::FixedPoint(0) ||
                bestPlot->GetLocation() == unit->GetLocation()) {
                unit->FinishMoves();
            }
            if (log) {
                log->Message("%d, %d, %s, Operation Protect Units, %s, Move %d %d",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                    op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                    bestPlot->GetLocation().x, bestPlot->GetLocation().y);
            }
            currentAdvantage = unit->GetCombat(false) > unit->GetRangedCombat()
                ? unit->GetCombat(false) : unit->GetRangedCombat();
        }

        int promotionHorizon = GameCore::Context::Globals::GetGame()->GetGlobalAi().GetHorizon(
            GameCore::AI::ValueHorizon::SHORT);
        ::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > unitsToRemove;
        for (unsigned int & unitId : team) {
            GameCore::Unit::Instance * const & unit = player.GetUnits().Find(unitId);
            if (!unit || unit->IsDelayedDeath() || !(unit->GetMovesRemaining() > GameCore::FixedPoint(0)) ||
                !unit->GetPlot() || (minRangeNeeded >= 0 &&
                    map->GetPlotDistance(opTarget, unit->GetLocation()) < minRangeNeeded)) continue;

            const uint uiLayerID = unit->GetLocationLayer();
            bool endangered = unit->GetDamage() >= (damageNeededForProtection * 0.01f) * unit->GetMaxDamage();
            endangered |= unit->GetDomain() == GameCore::DomainTypes::DOMAIN_LAND && unit->GetPlot()->IsWater() &&
                !unit->GetFormation()->IncludesUnitOfClass(GameCore::FormationClassTypes::FORMATION_CLASS_NAVAL) &&
                influenceMap.GetInfluence(unit->GetPlot()->GetIndex()) > 0;
            if (!endangered) continue;

            GameEffects::DatabaseUtility & databaseUtility = GameCore::Context::Globals::GetGame()
                ->GetGameEffects()->GetDatabaseUtility();
            const char * modQuery = GameEffects::DatabaseUtility::GetUnitPromotionModifiersSql();
            if (unit->GetExperience().CanPromote()) {
                const GameCore::Unit::Experience & experience = unit->GetExperience();
                GameCore::UnitPromotionTypes bestPromotion = static_cast<GameCore::UnitPromotionTypes>(-1);
                GameCore::FixedPoint bestValue(0);
                GameCore::FixedPoint discount = player.GetGrandStrategicAI().GetPlayerDiscount();
                for (GameCore::Definition::UnitPromotion * const & promotion :
                        GameCore::Definitions::GetUnitPromotionDefinitions()) {
                    GameCore::UnitPromotionTypes promotionType =
                        static_cast<GameCore::UnitPromotionTypes>(promotion->GetCollectionIndex());
                    if (!experience.CanEarnPromotion(promotionType, false)) continue;
                    auto modifiers = databaseUtility.GetModifierDefinitions(modQuery, promotion->GetUnitPromotionType());
                    ::Types::Vector<GameCore::AI::ModifierAnalyzer, ::Types::LinearAlloc::Default<1, 0> > modList;
                    modList.reserve(static_cast<uint>(modifiers.size()));
                    for (std::shared_ptr<GameEffects::IModifierDefinition> & mod : modifiers) {
                        GameCore::AI::ModifierAnalyzer & modAnalyzer = modList.emplace_back();
                        GameCore::Context::Globals::GetGame()->GetGlobalAi().GetEffectAnalyzer()
                            .InitializeModifierAnalysis(mod, modAnalyzer);
                    }
                    GameCore::FixedPoint promotionValue = GameCore::AI::ValueManager::Value(
                        promotionType, discount, 0, promotionHorizon, *unit, &modList);
                    if (promotionValue > bestValue) {
                        bestValue = promotionValue;
                        bestPromotion = promotionType;
                    }
                }
                if (bestPromotion != static_cast<GameCore::UnitPromotionTypes>(-1)) {
                    GameCore::Unit::Commands::Request request;
                    GameCore::Unit::Commands::Promote::MakeRequests(bestPromotion, &request);
                    GameCore::Unit::Operations::Manager::Edit().Clear(unit);
                    if (GameCore::Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr))
                        GameCore::Unit::Commands::Manager::Edit().Start(unit, request);
                    unit->SetProcessedTurn(true);
                    if (log) {
                        log->Message("%d, %d, %s, Operation Protect Units, %s, Promote",
                            GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                            op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType());
                    }
                }
            }

            if (unit->GetBombardCombat() > 0) continue;
            if (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA && unit->GetPlot() &&
                GameCore::Rules::Movement::Get().GetDiplomaticTerritory(player.GetID(), unit->GetPlot()) !=
                    GameCore::TerritoryTypes::FRIENDLY_TERRITORY) {
                unitsToRemove.push_back(unit);
                continue;
            }

            if (unit->GetDomain() == GameCore::DomainTypes::DOMAIN_LAND && unit->GetPlot()->IsWater()) {
                const GameCore::Map::Plot::Instance * bestPlot = influenceMap.GetSafestMovePlotFor(
                    unit, unit->GetFormation()->GetMovesRemaining(), nullptr, false,
                    op->GetTargetPoint(), 0);
                unit->SetProcessedTurn(true);
                const uint uiLayerID = unit->GetLocationLayer();
                if (bestPlot) {
                    const GameCore::Map::ComponentIDFixedVector & plotUnits =
                        map->GetUnits().GetUnits(bestPlot->GetLocation(), uiLayerID);
                    if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
                            unit->GetFormation(), plotUnits, false)) {
                        GameCore::Unit::Operations::Manager::Edit().Add(
                            unit, GameCore::Unit::Operations::SwapUnits::MakeRequest(
                                bestPlot->GetLocation().x, bestPlot->GetLocation().y, 0),
                            GameCore::Unit::Operations::USE_REQUEST);
                    } else {
                        GameCore::Unit::Operations::Manager::Edit().Add(
                            unit, GameCore::Unit::Operations::MoveTo::MakeRequest(
                                bestPlot->GetLocation().x, bestPlot->GetLocation().y, 0),
                            GameCore::Unit::Operations::USE_REQUEST);
                    }
                    if (unit->GetMovesRemaining() == GameCore::FixedPoint(0) ||
                        bestPlot->GetLocation() == unit->GetLocation()) {
                        unit->FinishMoves();
                    }
                    if (log) {
                        log->Message("%d, %d, %s, Operation Protect Units, %s, Move %d %d",
                            GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                            op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                            bestPlot->GetLocation().x, bestPlot->GetLocation().y);
                    }
                    if (unit->IsDelayedDeath()) continue;
                }
            }

            if (unit->CanMove() && GameCore::Unit::Operations::Manager::Edit().CanStart(
                    unit, GameCore::Unit::Operations::Pillage::MakeRequest(), nullptr, false, nullptr)) {
                const GameCore::Map::Plot::Instance * const unitPlot = unit->GetPlot();
                GameCore::DistrictTypes eDistrict = unitPlot->GetCityAttributes().GetDistrictType();
                GameCore::ImprovementTypes eImprovement = unitPlot->GetImprovementType();
                int plunderAmt;
                if (eDistrict != static_cast<GameCore::DistrictTypes>(-1)) {
                    plunderAmt = GameCore::Rules::Combat::Get().CalculatePlunder(unit, eDistrict);
                } else if (eImprovement != static_cast<GameCore::ImprovementTypes>(-1)) {
                    plunderAmt = GameCore::Rules::Combat::Get().CalculatePlunder(unit, eImprovement);
                } else {
                    plunderAmt = 0;
                }
                if (plunderAmt > 0) {
                    GameCore::Unit::Operations::Manager::Edit().Add(
                        unit, GameCore::Unit::Operations::Pillage::MakeRequest(),
                        GameCore::Unit::Operations::USE_REQUEST);
                    if (log) {
                        log->Message("%d, %d, %s, Operation Protect Units, %s, Plunder %d %d",
                            GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                            op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                            unitPlot->GetLocation().x, unitPlot->GetLocation().y);
                    }
                }
                if (unit->IsDelayedDeath()) continue;
            }
            if (!unit->CanMove()) continue;
            if (player.IsBarbarian()) continue;

            if ((unit->GetPlot()->GetOwner() != static_cast<GameCore::PlayerTypes>(-1) &&
                 player.IsAtWarWith(unit->GetPlot()->GetOwner())) ||
                influenceMap.GetInfluence(unit->GetLocation()) > 0) {
                const GameCore::Map::Plot::Instance * bestPlot = influenceMap.GetSafestMovePlotFor(
                    unit, unit->GetFormation()->GetMovesRemaining(), nullptr, false, GameCore::PlotCoord(), 0);
                unit->SetProcessedTurn(true);
                if (bestPlot && bestPlot->GetLocation() != unit->GetLocation()) {
                    const GameCore::Map::ComponentIDFixedVector & plotUnits =
                        map->GetUnits().GetUnits(bestPlot->GetLocation(), uiLayerID);
                    if (GameCore::Unit::Placement::GetFriendlyUnitsOfTypeCount(
                            unit->GetFormation(), plotUnits, false)) {
                        GameCore::Unit::Operations::Manager::Edit().Add(
                            unit, GameCore::Unit::Operations::SwapUnits::MakeRequest(
                                bestPlot->GetLocation().x, bestPlot->GetLocation().y, 0),
                            GameCore::Unit::Operations::USE_REQUEST);
                    } else {
                        GameCore::Unit::Operations::Manager::Edit().Add(
                            unit, GameCore::Unit::Operations::MoveTo::MakeRequest(
                                bestPlot->GetLocation().x, bestPlot->GetLocation().y, 0),
                            GameCore::Unit::Operations::USE_REQUEST);
                    }
                    unit->FinishMoves();
                    if (log) {
                        log->Message("%d, %d, %s, Operation Protect Units, %s, Move %d %d",
                            GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                            op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                            bestPlot->GetLocation().x, bestPlot->GetLocation().y);
                    }
                    if (unit->IsDelayedDeath()) continue;
                }
            }

            GameCore::Unit::Operations::Request request;
            if (unit->IsFortifyable()) {
                request = GameCore::Unit::Operations::Fortify::MakeRequest();
            } else {
                request = GameCore::Unit::Operations::SkipTurn::MakeRequest();
            }
            GameCore::Unit::Operations::Manager::Edit().Add(
                unit, request, GameCore::Unit::Operations::USE_REQUEST);
            unit->SetProcessedTurn(true);
            unit->FinishMoves();
            if (log) {
                log->Message("%d, %d, %s, Operation Protect Units, %s, Fortify",
                    GameCore::Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(),
                    op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType());
            }
        }
        for (GameCore::Unit::Instance * unit : unitsToRemove) op->RemoveUnit(unit);
    }
}

// Linux XP2 RVA 0x26f12f0
const char* OperationAttackUnits::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26f3130
const char* OperationProtectUnits::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree
