#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/NodeDefinition.hpp"
#include "AutoVariable/ToString.inl"
#include "GameCore/AI/BehaviorTree/NodeDefinition.hpp"
#include "GameCore/AI/BehaviorTree/DecisionState.hpp"
#include "GameCore/AI/BehaviorTree/ACTION_STATE.hpp"
#include "AutoVariableString.hpp"
#include "GameCore/AI/Operation/OperationTeamMovement.inl"
#include "GameCore/AI/BehaviorTree/AddGoalTechNode.hpp"
#include "GameCore/AI/BehaviorTree/ChooseCityForBuildingNode.hpp"
#include "GameCore/AI/BehaviorTree/ContractManagerDecorator.hpp"
#include "GameCore/AI/BehaviorTree/DecodeTriggerNode.hpp"
#include "GameCore/AI/BehaviorTree/BuildFromCityNode.hpp"
#include "GameCore/AI/BehaviorTree/ChooseImprovementNode.hpp"
#include "GameCore/AI/BehaviorTree/PurchasePlotNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationMoveNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationDiplomacy.hpp"
#include "GameCore/AI/Control/Contract.hpp"
#include "GameCore/AI/Control/TechResearchContract.hpp"
#include "GameCore/AI/Control/CivicResearchContract.hpp"
#include "GameCore/AI/Control/UnitRequestContract.hpp"
#include "GameCore/AI/Control/PurchasePlotContract.hpp"
#include "GameCore/AI/Operation/Operation.hpp"
#include "GameCore/AI/Operation/OperationTeam.hpp"
#include "GameCore/AI/Operation/OPERATION_POINTS.hpp"
#include "GameCore/Player/Instance.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "FixedPointT.inl"
#include "String/BasicT.inl"
#include "GameCore/AI/BehaviorTree/ArchaeologistDonateNode.hpp"
#include "GameCore/AI/BehaviorTree/ArcheologistDigNode.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianRaidingScoreNode.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianRecruitNode.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianSpawnRateNode.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTree.hpp"
#include "GameCore/AI/BehaviorTree/BehaviorTreePriority.inl"
#include "GameCore/AI/BehaviorTree/BuildImprovementNode.hpp"
#include "GameCore/AI/BehaviorTree/BuildMilitaryImprovementNode.hpp"
#include "GameCore/AI/BehaviorTree/BuildProductionNode.hpp"
#include "GameCore/AI/BehaviorTree/CanAlphaStrikeCityNode.hpp"
#include "GameCore/AI/BehaviorTree/CancelContractNode.hpp"
#include "GameCore/AI/BehaviorTree/CheckPlotNode.hpp"
#include "GameCore/AI/BehaviorTree/ChooseRailroadTarget.hpp"
#include "GameCore/AI/BehaviorTree/CityAttackUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/ClearPlotNode.hpp"
#include "GameCore/AI/BehaviorTree/DifficultyDecorator.hpp"
#include "GameCore/AI/BehaviorTree/FindAvailableUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/FindTargetsNode.hpp"
#include "GameCore/AI/BehaviorTree/HasGreatPersonNode.hpp"
#include "GameCore/AI/BehaviorTree/HasInquisitionNode.hpp"
#include "GameCore/AI/BehaviorTree/HasPlayerAbilityDecorator.hpp"
#include "GameCore/AI/BehaviorTree/HasValidTargetNode.hpp"
#include "GameCore/AI/BehaviorTree/IntervalDecorator.hpp"
#include "GameCore/AI/BehaviorTree/IsAtWarNode.hpp"
#include "GameCore/AI/BehaviorTree/IsCityThreatenedNode.hpp"
#include "GameCore/AI/BehaviorTree/IsNearFalloutNode.hpp"
#include "GameCore/AI/BehaviorTree/LaunchInquisitionNode.hpp"
#include "GameCore/AI/BehaviorTree/LaunchNukesNode.hpp"
#include "GameCore/AI/BehaviorTree/LockUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/LuaScriptNode.hpp"
#include "GameCore/AI/BehaviorTree/MakeFormationNode.hpp"
#include "GameCore/AI/BehaviorTree/MoveUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/NavalChooseTargetDecorator.hpp"
#include "GameCore/AI/BehaviorTree/NavalPillageNode.hpp"
#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/NotifyOwnerNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationAirstrikeCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackUnits.hpp"
#include "GameCore/AI/BehaviorTree/OperationChangeTarget.hpp"
#include "GameCore/AI/BehaviorTree/OperationGarrisonCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationIsReadyNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationMakeFormation.hpp"
#include "GameCore/AI/BehaviorTree/OperationNavalEscort.hpp"
#include "GameCore/AI/BehaviorTree/OperationPillageCityNode.hpp"
#include "GameCore/AI/BehaviorTree/OperationProtectUnits.hpp"
#include "GameCore/AI/BehaviorTree/OperationSiegeCityNode.hpp"
#include "GameCore/AI/BehaviorTree/ProtectUnitNode.hpp"
#include "GameCore/AI/BehaviorTree/RecruitUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/ReservePlotNode.hpp"
#include "GameCore/AI/BehaviorTree/RunBehaviorTreeNode.hpp"
#include "GameCore/AI/BehaviorTree/SettleActionNode.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.inl"
#include "GameCore/AI/BehaviorTree/SpyChooseMissionNode.hpp"
#include "GameCore/AI/BehaviorTree/SpyDoOperationNode.hpp"
#include "GameCore/AI/BehaviorTree/SpyMoveToCityNode.hpp"
#include "GameCore/AI/BehaviorTree/TurnLimitDecorator.hpp"
#include "GameCore/AI/BehaviorTree/UpgradeUnitsNode.hpp"
#include "GameCore/AI/BehaviorTree/UseGreatPersonNode.hpp"
#include "GameCore/AI/BehaviorTree/UseScriptedCommand.hpp"
#include "GameCore/AI/BehaviorTree/WillUseNukesNode.hpp"
#include "GameCore/AI/Control/Handle.hpp"
#include "GameCore/Barbarian/Manager.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Instance.hpp"
#include "GameCore/AI/BehaviorTree/GatherBuildingsNode.hpp"
#include "GameCore/PlotCoord.hpp"
#include "String/Basic.hpp"
#include "Types/Vector.inl"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/AI/BehaviorTree/Manager.hpp"
#include "GameCore/Lua/Args/Handle.inl"
#include "GameCore/Context/ScriptSystem.inl"
#include "GameCore/Lua/Utility/Functions.hpp"
#include "au/GameCore/AI/BehaviorTree/NodeLogs.cpp.h"

namespace GameCore::AI::BehaviorTree {

static const char * const ACTION_STATE_NAMES[] = {"READY", "SUCCESS", "RUNNING", "FAILURE", "ERROR", "DEFERRED", "INVALID"};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

// These write the text that Manager puts after each node in the AI logs.

// Linux XP2 RVA 0x26b74f0
void BehaviorTree::LogNode(Interfaces::ILogFile1* log, const NodeDefinition& def, const NodeData& data,
                           ACTION_STATE result) {
    if (!log) return;
    ::String::Basic text;
    if (Definitions::GetNodeDefinitionDefinitions().At(static_cast<uint>(def.NodeType))->GetNodeType()) {
        log->Message("%d, %d, %s, %s, %s, %s, %s", Context::Globals::GetGame()->GetCurrentGameTurn(),
                     m_treeManager->GetOwner()->GetID(), m_ownerName.get().c_str(), m_name.get().c_str(),
                     ACTION_STATE_NAMES[static_cast<int>(result)],
                     Definitions::GetNodeDefinitionDefinitions().At(static_cast<uint>(def.NodeType))->GetNodeType(),
                     s_LogFunctions[def.NodeType](data, result, *this, text));
    }
}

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

// Linux XP2 RVA 0x26b23c0
const char* NotifyOwnerNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic&) {
    return "";
}

// Linux XP2 RVA 0x26b2dc0
const char* BarbarianRecruitNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.BarbarianRecruit;
    output.Format("Tribe %d: %s", myData.TribeNumber.Get() ? *myData.TribeNumber.Get() : -1,
                  result == ACTION_STATE::BT_SUCCESS ? "Complete" : "Ongoing");
    return output.c_str();
}

// Linux XP2 RVA 0x26b2f70
const char* BarbarianRaidingScoreNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.BarbarianRaiding;
    const auto& barbarians = Barbarian::Manager::Get();
    const int score = myData.TribeNumber.Get() ? barbarians.GetRaidScoreForTribe(*myData.TribeNumber.Get()) : -1;
    output.Format("Tribe %d Score: %d of %d", myData.TribeNumber.Get() ? *myData.TribeNumber.Get() : -1, score,
                  myData.NeededScore.Get() ? *myData.NeededScore.Get() : -1);
    return output.c_str();
}

// Linux XP2 RVA 0x26b3040
const char* BarbarianSpawnRateNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.BarbarianSpawn;
    const int rate = myData.NewRate.Get() ? *myData.NewRate.Get() : -1;
    const int tribe = myData.TribeNumber.Get() ? *myData.TribeNumber.Get() : -1;
    output.Format("Tribe %d spawn rate %d", tribe, rate);
    return output.c_str();
}

// Linux XP2 RVA 0x26b8bb0
const char* BehaviorTree::DefaultLogFunction(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic&) {
    return "";
}

// Linux XP2 RVA 0x26d3750
const char* BuildImprovementNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.BuildImprovement;
    output = "";
    if (result != ACTION_STATE::BT_FAILURE) {
        if (myData.ChosenImprovement != ImprovementTypes::NO_IMPROVEMENT) {
            if (myData.Repairing)
                output = "Repairing Improvement: ";
            else
                output = "Building Improvement: ";
            output += Definitions::GetImprovementDefinitions().At(uint(myData.ChosenImprovement))->GetImprovementType();
        } else {
            output = "Not building improvements, might be railroad";
        }
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26d3ea0
const char* BuildMilitaryImprovementNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.BuildMilitaryImprovement;
    output = "";
    if (result == ACTION_STATE::BT_SUCCESS && myData.SpecificImprovement != ImprovementTypes::NO_IMPROVEMENT) {
        output = "Building Military Improvement: ";
        output += Definitions::GetImprovementDefinitions().At(uint(myData.SpecificImprovement))->GetImprovementType();
    } else {
        output = "Not building military improvements";
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26d4230
const char* BuildProductionNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.BuildProduction;
    output = "";
    if (result != ACTION_STATE::BT_FAILURE && result != ACTION_STATE::BT_ERROR && myData.Location.Get())
        output.Format("Using builder charge at %d %d", myData.Location.Get()->x, myData.Location.Get()->y);
    return output.c_str();
}

// Linux XP2 RVA 0x26d4e50
const char* ChooseRailroadTarget::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    if (const auto* goal = data.CityBuildRailroad.NextPlot.Get())
        output.Format("Goal %d %d", goal->x, goal->y);
    else
        output = "NO LOCATION";
    return output.c_str();
}

// Linux XP2 RVA 0x26d5ba0
const char* FindAvailableUnitNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.FindUnits;
    if (!myData.NeededUnits.Get()) return "";
    if (myData.NeededUnits.Get()->size() == 0) {
        output = "Not seeking units";
    } else {
        const uint unit = uint(myData.NeededUnits.Get()->at(0).Item);
        if (result == ACTION_STATE::BT_SUCCESS)
            output = "Found: ";
        else
            output = "Seeking: ";
        if (Definitions::GetUnitDefinitions().Find(unit))
            output += Definitions::GetUnitDefinitions().At(unit)->GetUnitType();
        else
            output += "Unknown Type!";
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26d61e0
const char* FindTargetsNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic&) {
    return "";
}

// Linux XP2 RVA 0x26d6340
const char* HasValidTargetNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic&) {
    return "";
}

// Linux XP2 RVA 0x26d6550
const char* IsAtWarNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    output.Format("%d wars (min)", data.IsAtWar.CurrentWars);
    return output.c_str();
}

// Linux XP2 RVA 0x26d6760
const char* IsNearFalloutNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26d68d0
const char* LuaScriptNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26d6900
const char* HasInquisitionNode::Log(const NodeData&, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    output = result == ACTION_STATE::BT_SUCCESS ? "Has Inquisition" : "No Inquisition";
    return output.c_str();
}

// Linux XP2 RVA 0x26d6c50
const char* LaunchInquisitionNode::Log(const NodeData&, ACTION_STATE result, const BehaviorTree&, ::String::Basic&) {
    return result == ACTION_STATE::BT_SUCCESS ? "Launching Inquisition" : "Cannot launch inquisition";
}

// Linux XP2 RVA 0x26d6de0
const char* HasGreatPersonNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.HasGreatPerson;
    output.Format("%s: %s", result == ACTION_STATE::BT_SUCCESS ? "Has" : "Does not have",
                  myData.GreatPersonClass != GreatPersonClassTypes::NO_GREAT_PERSON_CLASS
                      ? Definitions::GetGreatPersonClassDefinitions().At(uint(myData.GreatPersonClass))->GetGreatPersonClassType()
                      : "any great people");
    return output.c_str();
}

// Linux XP2 RVA 0x26d7030
const char* UseGreatPersonNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic&) {
    return data.UseGreatPerson.GreatPersonClass != GreatPersonClassTypes::NO_GREAT_PERSON_CLASS ? "Used great person" : "No great person used";
}

// Linux XP2 RVA 0x26d8810
const char* MoveUnitNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.MoveUnit;
    output = "";
    if (result != ACTION_STATE::BT_READY && result != ACTION_STATE::BT_FAILURE &&
        myData.ChosenUnit != IDType(-1) && myData.Location.Get()) {
        const auto* location = myData.Location.Get();
        output.Format("Moving unit to %d %d", location->x, location->y);
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26d8ee0
const char* ProtectUnitNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    output = "";
    if (result != ACTION_STATE::BT_READY && result != ACTION_STATE::BT_FAILURE)
        output.Format("Protecting %d units", data.ProtectUnit.NumUnitsToProtect);
    return output.c_str();
}

// Linux XP2 RVA 0x26d95d0
const char* SettleActionNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    output = "";
    if (result != ACTION_STATE::BT_FAILURE && data.SettleAction.ChosenSettler != IDType(-1))
        output = "Settling unit to make new city";
    return output.c_str();
}

// Linux XP2 RVA 0x26d9920
const char* UpgradeUnitsNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26d9e00
const char* MakeFormationNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    output = "";
    return output.c_str();
}

// Linux XP2 RVA 0x26da4d0
const char* DifficultyDecorator::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.InDifficulty;
    const char* low = "Unbound";
    const char* high = "Unbound";
    if (myData.LowDifficulty != HandicapTypes::NO_HANDICAP)
        low = Definitions::GetDifficultyDefinitions().At(uint(myData.LowDifficulty))->GetDifficultyType();
    if (myData.HighDifficulty != HandicapTypes::NO_HANDICAP)
        high = Definitions::GetDifficultyDefinitions().At(uint(myData.HighDifficulty))->GetDifficultyType();
    output.Format("Difficulty %s to %s", low, high);
    return output.c_str();
}

// Linux XP2 RVA 0x26da640
const char* HasPlayerAbilityDecorator::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.HasPlayerAbility;
    const char* wonders = "--";
    if (myData.BuildersMakeWonders.Get()) wonders = *myData.BuildersMakeWonders.Get() ? "Wonders" : "--";
    const char* districts = "--";
    if (myData.BuildersMakeDistricts.Get()) districts = *myData.BuildersMakeDistricts.Get() ? "Wonders" : "--";
    output.Format("%s, %s, %s", wonders, districts, myData.HasPassed ? "Passed" : "Failed");
    return output.c_str();
}

// Linux XP2 RVA 0x26da7c0
const char* IntervalDecorator::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic&) {
    const auto& myData = data.Interval;
    if (myData.LastGoodUpdate > 0 &&
        myData.LastGoodUpdate + *myData.IntervalDuration.Get() > Context::Globals::GetGame()->GetCurrentGameTurn())
        return "BLOCKED";
    return "";
}

// Linux XP2 RVA 0x26da920
const char* TurnLimitDecorator::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.TurnLimit;
    output.Format("Child running %d of %d turns", Context::Globals::GetGame()->GetCurrentGameTurn() - myData.NumTurns,
                  myData.TurnLimit.Get() ? *myData.TurnLimit.Get() : -1);
    return output.c_str();
}

// Linux XP2 RVA 0x26db400
const char* RunBehaviorTreeNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.RunBehaviorTree;
    output.Format("%s:%s ", myData.BehaviorTreeName.Get()->c_str(), myData.BehaviorTreeDataTag.Get()->c_str());
    if (!myData.Initialized)
        output += "not instantiated";
    else if (result == ACTION_STATE::BT_DEFERRED || result == ACTION_STATE::BT_READY)
        output += "inactive";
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

// Linux XP2 RVA 0x26ddee0
const char* CityAttackUnitsNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.CityAttackUnits;
    if (result == ACTION_STATE::BT_FAILURE)
        output = "Cannot attack";
    else if (myData.AttackedUnit != UnitTypes::NO_UNIT)
        output.Format("Attacked: %s", Definitions::GetUnitDefinitions().At(uint(myData.AttackedUnit))->GetUnitType());
    else
        output = "No enemy units in range";
    return output.c_str();
}

// Linux XP2 RVA 0x26df4b0
const char* CheckPlotNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.CheckPlot;
    output = "";
    if (myData.PlotToCheck.Get()) {
        const int x = myData.PlotToCheck.Get()->x;
        const int y = myData.PlotToCheck.Get()->y;
        output.Format("Plot %d %d: %s", x, y,
                      myData.BlockingFeature != FeatureTypes::NO_FEATURE
                          ? Definitions::GetFeatureDefinitions().At(uint(myData.BlockingFeature))->GetFeatureType()
                          : "Clear");
    } else {
        output = "Error: No plot to check";
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26df790
const char* ClearPlotNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    output = "";
    output.Format("Clearing with %d", data.ClearPlot.ChosenBuilder);
    return output.c_str();
}

// Linux XP2 RVA 0x26e0020
const char* ReservePlotNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.ReservePlot;
    output = "";
    if (myData.PlotToCheck.Get()) {
        const int x = myData.PlotToCheck.Get()->x;
        const int y = myData.PlotToCheck.Get()->y;
        if (result == ACTION_STATE::BT_FAILURE)
            output.Format("Failed to reserve %d %d", x, y);
        else
            output.Format("Reserving plot %d %d", x, y);
    } else {
        output = "Error: No plot to reserve";
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26e9570
const char* NavalChooseTargetDecorator::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26e9890
const char* NavalPillageNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26f0b10
const char* WillUseNukesNode::Log(const NodeData&, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    output = result == ACTION_STATE::BT_SUCCESS ? "Will use nukes" : "Will not use nukes";
    return output.c_str();
}

// Linux XP2 RVA 0x26f0c20
const char* LaunchNukesNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26f12f0
const char* OperationAttackUnits::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26f3130
const char* OperationProtectUnits::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26f4ba0
const char* IsCityThreatenedNode::Log(const NodeData&, ACTION_STATE result, const BehaviorTree&, ::String::Basic&) {
    return result == ACTION_STATE::BT_SUCCESS ? "City under threat" : "City safe";
}

// Linux XP2 RVA 0x26f4ea0
const char* CanAlphaStrikeCityNode::Log(const NodeData&, ACTION_STATE result, const BehaviorTree&, ::String::Basic&) {
    return result == ACTION_STATE::BT_SUCCESS ? "Can Alpha Strike" : "No Alpha";
}

// Linux XP2 RVA 0x26f5590
const char* OperationAirstrikeCityNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    if (data.OperationAirAssault.ContractId) output.Format("Contract %d", data.OperationAirAssault.ContractId);
    return output.c_str();
}

// Linux XP2 RVA 0x26f6350
const char* OperationGarrisonCityNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26f6a80
const char* OperationPillageCityNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26f7680
const char* OperationSiegeCityNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26f9b10
const char* RecruitUnitsNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.RecruitUnits;
    output.Format("Recruited: %d; Recruiting: %s Total: %d. Ready: %s", myData.CurNumUnits - myData.LastNumUnits,
                  myData.UnitToMake != UnitTypes::NO_UNIT
                      ? Definitions::GetUnitAiInfoDefinitions().At(uint(myData.UnitToMake))->GetUnitType()
                      : "NONE",
                  myData.CurNumUnits, result == ACTION_STATE::BT_SUCCESS ? "YES" : "NO");
    return output.c_str();
}

// Linux XP2 RVA 0x26fc9c0
const char* OperationMakeFormation::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26fd340
const char* OperationNavalEscort::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    output.Format("%d unescorted formations, %d escorts recruited", data.OperationNavalEscort.EscortsNeeded,
                  data.OperationNavalEscort.EscortsRecruited);
    return output.c_str();
}

// Linux XP2 RVA 0x26fe1a0
const char* OperationChangeTarget::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    if (data.OperationChangeTarget.Fighting)
        output = "Fighting - swap ignored";
    else if (data.OperationChangeTarget.SwapTarget)
        output = "Swapping Target";
    else if (result == ACTION_STATE::BT_FAILURE)
        output = "Too weak or invalid target";
    else
        output = "OK";
    return output.c_str();
}

// Linux XP2 RVA 0x26fe210
const char* UseScriptedCommand::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26fe470
const char* OperationIsReadyNode::Log(const NodeData&, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    output.Format("Ready: %s", result == ACTION_STATE::BT_SUCCESS ? "YES" : "NO");
    return output.c_str();
}

// Linux XP2 RVA 0x2703860
const char* SpyMoveToCityNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.SpyMoveToCity;
    if (result != ACTION_STATE::BT_ERROR) {
        if (myData.CityLocation.Get()) {
            const PlotCoord location = *myData.CityLocation.Get();
            output.Format("Moving to %d %d", location.x, location.y);
        } else {
            output = "Moving to capital";
        }
    }
    return output.c_str();
}

// Linux XP2 RVA 0x2704240
const char* SpyDoOperationNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.SpyDoOperation;
    if (result != ACTION_STATE::BT_ERROR) {
        const int* operation = myData.SpyOperation.Get();
        if (myData.HasStartedOp)
            output.Format("Running operation %d", *operation);
        else if (myData.GainingSources)
            output = "Gaining sources";
    }
    return output.c_str();
}

// Linux XP2 RVA 0x2704880
const char* SpyChooseMissionNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.SpyChooseMission;
    if (result != ACTION_STATE::BT_ERROR)
        output.Format("Choose operation %d", myData.SpyOperation.Get() ? *myData.SpyOperation.Get() : -1);
    return output.c_str();
}

// Linux XP2 RVA 0x26d0cb0
const char* AddGoalTechNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree& currentTree, ::String::Basic& output) {
    const auto& myData = data.AddGoalTech;
    const Control::TechResearchContract* tech =
        currentTree.GetContract(myData.TechContract).As<Control::TechResearchContract>();
    output = "";
    if (tech) {
        if (tech->GetTech() != static_cast<TechTypes>(-1) && Definitions::GetTechnologyDefinitions().At(uint(tech->GetTech())))
            output = Definitions::GetTechnologyDefinitions().At(uint(tech->GetTech()))->GetTechnologyType();
        else
            output = "ERROR IN CONTRACT";
        switch (tech->GetProgress()) {
            case Control::Contract::ContractProgress::CP_SUBMITTED: output += ": Submitted"; break;
            case Control::Contract::ContractProgress::CP_ACCEPTED: output += ": Accepted"; break;
            case Control::Contract::ContractProgress::CP_IN_PROGRESS: output += ": Building"; break;
            case Control::Contract::ContractProgress::CP_COMPLETED: output += ": Done"; break;
            default: output += ": Unknown Status"; break;
        }
    } else {
        output = "No tech submitted";
    }
    const Control::CivicResearchContract* civic =
        currentTree.GetContract(myData.CivicContract).As<Control::CivicResearchContract>();
    output += "/";
    if (civic) {
        if (civic->GetCivic() != static_cast<CivicTypes>(-1))
            output = Definitions::GetCivicDefinitions().At(uint(civic->GetCivic()))->GetCivicType();
        else
            output = "ERROR IN CONTRACT";
        switch (civic->GetProgress()) {
            case Control::Contract::ContractProgress::CP_SUBMITTED: output += ": Submitted"; break;
            case Control::Contract::ContractProgress::CP_ACCEPTED: output += ": Accepted"; break;
            case Control::Contract::ContractProgress::CP_IN_PROGRESS: output += ": Building"; break;
            case Control::Contract::ContractProgress::CP_COMPLETED: output += ": Done"; break;
            default: output += ": Unknown Status"; break;
        }
    } else {
        output += "No civic submitted";
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26d4b10
const char* ChooseCityForBuildingNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.ChooseCity;
    output = "";
    if (myData.BuildingList.Get() && myData.BuildingList.Get()->size()) {
        if (result == ACTION_STATE::BT_FAILURE) {
            if (myData.NoTech)
                output = "No tech for: ";
            else
                output = "No city for: ";
            output += Definitions::GetBuildingDefinitions().At(uint(myData.BuildingList.Get()->at(0).Item))->GetBuildingType();
        } else {
            output = "Building: ";
            output += Definitions::GetBuildingDefinitions().At(uint(myData.BuildingList.Get()->at(0).Item))->GetBuildingType();
            if (myData.NeededDistrict.Get() && myData.NeededDistrict.Get()->size()) {
                output += " District: ";
                output += Definitions::GetDistrictDefinitions().At(uint(myData.NeededDistrict.Get()->at(0).Item))->GetDistrictType();
            }
        }
    }
    return output.c_str();
}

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

// Linux XP2 RVA 0x26de9a0
const char* ChooseImprovementNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.ChooseImprovement;
    output = "";
    if (result == ACTION_STATE::BT_FAILURE) {
        if (myData.ImprovementList.Get() && myData.ImprovementList.Get()->size() == 0) {
            output = "No improvements to make";
        } else if (myData.ImprovementList.Get()) {
            output = "No place to make: ";
            output += Definitions::GetImprovementDefinitions().At(uint(myData.ImprovementList.Get()->at(0).Item))->GetImprovementType();
            ::String::Basic text;
            text.Format(". Checked %d improvements.", myData.ImprovementList.Get()->size());
            output += text;
        }
    } else if (myData.Improvement.Get() && myData.Improvement.Get()->size()) {
        output = "Making Improvement: ";
        output += Definitions::GetImprovementDefinitions().At(uint(myData.Improvement.Get()->at(0).Item))->GetImprovementType();
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26dfa20
const char* PurchasePlotNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree& currentTree, ::String::Basic& output) {
    const auto& myData = data.PurchasePlot;
    if (result == ACTION_STATE::BT_ERROR || result == ACTION_STATE::BT_DEFERRED) return "";
    const Control::PurchasePlotContract* contract =
        currentTree.GetContract(myData.PlotContract).As<Control::PurchasePlotContract>();
    if (!contract) return "Not Buying anything";
    Context::Globals::GetPlayer(myData.ContractOwner);
    const auto* position = myData.Position.Get();
    output.Format("Purchase %d %d: ", position->x, position->y);
    switch (contract->GetProgress()) {
        case Control::Contract::ContractProgress::CP_SUBMITTED: output += "Submitted"; break;
        case Control::Contract::ContractProgress::CP_ACCEPTED: output += "Accepted"; break;
        case Control::Contract::ContractProgress::CP_IN_PROGRESS: output += "Building"; break;
        case Control::Contract::ContractProgress::CP_COMPLETED: output += "Done"; break;
        default: output += "Unknown Status"; break;
    }
    ::String::Basic text;
    text.Format(" on #%d", contract->GetId());
    output += text;
    return output.c_str();
}

// Linux XP2 RVA 0x26fb920
const char* OperationMoveNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree& currentTree, ::String::Basic& output) {
    const auto& myData = data.OperationMove;
    const auto position = static_cast<Operation::OPERATION_POINTS>(myData.MovePosition.Get() ? *myData.MovePosition.Get() : 0);
    const auto* operation = currentTree.GetOperation();
    if (!operation) return "No operation";
    if (result == ACTION_STATE::BT_READY || result == ACTION_STATE::BT_DEFERRED) return "Inactive";
    if (myData.GoodPosition)
        output = "Finished moving to ";
    else
        output = "Moving to ";
    ::String::Basic text;
    for (const auto& team : *operation) {
        const auto& location = team.GetOpPosition(position);
        switch (position) {
            case Operation::OP_RALLY_POSITION: text.Format("rally position %d: %d", location.x, location.y); break;
            case Operation::OP_TARGET_POSITION: text.Format("target position %d: %d", location.x, location.y); break;
            case Operation::OP_RETREAT_POSITION: text.Format("retreat position %d: %d", location.x, location.y); break;
            case Operation::OP_NONWAR_TARGET_POSITION:
                text.Format("no-war target position %d: %d", location.x, location.y);
                break;
        }
        output += text;
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26fe650
const char* OperationDiplomacy::Log(const NodeData&, ACTION_STATE result, const BehaviorTree& currentTree, ::String::Basic& output) {
    const auto* operation = currentTree.GetOperation();
    if (result == ACTION_STATE::BT_ERROR || !operation) return "";
    const PlayerTypes enemy = operation->GetEnemyPlayer();
    const auto* owner = operation->GetOwner();
    if (enemy == PlayerTypes::NO_PLAYER) {
        output = "No enemy player noted";
    } else {
        output.Format("Enemy %d: %s denounced %s at war", enemy,
                      owner->GetDiplomacy().HasDenounced(enemy) || owner->GetDiplomacy().HasBeenDenouncedBy(enemy) ? "Has" : "Not",
                      owner->GetDiplomacy().IsAtWarWith(enemy) ? "Is" : "Not");
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26e4030
const char* GatherBuildingsNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26d6770
ACTION_STATE LuaScriptNode::Update(NodeData& data, ACTION_STATE, bool, const Player::Instance&, BehaviorTree&) {
    const LuaScriptData& script = data.LuaScript;
    const ::String::Basic* functionName = script.FunctionName.Get();
    if (!functionName) return ACTION_STATE::BT_ERROR;
    PlotCoord location;
    static Data::TypedVariantManager ms_kVariantManager;
    Data::TypedVariantMap results(&ms_kVariantManager);
    Lua::Args::Handle args;
    Interfaces::IScriptSystem1* scriptSystem = Context::Globals::GetScriptSystem();
    if (Lua::Utility::CallProcessor(scriptSystem, functionName->c_str(), args.get(), results)) {
        const Data::TypedVariant* result = results.FindVariant(0x7301dd9eu);
        if (result && static_cast<int>(*result) > 0) return ACTION_STATE::BT_SUCCESS;
        return ACTION_STATE::BT_FAILURE;
    }
    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree

// Linux XP2 RVA 0x26ec640
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BehaviorTree::ACTION_STATE & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%s", GameCore::AI::BehaviorTree::ACTION_STATE_NAMES[static_cast<int>(readFrom)]);
    return saveTo;
}

// Linux XP2 RVA 0x26ec690
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BehaviorTree::DecisionState & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("State %d:%d:%d:%d:%d", readFrom.FirstChild, readFrom.LastChild, readFrom.Jump, readFrom.Parent, readFrom.StartAt);
    return saveTo;
}

// Linux XP2 RVA 0x26ec6e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BehaviorTree::NodeDefinition & readFrom) {
    saveTo.reserve(saveTo.size() + 64);
    saveTo.append_sprintf("Def %d:%s %d shared, NodeData=", readFrom.NodeShape,
        GameCore::Definitions::GetNodeDefinitionDefinitions().At(static_cast<uint>(readFrom.NodeType))->GetNodeType(), readFrom.NumSharedData);
    saveTo << readFrom.Data.ToStringNodeData(readFrom.NodeType);
    return saveTo;
}
