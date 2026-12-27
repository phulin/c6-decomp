#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/TargetList.inl"
#include "GameCore/AI/BehaviorTree/OperationAirstrikeCityNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/Handle.inl"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/GlobalAi.inl"
#include "GameCore/AI/GrandStrategic.inl"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/Targets.hpp"
#include "GameCore/AI/UnitProduction.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "GameCore/Game/Instance.inl"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/Instance.inl"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Rules/Movement/Functions.hpp"
#include "GameCore/Rules/Movement/Instance.hpp"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/AirAttack.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/ReBase.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Utilities/Functions.hpp"
#include "RecycledIDContainer.inl"
#include "au/GameCore/AI/BehaviorTree/OperationAirstrikeCityNode.cpp.h"
#include <EASTL/vector.h>
#include <algorithm>

namespace GameCore::AI {
extern AiTargetType TARGET_ENEMY_IMPROVEMENT;
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
extern AiTargetType TARGET_ENEMY_PASSIVE_DISTRICT;
}

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26f54e0
ACTION_STATE OperationAirstrikeCityNode::Update(NodeData &, const GameCore::Player::Instance &, BehaviorTree & currentTree) {
    const auto * op = currentTree.GetOperation();
    if (op->IsFinished()) return ACTION_STATE::BT_SUCCESS;
    const auto * plot = Context::Globals::GetMap()->GetPlot(op->GetTargetPoint());
    const DistrictTypes district = plot->GetCityAttributes().GetDistrictType();
    if (!plot->IsCity() &&
        (district == DistrictTypes(-1) ||
         !Definitions::GetDistrictDefinitions().At(static_cast<unsigned int>(district))->IsZOC()))
        return ACTION_STATE::BT_FAILURE;
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26f55c0
void OperationAirstrikeCityNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &,
                                         GameCore::Player::Instance & player) {
    auto & myData = data.OperationAirAssault;
    const auto * op = currentTree.GetOperation();
    if (!op) return;
    const auto * map = Context::Globals::GetMap();
    if (player.IsHuman()) return;

    auto * log = Context::Globals::GetLogging()->GetLogFile(0x52137a3fu);
    ::Types::Vector<Unit::Instance *, ::Types::LinearAlloc::Default<1, 0>> teamUnits;
    teamUnits.reserve(10);
    for (const auto & team : *op) {
        for (const unsigned int & unitId : team) {
            Unit::Instance * const & unit = player.GetUnits().Find(unitId);
            if (unit && unit->GetDomain() == DomainTypes::DOMAIN_AIR && unit->GetBombardCombat() > 0 &&
                !unit->IsDelayedDeath() && unit->CanMove()) {
                teamUnits.push_back(unit);
            }
        }

        const PlotCoord & targetLocation = op->GetTargetPoint();
        for (auto & unit : player.EditUnits()) {
            if (unit.GetAiController() == UINT32_MAX && unit.GetDomain() == DomainTypes::DOMAIN_AIR &&
                unit.GetBombardCombat() > 0 && !unit.IsDelayedDeath() && unit.CanMove() &&
                map->GetPlotDistance(unit.GetLocation(), targetLocation) <= unit.GetRange()) {
                teamUnits.push_back(&unit);
            }
        }
    }

    if (teamUnits.size() > 0) {
        ::Types::Vector<AiTargetType, ::Types::LinearAlloc::Default<1, 0>> prioritizedTargets;
        prioritizedTargets.assign(3, AiTargetType::NO_AI_TARGET);
        if (myData.ImprovementPriority.Get()) {
            int index = std::max(0, std::min(2, *myData.ImprovementPriority.Get() - 1));
            prioritizedTargets[index] = TARGET_ENEMY_IMPROVEMENT;
        }
        if (myData.CombatDistrictPriority.Get()) {
            int index = std::max(0, std::min(2, *myData.CombatDistrictPriority.Get() - 1));
            prioritizedTargets[index] = TARGET_ENEMY_COMBAT_DISTRICT;
        }
        if (myData.PassiveDistrictPriority.Get()) {
            int index = std::max(0, std::min(2, *myData.PassiveDistrictPriority.Get() - 1));
            prioritizedTargets[index] = TARGET_ENEMY_PASSIVE_DISTRICT;
        }

        const int CITY_RANGE = 3;
        const PlotCoord & targetLocation = op->GetTargetPoint();
        int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
        for (const auto & targetType : prioritizedTargets) {
            if (targetType == AiTargetType::NO_AI_TARGET) continue;

            // Linux XP2 RVA 0x26f6200
            TargetList targetList = player.GetTargets().GetTargetList().Filter(
                // Linux XP2 RVA 0x26f8490
                [map, targetLocation, targetType, CITY_RANGE](const AiTarget & target) {
                    return target.TargetType == targetType &&
                           map->GetPlotDistance(target.Location, targetLocation) <= CITY_RANGE;
                });
            for (auto & target : targetList) {
                for (auto & unit : teamUnits) {
                    if (unit->CanMove() && map->GetPlotDistance(unit->GetLocation(), target.Location) <= unit->GetRange()) {
                        Unit::Operations::Request req;
                        Unit::Operations::AirAttack::MakeRequest(target.Location, &req);
                        Unit::Operations::Manager::Edit().Add(unit, req, Unit::Operations::USE_REQUEST);
                        if (log) {
                            log->Message("%d, %d, %s, Operation Air Attack, %s, %d:%d, Attack %d:%d",
                                gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                                unit->GetLocation().x, unit->GetLocation().y, target.Location.x, target.Location.y);
                        }
                    }
                }
            }
        }

        for (auto & unit : teamUnits) {
            if (unit->CanMove()) {
                eastl::vector<unsigned int, eastl::allocator> targetPlots;
                targetPlots.reserve(64);
                Rules::Movement::Get().GetReBaseLocations(unit, unit->GetPlot(), targetPlots);

                int bestDistance = map->GetPlotDistance(unit->GetLocation(), op->GetTargetPoint());
                PlotCoord bestPlot = unit->GetLocation();
                for (const auto & plot : targetPlots) {
                    const auto * const curPlot = map->GetPlot(plot);
                    if (curPlot->GetLocation() != unit->GetLocation() &&
                        (bestDistance < 0 || map->GetPlotDistance(curPlot->GetLocation(), op->GetTargetPoint()) < bestDistance)) {
                        bestDistance = map->GetPlotDistance(curPlot->GetLocation(), op->GetTargetPoint());
                        bestPlot = curPlot->GetLocation();
                    }
                }

                if (bestPlot.IsValid() && bestPlot != unit->GetLocation()) {
                    if (log) {
                        log->Message("%d, %d, %s, Operation Air Attack, %s, %d:%d, ReBase %d:%d",
                            gameTurn, player.GetID(), op->GetOpDef().OpName.c_str(), unit->GetDefinition()->GetUnitType(),
                            unit->GetLocation().x, unit->GetLocation().y, bestPlot.x, bestPlot.y);
                    }
                    Unit::Operations::Request req;
                    Unit::Operations::ReBase::MakeRequest(bestPlot, &req);
                    Unit::Operations::Manager::Edit().Add(unit, req, Unit::Operations::USE_REQUEST);
                    unit->FinishMoves();
                    unit->SetProcessedTurn(true);
                } else {
                    auto * editableOp = currentTree.EditOperation();
                    editableOp->RemoveUnit(unit);
                }
            }
        }
    } else {
        const auto contract = currentTree.GetContract(myData.ContractId);
        using Progress = Control::Contract::ContractProgress;
        if (!contract.get() || (contract->GetProgress() != Progress::CP_ACCEPTED &&
                                contract->GetProgress() != Progress::CP_IN_PROGRESS)) {
            const char * const unitTypeToMake = myData.AirBomberUnitType.Get()
                ? myData.AirBomberUnitType.Get()->c_str() : "UNITTYPE_AIR_SIEGE";
            UnitTypes unitToMake = player.GetGrandStrategicAI().GetUnitProduction().GetBestUnitWith(
                Utilities::MakeHash(unitTypeToMake));
            if (static_cast<int>(unitToMake) == -1) return;

            int value = myData.PresentValue.Get() ? *myData.PresentValue.Get() : 0;
            auto contract = Context::Globals::GetGame()->GetGlobalAi().GetControlFactory().CreateContract(
                Control::ContractType::CreateUnit);
            auto * unitContract = contract.As<Control::UnitRequestContract>();
            if (unitContract) {
                contract = unitContract->Initialize(unitToMake, player.GetID(), currentTree.GetControlId(),
                                                    currentTree.GetRequestPriority(), value, UINT32_MAX, true);
                currentTree.ManageContract(contract);
                player.GetAiControlManager().SubmitContract(contract);
                myData.ContractId = contract->GetId();
            }
        }
    }
}

} // namespace GameCore::AI::BehaviorTree
