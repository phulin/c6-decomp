#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationCityAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GrandStrategic.parts/GrandStrategic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetDistrictDefinitions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Reconstruction/inc/GameCore/Rules/Movement/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_AirAttack.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ReBase.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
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
