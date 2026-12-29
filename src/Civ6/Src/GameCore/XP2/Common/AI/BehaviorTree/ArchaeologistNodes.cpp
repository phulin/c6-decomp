#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/ArchaeologistNodes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_ExtractArtifact.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "Reconstruction/inc/String/Base.hpp"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/String/Common/String_Buffer.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/Types/Types_HashTable.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Archaeology.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Culture.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_PlayerOperations.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Operations_Types.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/Core/Common/Messages/Messages_BaseMessage.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"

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

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26b1c60
const char* ArcheologistDigNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    if (result == ACTION_STATE::BT_SUCCESS || result == ACTION_STATE::BT_RUNNING) {
        const PlotCoord goal = *data.ArchaeologistDig.GoalPlot.Get();
        output.Format("Sending %d to %d %d", data.ArchaeologistDig.ChosenUnit, goal.x, goal.y);
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26b1f00
const char* ArchaeologistDonateNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    if (data.ArchaeologistDonate.ChosenUnit != IDType(-1)) output = "Moving Unit Home";
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree
