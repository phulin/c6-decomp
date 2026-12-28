#include "GameCore/Player/Instance.inl"
#include "Types/Vector.inl"
#include "GameCore/AI/BehaviorTree/ArchaeologistDonateNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Archaeology.hpp"
#include "GameCore/Game/ArchaeologicalRecord.hpp"
#include "GameCore/Game/Culture.hpp"
#include "GameCore/Game/GreatWork.hpp"
#include "GameCore/IdList.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Messages/PlayerOperation.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Player/Operations/Request.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Unit/Archaeology.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/AI/BehaviorTree/ArchaeologistDonateNode.cpp.h"

namespace GameCore::AI::BehaviorTree {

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
