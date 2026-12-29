#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperationEnd.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscape.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/SpyNodes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/SpyNodes.parts/SpyAtCityEvaluator.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_CityAttributes.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_SpyTravelNewCity.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.parts/WeightedVector.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/MakeDelegate.inl"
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

    if (myData.ReturnTurn <= 0) return isOnWay ? ACTION_STATE::BT_RUNNING : ACTION_STATE::BT_FAILURE;
    if (Context::Globals::GetGame()->GetCurrentGameTurn() < myData.ReturnTurn) return ACTION_STATE::BT_RUNNING;
    SpyAtCityEvaluator evaluator(destination);
    owner.GetAiControlManager().RecruitUnits(currentTree.GetRecruitPriority(), currentTree.GetControlId(), &evaluator,
                                             currentTree.GetPresentValue().AsInt(), false);
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    if (myUnits.size() > 0) return ACTION_STATE::BT_SUCCESS;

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
            if (!unit->GetEspionage().IsEscapingSpy()) {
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
            } else {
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
            }
            break;
        }
        if (unit->GetLocation() == destination) unit->SetProcessedTurn(true);
    }
}

} // namespace GameCore::AI::BehaviorTree
