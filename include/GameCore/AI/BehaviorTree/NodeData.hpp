#pragma once

#include "AutoVariableString.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.hpp"
#include <variant>

#include "XP2/Types.hpp"

namespace GameCore::AI::BehaviorTree {

enum class ACTION_STATE : int { BT_READY, BT_SUCCESS, BT_RUNNING, BT_FAILURE, BT_ERROR, BT_DEFERRED, BT_NUM };
enum class NODE_SHAPE : int { NS_PARENT, NS_LEAF, NS_DECISION, NS_DECORATOR, NS_SUBTREE };

// The image resolves NT_* from the loaded definitions. These dense indices
// are local to configured trees, never database row IDs or save values.
enum class NODE_TYPE : int {
    NT_INVALID_NODE = -1, NT_CONCURRENT, NT_PRIORITY, NT_SEQUENCE, NT_DIFFICULTY_DECORATOR,
    NT_NOT, NT_INTERVAL_DECORATOR, NT_TURNLIMIT_DECORATOR, NT_UPGRADE_UNITS, NT_NOTIFY_OWNER, NT_BARBARIAN_RAID,
    NT_BARBARIAN_RECRUIT, NT_BARBARIAN_SPAWN, NT_BUILD_FROM_CITY, NT_FINDUNIT,
    NT_OPERATION_IS_READY, NT_OPERATION_CHANGE_TARGET, NT_FIND_TARGETS, NT_MAKE_FORMATION, NT_MOVEUNIT,
    NT_DECODE_TRIGGER, NT_PROTECT_UNIT, NT_OPERATION_MOVE, NT_OPERATION_CITY_ATTACK, NT_OPERATION_MOVE_ATTACK,
    NT_OPERATION_PROTECT, NT_OPERATION_PILLAGE, NT_OPERATION_SIEGE_CITY, NT_RECRUIT_UNITS, NT_CITY_THREATENED,
    NT_CONTRACT_DECORATOR, NT_OPERATION_ATTACK, NT_NAVAL_CHOOSE_TARGET, NT_NAVAL_PATROL, NT_NAVAL_PILLAGE,
    NT_LOCK_UNITS, NT_IS_AT_WAR, NT_RESERVE_PLOT, NT_PURCHASE_PLOT, NT_CANCEL_CONTRACT,
    NT_PLAYER_ABILITY_DECORATOR, NT_ADDGOALTECH, NT_BUILDIMPROVEMENT, NT_BUILDPRODUCTION,
    NT_CHECK_PLOT, NT_CLEAR_PLOT, NT_CITY_ATTACK_UNITS,
    NT_CITY_CAN_ALPHA, NT_OPERATION_GARRISON_CITY,
    NT_SPY_CHOOSE_MISSION, NT_SPY_DO_OPERATION, NT_SPY_MOVE_TO_CITY,
    NT_ARCHAEOLOGIST_DIG, NT_ARCHAEOLOGIST_DONATE, NT_CITY_BUILD_RAILROAD, NT_OPERATION_AIR_ATTACK,
    NT_OPERATION_NAVAL_ESCORT, NT_DIPLOMACY, NT_CHOOSE_CITY, NT_BUILDMILITARYIMPROVEMENT, NT_HAS_GREAT_PERSON,
    NT_USE_GREAT_PERSON, NT_WILL_USE_NUKES, NT_OPERATION_LAUNCH_NUKES, NT_SETTLE_ACTION, NT_HAS_VALID_TARGET,
    NT_RUNTREE, NT_CHOOSE_IMPROVEMENT, NT_HAS_INQUISITION, NT_LAUNCH_INQUISITION,
    NT_IS_NEAR_FALLOUT, NT_LUA_SCRIPT, NT_OPERATION_MILITARY_FORMATION, NT_USE_SCRIPTED_COMMAND,
    Count
};

struct RunBehaviorTreeData {
    SharedData<const String::Basic> BehaviorTreeName, BehaviorTreeDataTag;
    int ChildTree{};
    bool Initialized{};
};
struct ChooseImprovementData {
    SharedData<const PriorityList<ImprovementTypes>> ImprovementList;
    SharedData<PriorityList<UnitTypes>> BuilderList;
    SharedData<PlotCoord> ImprovementLocation;
    SharedData<PriorityList<ImprovementTypes>> Improvement;
    UnitTypes BuilderType{};
};
struct HasInquisitionData { SharedData<const int> Unused; };
struct LaunchInquisitionData { SharedData<const PriorityList<unsigned>> Units; };
struct IsNearFalloutData { SharedData<int> Range; };
struct LuaScriptData { SharedData<const String::Basic> FunctionName; };

struct ArcheologistDigData {
    SharedData<const PlotCoord> GoalPlot;
    IDType ChosenUnit{};
};
struct ArcheologistDonateData {
    IDType ChosenUnit{};
};
struct CityBuildRailroadData {
    SharedData<PlotCoord> NextPlot;
    IDType OriginCity{};
    IDType DestinationCity{};
};
struct OperationAirAssaultData {
    SharedData<const int> ImprovementPriority;
    SharedData<const int> CombatDistrictPriority;
    SharedData<const int> PassiveDistrictPriority;
    SharedData<const String::Basic> AirBomberUnitType;
    SharedData<const int> PresentValue;
    int ContractId{};
};
struct OperationNavalEscortData {
    SharedData<const int> MovePosition;
    int EscortsNeeded{};
    int EscortsRecruited{};
};
struct DiplomacyData {
    SharedData<const bool> DesiresDenouncement;
    SharedData<const bool> HasDenounced;
    SharedData<const bool> DesiresWarDeclaration;
    SharedData<const bool> IsAtWar;
    SharedData<const int> PresentValue;
    SharedData<int> Contract;
};
struct ChooseCityData {
    SharedData<const PriorityList<BuildingTypes>> BuildingList;
    SharedData<int> ChosenCityId;
    SharedData<PriorityList<DistrictTypes>> NeededDistrict;
    SharedData<PlotCoord> DistrictLocation;
    SharedData<PlotCoord> WonderLocation;
    bool NoTech{};
};
struct BuildMilitaryImprovementData {
    SharedData<const bool> DefensiveBuilding;
    SharedData<const String::Basic> ImprovementName;
    unsigned SpecificWorker{};
    ImprovementTypes SpecificImprovement{};
};
struct HasGreatPersonData {
    SharedData<const String::Basic> GreatPerson;
    GreatPersonClassTypes GreatPersonClass{};
};
struct UseGreatPersonData {
    GreatPersonClassTypes GreatPersonClass{};
};
struct LaunchNukesData {
    SharedData<const bool> TargetUnits;
};
struct SettleActionData {
    SharedData<const PriorityList<unsigned int>> SettlerUnit;
    IDType ChosenSettler{};
};
struct SpyChooseMissionData {
    SharedData<int> SpyOperation;
    SharedData<const int> MinimumOdds;
};
struct SpyDoOperationData {
    SharedData<const int> SpyOperation;
    SharedData<const bool> AllowGainSources;
    SharedData<const int> MinimumOdds;
    bool HasStartedOp{}, GainingSources{};
};
struct SpyMoveToCityData {
    SharedData<const PlotCoord> CityLocation;
    SharedData<const bool> GoHome;
    int ReturnTurn{};
};
struct AddGoalTechData {
    SharedData<const PriorityList<UnitTypes>> GoalUnits;
    SharedData<const PriorityList<BuildingTypes>> GoalBuildings;
    SharedData<const PriorityList<ImprovementTypes>> GoalImprovements;
    SharedData<const PlotCoord> GoalPlot;
    SharedData<const PriorityList<TechTypes>> GoalTechs;
    SharedData<const bool> PassAll;
    SharedData<const PriorityList<CivicTypes>> GoalCivics;
    SharedData<PriorityList<unsigned>> ContractIds;
    SharedData<const int> PresentValue;
    bool PresentValueAlreadyIncluded{};
    IDType TechContract{};
    TechTypes TechToResearch{};
    IDType CivicContract{};
    CivicTypes CivicToResearch{};
    PlayerTypes ContractOwner{};
};
struct BuildImprovementData {
    SharedData<const PriorityList<unsigned>> WorkerList;
    SharedData<const PlotCoord> ImprovementLocation;
    SharedData<const PriorityList<ImprovementTypes>> ImprovementList;
    SharedData<const bool> Release;
    SharedData<const PlotCoord> BuilderLocation;
    IDType ChosenBuilder{};
    ImprovementTypes ChosenImprovement{};
    bool Repairing{};
};
struct BuildProductionData {
    SharedData<const PlotCoord> Location;
    SharedData<const bool> Release;
    IDType ChosenBuilder{};
};
struct CheckPlotData {
    SharedData<const PlotCoord> PlotToCheck;
    SharedData<const PriorityList<DistrictTypes>> DistrictToCheck;
    SharedData<const PriorityList<BuildingTypes>> BuildingsToCheck;
    SharedData<const PriorityList<ImprovementTypes>> ImprovementsToCheck;
    SharedData<bool> HarvestResource;
    SharedData<PriorityList<UnitTypes>> BuilderList;
    SharedData<PlotCoord> PlotToMove;
    UnitTypes BuilderType{};
    FeatureTypes BlockingFeature{};
};
struct CityAttackUnitsData {
    SharedData<const String::Basic> PreferredTag;
    unsigned TagHash{};
    UnitTypes AttackedUnit{};
};
struct ClearPlotData {
    SharedData<const PriorityList<unsigned>> BuilderUnit;
    SharedData<const bool> ReleaseWhenDone;
    SharedData<const PlotCoord> PlotToClear;
    SharedData<const bool> ResourceHarvesting;
    IDType ChosenBuilder{};
};
struct LockUnitsData {
    SharedData<const bool> Lock, SendReadySignal;
};
struct PurchasePlotData {
    SharedData<const int> ActualCity;
    SharedData<const PlotCoord> Position;
    SharedData<int> Contract;
    IDType PlotContract{};
    bool MakeContract{};
    PlayerTypes ContractOwner{-1};
};
struct CancelContractData { SharedData<int> ContractId; };
struct HasPlayerAbilityData {
    SharedData<const bool> FailIfNone, BuildersMakeWonders, BuildersMakeDistricts;
    bool HasPassed{};
};
struct ReservePlotData {
    SharedData<const PlotCoord> PlotToCheck;
    SharedData<const int> ActualCity, ReservationValue;
    SharedData<const String::Basic> ReservationTag;
    IDType CityId{};
    int ReservedLoc{};
};
struct IsAtWarData {
    SharedData<int> MinimumNeeded;
    SharedData<bool> IncludeBarbarians;
    SharedData<const bool> WithOperationTarget, SkipMinors;
    int CurrentWars{};
};
struct DecisionState {
    unsigned Parent{}, Jump{}, FirstChild{}, LastChild{}, StartAt{};
};
struct ContractData {
    SharedData<int> Contract;
    SharedData<PriorityList<unsigned>> MultiContracts;
    SharedData<const int> TurnsUntilRun;
    SharedData<const bool> BlockWhileRunning;
    SharedData<const int> TurnsRemaining;
    int TurnsRunning{};
};
struct DecodeTriggerData {
    SharedData<PriorityList<UnitTypes>> OutputUnits;
    SharedData<PriorityList<BuildingTypes>> OutputBuildings;
    SharedData<PriorityList<ImprovementTypes>> OutputImprovements;
    SharedData<PriorityList<DistrictTypes>> OutputDistricts;
    SharedData<unsigned> OutputCity;
    SharedData<GameCore::PlotCoord> OutputLocation;
    SharedData<PriorityList<TechTypes>> OutputTech;
    SharedData<PriorityList<CivicTypes>> OutputCivic;
    SharedData<int> OutputPresentValue;
};
struct ConcurrentNodeData {
    SharedData<int> MaxFailures;
    SharedData<const bool> ExitOnSuccess;
    int CurrentFailures{};
    unsigned LastChildIndex{};
};
struct ProtectUnitData {
    SharedData<const PriorityList<unsigned>> UnitList;
    SharedData<const FixedPointT<8>> DamagePercentage;
    int NumUnitsToProtect{};
};
struct NavalChooseTargetData {
    SharedData<const String::Basic> DomainString;
    SharedData<const bool> FailIfNoTarget;
    DomainTypes ActualDomain{};
    bool FoundValidTarget{};
};
struct OperationPillageData {
    SharedData<const bool> PillageDistricts, PillageImprovements, GoodyHuts;
};
struct OperationProtectUnitsData {
    SharedData<const int> ProtectPercent, ProtectOutsideRange;
    bool EndangeredUnits{};
};
struct OperationAttackUnitsData {
    SharedData<const bool> NearbyUnits, LineOfMarch, AllowUnequalAttacks, AlwaysRunning, NearTarget;
    bool EnemiesNear{};
};
struct OperationMoveData {
    SharedData<const int> MovePosition, NearestUnit;
    SharedData<const bool> IgnoreNewRecruits;
    SharedData<const int> InterUnitDistance;
    SharedData<const String::Basic> LeaderUnitTag;
    SharedData<const bool> AlwaysRunning, CanExplore;
    bool GoodPosition{};
    int RequestId{}, VerifyRequestId{};
    UnitAITypes LeaderAiType{};
};
struct MoveUnitData {
    SharedData<const PriorityList<unsigned>> UnitList;
    SharedData<const PlotCoord> Location;
    SharedData<const bool> Release, AllowDanger;
    SharedData<const int> Range;
    unsigned ChosenUnit{UINT32_MAX};
};
struct MakeFormationData {
    SharedData<const bool> DestroyFormation;
    SharedData<const String::Basic> CombatUnitTag, CivilianUnitTag, SupportUnitTag, NavalUnitTag;
};
struct SequenceNodeData { SharedData<bool> Looping; };
struct InDifficultyData {
    SharedData<const String::Basic> LowEndDifficulty, HighEndDifficulty;
    SharedData<const bool> ApplyToOpponent, FailIfOutside;
    HandicapTypes LowDifficulty{}, HighDifficulty{};
};
struct TurnLimitData {
    SharedData<const int> TurnLimit;
    SharedData<const bool> FailAtLimit, TurnLimitIsMinimum;
    int NumTurns{};
};
struct IntervalData {
    SharedData<const int> IntervalDuration;
    int LastGoodUpdate{};
};
struct UpgradeUnitsData { SharedData<const bool> CanDelete; };
struct NotifyOwnerData { SharedData<const int> ExtraData; };
struct RecruitUnitsData {
    SharedData<const bool> OperationInProgress;
    SharedData<int> UnitContract;
    SharedData<const int> AllowedRange;
    SharedData<const bool> AllowCreation;
    SharedData<const int> RecruitValue, TimeLimit;
    SharedData<const bool> AllowStealing, AllowLevying;
    int LastNumUnits{}, CurNumUnits{};
    bool RecruitedToReady{};
    UnitTypes UnitToMake{-1};
};
struct BarbarianRecruitData {
    SharedData<const int> TribeNumber, NumMelee, NumRanged, NumSiege, NumSupport;
    SharedData<const bool> RaidingParty;
};
struct BarbarianSpawnRateData {
    SharedData<const int> TribeNumber, NewRate;
    SharedData<const bool> RaidingForce;
};
struct BarbarianRaidingScoreData {
    SharedData<const int> TribeNumber, NeededScore;
    SharedData<const bool> SignalAtStart;
    bool HasSignaled{};
};

struct FindTargetsData {
    SharedData<const bool> NearestOwnedCity;
    SharedData<PriorityList<DistrictTypes>> District;
    SharedData<PriorityList<BuildingTypes>> Buildings;
    SharedData<int> ContractValue;
    int JobNumber{};
};

struct FindUnitsData {
    SharedData<PriorityList<UnitTypes>> NeededUnits;
    SharedData<const GameCore::PlotCoord> GoalLocation;
    SharedData<PriorityList<unsigned>> LocatedUnits;
    SharedData<bool> UpgradeableUnits;
    SharedData<const String::Basic> UnitTypeName;
};

struct OperationChangeTargetData {
    SharedData<const FixedPointT<8>> StrengthWithBackup, StrengthForFailure;
    SharedData<const bool> FailOnInvalid;
    SharedData<const String::Basic> RequiredAiTag;
    SharedData<const bool> AlwaysSwap;
    bool Fighting{}, SwapTarget{};
};

struct BuildFromCityData {
    SharedData<const PriorityList<UnitTypes>> DesiredUnits;
    SharedData<const PriorityList<BuildingTypes>> DesiredBuildings;
    SharedData<const unsigned> RequiredCity;
    SharedData<const bool> ReleaseUnitWhenBuilt;
    SharedData<int> ContractId, ContractPriority;
    SharedData<const PriorityList<DistrictTypes>> DesiredDistricts;
    SharedData<const Simulation::PlotCoord> DesiredLocation;
    SharedData<const int> PresentValue;
    unsigned UnitContract{}, ChosenCity{UINT32_MAX};
    bool MakeContract{};
    PlayerTypes ContractOwner{-1};
};

class NodeData {
public:
    void WriteNodeData(Serialization::OStream & stream, GameCore::AI::BehaviorTree::NODE_TYPE node) const;
    void ReadNodeData(Serialization::IStream & stream, GameCore::AI::BehaviorTree::NODE_TYPE node);
    // XP2 declaration 0x26ec780
    // DWARF: AutoVariableString ToStringNodeData(GameCore::AI::BehaviorTree::NODE_TYPE node) const;
    AutoVariableString ToStringNodeData(GameCore::AI::BehaviorTree::NODE_TYPE node) const;
    void SyncNodeData(GameCore::AI::BehaviorTree::NODE_TYPE node, GameCore::AI::BehaviorTree::Blackboard & blackboard);
    void UninitializeData(GameCore::AI::BehaviorTree::NODE_TYPE node);

    // Checked storage for the native union.
    std::variant<std::monostate, ConcurrentNodeData, SequenceNodeData, InDifficultyData,
                 TurnLimitData, IntervalData, UpgradeUnitsData, NotifyOwnerData, BarbarianRaidingScoreData,
                 BarbarianRecruitData, BarbarianSpawnRateData, BuildFromCityData,
                 FindUnitsData, OperationChangeTargetData, FindTargetsData, MakeFormationData, MoveUnitData,
                 DecodeTriggerData, ProtectUnitData, OperationMoveData, OperationAttackUnitsData,
                 OperationProtectUnitsData, OperationPillageData, RecruitUnitsData, ContractData,
                 NavalChooseTargetData, SharedData<const String::Basic>, LockUnitsData, ReservePlotData, IsAtWarData,
                 PurchasePlotData, CancelContractData, HasPlayerAbilityData, AddGoalTechData,
                 BuildImprovementData, BuildProductionData, CheckPlotData, ClearPlotData, CityAttackUnitsData,
                 SpyChooseMissionData, SpyDoOperationData, SpyMoveToCityData,
                 ArcheologistDigData, ArcheologistDonateData, CityBuildRailroadData, OperationAirAssaultData,
                 OperationNavalEscortData, DiplomacyData, ChooseCityData, BuildMilitaryImprovementData,
                 HasGreatPersonData, UseGreatPersonData, LaunchNukesData, SettleActionData,
                 RunBehaviorTreeData, ChooseImprovementData, HasInquisitionData, LaunchInquisitionData,
                 IsNearFalloutData, LuaScriptData> value;
    template<class T> T& get() { return std::get<T>(value); }
};

} // namespace GameCore::AI::BehaviorTree
