#include "GameCore/Unit/EspionageOperationEnd.inl"
#include "GameCore/Context/Logging.inl"
#include "GameCore/Definition/Unit.inl"
#include "GameCore/Definition/DistrictTravel.inl"
#include "GameCore/Player/EspionageAccess.inl"
#include "GameCore/Unit/EspionageEscape.inl"
#include "GameCore/Unit/IInstance.inl"
#include "GameCore/Player/Instance.inl"
#include "Types/Vector.inl"
#include "FixedPointT.inl"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/SpyMoveToCityNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/SpyAtCityEvaluator.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/City/CManager.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/District/Instance.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Interfaces/ILoggingManager1.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/CityAttributes.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Espionage.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/OffMapSpy.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoordOperations.inl"
#include "GameCore/Unit/Espionage.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"
#include "GameCore/Unit/Operations/Request.hpp"
#include "GameCore/Unit/Operations/SpyTravelNewCity.hpp"
#include "GameCore/Utilities/WeightedVector.inl"
#include "fastdelegate/FastDelegate2.inl"
#include "fastdelegate/MakeDelegate.inl"
#include "au/GameCore/AI/BehaviorTree/SpyMoveToCityNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x2703440
ACTION_STATE SpyMoveToCityNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    SpyMoveToCityData & myData = data.SpyMoveToCity;
    if (!myData.CityLocation.Get() && !myData.GoHome.Get()) return ACTION_STATE::BT_ERROR;

    const PlotCoord destination = myData.CityLocation.Get() ? *myData.CityLocation.Get()
        : owner.GetCities().GetCapitalCity() ? owner.GetCities().GetCapitalCity()->GetLocation() : PlotCoord();
    if (!destination.IsValid() ||
        !Context::Globals::GetMap()->GetPlot(destination)->GetCityAttributes().IsCity())
        return ACTION_STATE::BT_FAILURE;

    bool isOnWay = false;
    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    Interfaces::ILogFile1 * log = Context::Globals::GetLogging()->GetLogFile(0x20100190u);
    for (const unsigned int & unitId : myUnits) {
        const Unit::Instance * unit = owner.GetUnits().Find(unitId);
        if (!unit->GetDefinition()->IsSpy()) continue;
        if (unit->GetEspionage().GetOperationEndDestination().IsValid() &&
            unit->GetEspionage().GetOperationEndTurn() >= Context::Globals::GetGame()->GetCurrentGameTurn()) {
            if (log) {
                log->Message("%d, %d, %d, MOVE TO CITY, COMPLETE, %d:%d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(), owner.GetID(), unit->GetID(),
                             unit->GetLocation().x, unit->GetLocation().y);
            }
            return ACTION_STATE::BT_SUCCESS;
        }
        if (unit->GetLocation() == destination) {
            if (log) {
                log->Message("%d, %d, %d, MOVE TO CITY (ALREADY THERE), COMPLETE, %d:%d",
                             Context::Globals::GetGame()->GetCurrentGameTurn(), owner.GetID(), unit->GetID(),
                             unit->GetLocation().x, unit->GetLocation().y);
            }
            return ACTION_STATE::BT_SUCCESS;
        }
        isOnWay = true;
    }

    if (myData.ReturnTurn > 0) {
        if (Context::Globals::GetGame()->GetCurrentGameTurn() < myData.ReturnTurn) return ACTION_STATE::BT_RUNNING;
        SpyAtCityEvaluator evaluator(destination);
        owner.GetAiControlManager().RecruitUnits(currentTree.GetRecruitPriority(), currentTree.GetControlId(), &evaluator,
                                                 currentTree.GetPresentValue().AsInt(), false);
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
        if (myUnits.size() > 0) return ACTION_STATE::BT_SUCCESS;
    }
    return isOnWay ? ACTION_STATE::BT_RUNNING : ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x27038d0
void SpyMoveToCityNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    SpyMoveToCityData & myData = data.SpyMoveToCity;
    const PlotCoord destination = myData.CityLocation.Get()
        ? *myData.CityLocation.Get() : player.GetCities().GetCapitalCity()->GetLocation();
    if (player.IsHuman()) return;

    IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    Interfaces::ILogFile1 * log = Context::Globals::GetLogging()->GetLogFile(0x20100190u);
    for (const unsigned int & unitId : myUnits) {
        Unit::Instance * unit = player.GetUnits().Find(unitId);
        if (!unit->GetDefinition()->IsSpy()) continue;
        if (!unit->GetEspionage().GetOperationEndDestination().IsValid() && unit->GetLocation() != destination) {
            if (unit->GetEspionage().IsEscapingSpy()) {
                Random::RandomNumberDelegate random = fastdelegate::MakeDelegate(
                    Context::Globals::GetGame(), &Game::Instance::GetRandNum);
                Utilities::WeightedVector<DistrictTypes, 1> escapeRoutes;
                const City::Instance * city =
                    City::CManager::GetCity(unit->GetPlot()->GetCityAttributes().GetOwningCity());
                if (city) {
                    for (const auto & districtId : city->GetDistricts()) {
                        const District::Instance * district = city->GetDistricts().GetDistrictByID(districtId);
                        if (district) {
                            const int travelTime = district->GetDefinition()->GetTravelTime();
                            if (travelTime > 0) escapeRoutes.push_back(district->GetType(), 1);
                        }
                    }
                }
                if (escapeRoutes.size() > 0) {
                    const DistrictTypes escapeRoute = escapeRoutes.ChooseAtRandom(&random, "Spy EscapeRoute");
                    Player::Operations::Request request;
                    Player::Operations::ParameterMap parameters;
                    parameters.SetVariant(0x5fae19efu, static_cast<int>(escapeRoute));
                    parameters.SetVariant(0xc26f6f5bu, unit->GetID());
                    Player::Operations::Manager::MakeRequest(
                        player.GetID(), Player::Operations::Types::SET_ESCAPE_ROUTE, parameters, &request);
                    if (Player::Operations::Manager::CanStart(player.GetID(), request, false, nullptr)) {
                        Messages::PlayerOperation operation(player.GetID(), request);
                        operation.Execute();
                    }
                }
            } else {
                const Player::Espionage & espionage = player.GetEspionage();
                const int spiesOffMap = espionage.GetNumSpiesOffMap();
                Unit::Operations::Request request;
                Unit::Operations::SpyTravelNewCity::MakeRequest(destination, &request);
                if (log) {
                    log->Message("%d, %d, %d, MOVE TO CITY(%d %d), BEGIN, %d:%d",
                                 Context::Globals::GetGame()->GetCurrentGameTurn(), player.GetID(), unit->GetID(),
                                 destination.x, destination.y, unit->GetLocation().x, unit->GetLocation().y);
                }
                Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
                unit->SetProcessedTurn(true);
                const int newSpiesOffMap = espionage.GetNumSpiesOffMap();
                if (newSpiesOffMap > spiesOffMap)
                    myData.ReturnTurn = espionage.GetNthOffMapSpy(newSpiesOffMap - 1)->m_iReturnTurn;
            }
            break;
        }
        if (unit->GetLocation() == destination) unit->SetProcessedTurn(true);
    }
}

} // namespace GameCore::AI::BehaviorTree
