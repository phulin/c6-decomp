#pragma once

#include "c6/auto_variable_string.hpp"
#include "xp2/types.hpp"

namespace GameCore::AI::BehaviorTree {

class NodeData {
public:
    // XP2 declaration 0x26e9ff0
    void WriteNodeData(Serialization::OStream & stream, GameCore::AI::BehaviorTree::NODE_TYPE node) const;
    // XP2 declaration 0x26eb070
    void ReadNodeData(Serialization::IStream & stream, GameCore::AI::BehaviorTree::NODE_TYPE node);
    // XP2 declaration 0x26ec780
    // DWARF: AutoVariableString ToStringNodeData(GameCore::AI::BehaviorTree::NODE_TYPE node) const;
    AutoVariableString ToStringNodeData(GameCore::AI::BehaviorTree::NODE_TYPE node) const;
    // XP2 declaration 0x26ec930
    void SyncNodeData(GameCore::AI::BehaviorTree::NODE_TYPE node, GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26ed440
    void UninitializeData(GameCore::AI::BehaviorTree::NODE_TYPE node);
private:
    GameCore::AI::BehaviorTree::AddGoalTechData AddGoalTech;  // 0x0
    GameCore::AI::BehaviorTree::ArcheologistDigData ArchaeologistDig;  // 0x0
    GameCore::AI::BehaviorTree::ArcheologistDonateData ArchaeologistDonate;  // 0x0
    GameCore::AI::BehaviorTree::BarbarianRaidingScoreData BarbarianRaiding;  // 0x0
    GameCore::AI::BehaviorTree::BarbarianRecruitData BarbarianRecruit;  // 0x0
    GameCore::AI::BehaviorTree::BarbarianSpawnRateData BarbarianSpawn;  // 0x0
    GameCore::AI::BehaviorTree::BuildFromCityData BuildFromCity;  // 0x0
    GameCore::AI::BehaviorTree::BuildImprovementData BuildImprovement;  // 0x0
    GameCore::AI::BehaviorTree::BuildMilitaryImprovementData BuildMilitaryImprovement;  // 0x0
    GameCore::AI::BehaviorTree::BuildProductionData BuildProduction;  // 0x0
    GameCore::AI::BehaviorTree::CancelContractData CancelContract;  // 0x0
    GameCore::AI::BehaviorTree::CheckPlotData CheckPlot;  // 0x0
    GameCore::AI::BehaviorTree::ChooseCityData ChooseCity;  // 0x0
    GameCore::AI::BehaviorTree::ChooseImprovementData ChooseImprovement;  // 0x0
    GameCore::AI::BehaviorTree::CityAttackUnitsData CityAttackUnits;  // 0x0
    GameCore::AI::BehaviorTree::CityBuildRailroadData CityBuildRailroad;  // 0x0
    GameCore::AI::BehaviorTree::ClearPlotData ClearPlot;  // 0x0
    GameCore::AI::BehaviorTree::ConcurrentNodeData ConcurrentNode;  // 0x0
    GameCore::AI::BehaviorTree::ContractData Contracts;  // 0x0
    GameCore::AI::BehaviorTree::DecodeTriggerData DecodeTrigger;  // 0x0
    GameCore::AI::BehaviorTree::DiplomacyData Diplomacy;  // 0x0
    GameCore::AI::BehaviorTree::FindTargetsData FindTargets;  // 0x0
    GameCore::AI::BehaviorTree::FindUnitsData FindUnits;  // 0x0
    GameCore::AI::BehaviorTree::GarrisonCityData GarrisonCity;  // 0x0
    GameCore::AI::BehaviorTree::HasGreatPersonData HasGreatPerson;  // 0x0
    GameCore::AI::BehaviorTree::HasInquisitionData HasInquisition;  // 0x0
    GameCore::AI::BehaviorTree::HasPlayerAbilityData HasPlayerAbility;  // 0x0
    GameCore::AI::BehaviorTree::InDifficultyData InDifficulty;  // 0x0
    GameCore::AI::BehaviorTree::IntervalData Interval;  // 0x0
    GameCore::AI::BehaviorTree::IsAtWarData IsAtWar;  // 0x0
    GameCore::AI::BehaviorTree::IsNearFalloutData IsNearFallout;  // 0x0
    GameCore::AI::BehaviorTree::IsCityThreatenedData IsCityThreatened;  // 0x0
    GameCore::AI::BehaviorTree::LaunchInquisitionData LaunchInquisition;  // 0x0
    GameCore::AI::BehaviorTree::LaunchNukesData LaunchNukes;  // 0x0
    GameCore::AI::BehaviorTree::LockUnitsData LockUnits;  // 0x0
    GameCore::AI::BehaviorTree::LuaScriptData LuaScript;  // 0x0
    GameCore::AI::BehaviorTree::MakeFormationData MakeFormation;  // 0x0
    GameCore::AI::BehaviorTree::MoveUnitData MoveUnit;  // 0x0
    GameCore::AI::BehaviorTree::NavalChooseTargetData NavalChooseTarget;  // 0x0
    GameCore::AI::BehaviorTree::NotifyOwnerData NotifyOwner;  // 0x0
    GameCore::AI::BehaviorTree::OperationAirAssaultData OperationAirAssault;  // 0x0
    GameCore::AI::BehaviorTree::OperationAttackUnitsData OperationAttackUnits;  // 0x0
    GameCore::AI::BehaviorTree::OperationChangeTargetData OperationChangeTarget;  // 0x0
    GameCore::AI::BehaviorTree::OperationIsReadyData OperationIsReady;  // 0x0
    GameCore::AI::BehaviorTree::OperationMoveData OperationMove;  // 0x0
    GameCore::AI::BehaviorTree::OperationNavalEscortData OperationNavalEscort;  // 0x0
    GameCore::AI::BehaviorTree::OperationPillageData OperationPillage;  // 0x0
    GameCore::AI::BehaviorTree::OperationProtectUnitsData OperationProtectUnits;  // 0x0
    GameCore::AI::BehaviorTree::ProtectUnitData ProtectUnit;  // 0x0
    GameCore::AI::BehaviorTree::PurchasePlotData PurchasePlot;  // 0x0
    GameCore::AI::BehaviorTree::RecruitUnitsData RecruitUnits;  // 0x0
    GameCore::AI::BehaviorTree::ReservePlotData ReservePlot;  // 0x0
    GameCore::AI::BehaviorTree::RunBehaviorTreeData RunBehaviorTree;  // 0x0
    GameCore::AI::BehaviorTree::SequenceNodeData SequenceNode;  // 0x0
    GameCore::AI::BehaviorTree::SettleActionData SettleAction;  // 0x0
    GameCore::AI::BehaviorTree::SpyChooseMissionData SpyChooseMission;  // 0x0
    GameCore::AI::BehaviorTree::SpyDoOperationData SpyDoOperation;  // 0x0
    GameCore::AI::BehaviorTree::SpyMoveToCityData SpyMoveToCity;  // 0x0
    GameCore::AI::BehaviorTree::TurnLimitData TurnLimit;  // 0x0
    GameCore::AI::BehaviorTree::UpgradeUnitsData UpgradeUnits;  // 0x0
    GameCore::AI::BehaviorTree::UseGreatPersonData UseGreatPerson;  // 0x0
    GameCore::AI::BehaviorTree::GetterData GetData;  // 0x0
};

} // namespace GameCore::AI::BehaviorTree
