#include "GameCore/Context/Logging.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Player/ComponentIDInvalid.inl"
#include "GameCore/Player/EspionageAccess.inl"
#include "GameCore/Unit/EspionageEscape.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Player/Instance.inl"
#include "Types/Vector.inl"
#include "FixedPointT.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/SpyDoOperationNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Espionage.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Rules/Espionage/Functions.hpp"
#include "GameCore/Rules/Espionage/Instance.hpp"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/SpyGainSources.hpp"
#include "GameCore/Utilities/Queue.inl"
#include "au/GameCore/AI/BehaviorTree/SpyDoOperationNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x2703e30
ACTION_STATE SpyDoOperationNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    SpyDoOperationData & myData = data.SpyDoOperation;
    if (!myData.SpyOperation.Get()) return ACTION_STATE::BT_ERROR;
    const EspionageAct act = static_cast<EspionageAct>(*myData.SpyOperation.Get());
    if (act == static_cast<EspionageAct>(-1)) return ACTION_STATE::BT_SUCCESS;

    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    Interfaces::ILogFile1 * log = Context::Globals::GetLogging()->GetLogFile(0x20100190u);
    bool hasSpy = false;
    for (const unsigned int & unitId : myUnits) {
        const Unit::Instance * unit = owner.GetUnits().Find(unitId);
        if (unit->GetDefinition()->IsSpy()) {
            const Player::CityID cityId = unit->GetPlot()->GetCityAttributes().GetOwningCity();
            if (cityId.IsInvalid()) continue;

            if (myData.GainingSources &&
                unit->GetEspionage().GetOperationEndTurn() <= Context::Globals::GetGame()->GetCurrentGameTurn())
                myData.GainingSources = false;
            if (myData.HasStartedOp) {
                if (unit->GetEspionage().GetOperationEndTurn() > Context::Globals::GetGame()->GetCurrentGameTurn())
                    return ACTION_STATE::BT_RUNNING;
                if (log) {
                    const char * const & operationName = Definitions::GetUnitOperationDefinitions().Find(
                        static_cast<unsigned int>(Espionage::GetUnitOperationType(act)))->GetOperationType();
                    log->Message("%d, %d, %d, %s, COMPLETE, %d:%d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), owner.GetID(), unit->GetID(),
                                 operationName, unit->GetLocation().x, unit->GetLocation().y);
                }
                if (unit->GetEspionage().IsEscapingSpy()) return ACTION_STATE::BT_FAILURE;
                return ACTION_STATE::BT_SUCCESS;
            }
            if (!myData.GainingSources && myData.MinimumOdds.Get()) {
                const UnitOperationTypes operation = Espionage::GetUnitOperationType(act);
                const FixedPoint success =
                    Rules::Espionage::Get().GetResultProbability(Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_MUST_ESCAPE,
                                                                 operation, unit, nullptr, unit->GetLocation()) +
                    Rules::Espionage::Get().GetResultProbability(Rules::EspionageResultTypes::ESPIONAGE_SUCCESS_UNDETECTED,
                                                                 operation, unit, nullptr, unit->GetLocation());
                if ((success * FixedPoint(100)).AsInt() < *myData.MinimumOdds.Get()) {
                    if ((!myData.AllowGainSources.Get() || *myData.AllowGainSources.Get()) &&
                        !owner.GetEspionage().IsCityWithSources(cityId)) {
                        myData.GainingSources = true;
                        return ACTION_STATE::BT_RUNNING;
                    }
                    return ACTION_STATE::BT_FAILURE;
                }
            }
            hasSpy = true;
        }
    }
    if (!hasSpy) return ACTION_STATE::BT_FAILURE;
    return ACTION_STATE::BT_RUNNING;
}

// Linux XP2 RVA 0x27042a0
void SpyDoOperationNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    SpyDoOperationData & myData = data.SpyDoOperation;
    const EspionageAct act = static_cast<EspionageAct>(*myData.SpyOperation.Get());
    if (player.IsHuman()) return;

    IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    Interfaces::ILogFile1 * log = Context::Globals::GetLogging()->GetLogFile(0x20100190u);
    for (const unsigned int & unitId : myUnits) {
        Unit::Instance * unit = player.GetUnits().Find(unitId);
        if (!unit->GetDefinition()->IsSpy()) continue;
        const Player::CityID cityId = unit->GetPlot()->GetCityAttributes().GetOwningCity();
        if (cityId.IsInvalid()) continue;

        if (!myData.HasStartedOp && unit->GetOperationQueue().IsEmpty()) {
            if (!myData.GainingSources || player.GetEspionage().IsCityWithSources(cityId)) {
                Unit::Operations::Request request(Espionage::GetUnitOperationOperationType(act));
                Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
                myData.HasStartedOp = true;
                if (log) {
                    const char * const & operationName = Definitions::GetUnitOperationDefinitions().Find(
                        static_cast<unsigned int>(Espionage::GetUnitOperationType(act)))->GetOperationType();
                    log->Message("%d, %d, %d, %s, BEGIN, %d:%d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(), unit->GetID(),
                                 operationName, unit->GetLocation().x, unit->GetLocation().y);
                }
            } else {
                Unit::Operations::Request request(Unit::Operations::SpyGainSources::GetOperationType());
                Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
                if (!log) continue;
                log->Message("%d, %d, %d, GAIN SOURCES, BEGIN, %d:%d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(), unit->GetID(),
                             unit->GetLocation().x, unit->GetLocation().y);
            
            }
        }
        unit->SetProcessedTurn(true);
    }
}

} // namespace GameCore::AI::BehaviorTree
