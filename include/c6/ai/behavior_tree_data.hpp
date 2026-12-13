#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::DecisionState
namespace GameCore::AI::BehaviorTree {
struct DecisionState {
public:
    unsigned int Parent;  // offset 0x0
    unsigned int Jump;  // offset 0x4
    unsigned int FirstChild;  // offset 0x8
    unsigned int LastChild;  // offset 0xc
    unsigned int StartAt;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::GetterData
namespace GameCore::AI::BehaviorTree {
struct GetterData {
public:
    static const int MAX_TREE_DATA = 9;
    GameCore::AI::BehaviorTree::SharedData<void *> Get[9];  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::NodeData
namespace GameCore::AI::BehaviorTree {
union NodeData {
public:
    GameCore::AI::BehaviorTree::AddGoalTechData AddGoalTech;  // offset 0x0
    GameCore::AI::BehaviorTree::ArcheologistDigData ArchaeologistDig;  // offset 0x0
    GameCore::AI::BehaviorTree::ArcheologistDonateData ArchaeologistDonate;  // offset 0x0
    GameCore::AI::BehaviorTree::BarbarianRaidingScoreData BarbarianRaiding;  // offset 0x0
    GameCore::AI::BehaviorTree::BarbarianRecruitData BarbarianRecruit;  // offset 0x0
    GameCore::AI::BehaviorTree::BarbarianSpawnRateData BarbarianSpawn;  // offset 0x0
    GameCore::AI::BehaviorTree::BuildFromCityData BuildFromCity;  // offset 0x0
    GameCore::AI::BehaviorTree::BuildImprovementData BuildImprovement;  // offset 0x0
    GameCore::AI::BehaviorTree::BuildMilitaryImprovementData BuildMilitaryImprovement;  // offset 0x0
    GameCore::AI::BehaviorTree::BuildProductionData BuildProduction;  // offset 0x0
    GameCore::AI::BehaviorTree::CancelContractData CancelContract;  // offset 0x0
    GameCore::AI::BehaviorTree::CheckPlotData CheckPlot;  // offset 0x0
    GameCore::AI::BehaviorTree::ChooseCityData ChooseCity;  // offset 0x0
    GameCore::AI::BehaviorTree::ChooseImprovementData ChooseImprovement;  // offset 0x0
    GameCore::AI::BehaviorTree::CityAttackUnitsData CityAttackUnits;  // offset 0x0
    GameCore::AI::BehaviorTree::CityBuildRailroadData CityBuildRailroad;  // offset 0x0
    GameCore::AI::BehaviorTree::ClearPlotData ClearPlot;  // offset 0x0
    GameCore::AI::BehaviorTree::ConcurrentNodeData ConcurrentNode;  // offset 0x0
    GameCore::AI::BehaviorTree::ContractData Contracts;  // offset 0x0
    GameCore::AI::BehaviorTree::DecodeTriggerData DecodeTrigger;  // offset 0x0
    GameCore::AI::BehaviorTree::DiplomacyData Diplomacy;  // offset 0x0
    GameCore::AI::BehaviorTree::FindTargetsData FindTargets;  // offset 0x0
    GameCore::AI::BehaviorTree::FindUnitsData FindUnits;  // offset 0x0
    GameCore::AI::BehaviorTree::GarrisonCityData GarrisonCity;  // offset 0x0
    GameCore::AI::BehaviorTree::HasGreatPersonData HasGreatPerson;  // offset 0x0
    GameCore::AI::BehaviorTree::HasInquisitionData HasInquisition;  // offset 0x0
    GameCore::AI::BehaviorTree::HasPlayerAbilityData HasPlayerAbility;  // offset 0x0
    GameCore::AI::BehaviorTree::InDifficultyData InDifficulty;  // offset 0x0
    GameCore::AI::BehaviorTree::IntervalData Interval;  // offset 0x0
    GameCore::AI::BehaviorTree::IsAtWarData IsAtWar;  // offset 0x0
    GameCore::AI::BehaviorTree::IsNearFalloutData IsNearFallout;  // offset 0x0
    GameCore::AI::BehaviorTree::IsCityThreatenedData IsCityThreatened;  // offset 0x0
    GameCore::AI::BehaviorTree::LaunchInquisitionData LaunchInquisition;  // offset 0x0
    GameCore::AI::BehaviorTree::LaunchNukesData LaunchNukes;  // offset 0x0
    GameCore::AI::BehaviorTree::LockUnitsData LockUnits;  // offset 0x0
    GameCore::AI::BehaviorTree::LuaScriptData LuaScript;  // offset 0x0
    GameCore::AI::BehaviorTree::MakeFormationData MakeFormation;  // offset 0x0
    GameCore::AI::BehaviorTree::MoveUnitData MoveUnit;  // offset 0x0
    GameCore::AI::BehaviorTree::NavalChooseTargetData NavalChooseTarget;  // offset 0x0
    GameCore::AI::BehaviorTree::NotifyOwnerData NotifyOwner;  // offset 0x0
    GameCore::AI::BehaviorTree::OperationAirAssaultData OperationAirAssault;  // offset 0x0
    GameCore::AI::BehaviorTree::OperationAttackUnitsData OperationAttackUnits;  // offset 0x0
    GameCore::AI::BehaviorTree::OperationChangeTargetData OperationChangeTarget;  // offset 0x0
    GameCore::AI::BehaviorTree::OperationIsReadyData OperationIsReady;  // offset 0x0
    GameCore::AI::BehaviorTree::OperationMoveData OperationMove;  // offset 0x0
    GameCore::AI::BehaviorTree::OperationNavalEscortData OperationNavalEscort;  // offset 0x0
    GameCore::AI::BehaviorTree::OperationPillageData OperationPillage;  // offset 0x0
    GameCore::AI::BehaviorTree::OperationProtectUnitsData OperationProtectUnits;  // offset 0x0
    GameCore::AI::BehaviorTree::ProtectUnitData ProtectUnit;  // offset 0x0
    GameCore::AI::BehaviorTree::PurchasePlotData PurchasePlot;  // offset 0x0
    GameCore::AI::BehaviorTree::RecruitUnitsData RecruitUnits;  // offset 0x0
    GameCore::AI::BehaviorTree::ReservePlotData ReservePlot;  // offset 0x0
    GameCore::AI::BehaviorTree::RunBehaviorTreeData RunBehaviorTree;  // offset 0x0
    GameCore::AI::BehaviorTree::SequenceNodeData SequenceNode;  // offset 0x0
    GameCore::AI::BehaviorTree::SettleActionData SettleAction;  // offset 0x0
    GameCore::AI::BehaviorTree::SpyChooseMissionData SpyChooseMission;  // offset 0x0
    GameCore::AI::BehaviorTree::SpyDoOperationData SpyDoOperation;  // offset 0x0
    GameCore::AI::BehaviorTree::SpyMoveToCityData SpyMoveToCity;  // offset 0x0
    GameCore::AI::BehaviorTree::TurnLimitData TurnLimit;  // offset 0x0
    GameCore::AI::BehaviorTree::UpgradeUnitsData UpgradeUnits;  // offset 0x0
    GameCore::AI::BehaviorTree::UseGreatPersonData UseGreatPerson;  // offset 0x0
    GameCore::AI::BehaviorTree::GetterData GetData;  // offset 0x0
    // XP2 declaration 0x26eb070
    void ReadNodeData(Serialization::IStream & stream, GameCore::AI::BehaviorTree::NODE_TYPE node);
    // XP2 declaration 0x26e9ff0
    void WriteNodeData(Serialization::OStream & stream, GameCore::AI::BehaviorTree::NODE_TYPE node) const;
    // XP2 declaration 0x26ec780
    AutoVariableString ToStringNodeData(GameCore::AI::BehaviorTree::NODE_TYPE node) const;
    // XP2 declaration 0x26ec930
    void SyncNodeData(GameCore::AI::BehaviorTree::NODE_TYPE node, GameCore::AI::BehaviorTree::Blackboard & blackboard);
    // XP2 declaration 0x26ed440
    void UninitializeData(GameCore::AI::BehaviorTree::NODE_TYPE node);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::NodeDefinition
namespace GameCore::AI::BehaviorTree {
struct NodeDefinition {
public:
    GameCore::AI::BehaviorTree::NODE_SHAPE NodeShape;  // offset 0x0
    GameCore::AI::BehaviorTree::NODE_TYPE NodeType;  // offset 0x4
    GameCore::AI::BehaviorTree::NodeData Data;  // offset 0x8
    uint NumSharedData;  // offset 0xb0
    // XP2 declaration 0x26e2380
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > & Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > >(unsigned int i);
    // XP2 declaration 0x26e2460
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > & Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > >(unsigned int i);
    // XP2 declaration 0x26e2540
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > & Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > >(unsigned int i);
    // XP2 declaration 0x26e2620
    GameCore::AI::BehaviorTree::SharedData<int> & Get<int>(unsigned int i);
    // XP2 declaration 0x26e2700
    GameCore::AI::BehaviorTree::SharedData<bool> & Get<bool>(unsigned int i);
    // XP2 declaration 0x26e27e0
    GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> & Get<GameCore::PlotCoord>(unsigned int i);
    // XP2 declaration 0x26e28c0
    GameCore::AI::BehaviorTree::SharedData<String::BasicT<String::BasicStringAlloc, ASCII> > & Get<String::BasicT<String::BasicStringAlloc, ASCII> >(unsigned int i);
    // XP2 declaration 0x26e29a0
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > & Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > >(unsigned int i);
    // XP2 declaration 0x26e2a80
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > & Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > >(unsigned int i);
    // XP2 declaration 0x26e2b60
    GameCore::AI::BehaviorTree::SharedData<FixedPointT<8> > & Get<FixedPointT<8> >(unsigned int i);
    // XP2 declaration 0x26e2c40
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > & Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > >(unsigned int i);
    // XP2 declaration 0x26e2d20
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > & Get<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > >(unsigned int i);
};
}
#endif // XP2 scaffold
