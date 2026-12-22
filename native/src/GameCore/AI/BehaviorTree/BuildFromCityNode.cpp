#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/BuildFromCityNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/BuildFromCityData.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/Handle.inl"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/GlobalAi.inl"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26dd2c0
void BuildFromCityNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    if (player.IsHuman()) return;

    BuildFromCityData & myData = data.BuildFromCity;
    if (!myData.MakeContract) return;
    if (currentTree.GetContract(myData.UnitContract).As<GameCore::AI::Control::UnitRequestContract>()) return;

    GameCore::AI::Control::Handle contract = Context::Globals::GetGame()->GetGlobalAi().GetControlFactory().CreateContract(GameCore::AI::Control::ContractType::CreateUnit);
    GameCore::AI::Control::UnitRequestContract * unitContract = contract.As<GameCore::AI::Control::UnitRequestContract>();
    if (!unitContract) return;

    const int presentValue = myData.PresentValue.Get() ? *myData.PresentValue.Get() : 0;

    const GameCore::AI::Control::ControlPriority priority = myData.ContractPriority.Get()
        ? static_cast<GameCore::AI::Control::ControlPriority>(*myData.ContractPriority.Get())
        : currentTree.GetRequestPriority();

    if (myData.DesiredDistricts.Get() && myData.DesiredDistricts.Get()->size() != 0) {
        const GameCore::DistrictTypes district = myData.DesiredDistricts.Get()->at(0).Item;
        const GameCore::PlotCoord location = myData.DesiredLocation.Get() && myData.DesiredLocation.Get()->IsValid()
            ? *myData.DesiredLocation.Get() : GameCore::PlotCoord();
        contract = unitContract->Initialize(district, location, player.GetID(), currentTree.GetControlId(), priority, presentValue, myData.ChosenCity);
    } else if (myData.DesiredUnits.Get() && myData.DesiredUnits.Get()->size() != 0) {
        const GameCore::UnitTypes desiredUnit = myData.DesiredUnits.Get()->at(0).Item;
        const GameCore::UnitTypes unit = player.GetUnits().GetBuildUnit(desiredUnit);
        if (static_cast<int>(unit) == -1) return;

        const bool holdControl = myData.ReleaseUnitWhenBuilt.Get() ? !*myData.ReleaseUnitWhenBuilt.Get() : false;
        contract = unitContract->Initialize(unit, player.GetID(), currentTree.GetControlId(), priority, presentValue, myData.ChosenCity, holdControl);
    } else if (myData.DesiredBuildings.Get() && myData.DesiredBuildings.Get()->size() != 0) {
        const GameCore::BuildingTypes desiredBuilding = myData.DesiredBuildings.Get()->at(0).Item;
        const GameCore::BuildingTypes building = player.GetCities().GetBuildBuilding(desiredBuilding);
        if (static_cast<int>(building) == -1) return;
        const GameCore::PlotCoord location = myData.DesiredLocation.Get() && myData.DesiredLocation.Get()->IsValid()
            ? *myData.DesiredLocation.Get() : GameCore::PlotCoord();
        contract = unitContract->Initialize(building, location, player.GetID(), currentTree.GetControlId(), priority, presentValue, myData.ChosenCity);
    }

    myData.ContractOwner = player.GetID();
    player.GetAiControlManager().SubmitContract(contract);
    myData.UnitContract = contract->GetId();
    if (contract->GetProgress() != Control::Contract::ContractProgress::CP_ACCEPTED) return;
    currentTree.ManageContract(contract);
    if (myData.ContractId.Get()) *myData.ContractId.Get() = contract->GetId();
}

} // namespace GameCore::AI::BehaviorTree
