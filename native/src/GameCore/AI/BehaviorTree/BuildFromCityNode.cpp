#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/BuildFromCityNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/BuildFromCityData.hpp"
#include "GameCore/AI/BehaviorTree/BuildingPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/DistrictPriorityList.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/UnitPriorityList.hpp"
#include "GameCore/AI/Control/Factory.hpp"
#include "GameCore/AI/Control/Handle.inl"
#include "GameCore/AI/Control/Manager.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/GlobalAi.inl"
#include "GameCore/City/Buildings.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/Player/Cities.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/Units.hpp"
#include "GameCore/PlotCoord.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26dccd0
ACTION_STATE BuildFromCityNode::Update(NodeData& data, const Player::Instance& owner,
                                      BehaviorTree& currentTree) {
    auto& myData = data.BuildFromCity;
    const UnitPriorityList* neededUnits = myData.DesiredUnits.Get();
    const BuildingPriorityList* neededBuildings = myData.DesiredBuildings.Get();
    const DistrictPriorityList* neededDistricts = myData.DesiredDistricts.Get();
    myData.MakeContract = false;

    if (!neededUnits && !neededBuildings && !neededDistricts)
        return ACTION_STATE::BT_ERROR;

    if (myData.ContractId.Get()) {
        if (currentTree.GetContract(*myData.ContractId.Get()) != nullptr)
            return ACTION_STATE::BT_RUNNING;
        if (myData.UnitContract)
            return ACTION_STATE::BT_FAILURE;
    }

    IdList cityList;
    owner.GetAiControlManager().GetMyCities(currentTree.GetControlId(), cityList);
    IDType buildCity = UINT32_MAX;
    if (cityList.size()) {
        if (cityList.size() >= 2)
            buildCity = cityList.at(0);
    } else if (myData.RequiredCity.Get()) {
        buildCity = *myData.RequiredCity.Get();
    }
    myData.ChosenCity = buildCity;

    const UnitTypes invalidUnit = static_cast<UnitTypes>(-1);
    const BuildingTypes invalidBuilding = static_cast<BuildingTypes>(-1);
    const DistrictTypes invalidDistrict = static_cast<DistrictTypes>(-1);
    UnitTypes bestUnit = invalidUnit;
    BuildingTypes bestBuilding = invalidBuilding;
    DistrictTypes bestDistrict = invalidDistrict;
    int buildTurns = 0;

    if (neededUnits && neededUnits->size()) {
        bestUnit = neededUnits->at(0).Item;
        buildTurns = neededUnits->at(0).NumTurns;
    }
    if (neededBuildings && neededBuildings->size()) {
        bestBuilding = neededBuildings->at(0).Item;
        if (buildTurns <= neededBuildings->at(0).NumTurns)
            buildTurns = neededBuildings->at(0).NumTurns;
    }
    if (neededDistricts && neededDistricts->size()) {
        bestDistrict = neededDistricts->at(0).Item;
        if (buildTurns <= neededDistricts->at(0).NumTurns)
            buildTurns = neededDistricts->at(0).NumTurns;
    }

    if (bestUnit == invalidUnit && bestBuilding == invalidBuilding &&
        bestDistrict == invalidDistrict)
        return ACTION_STATE::BT_SUCCESS;

    if (auto* const city = owner.GetCities().Find(buildCity)) {
        if (bestBuilding != invalidBuilding && city->GetBuildings().HasBuilding(bestBuilding) &&
            !city->GetBuildings().IsPillaged(bestBuilding))
            return ACTION_STATE::BT_SUCCESS;
        if (bestDistrict != invalidDistrict &&
            city->GetDistricts().HasDistrict(bestDistrict, true, false) &&
            !city->GetDistricts().AreAllPillaged(bestDistrict))
            return ACTION_STATE::BT_SUCCESS;
    }

    if (bestUnit != invalidUnit && owner.GetTechs().HasTechFor(bestUnit) &&
        owner.GetCulture().HasCivicsFor(bestUnit)) {
        myData.MakeContract = true;
        return ACTION_STATE::BT_RUNNING;
    }
    if (bestBuilding != invalidBuilding && owner.GetTechs().HasTechFor(bestBuilding) &&
        owner.GetCulture().HasCivicsFor(bestBuilding)) {
        myData.MakeContract = true;
        return ACTION_STATE::BT_RUNNING;
    }
    if (bestDistrict != invalidDistrict && owner.GetTechs().HasTechFor(bestDistrict) &&
        owner.GetCulture().HasCivicsFor(bestDistrict)) {
        myData.MakeContract = true;
        return ACTION_STATE::BT_RUNNING;
    }
    return ACTION_STATE::BT_FAILURE;
}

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
