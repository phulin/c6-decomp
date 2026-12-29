#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BuildFromCity.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Factory.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Techs.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.h"
#include "CivTech/Libs/DataVariant/Data_Variant.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.h"
#include "Civ6/Src/GameCore/Shared/Utilities.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.h"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Random.h"
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.h"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"
#include "CivTech/Libs/Types/Types_FastDelegate.h"
#include "CivTech/Libs/AutoVariable/FAutoArchive.h"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.h"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "CivTech/Libs/Types/Types_BitField.h"
#include "CivTech/Libs/Types/Types_Array.h"
#include "CivTech/Libs/Types/Types_Vector.h"
#include "CivTech/Libs/Types/Types_Pair.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.h"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/Shared/Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26dccd0
ACTION_STATE BuildFromCityNode::Update(NodeData& data, const Player::Instance& owner,
                                      BehaviorTree& currentTree) {
    auto& myData = data.BuildFromCity;
    const UnitPriorityList* neededUnits = myData.DesiredUnits.Get();
    const BuildingPriorityList* neededBuildings = myData.DesiredBuildings.Get();
    const DistrictPriorityList* neededDistricts = myData.DesiredDistricts.Get();
    myData.MakeContract = false;

    if (!neededBuildings && !neededUnits && !neededDistricts)
        return ACTION_STATE::BT_ERROR;

    if (myData.ContractId.Get()) {
        if (currentTree.GetContract(*myData.ContractId.Get()) != nullptr)
            return ACTION_STATE::BT_RUNNING;
        if (myData.UnitContract)
            return ACTION_STATE::BT_FAILURE;
    }

    IDType buildCity = UINT32_MAX;
    IdList cityList;
    owner.GetAiControlManager().GetMyCities(currentTree.GetControlId(), cityList);
    if (!cityList.size()) {
        buildCity = myData.RequiredCity.Get() ? *myData.RequiredCity.Get() : UINT32_MAX;
    } else if (cityList.size() > 1) {
        buildCity = cityList.at(0);
    }
    myData.ChosenCity = buildCity;

    const UnitTypes invalidUnit = static_cast<UnitTypes>(-1);
    const BuildingTypes invalidBuilding = static_cast<BuildingTypes>(-1);
    const DistrictTypes invalidDistrict = static_cast<DistrictTypes>(-1);
    UnitTypes bestUnit = invalidUnit;
    int buildTurns = 0;

    if (neededUnits && neededUnits->size()) {
        bestUnit = neededUnits->at(0).Item;
        buildTurns = neededUnits->at(0).NumTurns;
    }
    BuildingTypes bestBuilding = invalidBuilding;
    if (neededBuildings && neededBuildings->size()) {
        bestBuilding = neededBuildings->at(0).Item;
        if (buildTurns <= neededBuildings->at(0).NumTurns)
            buildTurns = neededBuildings->at(0).NumTurns;
    }
    DistrictTypes bestDistrict = invalidDistrict;
    if (neededDistricts && neededDistricts->size()) {
        bestDistrict = neededDistricts->at(0).Item;
        if (buildTurns <= neededDistricts->at(0).NumTurns)
            buildTurns = neededDistricts->at(0).NumTurns;
    }

    if (bestUnit == invalidUnit && bestBuilding == invalidBuilding &&
        bestDistrict == invalidDistrict)
        return ACTION_STATE::BT_SUCCESS;

    auto* const city = owner.GetCities().Find(buildCity);
    if (city) {
        if (bestBuilding != invalidBuilding && city->GetBuildings().HasBuilding(bestBuilding) &&
            !city->GetBuildings().IsPillaged(bestBuilding))
            return ACTION_STATE::BT_SUCCESS;
        if (bestDistrict != invalidDistrict &&
            city->GetDistricts().HasDistrict(bestDistrict, true, false) &&
            !city->GetDistricts().AreAllPillaged(bestDistrict))
            return ACTION_STATE::BT_SUCCESS;
    }

    if ((bestUnit != invalidUnit && owner.GetTechs().HasTechFor(bestUnit) &&
         owner.GetCulture().HasCivicsFor(bestUnit)) ||
        (bestBuilding != invalidBuilding && owner.GetTechs().HasTechFor(bestBuilding) &&
         owner.GetCulture().HasCivicsFor(bestBuilding)) ||
        (bestDistrict != invalidDistrict && owner.GetTechs().HasTechFor(bestDistrict) &&
         owner.GetCulture().HasCivicsFor(bestDistrict))) {
        myData.MakeContract = true;
        return ACTION_STATE::BT_RUNNING;
    }
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26dd2c0
void BuildFromCityNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, GameCore::Player::Instance & player) {
    if (player.IsHuman()) return;

    BuildFromCityData & myData = data.BuildFromCity;
    if (!myData.MakeContract || currentTree.GetContract(myData.UnitContract).As<GameCore::AI::Control::UnitRequestContract>()) return;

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
        GameCore::UnitTypes unit = myData.DesiredUnits.Get()->at(0).Item;
        unit = player.GetUnits().GetBuildUnit(unit);
        if (static_cast<int>(unit) == -1) return;

        const bool holdControl = myData.ReleaseUnitWhenBuilt.Get() ? !*myData.ReleaseUnitWhenBuilt.Get() : false;
        contract = unitContract->Initialize(unit, player.GetID(), currentTree.GetControlId(), priority, presentValue, myData.ChosenCity, holdControl);
    } else if (myData.DesiredBuildings.Get() && myData.DesiredBuildings.Get()->size() != 0) {
        GameCore::BuildingTypes building = myData.DesiredBuildings.Get()->at(0).Item;
        building = player.GetCities().GetBuildBuilding(building);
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

// Linux XP2 RVA 0x26dd7b0
ACTION_STATE CancelContractNode::Update(NodeData & data, ACTION_STATE, bool, const Player::Instance &, BehaviorTree &) {
    CancelContractData & myData = data.CancelContract;
    if (myData.ContractId.Get()) return ACTION_STATE::BT_SUCCESS;
    return ACTION_STATE::BT_ERROR;
}

// Linux XP2 RVA 0x26dd890
void CancelContractNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance &) {
    CancelContractData & myData = data.CancelContract;
    int & contractId = *myData.ContractId.Get();
    auto contract = currentTree.GetContract(contractId);
    if (contract != nullptr) contract->CancelContract();
}

// Linux XP2 RVA 0x26dd900
ACTION_STATE LockUnitsNode::Update(NodeData& data, ACTION_STATE, bool,
                                  const Player::Instance& owner, BehaviorTree& currentTree) {
    auto& myData = data.LockUnits;
    if (myData.Lock.Get()) {
        if (*myData.Lock.Get())
            currentTree.SetAllowRecruiting(false);
        else
            currentTree.SetAllowRecruiting(true);
    } else {
        currentTree.SetAllowRecruiting(false);
    }

    if (myData.SendReadySignal.Get() && *myData.SendReadySignal.Get()) {
        const auto* operation = currentTree.GetOperation();
        if (!operation)
            return ACTION_STATE::BT_ERROR;
        Context::Globals::GetGame()->GetSignals().OnAiBeginMilitaryOperation.Dispatch(
            owner, operation->GetEnemyPlayer(), operation->GetOpDef().OpName.c_str());
    }
    return ACTION_STATE::BT_SUCCESS;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26dd0b0
const char* BuildFromCityNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree& currentTree, ::String::Basic& output) {
    const auto& myData = data.BuildFromCity;
    if (result == ACTION_STATE::BT_ERROR || result == ACTION_STATE::BT_DEFERRED) return "";
    const Control::UnitRequestContract* contract =
        currentTree.GetContract(myData.UnitContract).As<Control::UnitRequestContract>();
    if (!contract) return "Not Building";
    Context::Globals::GetPlayer(myData.ContractOwner);
    if (contract->GetUnit() != UnitTypes::NO_UNIT)
        output = Definitions::GetUnitDefinitions().At(uint(contract->GetUnit()))->GetUnitType();
    else if (contract->GetBuilding() != BuildingTypes::NO_BUILDING)
        output = Definitions::GetBuildingDefinitions().At(uint(contract->GetBuilding()))->GetBuildingType();
    else if (contract->GetDistrict() != DistrictTypes::NO_DISTRICT)
        output = Definitions::GetDistrictDefinitions().At(uint(contract->GetDistrict()))->GetDistrictType();
    else
        output = "ERROR IN CONTRACT";
    output += ": ";
    switch (contract->GetProgress()) {
        case Control::Contract::ContractProgress::CP_SUBMITTED: output += "Submitted"; break;
        case Control::Contract::ContractProgress::CP_ACCEPTED: output += "Accepted"; break;
        case Control::Contract::ContractProgress::CP_IN_PROGRESS: output += "Building"; break;
        case Control::Contract::ContractProgress::CP_COMPLETED: output += "Done"; break;
        default: output += "Unknown Status"; break;
    }
    ::String::Basic text;
    text.Format(" at %3.1f", contract->GetPresentValue().AsFloat());
    output += text;
    return output.c_str();
}

// Linux XP2 RVA 0x26dd7d0
const char* CancelContractNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree& currentTree, ::String::Basic& output) {
    const auto& myData = data.CancelContract;
    if (result == ACTION_STATE::BT_ERROR || result == ACTION_STATE::BT_DEFERRED || !myData.ContractId.Get()) return "";
    const int id = *myData.ContractId.Get();
    const Control::Handle contract = currentTree.GetContract(id);
    if (contract != nullptr)
        output.Format("Canceling contract %d", id);
    else
        output = "No contract";
    return output.c_str();
}

// Linux XP2 RVA 0x26dd9c0
const char* LockUnitsNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.LockUnits;
    if (result == ACTION_STATE::BT_ERROR || result == ACTION_STATE::BT_DEFERRED) return "";
    if (!myData.Lock.Get() || *myData.Lock.Get())
        output.Format("Units Locked");
    else
        output = "Units Unlocked";
    return output.c_str();
}

} // namespace GameCore::AI::BehaviorTree
