#pragma once

#include "Libraries.hpp"

class AutoVariableString;
namespace GameCore::AI::BehaviorTree { class Blackboard; }
namespace GameCore::AI::BehaviorTree { class ConcurrentNode; }
namespace GameCore::AI::BehaviorTree { class OperationAttackUnits; }
namespace GameCore::AI::BehaviorTree { class OperationChangeTarget; }
namespace GameCore::AI::BehaviorTree { class OperationNavalEscort; }
namespace GameCore::AI::BehaviorTree { class OperationProtectUnits; }
namespace GameCore::AI::BehaviorTree { class SequenceNode; }
namespace Serialization { class IStream; }
namespace Serialization { class OStream; }

#include "GameCore/AI/BehaviorTree/AddGoalTechData.hpp"
#include "GameCore/AI/BehaviorTree/ArcheologistDigData.hpp"
#include "GameCore/AI/BehaviorTree/ArcheologistDonateData.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianRaidingScoreData.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianRecruitData.hpp"
#include "GameCore/AI/BehaviorTree/BarbarianSpawnRateData.hpp"
#include "GameCore/AI/BehaviorTree/BuildFromCityData.hpp"
#include "GameCore/AI/BehaviorTree/BuildImprovementData.hpp"
#include "GameCore/AI/BehaviorTree/BuildMilitaryImprovementData.hpp"
#include "GameCore/AI/BehaviorTree/BuildProductionData.hpp"
#include "GameCore/AI/BehaviorTree/CancelContractData.hpp"
#include "GameCore/AI/BehaviorTree/CheckPlotData.hpp"
#include "GameCore/AI/BehaviorTree/ChooseCityData.hpp"
#include "GameCore/AI/BehaviorTree/ChooseImprovementData.hpp"
#include "GameCore/AI/BehaviorTree/CityAttackUnitsData.hpp"
#include "GameCore/AI/BehaviorTree/CityBuildRailroadData.hpp"
#include "GameCore/AI/BehaviorTree/ClearPlotData.hpp"
#include "GameCore/AI/BehaviorTree/ConcurrentNodeData.hpp"
#include "GameCore/AI/BehaviorTree/ContractData.hpp"
#include "GameCore/AI/BehaviorTree/DecodeTriggerData.hpp"
#include "GameCore/AI/BehaviorTree/DiplomacyData.hpp"
#include "GameCore/AI/BehaviorTree/FindTargetsData.hpp"
#include "GameCore/AI/BehaviorTree/FindUnitsData.hpp"
#include "GameCore/AI/BehaviorTree/GarrisonCityData.hpp"
#include "GameCore/AI/BehaviorTree/GetterData.hpp"
#include "GameCore/AI/BehaviorTree/HasGreatPersonData.hpp"
#include "GameCore/AI/BehaviorTree/HasInquisitionData.hpp"
#include "GameCore/AI/BehaviorTree/HasPlayerAbilityData.hpp"
#include "GameCore/AI/BehaviorTree/InDifficultyData.hpp"
#include "GameCore/AI/BehaviorTree/IntervalData.hpp"
#include "GameCore/AI/BehaviorTree/IsAtWarData.hpp"
#include "GameCore/AI/BehaviorTree/IsCityThreatenedData.hpp"
#include "GameCore/AI/BehaviorTree/IsNearFalloutData.hpp"
#include "GameCore/AI/BehaviorTree/LaunchInquisitionData.hpp"
#include "GameCore/AI/BehaviorTree/LaunchNukesData.hpp"
#include "GameCore/AI/BehaviorTree/LockUnitsData.hpp"
#include "GameCore/AI/BehaviorTree/LuaScriptData.hpp"
#include "GameCore/AI/BehaviorTree/MakeFormationData.hpp"
#include "GameCore/AI/BehaviorTree/MoveUnitData.hpp"
#include "GameCore/AI/BehaviorTree/NODE_TYPE.hpp"
#include "GameCore/AI/BehaviorTree/NavalChooseTargetData.hpp"
#include "GameCore/AI/BehaviorTree/NotifyOwnerData.hpp"
#include "GameCore/AI/BehaviorTree/OperationAirAssaultData.hpp"
#include "GameCore/AI/BehaviorTree/OperationAttackUnitsData.hpp"
#include "GameCore/AI/BehaviorTree/OperationChangeTargetData.hpp"
#include "GameCore/AI/BehaviorTree/OperationIsReadyData.hpp"
#include "GameCore/AI/BehaviorTree/OperationMoveData.hpp"
#include "GameCore/AI/BehaviorTree/OperationNavalEscortData.hpp"
#include "GameCore/AI/BehaviorTree/OperationPillageData.hpp"
#include "GameCore/AI/BehaviorTree/OperationProtectUnitsData.hpp"
#include "GameCore/AI/BehaviorTree/ProtectUnitData.hpp"
#include "GameCore/AI/BehaviorTree/PurchasePlotData.hpp"
#include "GameCore/AI/BehaviorTree/RecruitUnitsData.hpp"
#include "GameCore/AI/BehaviorTree/ReservePlotData.hpp"
#include "GameCore/AI/BehaviorTree/RunBehaviorTreeData.hpp"
#include "GameCore/AI/BehaviorTree/SequenceNodeData.hpp"
#include "GameCore/AI/BehaviorTree/SettleActionData.hpp"
#include "GameCore/AI/BehaviorTree/SpyChooseMissionData.hpp"
#include "GameCore/AI/BehaviorTree/SpyDoOperationData.hpp"
#include "GameCore/AI/BehaviorTree/SpyMoveToCityData.hpp"
#include "GameCore/AI/BehaviorTree/TurnLimitData.hpp"
#include "GameCore/AI/BehaviorTree/UpgradeUnitsData.hpp"
#include "GameCore/AI/BehaviorTree/UseGreatPersonData.hpp"

namespace GameCore::AI::BehaviorTree {

union NodeData {
    GameCore::AI::BehaviorTree::AddGoalTechData AddGoalTech;
    GameCore::AI::BehaviorTree::ArcheologistDigData ArchaeologistDig;
    GameCore::AI::BehaviorTree::ArcheologistDonateData ArchaeologistDonate;
    GameCore::AI::BehaviorTree::BarbarianRaidingScoreData BarbarianRaiding;
    GameCore::AI::BehaviorTree::BarbarianRecruitData BarbarianRecruit;
    GameCore::AI::BehaviorTree::BarbarianSpawnRateData BarbarianSpawn;
    GameCore::AI::BehaviorTree::BuildFromCityData BuildFromCity;
    GameCore::AI::BehaviorTree::BuildImprovementData BuildImprovement;
    GameCore::AI::BehaviorTree::BuildMilitaryImprovementData BuildMilitaryImprovement;
    GameCore::AI::BehaviorTree::BuildProductionData BuildProduction;
    GameCore::AI::BehaviorTree::CancelContractData CancelContract;
    GameCore::AI::BehaviorTree::CheckPlotData CheckPlot;
    GameCore::AI::BehaviorTree::ChooseCityData ChooseCity;
    GameCore::AI::BehaviorTree::ChooseImprovementData ChooseImprovement;
    GameCore::AI::BehaviorTree::CityAttackUnitsData CityAttackUnits;
    GameCore::AI::BehaviorTree::CityBuildRailroadData CityBuildRailroad;
    GameCore::AI::BehaviorTree::ClearPlotData ClearPlot;
    GameCore::AI::BehaviorTree::ConcurrentNodeData ConcurrentNode;
    GameCore::AI::BehaviorTree::ContractData Contracts;
    GameCore::AI::BehaviorTree::DecodeTriggerData DecodeTrigger;
    GameCore::AI::BehaviorTree::DiplomacyData Diplomacy;
    GameCore::AI::BehaviorTree::FindTargetsData FindTargets;
    GameCore::AI::BehaviorTree::FindUnitsData FindUnits;
    GameCore::AI::BehaviorTree::GarrisonCityData GarrisonCity;
    GameCore::AI::BehaviorTree::HasGreatPersonData HasGreatPerson;
    GameCore::AI::BehaviorTree::HasInquisitionData HasInquisition;
    GameCore::AI::BehaviorTree::HasPlayerAbilityData HasPlayerAbility;
    GameCore::AI::BehaviorTree::InDifficultyData InDifficulty;
    GameCore::AI::BehaviorTree::IntervalData Interval;
    GameCore::AI::BehaviorTree::IsAtWarData IsAtWar;
    GameCore::AI::BehaviorTree::IsNearFalloutData IsNearFallout;
    GameCore::AI::BehaviorTree::IsCityThreatenedData IsCityThreatened;
    GameCore::AI::BehaviorTree::LaunchInquisitionData LaunchInquisition;
    GameCore::AI::BehaviorTree::LaunchNukesData LaunchNukes;
    GameCore::AI::BehaviorTree::LockUnitsData LockUnits;
    GameCore::AI::BehaviorTree::LuaScriptData LuaScript;
    GameCore::AI::BehaviorTree::MakeFormationData MakeFormation;
    GameCore::AI::BehaviorTree::MoveUnitData MoveUnit;
    GameCore::AI::BehaviorTree::NavalChooseTargetData NavalChooseTarget;
    GameCore::AI::BehaviorTree::NotifyOwnerData NotifyOwner;
    GameCore::AI::BehaviorTree::OperationAirAssaultData OperationAirAssault;
    GameCore::AI::BehaviorTree::OperationAttackUnitsData OperationAttackUnits;
    GameCore::AI::BehaviorTree::OperationChangeTargetData OperationChangeTarget;
    GameCore::AI::BehaviorTree::OperationIsReadyData OperationIsReady;
    GameCore::AI::BehaviorTree::OperationMoveData OperationMove;
    GameCore::AI::BehaviorTree::OperationNavalEscortData OperationNavalEscort;
    GameCore::AI::BehaviorTree::OperationPillageData OperationPillage;
    GameCore::AI::BehaviorTree::OperationProtectUnitsData OperationProtectUnits;
    GameCore::AI::BehaviorTree::ProtectUnitData ProtectUnit;
    GameCore::AI::BehaviorTree::PurchasePlotData PurchasePlot;
    GameCore::AI::BehaviorTree::RecruitUnitsData RecruitUnits;
    GameCore::AI::BehaviorTree::ReservePlotData ReservePlot;
    GameCore::AI::BehaviorTree::RunBehaviorTreeData RunBehaviorTree;
    GameCore::AI::BehaviorTree::SequenceNodeData SequenceNode;
    GameCore::AI::BehaviorTree::SettleActionData SettleAction;
    GameCore::AI::BehaviorTree::SpyChooseMissionData SpyChooseMission;
    GameCore::AI::BehaviorTree::SpyDoOperationData SpyDoOperation;
    GameCore::AI::BehaviorTree::SpyMoveToCityData SpyMoveToCity;
    GameCore::AI::BehaviorTree::TurnLimitData TurnLimit;
    GameCore::AI::BehaviorTree::UpgradeUnitsData UpgradeUnits;
    GameCore::AI::BehaviorTree::UseGreatPersonData UseGreatPerson;
    GameCore::AI::BehaviorTree::GetterData GetData;
    // XP2 declaration 0x26eb070
    void ReadNodeData(::Serialization::IStream & stream, GameCore::AI::BehaviorTree::NODE_TYPE node);
    // XP2 declaration 0x26e9ff0
    void WriteNodeData(::Serialization::OStream & stream, GameCore::AI::BehaviorTree::NODE_TYPE node) const;
    // XP2 declaration 0x26ec780
    AutoVariableString ToStringNodeData(GameCore::AI::BehaviorTree::NODE_TYPE node) const;
    // XP2 declaration 0x26ec930
    void SyncNodeData(GameCore::AI::BehaviorTree::NODE_TYPE node, GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26ed440
    void UninitializeData(GameCore::AI::BehaviorTree::NODE_TYPE node);
};

} // namespace GameCore::AI::BehaviorTree
