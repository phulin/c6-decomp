#pragma once

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::AddGoalTechData
namespace GameCore::AI::BehaviorTree {
struct AddGoalTechData {
public:
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > GoalUnits;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > GoalBuildings;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > GoalImprovements;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> GoalPlot;  // offset 0x30
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > GoalTechs;  // offset 0x40
    GameCore::AI::BehaviorTree::SharedData<const bool> PassAll;  // offset 0x50
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > GoalCivics;  // offset 0x60
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > ContractIds;  // offset 0x70
    GameCore::AI::BehaviorTree::SharedData<const int> PresentValue;  // offset 0x80
    bool PresentValueAlreadyIncluded;  // offset 0x90
    GameCore::IDType TechContract;  // offset 0x94
    GameCore::TechTypes TechToResearch;  // offset 0x98
    GameCore::IDType CivicContract;  // offset 0x9c
    GameCore::CivicTypes CivicToResearch;  // offset 0xa0
    GameCore::PlayerTypes ContractOwner;  // offset 0xa4
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ArcheologistDigData
namespace GameCore::AI::BehaviorTree {
struct ArcheologistDigData {
public:
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> GoalPlot;  // offset 0x0
    GameCore::IDType ChosenUnit;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ArcheologistDonateData
namespace GameCore::AI::BehaviorTree {
struct ArcheologistDonateData {
public:
    GameCore::IDType ChosenUnit;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BarbarianRaidingScoreData
namespace GameCore::AI::BehaviorTree {
struct BarbarianRaidingScoreData {
public:
    GameCore::AI::BehaviorTree::SharedData<const int> TribeNumber;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const int> NeededScore;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const bool> SignalAtStart;  // offset 0x20
    bool HasSignaled;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BarbarianRecruitData
namespace GameCore::AI::BehaviorTree {
struct BarbarianRecruitData {
public:
    GameCore::AI::BehaviorTree::SharedData<const int> TribeNumber;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const int> NumMelee;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const int> NumRanged;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const int> NumSiege;  // offset 0x30
    GameCore::AI::BehaviorTree::SharedData<const int> NumSupport;  // offset 0x40
    GameCore::AI::BehaviorTree::SharedData<const bool> RaidingParty;  // offset 0x50
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BarbarianSpawnRateData
namespace GameCore::AI::BehaviorTree {
struct BarbarianSpawnRateData {
public:
    GameCore::AI::BehaviorTree::SharedData<const int> TribeNumber;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const int> NewRate;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const bool> RaidingForce;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BuildFromCityData
namespace GameCore::AI::BehaviorTree {
struct BuildFromCityData {
public:
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > DesiredUnits;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > DesiredBuildings;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const unsigned int> RequiredCity;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const bool> ReleaseUnitWhenBuilt;  // offset 0x30
    GameCore::AI::BehaviorTree::SharedData<int> ContractId;  // offset 0x40
    GameCore::AI::BehaviorTree::SharedData<int> ContractPriority;  // offset 0x50
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > DesiredDistricts;  // offset 0x60
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> DesiredLocation;  // offset 0x70
    GameCore::AI::BehaviorTree::SharedData<const int> PresentValue;  // offset 0x80
    GameCore::IDType UnitContract;  // offset 0x90
    GameCore::IDType ChosenCity;  // offset 0x94
    bool MakeContract;  // offset 0x98
    GameCore::PlayerTypes ContractOwner;  // offset 0x9c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BuildImprovementData
namespace GameCore::AI::BehaviorTree {
struct BuildImprovementData {
public:
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > WorkerList;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> ImprovementLocation;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > ImprovementList;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const bool> Release;  // offset 0x30
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> BuilderLocation;  // offset 0x40
    GameCore::IDType ChosenBuilder;  // offset 0x50
    GameCore::ImprovementTypes ChosenImprovement;  // offset 0x54
    bool Repairing;  // offset 0x58
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BuildMilitaryImprovementData
namespace GameCore::AI::BehaviorTree {
struct BuildMilitaryImprovementData {
public:
    GameCore::AI::BehaviorTree::SharedData<const bool> DefensiveBuilding;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > ImprovementName;  // offset 0x10
    uint SpecificWorker;  // offset 0x20
    GameCore::ImprovementTypes SpecificImprovement;  // offset 0x24
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::BuildProductionData
namespace GameCore::AI::BehaviorTree {
struct BuildProductionData {
public:
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> Location;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const bool> Release;  // offset 0x10
    GameCore::IDType ChosenBuilder;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::CancelContractData
namespace GameCore::AI::BehaviorTree {
struct CancelContractData {
public:
    GameCore::AI::BehaviorTree::SharedData<int> ContractId;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::CheckPlotData
namespace GameCore::AI::BehaviorTree {
struct CheckPlotData {
public:
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> PlotToCheck;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > DistrictToCheck;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > BuildingsToCheck;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > ImprovementsToCheck;  // offset 0x30
    GameCore::AI::BehaviorTree::SharedData<bool> HarvestResource;  // offset 0x40
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > BuilderList;  // offset 0x50
    GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> PlotToMove;  // offset 0x60
    GameCore::UnitTypes BuilderType;  // offset 0x70
    GameCore::FeatureTypes BlockingFeature;  // offset 0x74
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ChooseCityData
namespace GameCore::AI::BehaviorTree {
struct ChooseCityData {
public:
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > BuildingList;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<int> ChosenCityId;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > NeededDistrict;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> DistrictLocation;  // offset 0x30
    GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> WonderLocation;  // offset 0x40
    bool NoTech;  // offset 0x50
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ChooseImprovementData
namespace GameCore::AI::BehaviorTree {
struct ChooseImprovementData {
public:
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > ImprovementList;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > BuilderList;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> ImprovementLocation;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > Improvement;  // offset 0x30
    GameCore::UnitTypes BuilderType;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::CityAttackUnitsData
namespace GameCore::AI::BehaviorTree {
struct CityAttackUnitsData {
public:
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > PreferredTag;  // offset 0x0
    uint TagHash;  // offset 0x10
    GameCore::UnitTypes AttackedUnit;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::CityBuildRailroadData
namespace GameCore::AI::BehaviorTree {
struct CityBuildRailroadData {
public:
    GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> NextPlot;  // offset 0x0
    GameCore::IDType OriginCity;  // offset 0x10
    GameCore::IDType DestinationCity;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ClearPlotData
namespace GameCore::AI::BehaviorTree {
struct ClearPlotData {
public:
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > BuilderUnit;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const bool> ReleaseWhenDone;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> PlotToClear;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const bool> ResourceHarvesting;  // offset 0x30
    GameCore::IDType ChosenBuilder;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ConcurrentNodeData
namespace GameCore::AI::BehaviorTree {
struct ConcurrentNodeData {
public:
    GameCore::AI::BehaviorTree::SharedData<int> MaxFailures;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const bool> ExitOnSuccess;  // offset 0x10
    int CurrentFailures;  // offset 0x20
    uint LastChildIndex;  // offset 0x24
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ContractData
namespace GameCore::AI::BehaviorTree {
struct ContractData {
public:
    GameCore::AI::BehaviorTree::SharedData<int> Contract;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > MultiContracts;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const int> TurnsUntilRun;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const bool> BlockWhileRunning;  // offset 0x30
    GameCore::AI::BehaviorTree::SharedData<const int> TurnsRemaining;  // offset 0x40
    int TurnsRunning;  // offset 0x50
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::DecodeTriggerData
namespace GameCore::AI::BehaviorTree {
struct DecodeTriggerData {
public:
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > OutputUnits;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > OutputBuildings;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1, 0> > > OutputImprovements;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > OutputDistricts;  // offset 0x30
    GameCore::AI::BehaviorTree::SharedData<unsigned int> OutputCity;  // offset 0x40
    GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> OutputLocation;  // offset 0x50
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1, 0> > > OutputTech;  // offset 0x60
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1, 0> > > OutputCivic;  // offset 0x70
    GameCore::AI::BehaviorTree::SharedData<int> OutputPresentValue;  // offset 0x80
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::DiplomacyData
namespace GameCore::AI::BehaviorTree {
struct DiplomacyData {
public:
    GameCore::AI::BehaviorTree::SharedData<const bool> DesiresDenouncement;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const bool> HasDenounced;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const bool> DesiresWarDeclaration;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const bool> IsAtWar;  // offset 0x30
    GameCore::AI::BehaviorTree::SharedData<const int> PresentValue;  // offset 0x40
    GameCore::AI::BehaviorTree::SharedData<int> Contract;  // offset 0x50
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::FindTargetsData
namespace GameCore::AI::BehaviorTree {
struct FindTargetsData {
public:
    GameCore::AI::BehaviorTree::SharedData<const bool> NearestOwnedCity;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1, 0> > > District;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1, 0> > > Buildings;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<int> ContractValue;  // offset 0x30
    int JobNumber;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::FindUnitsData
namespace GameCore::AI::BehaviorTree {
struct FindUnitsData {
public:
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1, 0> > > NeededUnits;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> GoalLocation;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > LocatedUnits;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<bool> UpgradeableUnits;  // offset 0x30
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > UnitTypeName;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::GarrisonCityData
namespace GameCore::AI::BehaviorTree {
struct GarrisonCityData {
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::HasGreatPersonData
namespace GameCore::AI::BehaviorTree {
struct HasGreatPersonData {
public:
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > GreatPerson;  // offset 0x0
    GameCore::GreatPersonClassTypes GreatPersonClass;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::HasInquisitionData
namespace GameCore::AI::BehaviorTree {
struct HasInquisitionData {
public:
    GameCore::AI::BehaviorTree::SharedData<const int> Unused;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::HasPlayerAbilityData
namespace GameCore::AI::BehaviorTree {
struct HasPlayerAbilityData {
public:
    GameCore::AI::BehaviorTree::SharedData<const bool> FailIfNone;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const bool> BuildersMakeWonders;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const bool> BuildersMakeDistricts;  // offset 0x20
    bool HasPassed;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::InDifficultyData
namespace GameCore::AI::BehaviorTree {
struct InDifficultyData {
public:
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > LowEndDifficulty;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > HighEndDifficulty;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const bool> ApplyToOpponent;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const bool> FailIfOutside;  // offset 0x30
    GameCore::HandicapTypes LowDifficulty;  // offset 0x40
    GameCore::HandicapTypes HighDifficulty;  // offset 0x44
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::IntervalData
namespace GameCore::AI::BehaviorTree {
struct IntervalData {
public:
    GameCore::AI::BehaviorTree::SharedData<const int> IntervalDuration;  // offset 0x0
    int LastGoodUpdate;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::IsAtWarData
namespace GameCore::AI::BehaviorTree {
struct IsAtWarData {
public:
    GameCore::AI::BehaviorTree::SharedData<int> MinimumNeeded;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<bool> IncludeBarbarians;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const bool> WithOperationTarget;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const bool> SkipMinors;  // offset 0x30
    int CurrentWars;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::IsCityThreatenedData
namespace GameCore::AI::BehaviorTree {
struct IsCityThreatenedData {
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::IsNearFalloutData
namespace GameCore::AI::BehaviorTree {
struct IsNearFalloutData {
public:
    GameCore::AI::BehaviorTree::SharedData<int> Range;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::LaunchInquisitionData
namespace GameCore::AI::BehaviorTree {
struct LaunchInquisitionData {
public:
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > Units;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::LaunchNukesData
namespace GameCore::AI::BehaviorTree {
struct LaunchNukesData {
public:
    GameCore::AI::BehaviorTree::SharedData<const bool> TargetUnits;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::LockUnitsData
namespace GameCore::AI::BehaviorTree {
struct LockUnitsData {
public:
    GameCore::AI::BehaviorTree::SharedData<const bool> Lock;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const bool> SendReadySignal;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::LuaScriptData
namespace GameCore::AI::BehaviorTree {
struct LuaScriptData {
public:
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > FunctionName;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::MakeFormationData
namespace GameCore::AI::BehaviorTree {
struct MakeFormationData {
public:
    GameCore::AI::BehaviorTree::SharedData<const bool> DestroyFormation;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > CombatUnitTag;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > CivilianUnitTag;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > SupportUnitTag;  // offset 0x30
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > NavalUnitTag;  // offset 0x40
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::MoveUnitData
namespace GameCore::AI::BehaviorTree {
struct MoveUnitData {
public:
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > UnitList;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> Location;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const bool> Release;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowDanger;  // offset 0x30
    GameCore::AI::BehaviorTree::SharedData<const int> Range;  // offset 0x40
    GameCore::IDType ChosenUnit;  // offset 0x50
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::NavalChooseTargetData
namespace GameCore::AI::BehaviorTree {
struct NavalChooseTargetData {
public:
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > DomainString;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const bool> FailIfNoTarget;  // offset 0x10
    GameCore::DomainTypes ActualDomain;  // offset 0x20
    bool FoundValidTarget;  // offset 0x24
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::NotifyOwnerData
namespace GameCore::AI::BehaviorTree {
struct NotifyOwnerData {
public:
    GameCore::AI::BehaviorTree::SharedData<const int> ExtraData;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationAirAssaultData
namespace GameCore::AI::BehaviorTree {
struct OperationAirAssaultData {
public:
    GameCore::AI::BehaviorTree::SharedData<const int> ImprovementPriority;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const int> CombatDistrictPriority;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const int> PassiveDistrictPriority;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > AirBomberUnitType;  // offset 0x30
    GameCore::AI::BehaviorTree::SharedData<const int> PresentValue;  // offset 0x40
    int ContractId;  // offset 0x50
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationAttackUnitsData
namespace GameCore::AI::BehaviorTree {
struct OperationAttackUnitsData {
public:
    GameCore::AI::BehaviorTree::SharedData<const bool> NearbyUnits;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const bool> LineOfMarch;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowUnequalAttacks;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const bool> AlwaysRunning;  // offset 0x30
    GameCore::AI::BehaviorTree::SharedData<const bool> NearTarget;  // offset 0x40
    bool EnemiesNear;  // offset 0x50
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationChangeTargetData
namespace GameCore::AI::BehaviorTree {
struct OperationChangeTargetData {
public:
    GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> > StrengthWithBackup;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> > StrengthForFailure;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const bool> FailOnInvalid;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > RequiredAiTag;  // offset 0x30
    GameCore::AI::BehaviorTree::SharedData<const bool> AlwaysSwap;  // offset 0x40
    bool Fighting;  // offset 0x50
    bool SwapTarget;  // offset 0x51
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationIsReadyData
namespace GameCore::AI::BehaviorTree {
struct OperationIsReadyData {
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationMoveData
namespace GameCore::AI::BehaviorTree {
struct OperationMoveData {
public:
    GameCore::AI::BehaviorTree::SharedData<const int> MovePosition;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const int> NearestUnit;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const bool> IgnoreNewRecruits;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const int> InterUnitDistance;  // offset 0x30
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > LeaderUnitTag;  // offset 0x40
    GameCore::AI::BehaviorTree::SharedData<const bool> AlwaysRunning;  // offset 0x50
    GameCore::AI::BehaviorTree::SharedData<const bool> CanExplore;  // offset 0x60
    bool GoodPosition;  // offset 0x70
    int RequestId;  // offset 0x74
    int VerifyRequestId;  // offset 0x78
    GameCore::UnitAITypes LeaderAiType;  // offset 0x7c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationNavalEscortData
namespace GameCore::AI::BehaviorTree {
struct OperationNavalEscortData {
public:
    GameCore::AI::BehaviorTree::SharedData<const int> MovePosition;  // offset 0x0
    int EscortsNeeded;  // offset 0x10
    int EscortsRecruited;  // offset 0x14
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationPillageData
namespace GameCore::AI::BehaviorTree {
struct OperationPillageData {
public:
    GameCore::AI::BehaviorTree::SharedData<const bool> PillageDistricts;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const bool> PillageImprovements;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const bool> GoodyHuts;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::OperationProtectUnitsData
namespace GameCore::AI::BehaviorTree {
struct OperationProtectUnitsData {
public:
    GameCore::AI::BehaviorTree::SharedData<const int> ProtectPercent;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const int> ProtectOutsideRange;  // offset 0x10
    bool EndangeredUnits;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ProtectUnitData
namespace GameCore::AI::BehaviorTree {
struct ProtectUnitData {
public:
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > UnitList;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> > DamagePercentage;  // offset 0x10
    int NumUnitsToProtect;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::PurchasePlotData
namespace GameCore::AI::BehaviorTree {
struct PurchasePlotData {
public:
    GameCore::AI::BehaviorTree::SharedData<const int> ActualCity;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> Position;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<int> Contract;  // offset 0x20
    GameCore::IDType PlotContract;  // offset 0x30
    bool MakeContract;  // offset 0x34
    GameCore::PlayerTypes ContractOwner;  // offset 0x38
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::RecruitUnitsData
namespace GameCore::AI::BehaviorTree {
struct RecruitUnitsData {
public:
    GameCore::AI::BehaviorTree::SharedData<const bool> OperationInProgress;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<int> UnitContract;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const int> AllowedRange;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowCreation;  // offset 0x30
    GameCore::AI::BehaviorTree::SharedData<const int> RecruitValue;  // offset 0x40
    GameCore::AI::BehaviorTree::SharedData<const int> TimeLimit;  // offset 0x50
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowStealing;  // offset 0x60
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowLevying;  // offset 0x70
    int LastNumUnits;  // offset 0x80
    int CurNumUnits;  // offset 0x84
    bool RecruitedToReady;  // offset 0x88
    GameCore::UnitTypes UnitToMake;  // offset 0x8c
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::ReservePlotData
namespace GameCore::AI::BehaviorTree {
struct ReservePlotData {
public:
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> PlotToCheck;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const int> ActualCity;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const int> ReservationValue;  // offset 0x20
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > ReservationTag;  // offset 0x30
    GameCore::IDType CityId;  // offset 0x40
    int ReservedLoc;  // offset 0x44
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::RunBehaviorTreeData
namespace GameCore::AI::BehaviorTree {
struct RunBehaviorTreeData {
public:
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > BehaviorTreeName;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const String::BasicT<String::BasicStringAlloc, ASCII> > BehaviorTreeDataTag;  // offset 0x10
    int ChildTree;  // offset 0x20
    bool Initialized;  // offset 0x24
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SequenceNodeData
namespace GameCore::AI::BehaviorTree {
struct SequenceNodeData {
public:
    GameCore::AI::BehaviorTree::SharedData<bool> Looping;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SettleActionData
namespace GameCore::AI::BehaviorTree {
struct SettleActionData {
public:
    GameCore::AI::BehaviorTree::SharedData<const Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1, 0> > > SettlerUnit;  // offset 0x0
    GameCore::IDType ChosenSettler;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SpyChooseMissionData
namespace GameCore::AI::BehaviorTree {
struct SpyChooseMissionData {
public:
    GameCore::AI::BehaviorTree::SharedData<int> SpyOperation;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const int> MinimumOdds;  // offset 0x10
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SpyDoOperationData
namespace GameCore::AI::BehaviorTree {
struct SpyDoOperationData {
public:
    GameCore::AI::BehaviorTree::SharedData<const int> SpyOperation;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowGainSources;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const int> MinimumOdds;  // offset 0x20
    bool HasStartedOp;  // offset 0x30
    bool GainingSources;  // offset 0x31
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::SpyMoveToCityData
namespace GameCore::AI::BehaviorTree {
struct SpyMoveToCityData {
public:
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> CityLocation;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const bool> GoHome;  // offset 0x10
    int ReturnTurn;  // offset 0x20
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::TurnLimitData
namespace GameCore::AI::BehaviorTree {
struct TurnLimitData {
public:
    GameCore::AI::BehaviorTree::SharedData<const int> TurnLimit;  // offset 0x0
    GameCore::AI::BehaviorTree::SharedData<const bool> FailAtLimit;  // offset 0x10
    GameCore::AI::BehaviorTree::SharedData<const bool> TurnLimitIsMinimum;  // offset 0x20
    int NumTurns;  // offset 0x30
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::UpgradeUnitsData
namespace GameCore::AI::BehaviorTree {
struct UpgradeUnitsData {
public:
    GameCore::AI::BehaviorTree::SharedData<const bool> CanDelete;  // offset 0x0
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::AI::BehaviorTree::UseGreatPersonData
namespace GameCore::AI::BehaviorTree {
struct UseGreatPersonData {
public:
    GameCore::GreatPersonClassTypes GreatPersonClass;  // offset 0x0
};
}
#endif // XP2 scaffold
