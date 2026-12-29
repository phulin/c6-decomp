#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/ArchaeologistNodes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ExtractArtifact.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "au/GameCore/AI/BehaviorTree/ArcheologistDigNode.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "au/GameCore/AI/BehaviorTree/ArchaeologistDonateNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b1a50
ACTION_STATE ArcheologistDigNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    ArcheologistDigData & myData = data.ArchaeologistDig;
    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    if (myUnits.size() == 0 || !myData.GoalPlot.Get() || !myData.GoalPlot.Get()->IsValid())
        return ACTION_STATE::BT_FAILURE;

    PlotCoord goal = *myData.GoalPlot.Get();
    myData.ChosenUnit = UINT32_MAX;
    bool isOnWay = false;
    for (auto it = myUnits.begin(); it != myUnits.end(); ++it) {
        const Unit::Instance * unit = owner.GetUnits().Find(*it);
        if (!unit || unit->GetArchaeology().GetHomeCityID() == UINT32_MAX) continue;
        if (unit->GetLocation() == goal ||
            (unit->GetAiPlanner() && unit->GetAiPlanner()->CanReach(goal, 1, true, 0, nullptr))) {
            myData.ChosenUnit = unit->GetID();
            break;
        }
        if (unit->GetAiPlanner() && unit->GetAiPlanner()->CanReach(goal, 1, false, 0, nullptr)) isOnWay = true;
    }
    if (myData.ChosenUnit != UINT32_MAX) return ACTION_STATE::BT_SUCCESS;
    if (isOnWay) return ACTION_STATE::BT_RUNNING;
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26b1cc0
void ArcheologistDigNode::Execute(NodeData & data, BehaviorTree &, Manager &, Player::Instance & player) {
    const ArcheologistDigData & myData = data.ArchaeologistDig;
    PlotCoord goal = *myData.GoalPlot.Get();
    if (myData.ChosenUnit == UINT32_MAX || !goal.IsValid()) return;
    Unit::Instance * unit = player.GetUnits().Find(myData.ChosenUnit);
    if (unit && !unit->IsDelayedDeath()) {
        Unit::Operations::Request request;
        request.eOperation = Unit::Operations::ExtractArtifact::GetOperationType();
        Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
    }
}

// Linux XP2 RVA 0x26b1d70
ACTION_STATE ArchaeologistDonateNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    ArcheologistDonateData & myData = data.ArchaeologistDonate;
    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    if (myUnits.size() == 0) return ACTION_STATE::BT_FAILURE;

    myData.ChosenUnit = UINT32_MAX;
    for (auto it = myUnits.begin(); it != myUnits.end(); ++it) {
        const Unit::Instance * unit = owner.GetUnits().Find(*it);
        if (!unit || unit->GetArchaeology().GetHomeCityID() == UINT32_MAX) continue;
        myData.ChosenUnit = unit->GetID();
        const City::Instance * city = owner.GetCities().Find(unit->GetArchaeology().GetHomeCityID());
        if (city && !city->IsDelayedDeath()) PlotCoord homeLocation = city->GetLocation();
    }
    if (myData.ChosenUnit != UINT32_MAX) return ACTION_STATE::BT_SUCCESS;
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26b1f30
void ArchaeologistDonateNode::Execute(NodeData & data, BehaviorTree &, Manager &, Player::Instance & player) {
    ArcheologistDonateData & myData = data.ArchaeologistDonate;
    if (myData.ChosenUnit == UINT32_MAX) return;
    const Unit::Instance * unit = player.GetUnits().Find(myData.ChosenUnit);
    if (!unit || unit->IsDelayedDeath() || !unit->GetArchaeology().IsChoosingArtifact()) return;

    const Game::Archaeology & archaeology = Game::Archaeology::Get();
    const Game::Culture & culture = Game::Culture::Get();
    const Game::ArchaeologicalRecord & record =
        archaeology.GetArchaeologyList()[archaeology.GetObjectAtPlot(unit->GetPlot()->GetIndex())];
    const City::Instance * city = player.GetCities().Find(unit->GetArchaeology().GetHomeCityID());
    if (!city || city->IsDelayedDeath()) return;

    const BuildingTypes building = unit->GetArchaeology().GetHomeBuilding();
    const City::Buildings & buildings = city->GetBuildings();
    const int numSlots = buildings.GetNumGreatWorkSlots(building);
    PlayerTypes chosen = PlayerTypes::NO_PLAYER;
    bool isActingNew = true;
    if (record.m_eActingPlayerID != PlayerTypes::NO_PLAYER) {
        for (int slot = 0; slot < numSlots; ++slot) {
            const auto greatWork = buildings.GetGreatWorkInSlot(building, slot);
            if (static_cast<int>(greatWork) != -1 &&
                culture.GetGreatWorks().at(static_cast<unsigned int>(greatWork)).m_ePlayer == record.m_eActingPlayerID)
                isActingNew = false;
        }
        chosen = record.m_eActingPlayerID;
    }
    if (record.m_eTargetPlayerID != PlayerTypes::NO_PLAYER) {
        bool isTargetNew = true;
        for (int slot = 0; slot < numSlots; ++slot) {
            const auto greatWork = buildings.GetGreatWorkInSlot(building, slot);
            if (static_cast<int>(greatWork) != -1 &&
                culture.GetGreatWorks().at(static_cast<unsigned int>(greatWork)).m_ePlayer == record.m_eTargetPlayerID)
                isTargetNew = false;
        }
        if (chosen == PlayerTypes::NO_PLAYER || (!isActingNew && isTargetNew) || chosen == player.GetID())
            chosen = record.m_eTargetPlayerID;
    }
    if (chosen == PlayerTypes::NO_PLAYER) return;

    Player::Operations::Request request;
    Player::Operations::ParameterMap parameters;
    parameters.SetVariant(0x0483191cu, static_cast<int>(chosen));
    Player::Operations::Manager::MakeRequest(
        player.GetID(), Player::Operations::Types::CHOOSE_ARTIFACT_PLAYER, parameters, &request);
    if (Player::Operations::Manager::CanStart(player.GetID(), request, false, nullptr)) {
        Messages::PlayerOperation operation(player.GetID(), request);
        operation.Execute();
    }
}

} // namespace GameCore::AI::BehaviorTree
