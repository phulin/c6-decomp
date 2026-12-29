#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::AI::BehaviorTree {

struct ConcurrentNodeData {
    GameCore::AI::BehaviorTree::SharedData<int> MaxFailures;
    GameCore::AI::BehaviorTree::SharedData<const bool> ExitOnSuccess;
    int CurrentFailures;
    uint LastChildIndex;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct SequenceNodeData {
    GameCore::AI::BehaviorTree::SharedData<bool> Looping;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore { struct PlotCoord; }

#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI::BehaviorTree {

struct AddGoalTechData {
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, ::Types::LinearAlloc::Default<1, 0> > > GoalUnits;
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, ::Types::LinearAlloc::Default<1, 0> > > GoalBuildings;
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, ::Types::LinearAlloc::Default<1, 0> > > GoalImprovements;
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> GoalPlot;
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, ::Types::LinearAlloc::Default<1, 0> > > GoalTechs;
    GameCore::AI::BehaviorTree::SharedData<const bool> PassAll;
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, ::Types::LinearAlloc::Default<1, 0> > > GoalCivics;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> > > ContractIds;
    GameCore::AI::BehaviorTree::SharedData<const int> PresentValue;
    bool PresentValueAlreadyIncluded;
    GameCore::IDType TechContract;
    GameCore::TechTypes TechToResearch;
    GameCore::IDType CivicContract;
    GameCore::CivicTypes CivicToResearch;
    GameCore::PlayerTypes ContractOwner;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore { struct PlotCoord; }

namespace GameCore::AI::BehaviorTree {

struct ArcheologistDigData {
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> GoalPlot;
    GameCore::IDType ChosenUnit;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct ArcheologistDonateData {
    GameCore::IDType ChosenUnit;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct BarbarianRaidingScoreData {
    GameCore::AI::BehaviorTree::SharedData<const int> TribeNumber;
    GameCore::AI::BehaviorTree::SharedData<const int> NeededScore;
    GameCore::AI::BehaviorTree::SharedData<const bool> SignalAtStart;
    bool HasSignaled;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct BarbarianRecruitData {
    GameCore::AI::BehaviorTree::SharedData<const int> TribeNumber;
    GameCore::AI::BehaviorTree::SharedData<const int> NumMelee;
    GameCore::AI::BehaviorTree::SharedData<const int> NumRanged;
    GameCore::AI::BehaviorTree::SharedData<const int> NumSiege;
    GameCore::AI::BehaviorTree::SharedData<const int> NumSupport;
    GameCore::AI::BehaviorTree::SharedData<const bool> RaidingParty;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct BarbarianSpawnRateData {
    GameCore::AI::BehaviorTree::SharedData<const int> TribeNumber;
    GameCore::AI::BehaviorTree::SharedData<const int> NewRate;
    GameCore::AI::BehaviorTree::SharedData<const bool> RaidingForce;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore { struct PlotCoord; }

namespace GameCore::AI::BehaviorTree {

struct BuildImprovementData {
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> > > WorkerList;
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> ImprovementLocation;
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, ::Types::LinearAlloc::Default<1, 0> > > ImprovementList;
    GameCore::AI::BehaviorTree::SharedData<const bool> Release;
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> BuilderLocation;
    GameCore::IDType ChosenBuilder;
    GameCore::ImprovementTypes ChosenImprovement;
    bool Repairing;
};

} // namespace GameCore::AI::BehaviorTree

#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

namespace GameCore::AI::BehaviorTree {

struct BuildMilitaryImprovementData {
    GameCore::AI::BehaviorTree::SharedData<const bool> DefensiveBuilding;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > ImprovementName;
    uint SpecificWorker;
    GameCore::ImprovementTypes SpecificImprovement;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore { struct PlotCoord; }

namespace GameCore::AI::BehaviorTree {

struct BuildProductionData {
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> Location;
    GameCore::AI::BehaviorTree::SharedData<const bool> Release;
    GameCore::IDType ChosenBuilder;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore { struct PlotCoord; }

namespace GameCore::AI::BehaviorTree {

struct BuildFromCityData {
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, ::Types::LinearAlloc::Default<1, 0> > > DesiredUnits;
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, ::Types::LinearAlloc::Default<1, 0> > > DesiredBuildings;
    GameCore::AI::BehaviorTree::SharedData<const unsigned int> RequiredCity;
    GameCore::AI::BehaviorTree::SharedData<const bool> ReleaseUnitWhenBuilt;
    GameCore::AI::BehaviorTree::SharedData<int> ContractId;
    GameCore::AI::BehaviorTree::SharedData<int> ContractPriority;
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, ::Types::LinearAlloc::Default<1, 0> > > DesiredDistricts;
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> DesiredLocation;
    GameCore::AI::BehaviorTree::SharedData<const int> PresentValue;
    GameCore::IDType UnitContract;
    GameCore::IDType ChosenCity;
    bool MakeContract;
    GameCore::PlayerTypes ContractOwner;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct CancelContractData {
    GameCore::AI::BehaviorTree::SharedData<int> ContractId;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore { struct PlotCoord; }

namespace GameCore::AI::BehaviorTree {

struct CheckPlotData {
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> PlotToCheck;
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, ::Types::LinearAlloc::Default<1, 0> > > DistrictToCheck;
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, ::Types::LinearAlloc::Default<1, 0> > > BuildingsToCheck;
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, ::Types::LinearAlloc::Default<1, 0> > > ImprovementsToCheck;
    GameCore::AI::BehaviorTree::SharedData<bool> HarvestResource;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, ::Types::LinearAlloc::Default<1, 0> > > BuilderList;
    GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> PlotToMove;
    GameCore::UnitTypes BuilderType;
    GameCore::FeatureTypes BlockingFeature;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore { struct PlotCoord; }

namespace GameCore::AI::BehaviorTree {

struct ChooseCityData {
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, ::Types::LinearAlloc::Default<1, 0> > > BuildingList;
    GameCore::AI::BehaviorTree::SharedData<int> ChosenCityId;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, ::Types::LinearAlloc::Default<1, 0> > > NeededDistrict;
    GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> DistrictLocation;
    GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> WonderLocation;
    bool NoTech;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore { struct PlotCoord; }

namespace GameCore::AI::BehaviorTree {

struct ChooseImprovementData {
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, ::Types::LinearAlloc::Default<1, 0> > > ImprovementList;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, ::Types::LinearAlloc::Default<1, 0> > > BuilderList;
    GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> ImprovementLocation;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, ::Types::LinearAlloc::Default<1, 0> > > Improvement;
    GameCore::UnitTypes BuilderType;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct CityAttackUnitsData {
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > PreferredTag;
    uint TagHash;
    GameCore::UnitTypes AttackedUnit;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore { struct PlotCoord; }

namespace GameCore::AI::BehaviorTree {

struct CityBuildRailroadData {
    GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> NextPlot;
    GameCore::IDType OriginCity;
    GameCore::IDType DestinationCity;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore { struct PlotCoord; }

namespace GameCore::AI::BehaviorTree {

struct ClearPlotData {
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> > > BuilderUnit;
    GameCore::AI::BehaviorTree::SharedData<const bool> ReleaseWhenDone;
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> PlotToClear;
    GameCore::AI::BehaviorTree::SharedData<const bool> ResourceHarvesting;
    GameCore::IDType ChosenBuilder;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct ContractData {
    GameCore::AI::BehaviorTree::SharedData<int> Contract;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> > > MultiContracts;
    GameCore::AI::BehaviorTree::SharedData<const int> TurnsUntilRun;
    GameCore::AI::BehaviorTree::SharedData<const bool> BlockWhileRunning;
    GameCore::AI::BehaviorTree::SharedData<const int> TurnsRemaining;
    int TurnsRunning;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore { struct PlotCoord; }

namespace GameCore::AI::BehaviorTree {

struct DecodeTriggerData {
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, ::Types::LinearAlloc::Default<1, 0> > > OutputUnits;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, ::Types::LinearAlloc::Default<1, 0> > > OutputBuildings;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, ::Types::LinearAlloc::Default<1, 0> > > OutputImprovements;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, ::Types::LinearAlloc::Default<1, 0> > > OutputDistricts;
    GameCore::AI::BehaviorTree::SharedData<unsigned int> OutputCity;
    GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> OutputLocation;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, ::Types::LinearAlloc::Default<1, 0> > > OutputTech;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, ::Types::LinearAlloc::Default<1, 0> > > OutputCivic;
    GameCore::AI::BehaviorTree::SharedData<int> OutputPresentValue;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct DiplomacyData {
    GameCore::AI::BehaviorTree::SharedData<const bool> DesiresDenouncement;
    GameCore::AI::BehaviorTree::SharedData<const bool> HasDenounced;
    GameCore::AI::BehaviorTree::SharedData<const bool> DesiresWarDeclaration;
    GameCore::AI::BehaviorTree::SharedData<const bool> IsAtWar;
    GameCore::AI::BehaviorTree::SharedData<const int> PresentValue;
    GameCore::AI::BehaviorTree::SharedData<int> Contract;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct FindTargetsData {
    GameCore::AI::BehaviorTree::SharedData<const bool> NearestOwnedCity;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, ::Types::LinearAlloc::Default<1, 0> > > District;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, ::Types::LinearAlloc::Default<1, 0> > > Buildings;
    GameCore::AI::BehaviorTree::SharedData<int> ContractValue;
    int JobNumber;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore { struct PlotCoord; }

namespace GameCore::AI::BehaviorTree {

struct FindUnitsData {
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, ::Types::LinearAlloc::Default<1, 0> > > NeededUnits;
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> GoalLocation;
    GameCore::AI::BehaviorTree::SharedData<::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> > > LocatedUnits;
    GameCore::AI::BehaviorTree::SharedData<bool> UpgradeableUnits;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > UnitTypeName;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct GarrisonCityData {
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct HasGreatPersonData {
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > GreatPerson;
    GameCore::GreatPersonClassTypes GreatPersonClass;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct HasInquisitionData {
    GameCore::AI::BehaviorTree::SharedData<const int> Unused;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct HasPlayerAbilityData {
    GameCore::AI::BehaviorTree::SharedData<const bool> FailIfNone;
    GameCore::AI::BehaviorTree::SharedData<const bool> BuildersMakeWonders;
    GameCore::AI::BehaviorTree::SharedData<const bool> BuildersMakeDistricts;
    bool HasPassed;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct InDifficultyData {
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > LowEndDifficulty;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > HighEndDifficulty;
    GameCore::AI::BehaviorTree::SharedData<const bool> ApplyToOpponent;
    GameCore::AI::BehaviorTree::SharedData<const bool> FailIfOutside;
    GameCore::HandicapTypes LowDifficulty;
    GameCore::HandicapTypes HighDifficulty;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct IntervalData {
    GameCore::AI::BehaviorTree::SharedData<const int> IntervalDuration;
    int LastGoodUpdate;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct IsAtWarData {
    GameCore::AI::BehaviorTree::SharedData<int> MinimumNeeded;
    GameCore::AI::BehaviorTree::SharedData<bool> IncludeBarbarians;
    GameCore::AI::BehaviorTree::SharedData<const bool> WithOperationTarget;
    GameCore::AI::BehaviorTree::SharedData<const bool> SkipMinors;
    int CurrentWars;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct IsNearFalloutData {
    GameCore::AI::BehaviorTree::SharedData<int> Range;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct IsCityThreatenedData {
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct LaunchInquisitionData {
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> > > Units;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct LaunchNukesData {
    GameCore::AI::BehaviorTree::SharedData<const bool> TargetUnits;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct LockUnitsData {
    GameCore::AI::BehaviorTree::SharedData<const bool> Lock;
    GameCore::AI::BehaviorTree::SharedData<const bool> SendReadySignal;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct LuaScriptData {
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > FunctionName;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct MakeFormationData {
    GameCore::AI::BehaviorTree::SharedData<const bool> DestroyFormation;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > CombatUnitTag;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > CivilianUnitTag;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > SupportUnitTag;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > NavalUnitTag;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore { struct PlotCoord; }

namespace GameCore::AI::BehaviorTree {

struct MoveUnitData {
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> > > UnitList;
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> Location;
    GameCore::AI::BehaviorTree::SharedData<const bool> Release;
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowDanger;
    GameCore::AI::BehaviorTree::SharedData<const int> Range;
    GameCore::IDType ChosenUnit;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct NavalChooseTargetData {
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > DomainString;
    GameCore::AI::BehaviorTree::SharedData<const bool> FailIfNoTarget;
    GameCore::DomainTypes ActualDomain;
    bool FoundValidTarget;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct NotifyOwnerData {
    GameCore::AI::BehaviorTree::SharedData<const int> ExtraData;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct OperationAirAssaultData {
    GameCore::AI::BehaviorTree::SharedData<const int> ImprovementPriority;
    GameCore::AI::BehaviorTree::SharedData<const int> CombatDistrictPriority;
    GameCore::AI::BehaviorTree::SharedData<const int> PassiveDistrictPriority;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > AirBomberUnitType;
    GameCore::AI::BehaviorTree::SharedData<const int> PresentValue;
    int ContractId;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct OperationAttackUnitsData {
    GameCore::AI::BehaviorTree::SharedData<const bool> NearbyUnits;
    GameCore::AI::BehaviorTree::SharedData<const bool> LineOfMarch;
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowUnequalAttacks;
    GameCore::AI::BehaviorTree::SharedData<const bool> AlwaysRunning;
    GameCore::AI::BehaviorTree::SharedData<const bool> NearTarget;
    bool EnemiesNear;
};

} // namespace GameCore::AI::BehaviorTree

#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"

namespace GameCore::AI::BehaviorTree {

struct OperationChangeTargetData {
    GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> > StrengthWithBackup;
    GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> > StrengthForFailure;
    GameCore::AI::BehaviorTree::SharedData<const bool> FailOnInvalid;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > RequiredAiTag;
    GameCore::AI::BehaviorTree::SharedData<const bool> AlwaysSwap;
    bool Fighting;
    bool SwapTarget;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct OperationIsReadyData {
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct OperationMoveData {
    GameCore::AI::BehaviorTree::SharedData<const int> MovePosition;
    GameCore::AI::BehaviorTree::SharedData<const int> NearestUnit;
    GameCore::AI::BehaviorTree::SharedData<const bool> IgnoreNewRecruits;
    GameCore::AI::BehaviorTree::SharedData<const int> InterUnitDistance;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > LeaderUnitTag;
    GameCore::AI::BehaviorTree::SharedData<const bool> AlwaysRunning;
    GameCore::AI::BehaviorTree::SharedData<const bool> CanExplore;
    bool GoodPosition;
    int RequestId;
    int VerifyRequestId;
    GameCore::UnitAITypes LeaderAiType;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct OperationNavalEscortData {
    GameCore::AI::BehaviorTree::SharedData<const int> MovePosition;
    int EscortsNeeded;
    int EscortsRecruited;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct OperationPillageData {
    GameCore::AI::BehaviorTree::SharedData<const bool> PillageDistricts;
    GameCore::AI::BehaviorTree::SharedData<const bool> PillageImprovements;
    GameCore::AI::BehaviorTree::SharedData<const bool> GoodyHuts;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct OperationProtectUnitsData {
    GameCore::AI::BehaviorTree::SharedData<const int> ProtectPercent;
    GameCore::AI::BehaviorTree::SharedData<const int> ProtectOutsideRange;
    bool EndangeredUnits;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct ProtectUnitData {
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> > > UnitList;
    GameCore::AI::BehaviorTree::SharedData<const FixedPointT<8> > DamagePercentage;
    int NumUnitsToProtect;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore { struct PlotCoord; }

namespace GameCore::AI::BehaviorTree {

struct PurchasePlotData {
    GameCore::AI::BehaviorTree::SharedData<const int> ActualCity;
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> Position;
    GameCore::AI::BehaviorTree::SharedData<int> Contract;
    GameCore::IDType PlotContract;
    bool MakeContract;
    GameCore::PlayerTypes ContractOwner;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct RecruitUnitsData {
    GameCore::AI::BehaviorTree::SharedData<const bool> OperationInProgress;
    GameCore::AI::BehaviorTree::SharedData<int> UnitContract;
    GameCore::AI::BehaviorTree::SharedData<const int> AllowedRange;
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowCreation;
    GameCore::AI::BehaviorTree::SharedData<const int> RecruitValue;
    GameCore::AI::BehaviorTree::SharedData<const int> TimeLimit;
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowStealing;
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowLevying;
    int LastNumUnits;
    int CurNumUnits;
    bool RecruitedToReady;
    GameCore::UnitTypes UnitToMake;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore { struct PlotCoord; }

namespace GameCore::AI::BehaviorTree {

struct ReservePlotData {
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> PlotToCheck;
    GameCore::AI::BehaviorTree::SharedData<const int> ActualCity;
    GameCore::AI::BehaviorTree::SharedData<const int> ReservationValue;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > ReservationTag;
    GameCore::IDType CityId;
    int ReservedLoc;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct RunBehaviorTreeData {
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > BehaviorTreeName;
    GameCore::AI::BehaviorTree::SharedData<const ::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > BehaviorTreeDataTag;
    int ChildTree;
    bool Initialized;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct SettleActionData {
    GameCore::AI::BehaviorTree::SharedData<const ::Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, ::Types::LinearAlloc::Default<1, 0> > > SettlerUnit;
    GameCore::IDType ChosenSettler;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct SpyChooseMissionData {
    GameCore::AI::BehaviorTree::SharedData<int> SpyOperation;
    GameCore::AI::BehaviorTree::SharedData<const int> MinimumOdds;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct SpyDoOperationData {
    GameCore::AI::BehaviorTree::SharedData<const int> SpyOperation;
    GameCore::AI::BehaviorTree::SharedData<const bool> AllowGainSources;
    GameCore::AI::BehaviorTree::SharedData<const int> MinimumOdds;
    bool HasStartedOp;
    bool GainingSources;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore { struct PlotCoord; }

namespace GameCore::AI::BehaviorTree {

struct SpyMoveToCityData {
    GameCore::AI::BehaviorTree::SharedData<const GameCore::PlotCoord> CityLocation;
    GameCore::AI::BehaviorTree::SharedData<const bool> GoHome;
    int ReturnTurn;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct TurnLimitData {
    GameCore::AI::BehaviorTree::SharedData<const int> TurnLimit;
    GameCore::AI::BehaviorTree::SharedData<const bool> FailAtLimit;
    GameCore::AI::BehaviorTree::SharedData<const bool> TurnLimitIsMinimum;
    int NumTurns;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct UpgradeUnitsData {
    GameCore::AI::BehaviorTree::SharedData<const bool> CanDelete;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

struct UseGreatPersonData {
    GameCore::GreatPersonClassTypes GreatPersonClass;
};

} // namespace GameCore::AI::BehaviorTree
