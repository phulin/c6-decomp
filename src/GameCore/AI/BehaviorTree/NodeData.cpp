#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Hash.hpp"
#include "Serialization/TradeGraphStream.hpp"
#include <stdexcept>

namespace GameCore::AI::BehaviorTree {

namespace {
// The v33 dispatch writes named fields, including some handles out of
// declaration order. Only selected definition types travel as hashes.
template<class T, class Payload>
auto& nodeArm(Payload& payload) {
    if constexpr (std::is_const_v<Payload>) return std::get<T>(payload);
    else return payload.template emplace<T>();
}

template<class Stream, class Payload>
void nodeFields(Stream& stream, NODE_TYPE node, Payload& payload) {
    constexpr bool reading = std::is_same_v<Stream, Serialization::IStream>;
    auto field = [&](auto& value) {
        if constexpr (requires { value.DataType(); }) {
            if constexpr (reading) value.Read(stream.bytes);
            else value.Write(stream.bytes);
        } else if constexpr (reading) Simulation::MessageStream::Read(stream.bytes, value);
        else Simulation::MessageStream::Write(stream.bytes, value);
    };
    auto fields = [&](auto&... values) { (field(values), ...); };
    auto hash = [&](auto& value, const auto& definitions) {
        if constexpr (reading)
            value = static_cast<std::remove_reference_t<decltype(value)>>(Serialization::ReadHashToIndex(stream.bytes, definitions));
        else Serialization::WriteIndexToHash(stream.bytes, unsigned(value), definitions);
    };
    using enum NODE_TYPE;
    switch (node) {
    case NT_SETTLE_ACTION: {
        auto& d = nodeArm<SettleActionData>(payload);
        return fields(d.SettlerUnit, d.ChosenSettler);
    }
    case NT_OPERATION_LAUNCH_NUKES: {
        auto& d = nodeArm<LaunchNukesData>(payload);
        return fields(d.TargetUnits);
    }
    case NT_USE_GREAT_PERSON: {
        auto& d = nodeArm<UseGreatPersonData>(payload);
        return fields(d.GreatPersonClass);
    }
    case NT_HAS_GREAT_PERSON: {
        auto& d = nodeArm<HasGreatPersonData>(payload);
        return fields(d.GreatPerson, d.GreatPersonClass);
    }
    case NT_BUILDMILITARYIMPROVEMENT: {
        auto& d = nodeArm<BuildMilitaryImprovementData>(payload);
        fields(d.DefensiveBuilding, d.ImprovementName, d.SpecificWorker);
        return hash(d.SpecificImprovement, Definitions::GetImprovementDefinitions());
    }
    case NT_CHOOSE_CITY: {
        auto& d = nodeArm<ChooseCityData>(payload);
        return fields(d.BuildingList, d.ChosenCityId, d.NeededDistrict, d.DistrictLocation, d.WonderLocation,
                      d.NoTech);
    }
    case NT_DIPLOMACY: {
        auto& d = nodeArm<DiplomacyData>(payload);
        return fields(d.DesiresDenouncement, d.HasDenounced, d.DesiresWarDeclaration, d.IsAtWar, d.PresentValue,
                      d.Contract);
    }
    case NT_OPERATION_NAVAL_ESCORT: {
        auto& d = nodeArm<OperationNavalEscortData>(payload);
        return fields(d.MovePosition, d.EscortsNeeded, d.EscortsRecruited);
    }
    case NT_OPERATION_AIR_ATTACK: {
        auto& d = nodeArm<OperationAirAssaultData>(payload);
        return fields(d.CombatDistrictPriority, d.ImprovementPriority, d.PassiveDistrictPriority,
                      d.AirBomberUnitType, d.PresentValue, d.ContractId);
    }
    case NT_CITY_BUILD_RAILROAD: {
        auto& d = nodeArm<CityBuildRailroadData>(payload);
        return fields(d.NextPlot, d.OriginCity, d.DestinationCity);
    }
    case NT_ARCHAEOLOGIST_DONATE: {
        auto& d = nodeArm<ArcheologistDonateData>(payload);
        return fields(d.ChosenUnit);
    }
    case NT_ARCHAEOLOGIST_DIG: {
        auto& d = nodeArm<ArcheologistDigData>(payload);
        return fields(d.GoalPlot, d.ChosenUnit);
    }
    case NT_WILL_USE_NUKES:
    case NT_HAS_VALID_TARGET:
        if constexpr (reading) payload.template emplace<std::monostate>();
        return;
    case NT_SPY_CHOOSE_MISSION: {
        auto& d = nodeArm<SpyChooseMissionData>(payload);
        return fields(d.SpyOperation, d.MinimumOdds);
    }
    case NT_SPY_DO_OPERATION: {
        auto& d = nodeArm<SpyDoOperationData>(payload);
        return fields(d.SpyOperation, d.AllowGainSources, d.MinimumOdds, d.HasStartedOp, d.GainingSources);
    }
    case NT_SPY_MOVE_TO_CITY: {
        auto& d = nodeArm<SpyMoveToCityData>(payload);
        return fields(d.CityLocation, d.GoHome, d.ReturnTurn);
    }
    case NT_PRIORITY: case NT_NOT: case NT_CITY_CAN_ALPHA: case NT_OPERATION_GARRISON_CITY:
    case NT_CITY_THREATENED: case NT_NAVAL_PATROL: case NT_OPERATION_IS_READY:
    case NT_OPERATION_CITY_ATTACK: case NT_OPERATION_SIEGE_CITY: case NT_NAVAL_PILLAGE:
        if constexpr (reading) payload.template emplace<std::monostate>();
        return;
    case NT_CONCURRENT: {
        auto& d = nodeArm<ConcurrentNodeData>(payload);
        return fields(d.MaxFailures, d.ExitOnSuccess, d.CurrentFailures, d.LastChildIndex);
    }
    case NT_SEQUENCE: return fields(nodeArm<SequenceNodeData>(payload).Looping);
    case NT_ADDGOALTECH: {
        auto& d = nodeArm<AddGoalTechData>(payload);
        return fields(d.GoalUnits, d.GoalBuildings, d.GoalImprovements, d.GoalPlot, d.GoalTechs,
                      d.PassAll, d.GoalCivics, d.ContractIds, d.PresentValue, d.PresentValueAlreadyIncluded,
                      d.TechContract, d.TechToResearch, d.CivicContract, d.CivicToResearch, d.ContractOwner);
    }
    case NT_BARBARIAN_RAID: {
        auto& d = nodeArm<BarbarianRaidingScoreData>(payload);
        return fields(d.TribeNumber, d.NeededScore, d.SignalAtStart, d.HasSignaled);
    }
    case NT_BUILD_FROM_CITY: {
        auto& d = nodeArm<BuildFromCityData>(payload);
        return fields(d.DesiredUnits, d.DesiredBuildings, d.DesiredDistricts, d.DesiredLocation, d.PresentValue,
                      d.RequiredCity, d.ReleaseUnitWhenBuilt, d.ContractId, d.ContractPriority, d.UnitContract,
                      d.ChosenCity, d.MakeContract, d.ContractOwner);
    }
    case NT_NAVAL_CHOOSE_TARGET: {
        auto& d = nodeArm<NavalChooseTargetData>(payload);
        return fields(d.DomainString, d.FailIfNoTarget, d.ActualDomain, d.FoundValidTarget);
    }
    case NT_OPERATION_ATTACK: {
        auto& d = nodeArm<OperationAttackUnitsData>(payload);
        return fields(d.LineOfMarch, d.NearbyUnits, d.EnemiesNear);
    }
    case NT_OPERATION_MOVE_ATTACK: {
        auto& d = nodeArm<OperationAttackUnitsData>(payload);
        return fields(d.NearbyUnits, d.LineOfMarch, d.AllowUnequalAttacks, d.AlwaysRunning, d.NearTarget, d.EnemiesNear);
    }
    case NT_OPERATION_CHANGE_TARGET: {
        auto& d = nodeArm<OperationChangeTargetData>(payload);
        return fields(d.StrengthWithBackup, d.StrengthForFailure, d.FailOnInvalid, d.RequiredAiTag,
                      d.AlwaysSwap, d.Fighting, d.SwapTarget);
    }
    case NT_OPERATION_PILLAGE: {
        auto& d = nodeArm<OperationPillageData>(payload);
        return fields(d.PillageDistricts, d.PillageImprovements, d.GoodyHuts);
    }
    case NT_OPERATION_PROTECT: {
        auto& d = nodeArm<OperationProtectUnitsData>(payload);
        return fields(d.ProtectPercent, d.ProtectOutsideRange, d.EndangeredUnits);
    }
    case NT_OPERATION_MOVE: {
        auto& d = nodeArm<OperationMoveData>(payload);
        fields(d.MovePosition, d.NearestUnit, d.IgnoreNewRecruits, d.InterUnitDistance,
               d.LeaderUnitTag, d.AlwaysRunning, d.CanExplore, d.GoodPosition, d.RequestId, d.VerifyRequestId);
        return hash(d.LeaderAiType, Definitions::GetUnitAiTypeDefinitions());
    }
    case NT_CONTRACT_DECORATOR: {
        auto& d = nodeArm<ContractData>(payload);
        return fields(d.Contract, d.MultiContracts, d.TurnsUntilRun, d.BlockWhileRunning, d.TurnsRemaining, d.TurnsRunning);
    }
    case NT_DECODE_TRIGGER: {
        auto& d = nodeArm<DecodeTriggerData>(payload);
        return fields(d.OutputUnits, d.OutputBuildings, d.OutputImprovements, d.OutputDistricts,
                      d.OutputCity, d.OutputLocation, d.OutputTech, d.OutputCivic, d.OutputPresentValue);
    }
    case NT_FINDUNIT: {
        auto& d = nodeArm<FindUnitsData>(payload);
        return fields(d.NeededUnits, d.UpgradeableUnits, d.GoalLocation, d.LocatedUnits, d.UnitTypeName);
    }
    case NT_NOTIFY_OWNER: return fields(nodeArm<NotifyOwnerData>(payload).ExtraData);
    case NT_BARBARIAN_SPAWN: {
        auto& d = nodeArm<BarbarianSpawnRateData>(payload);
        return fields(d.TribeNumber, d.NewRate, d.RaidingForce);
    }
    case NT_PLAYER_ABILITY_DECORATOR: {
        auto& d = nodeArm<HasPlayerAbilityData>(payload);
        return fields(d.FailIfNone, d.BuildersMakeWonders, d.BuildersMakeDistricts, d.HasPassed);
    }
    case NT_RECRUIT_UNITS: {
        auto& d = nodeArm<RecruitUnitsData>(payload);
        fields(d.OperationInProgress, d.LastNumUnits, d.CurNumUnits, d.RecruitedToReady, d.UnitContract,
               d.AllowedRange, d.AllowCreation, d.RecruitValue, d.TimeLimit, d.AllowStealing, d.AllowLevying);
        return hash(d.UnitToMake, Definitions::GetUnitDefinitions());
    }
    case NT_RESERVE_PLOT: {
        auto& d = nodeArm<ReservePlotData>(payload);
        return fields(d.PlotToCheck, d.ActualCity, d.ReservationValue, d.ReservationTag, d.CityId, d.ReservedLoc);
    }
    case NT_BUILDIMPROVEMENT: {
        auto& d = nodeArm<BuildImprovementData>(payload);
        return fields(d.WorkerList, d.ImprovementList, d.ImprovementLocation, d.Release, d.BuilderLocation,
                      d.ChosenBuilder, d.ChosenImprovement, d.Repairing);
    }
    case NT_BUILDPRODUCTION: {
        auto& d = nodeArm<BuildProductionData>(payload);
        return fields(d.Location, d.Release, d.ChosenBuilder);
    }
    case NT_LOCK_UNITS: {
        auto& d = nodeArm<LockUnitsData>(payload);
        return fields(d.Lock, d.SendReadySignal);
    }
    case NT_MAKE_FORMATION: {
        auto& d = nodeArm<MakeFormationData>(payload);
        return fields(d.DestroyFormation, d.CombatUnitTag, d.CivilianUnitTag, d.SupportUnitTag, d.NavalUnitTag);
    }
    case NT_MOVEUNIT: {
        auto& d = nodeArm<MoveUnitData>(payload);
        return fields(d.UnitList, d.Location, d.Release, d.AllowDanger, d.ChosenUnit, d.Range);
    }
    case NT_PROTECT_UNIT: {
        auto& d = nodeArm<ProtectUnitData>(payload);
        return fields(d.UnitList, d.DamagePercentage, d.NumUnitsToProtect);
    }
    case NT_PURCHASE_PLOT: {
        auto& d = nodeArm<PurchasePlotData>(payload);
        return fields(d.ActualCity, d.Position, d.Contract, d.PlotContract, d.MakeContract, d.ContractOwner);
    }
    case NT_TURNLIMIT_DECORATOR: {
        auto& d = nodeArm<TurnLimitData>(payload);
        return fields(d.TurnLimit, d.FailAtLimit, d.TurnLimitIsMinimum, d.NumTurns);
    }
    case NT_CANCEL_CONTRACT: return fields(nodeArm<CancelContractData>(payload).ContractId);
    case NT_DIFFICULTY_DECORATOR: {
        auto& d = nodeArm<InDifficultyData>(payload);
        fields(d.LowEndDifficulty, d.HighEndDifficulty, d.ApplyToOpponent, d.FailIfOutside);
        const auto& rows = Definitions::GetDifficultyDefinitions();
        hash(d.LowDifficulty, rows);
        return hash(d.HighDifficulty, rows);
    }
    case NT_CHECK_PLOT: {
        auto& d = nodeArm<CheckPlotData>(payload);
        return fields(d.PlotToCheck, d.DistrictToCheck, d.BuildingsToCheck, d.ImprovementsToCheck,
                      d.HarvestResource, d.BuilderList, d.PlotToMove, d.BuilderType, d.BlockingFeature);
    }
    case NT_CLEAR_PLOT: {
        auto& d = nodeArm<ClearPlotData>(payload);
        return fields(d.BuilderUnit, d.ReleaseWhenDone, d.PlotToClear, d.ResourceHarvesting, d.ChosenBuilder);
    }
    case NT_BARBARIAN_RECRUIT: {
        auto& d = nodeArm<BarbarianRecruitData>(payload);
        return fields(d.TribeNumber, d.NumMelee, d.NumRanged, d.NumSiege, d.NumSupport, d.RaidingParty);
    }
    case NT_INTERVAL_DECORATOR: {
        auto& d = nodeArm<IntervalData>(payload);
        return fields(d.IntervalDuration, d.LastGoodUpdate);
    }
    case NT_CITY_ATTACK_UNITS: {
        auto& d = nodeArm<CityAttackUnitsData>(payload);
        fields(d.PreferredTag, d.TagHash);
        return hash(d.AttackedUnit, Definitions::GetUnitDefinitions());
    }
    case NT_IS_AT_WAR: {
        auto& d = nodeArm<IsAtWarData>(payload);
        return fields(d.MinimumNeeded, d.IncludeBarbarians, d.WithOperationTarget, d.SkipMinors, d.CurrentWars);
    }
    case NT_FIND_TARGETS: {
        auto& d = nodeArm<FindTargetsData>(payload);
        return fields(d.NearestOwnedCity, d.District, d.Buildings, d.ContractValue, d.JobNumber);
    }
    case NT_UPGRADE_UNITS: return fields(nodeArm<UpgradeUnitsData>(payload).CanDelete);
    default: throw std::invalid_argument("unsupported XP2 node payload");
    }
}
} // namespace

// Linux XP2 RVA 0x26e9ff0
void NodeData::WriteNodeData(Serialization::OStream & stream, GameCore::AI::BehaviorTree::NODE_TYPE node) const {
    /* XP2 assembly
    0x26e9ff0: push   rbp
    0x26e9ff1: push   r14
    0x26e9ff3: push   rbx
    0x26e9ff4: sub    rsp,0x10
    0x26e9ff8: mov    ebp,edx
    0x26e9ffa: mov    r14,rsi
    0x26e9ffd: mov    rbx,rdi
    0x26ea000: mov    DWORD PTR [rsp+0xc],0x21
    0x26ea008: lea    rsi,[rsp+0xc]
    0x26ea00d: mov    rdi,r14
    0x26ea010: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ea015: mov    rax,QWORD PTR [rip+0x142edd4]        # 3b18df0 <GameCore::AI::BehaviorTree::NT_CONCURRENT-0xe8a28>
    0x26ea01c: cmp    DWORD PTR [rax],ebp
    0x26ea01e: jne    26ea057
    0x26ea020: mov    rdi,r14
    0x26ea023: mov    rsi,rbx
    0x26ea026: call   1e8fca0 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int> const&)@plt>
    0x26ea02b: lea    rsi,[rbx+0x10]
    0x26ea02f: mov    rdi,r14
    0x26ea032: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea037: lea    rsi,[rbx+0x20]
    0x26ea03b: mov    rdi,r14
    0x26ea03e: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ea043: add    rbx,0x24
    0x26ea047: mov    rdi,r14
    0x26ea04a: mov    rsi,rbx
    0x26ea04d: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ea052: jmp    26ea15b
    0x26ea057: mov    rax,QWORD PTR [rip+0x142dcaa]        # 3b17d08 <GameCore::AI::BehaviorTree::NT_PRIORITY-0xe9b14>
    0x26ea05e: cmp    DWORD PTR [rax],ebp
    0x26ea060: je     26ea15b
    0x26ea066: mov    rax,QWORD PTR [rip+0x142c31b]        # 3b16388 <GameCore::AI::BehaviorTree::NT_SEQUENCE-0xeb498>
    0x26ea06d: cmp    DWORD PTR [rax],ebp
    0x26ea06f: jne    26ea081
    0x26ea071: mov    rdi,r14
    0x26ea074: mov    rsi,rbx
    0x26ea077: call   1ea5340 <Serialization::OStream& Serialization::operator<< <bool>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool> const&)@plt>
    0x26ea07c: jmp    26ea15b
    0x26ea081: mov    rax,QWORD PTR [rip+0x141fc30]        # 3b09cb8 <GameCore::AI::BehaviorTree::NT_ADDGOALTECH-0xf7b6c>
    0x26ea088: cmp    DWORD PTR [rax],ebp
    0x26ea08a: jne    26ea164
    0x26ea090: mov    rdi,r14
    0x26ea093: mov    rsi,rbx
    0x26ea096: call   1f7b0f0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26ea09b: lea    rsi,[rbx+0x10]
    0x26ea09f: mov    rdi,r14
    0x26ea0a2: call   1e372b0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26ea0a7: lea    rsi,[rbx+0x20]
    0x26ea0ab: mov    rdi,r14
    0x26ea0ae: call   1ea56e0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26ea0b3: lea    rsi,[rbx+0x30]
    0x26ea0b7: mov    rdi,r14
    0x26ea0ba: call   1e58350 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const> const&)@plt>
    0x26ea0bf: lea    rsi,[rbx+0x40]
    0x26ea0c3: mov    rdi,r14
    0x26ea0c6: call   1f7dea0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26ea0cb: lea    rsi,[rbx+0x50]
    0x26ea0cf: mov    rdi,r14
    0x26ea0d2: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea0d7: lea    rsi,[rbx+0x60]
    0x26ea0db: mov    rdi,r14
    0x26ea0de: call   1f60460 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26ea0e3: lea    rsi,[rbx+0x70]
    0x26ea0e7: mov    rdi,r14
    0x26ea0ea: call   1e697d0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26ea0ef: mov    rsi,rbx
    0x26ea0f2: sub    rsi,0xffffffffffffff80
    0x26ea0f6: mov    rdi,r14
    0x26ea0f9: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea0fe: lea    rsi,[rbx+0x90]
    0x26ea105: mov    rdi,r14
    0x26ea108: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x26ea10d: lea    rsi,[rbx+0x94]
    0x26ea114: mov    rdi,r14
    0x26ea117: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ea11c: lea    rsi,[rbx+0x98]
    0x26ea123: mov    rdi,r14
    0x26ea126: call   1f57df0 <void Serialization::EnumToStream<GameCore::TechTypes>(Serialization::OStream&, GameCore::TechTypes const&)@plt>
    0x26ea12b: lea    rsi,[rbx+0x9c]
    0x26ea132: mov    rdi,r14
    0x26ea135: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ea13a: lea    rsi,[rbx+0xa0]
    0x26ea141: mov    rdi,r14
    0x26ea144: call   1e59400 <void Serialization::EnumToStream<GameCore::CivicTypes>(Serialization::OStream&, GameCore::CivicTypes const&)@plt>
    0x26ea149: add    rbx,0xa4
    0x26ea150: mov    rdi,r14
    0x26ea153: mov    rsi,rbx
    0x26ea156: call   1ea9310 <void Serialization::EnumToStream<GameCore::PlayerTypes>(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x26ea15b: add    rsp,0x10
    0x26ea15f: pop    rbx
    0x26ea160: pop    r14
    0x26ea162: pop    rbp
    0x26ea163: ret
    0x26ea164: mov    rax,QWORD PTR [rip+0x1432c75]        # 3b1cde0 <GameCore::AI::BehaviorTree::NT_ARCHAEOLOGIST_DIG-0xe4b2c>
    0x26ea16b: cmp    DWORD PTR [rax],ebp
    0x26ea16d: jne    26ea183
    0x26ea16f: mov    rdi,r14
    0x26ea172: mov    rsi,rbx
    0x26ea175: call   1e58350 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const> const&)@plt>
    0x26ea17a: add    rbx,0x10
    0x26ea17e: jmp    26ea047
    0x26ea183: mov    rax,QWORD PTR [rip+0x14321c6]        # 3b1c350 <GameCore::AI::BehaviorTree::NT_ARCHAEOLOGIST_DONATE-0xe55c0>
    0x26ea18a: cmp    DWORD PTR [rax],ebp
    0x26ea18c: je     26ea047
    0x26ea192: mov    rax,QWORD PTR [rip+0x141d09f]        # 3b07238 <GameCore::AI::BehaviorTree::NT_BARBARIAN_RAID-0xfa638>
    0x26ea199: cmp    DWORD PTR [rax],ebp
    0x26ea19b: jne    26ea1d1
    0x26ea19d: mov    rdi,r14
    0x26ea1a0: mov    rsi,rbx
    0x26ea1a3: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea1a8: lea    rsi,[rbx+0x10]
    0x26ea1ac: mov    rdi,r14
    0x26ea1af: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea1b4: lea    rsi,[rbx+0x20]
    0x26ea1b8: mov    rdi,r14
    0x26ea1bb: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea1c0: add    rbx,0x30
    0x26ea1c4: mov    rdi,r14
    0x26ea1c7: mov    rsi,rbx
    0x26ea1ca: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x26ea1cf: jmp    26ea15b
    0x26ea1d1: mov    rax,QWORD PTR [rip+0x141ecd8]        # 3b08eb0 <GameCore::AI::BehaviorTree::NT_BUILD_FROM_CITY-0xf8978>
    0x26ea1d8: cmp    DWORD PTR [rax],ebp
    0x26ea1da: jne    26ea287
    0x26ea1e0: mov    rdi,r14
    0x26ea1e3: mov    rsi,rbx
    0x26ea1e6: call   1f7b0f0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26ea1eb: lea    rsi,[rbx+0x10]
    0x26ea1ef: mov    rdi,r14
    0x26ea1f2: call   1e372b0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26ea1f7: lea    rsi,[rbx+0x60]
    0x26ea1fb: mov    rdi,r14
    0x26ea1fe: call   1e89f30 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26ea203: lea    rsi,[rbx+0x70]
    0x26ea207: mov    rdi,r14
    0x26ea20a: call   1e58350 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const> const&)@plt>
    0x26ea20f: mov    rsi,rbx
    0x26ea212: sub    rsi,0xffffffffffffff80
    0x26ea216: mov    rdi,r14
    0x26ea219: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea21e: lea    rsi,[rbx+0x20]
    0x26ea222: mov    rdi,r14
    0x26ea225: call   1ea0ed0 <Serialization::OStream& Serialization::operator<< <unsigned int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<unsigned int const> const&)@plt>
    0x26ea22a: lea    rsi,[rbx+0x30]
    0x26ea22e: mov    rdi,r14
    0x26ea231: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea236: lea    rsi,[rbx+0x40]
    0x26ea23a: mov    rdi,r14
    0x26ea23d: call   1e8fca0 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int> const&)@plt>
    0x26ea242: lea    rsi,[rbx+0x50]
    0x26ea246: mov    rdi,r14
    0x26ea249: call   1e8fca0 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int> const&)@plt>
    0x26ea24e: lea    rsi,[rbx+0x90]
    0x26ea255: mov    rdi,r14
    0x26ea258: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ea25d: lea    rsi,[rbx+0x94]
    0x26ea264: mov    rdi,r14
    0x26ea267: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ea26c: lea    rsi,[rbx+0x98]
    0x26ea273: mov    rdi,r14
    0x26ea276: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x26ea27b: add    rbx,0x9c
    0x26ea282: jmp    26ea150
    0x26ea287: mov    rax,QWORD PTR [rip+0x141edba]        # 3b09048 <GameCore::AI::BehaviorTree::NT_CITY_THREATENED-0xf887c>
    0x26ea28e: cmp    DWORD PTR [rax],ebp
    0x26ea290: je     26ea15b
    0x26ea296: mov    rax,QWORD PTR [rip+0x142e75b]        # 3b189f8 <GameCore::AI::BehaviorTree::NT_CITY_CAN_ALPHA-0xe8ed0>
    0x26ea29d: cmp    DWORD PTR [rax],ebp
    0x26ea29f: je     26ea15b
    0x26ea2a5: mov    rax,QWORD PTR [rip+0x141d17c]        # 3b07428 <GameCore::AI::BehaviorTree::NT_CITY_BUILD_RAILROAD-0xfa4a4>
    0x26ea2ac: cmp    DWORD PTR [rax],ebp
    0x26ea2ae: jne    26ea2d0
    0x26ea2b0: mov    rdi,r14
    0x26ea2b3: mov    rsi,rbx
    0x26ea2b6: call   1f70810 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> const&)@plt>
    0x26ea2bb: lea    rsi,[rbx+0x10]
    0x26ea2bf: mov    rdi,r14
    0x26ea2c2: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ea2c7: add    rbx,0x14
    0x26ea2cb: jmp    26ea047
    0x26ea2d0: mov    rax,QWORD PTR [rip+0x1436271]        # 3b20548 <GameCore::AI::BehaviorTree::NT_NAVAL_CHOOSE_TARGET-0xe13ac>
    0x26ea2d7: cmp    DWORD PTR [rax],ebp
    0x26ea2d9: jne    26ea307
    0x26ea2db: mov    rdi,r14
    0x26ea2de: mov    rsi,rbx
    0x26ea2e1: call   1e75620 <Serialization::OStream& Serialization::operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> const&)@plt>
    0x26ea2e6: lea    rsi,[rbx+0x10]
    0x26ea2ea: mov    rdi,r14
    0x26ea2ed: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea2f2: lea    rsi,[rbx+0x20]
    0x26ea2f6: mov    rdi,r14
    0x26ea2f9: call   1e310b0 <Serialization::operator<<(Serialization::OStream&, GameCore::DomainTypes const&)@plt>
    0x26ea2fe: add    rbx,0x24
    0x26ea302: jmp    26ea1c4
    0x26ea307: mov    rax,QWORD PTR [rip+0x14367ca]        # 3b20ad8 <GameCore::AI::BehaviorTree::NT_NAVAL_PATROL-0xe0e20>
    0x26ea30e: cmp    DWORD PTR [rax],ebp
    0x26ea310: je     26ea15b
    0x26ea316: mov    rax,QWORD PTR [rip+0x1427d4b]        # 3b12068 <GameCore::AI::BehaviorTree::NT_NAVAL_PILLAGE-0xef894>
    0x26ea31d: cmp    DWORD PTR [rax],ebp
    0x26ea31f: je     26ea15b
    0x26ea325: mov    rax,QWORD PTR [rip+0x141cebc]        # 3b071e8 <GameCore::AI::BehaviorTree::NT_OPERATION_ATTACK-0xfa670>
    0x26ea32c: cmp    DWORD PTR [rax],ebp
    0x26ea32e: jne    26ea350
    0x26ea330: lea    rsi,[rbx+0x10]
    0x26ea334: mov    rdi,r14
    0x26ea337: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea33c: mov    rdi,r14
    0x26ea33f: mov    rsi,rbx
    0x26ea342: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea347: add    rbx,0x50
    0x26ea34b: jmp    26ea1c4
    0x26ea350: mov    rax,QWORD PTR [rip+0x142a159]        # 3b144b0 <GameCore::AI::BehaviorTree::NT_OPERATION_CHANGE_TARGET-0xed3e4>
    0x26ea357: cmp    DWORD PTR [rax],ebp
    0x26ea359: jne    26ea3ab
    0x26ea35b: mov    rdi,r14
    0x26ea35e: mov    rsi,rbx
    0x26ea361: call   1ef2f60 <Serialization::OStream& Serialization::operator<< <FixedPointT<8u> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const> const&)@plt>
    0x26ea366: lea    rsi,[rbx+0x10]
    0x26ea36a: mov    rdi,r14
    0x26ea36d: call   1ef2f60 <Serialization::OStream& Serialization::operator<< <FixedPointT<8u> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const> const&)@plt>
    0x26ea372: lea    rsi,[rbx+0x20]
    0x26ea376: mov    rdi,r14
    0x26ea379: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea37e: lea    rsi,[rbx+0x30]
    0x26ea382: mov    rdi,r14
    0x26ea385: call   1e75620 <Serialization::OStream& Serialization::operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> const&)@plt>
    0x26ea38a: lea    rsi,[rbx+0x40]
    0x26ea38e: mov    rdi,r14
    0x26ea391: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea396: lea    rsi,[rbx+0x50]
    0x26ea39a: mov    rdi,r14
    0x26ea39d: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x26ea3a2: add    rbx,0x51
    0x26ea3a6: jmp    26ea1c4
    0x26ea3ab: mov    rax,QWORD PTR [rip+0x1423dce]        # 3b0e180 <GameCore::AI::BehaviorTree::NT_OPERATION_IS_READY-0xf3718>
    0x26ea3b2: cmp    DWORD PTR [rax],ebp
    0x26ea3b4: je     26ea15b
    0x26ea3ba: mov    rax,QWORD PTR [rip+0x142255f]        # 3b0c920 <GameCore::AI::BehaviorTree::NT_OPERATION_AIR_ATTACK-0xf4f80>
    0x26ea3c1: cmp    DWORD PTR [rax],ebp
    0x26ea3c3: jne    26ea414
    0x26ea3c5: lea    rsi,[rbx+0x10]
    0x26ea3c9: mov    rdi,r14
    0x26ea3cc: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea3d1: mov    rdi,r14
    0x26ea3d4: mov    rsi,rbx
    0x26ea3d7: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea3dc: lea    rsi,[rbx+0x20]
    0x26ea3e0: mov    rdi,r14
    0x26ea3e3: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea3e8: lea    rsi,[rbx+0x30]
    0x26ea3ec: mov    rdi,r14
    0x26ea3ef: call   1e75620 <Serialization::OStream& Serialization::operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> const&)@plt>
    0x26ea3f4: lea    rsi,[rbx+0x40]
    0x26ea3f8: mov    rdi,r14
    0x26ea3fb: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea400: add    rbx,0x50
    0x26ea404: mov    rdi,r14
    0x26ea407: mov    rsi,rbx
    0x26ea40a: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ea40f: jmp    26ea15b
    0x26ea414: mov    rax,QWORD PTR [rip+0x14251fd]        # 3b0f618 <GameCore::AI::BehaviorTree::NT_OPERATION_CITY_ATTACK-0xf228c>
    0x26ea41b: cmp    DWORD PTR [rax],ebp
    0x26ea41d: je     26ea15b
    0x26ea423: mov    rax,QWORD PTR [rip+0x1435f66]        # 3b20390 <GameCore::AI::BehaviorTree::NT_OPERATION_GARRISON_CITY-0xe1530>
    0x26ea42a: cmp    DWORD PTR [rax],ebp
    0x26ea42c: je     26ea15b
    0x26ea432: mov    rax,QWORD PTR [rip+0x1422ab7]        # 3b0cef0 <GameCore::AI::BehaviorTree::NT_OPERATION_PILLAGE-0xf49c8>
    0x26ea439: cmp    DWORD PTR [rax],ebp
    0x26ea43b: jne    26ea468
    0x26ea43d: mov    rdi,r14
    0x26ea440: mov    rsi,rbx
    0x26ea443: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea448: lea    rsi,[rbx+0x10]
    0x26ea44c: mov    rdi,r14
    0x26ea44f: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea454: add    rbx,0x20
    0x26ea458: mov    rdi,r14
    0x26ea45b: mov    rsi,rbx
    0x26ea45e: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea463: jmp    26ea15b
    0x26ea468: mov    rax,QWORD PTR [rip+0x1426f29]        # 3b11398 <GameCore::AI::BehaviorTree::NT_OPERATION_PROTECT-0xf04f4>
    0x26ea46f: cmp    DWORD PTR [rax],ebp
    0x26ea471: jne    26ea493
    0x26ea473: mov    rdi,r14
    0x26ea476: mov    rsi,rbx
    0x26ea479: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea47e: lea    rsi,[rbx+0x10]
    0x26ea482: mov    rdi,r14
    0x26ea485: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea48a: add    rbx,0x20
    0x26ea48e: jmp    26ea1c4
    0x26ea493: mov    rax,QWORD PTR [rip+0x142ee4e]        # 3b192e8 <GameCore::AI::BehaviorTree::NT_OPERATION_SIEGE_CITY-0xe85d4>
    0x26ea49a: cmp    DWORD PTR [rax],ebp
    0x26ea49c: je     26ea15b
    0x26ea4a2: mov    rax,QWORD PTR [rip+0x141eb5f]        # 3b09008 <GameCore::AI::BehaviorTree::NT_OPERATION_MOVE-0xf8834>
    0x26ea4a9: cmp    DWORD PTR [rax],ebp
    0x26ea4ab: jne    26ea542
    0x26ea4b1: mov    rdi,r14
    0x26ea4b4: mov    rsi,rbx
    0x26ea4b7: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea4bc: lea    rsi,[rbx+0x10]
    0x26ea4c0: mov    rdi,r14
    0x26ea4c3: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea4c8: lea    rsi,[rbx+0x20]
    0x26ea4cc: mov    rdi,r14
    0x26ea4cf: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea4d4: lea    rsi,[rbx+0x30]
    0x26ea4d8: mov    rdi,r14
    0x26ea4db: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea4e0: lea    rsi,[rbx+0x40]
    0x26ea4e4: mov    rdi,r14
    0x26ea4e7: call   1e75620 <Serialization::OStream& Serialization::operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> const&)@plt>
    0x26ea4ec: lea    rsi,[rbx+0x50]
    0x26ea4f0: mov    rdi,r14
    0x26ea4f3: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea4f8: lea    rsi,[rbx+0x60]
    0x26ea4fc: mov    rdi,r14
    0x26ea4ff: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea504: lea    rsi,[rbx+0x70]
    0x26ea508: mov    rdi,r14
    0x26ea50b: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x26ea510: lea    rsi,[rbx+0x74]
    0x26ea514: mov    rdi,r14
    0x26ea517: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ea51c: lea    rsi,[rbx+0x78]
    0x26ea520: mov    rdi,r14
    0x26ea523: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ea528: mov    ebx,DWORD PTR [rbx+0x7c]
    0x26ea52b: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x26ea530: mov    rdi,r14
    0x26ea533: mov    esi,ebx
    0x26ea535: mov    rdx,rax
    0x26ea538: call   1e14a40 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> const&)@plt>
    0x26ea53d: jmp    26ea15b
    0x26ea542: mov    rax,QWORD PTR [rip+0x142e757]        # 3b18ca0 <GameCore::AI::BehaviorTree::NT_OPERATION_NAVAL_ESCORT-0xe8c74>
    0x26ea549: cmp    DWORD PTR [rax],ebp
    0x26ea54b: jne    26ea56d
    0x26ea54d: mov    rdi,r14
    0x26ea550: mov    rsi,rbx
    0x26ea553: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea558: lea    rsi,[rbx+0x10]
    0x26ea55c: mov    rdi,r14
    0x26ea55f: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ea564: add    rbx,0x14
    0x26ea568: jmp    26ea404
    0x26ea56d: mov    rax,QWORD PTR [rip+0x143359c]        # 3b1db10 <GameCore::AI::BehaviorTree::NT_CONTRACT_DECORATOR-0xe3d8c>
    0x26ea574: cmp    DWORD PTR [rax],ebp
    0x26ea576: jne    26ea5ac
    0x26ea578: mov    rdi,r14
    0x26ea57b: mov    rsi,rbx
    0x26ea57e: call   1e8fca0 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int> const&)@plt>
    0x26ea583: lea    rsi,[rbx+0x10]
    0x26ea587: mov    rdi,r14
    0x26ea58a: call   1e697d0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26ea58f: lea    rsi,[rbx+0x20]
    0x26ea593: mov    rdi,r14
    0x26ea596: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea59b: lea    rsi,[rbx+0x30]
    0x26ea59f: mov    rdi,r14
    0x26ea5a2: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea5a7: jmp    26ea3f4
    0x26ea5ac: mov    rax,QWORD PTR [rip+0x142c81d]        # 3b16dd0 <GameCore::AI::BehaviorTree::NT_DECODE_TRIGGER-0xeaa70>
    0x26ea5b3: cmp    DWORD PTR [rax],ebp
    0x26ea5b5: jne    26ea61c
    0x26ea5b7: mov    rdi,r14
    0x26ea5ba: mov    rsi,rbx
    0x26ea5bd: call   1f5db70 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26ea5c2: lea    rsi,[rbx+0x10]
    0x26ea5c6: mov    rdi,r14
    0x26ea5c9: call   1f7bbb0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26ea5ce: lea    rsi,[rbx+0x20]
    0x26ea5d2: mov    rdi,r14
    0x26ea5d5: call   1f36cd0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26ea5da: lea    rsi,[rbx+0x30]
    0x26ea5de: mov    rdi,r14
    0x26ea5e1: call   1e210e0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26ea5e6: lea    rsi,[rbx+0x40]
    0x26ea5ea: mov    rdi,r14
    0x26ea5ed: call   1e02f30 <Serialization::OStream& Serialization::operator<< <unsigned int>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<unsigned int> const&)@plt>
    0x26ea5f2: lea    rsi,[rbx+0x50]
    0x26ea5f6: mov    rdi,r14
    0x26ea5f9: call   1f70810 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> const&)@plt>
    0x26ea5fe: lea    rsi,[rbx+0x60]
    0x26ea602: mov    rdi,r14
    0x26ea605: call   1e25180 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26ea60a: lea    rsi,[rbx+0x70]
    0x26ea60e: mov    rdi,r14
    0x26ea611: call   1f1be30 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26ea616: sub    rbx,0xffffffffffffff80
    0x26ea61a: jmp    26ea666
    0x26ea61c: mov    rax,QWORD PTR [rip+0x142cff5]        # 3b17618 <GameCore::AI::BehaviorTree::NT_DIPLOMACY-0xea2d8>
    0x26ea623: cmp    DWORD PTR [rax],ebp
    0x26ea625: jne    26ea676
    0x26ea627: mov    rdi,r14
    0x26ea62a: mov    rsi,rbx
    0x26ea62d: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea632: lea    rsi,[rbx+0x10]
    0x26ea636: mov    rdi,r14
    0x26ea639: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea63e: lea    rsi,[rbx+0x20]
    0x26ea642: mov    rdi,r14
    0x26ea645: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea64a: lea    rsi,[rbx+0x30]
    0x26ea64e: mov    rdi,r14
    0x26ea651: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea656: lea    rsi,[rbx+0x40]
    0x26ea65a: mov    rdi,r14
    0x26ea65d: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea662: add    rbx,0x50
    0x26ea666: mov    rdi,r14
    0x26ea669: mov    rsi,rbx
    0x26ea66c: call   1e8fca0 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int> const&)@plt>
    0x26ea671: jmp    26ea15b
    0x26ea676: mov    rax,QWORD PTR [rip+0x1425f13]        # 3b10590 <GameCore::AI::BehaviorTree::NT_FINDUNIT-0xf129c>
    0x26ea67d: cmp    DWORD PTR [rax],ebp
    0x26ea67f: jne    26ea6c4
    0x26ea681: mov    rdi,r14
    0x26ea684: mov    rsi,rbx
    0x26ea687: call   1f5db70 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26ea68c: lea    rsi,[rbx+0x30]
    0x26ea690: mov    rdi,r14
    0x26ea693: call   1ea5340 <Serialization::OStream& Serialization::operator<< <bool>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool> const&)@plt>
    0x26ea698: lea    rsi,[rbx+0x10]
    0x26ea69c: mov    rdi,r14
    0x26ea69f: call   1e58350 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const> const&)@plt>
    0x26ea6a4: lea    rsi,[rbx+0x20]
    0x26ea6a8: mov    rdi,r14
    0x26ea6ab: call   1e697d0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26ea6b0: add    rbx,0x40
    0x26ea6b4: mov    rdi,r14
    0x26ea6b7: mov    rsi,rbx
    0x26ea6ba: call   1e75620 <Serialization::OStream& Serialization::operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> const&)@plt>
    0x26ea6bf: jmp    26ea15b
    0x26ea6c4: mov    rax,QWORD PTR [rip+0x142be15]        # 3b164e0 <GameCore::AI::BehaviorTree::NT_NOTIFY_OWNER-0xeb350>
    0x26ea6cb: cmp    DWORD PTR [rax],ebp
    0x26ea6cd: jne    26ea6df
    0x26ea6cf: mov    rdi,r14
    0x26ea6d2: mov    rsi,rbx
    0x26ea6d5: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea6da: jmp    26ea15b
    0x26ea6df: mov    rax,QWORD PTR [rip+0x14315b2]        # 3b1bc98 <GameCore::AI::BehaviorTree::NT_BARBARIAN_SPAWN-0xe5b9c>
    0x26ea6e6: cmp    DWORD PTR [rax],ebp
    0x26ea6e8: jne    26ea706
    0x26ea6ea: mov    rdi,r14
    0x26ea6ed: mov    rsi,rbx
    0x26ea6f0: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea6f5: lea    rsi,[rbx+0x10]
    0x26ea6f9: mov    rdi,r14
    0x26ea6fc: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea701: jmp    26ea454
    0x26ea706: mov    rax,QWORD PTR [rip+0x1431473]        # 3b1bb80 <GameCore::AI::BehaviorTree::NT_PLAYER_ABILITY_DECORATOR-0xe5d98>
    0x26ea70d: cmp    DWORD PTR [rax],ebp
    0x26ea70f: jne    26ea72d
    0x26ea711: mov    rdi,r14
    0x26ea714: mov    rsi,rbx
    0x26ea717: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea71c: lea    rsi,[rbx+0x10]
    0x26ea720: mov    rdi,r14
    0x26ea723: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea728: jmp    26ea1b4
    0x26ea72d: mov    rax,QWORD PTR [rip+0x14269ac]        # 3b110e0 <GameCore::AI::BehaviorTree::NT_RECRUIT_UNITS-0xf0784>
    0x26ea734: cmp    DWORD PTR [rax],ebp
    0x26ea736: jne    26ea7e5
    0x26ea73c: mov    rdi,r14
    0x26ea73f: mov    rsi,rbx
    0x26ea742: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea747: mov    rsi,rbx
    0x26ea74a: sub    rsi,0xffffffffffffff80
    0x26ea74e: mov    rdi,r14
    0x26ea751: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ea756: lea    rsi,[rbx+0x84]
    0x26ea75d: mov    rdi,r14
    0x26ea760: call   1f5fbd0 <Serialization::OStream& Serialization::OStream::operator<< <int>(int const&)@plt>
    0x26ea765: lea    rsi,[rbx+0x88]
    0x26ea76c: mov    rdi,r14
    0x26ea76f: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x26ea774: lea    rsi,[rbx+0x10]
    0x26ea778: mov    rdi,r14
    0x26ea77b: call   1e8fca0 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int> const&)@plt>
    0x26ea780: lea    rsi,[rbx+0x20]
    0x26ea784: mov    rdi,r14
    0x26ea787: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea78c: lea    rsi,[rbx+0x30]
    0x26ea790: mov    rdi,r14
    0x26ea793: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea798: lea    rsi,[rbx+0x40]
    0x26ea79c: mov    rdi,r14
    0x26ea79f: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea7a4: lea    rsi,[rbx+0x50]
    0x26ea7a8: mov    rdi,r14
    0x26ea7ab: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea7b0: lea    rsi,[rbx+0x60]
    0x26ea7b4: mov    rdi,r14
    0x26ea7b7: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea7bc: lea    rsi,[rbx+0x70]
    0x26ea7c0: mov    rdi,r14
    0x26ea7c3: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea7c8: mov    ebx,DWORD PTR [rbx+0x8c]
    0x26ea7ce: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26ea7d3: mov    rdi,r14
    0x26ea7d6: mov    esi,ebx
    0x26ea7d8: mov    rdx,rax
    0x26ea7db: call   1f21600 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x26ea7e0: jmp    26ea15b
    0x26ea7e5: mov    rax,QWORD PTR [rip+0x1435494]        # 3b1fc80 <GameCore::AI::BehaviorTree::NT_RESERVE_PLOT-0xe1c34>
    0x26ea7ec: cmp    DWORD PTR [rax],ebp
    0x26ea7ee: jne    26ea834
    0x26ea7f0: mov    rdi,r14
    0x26ea7f3: mov    rsi,rbx
    0x26ea7f6: call   1e58350 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const> const&)@plt>
    0x26ea7fb: lea    rsi,[rbx+0x10]
    0x26ea7ff: mov    rdi,r14
    0x26ea802: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea807: lea    rsi,[rbx+0x20]
    0x26ea80b: mov    rdi,r14
    0x26ea80e: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26ea813: lea    rsi,[rbx+0x30]
    0x26ea817: mov    rdi,r14
    0x26ea81a: call   1e75620 <Serialization::OStream& Serialization::operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> const&)@plt>
    0x26ea81f: lea    rsi,[rbx+0x40]
    0x26ea823: mov    rdi,r14
    0x26ea826: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ea82b: add    rbx,0x44
    0x26ea82f: jmp    26ea404
    0x26ea834: mov    rax,QWORD PTR [rip+0x14201bd]        # 3b0a9f8 <GameCore::AI::BehaviorTree::NT_RUNTREE-0xf6e40>
    0x26ea83b: cmp    DWORD PTR [rax],ebp
    0x26ea83d: jne    26ea86b
    0x26ea83f: mov    rdi,r14
    0x26ea842: mov    rsi,rbx
    0x26ea845: call   1e75620 <Serialization::OStream& Serialization::operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> const&)@plt>
    0x26ea84a: lea    rsi,[rbx+0x10]
    0x26ea84e: mov    rdi,r14
    0x26ea851: call   1e75620 <Serialization::OStream& Serialization::operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> const&)@plt>
    0x26ea856: lea    rsi,[rbx+0x24]
    0x26ea85a: mov    rdi,r14
    0x26ea85d: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x26ea862: add    rbx,0x20
    0x26ea866: jmp    26ea404
    0x26ea86b: mov    rax,QWORD PTR [rip+0x14338ee]        # 3b1e160 <GameCore::AI::BehaviorTree::NT_CHOOSE_CITY-0xe36e4>
    0x26ea872: cmp    DWORD PTR [rax],ebp
    0x26ea874: jne    26ea8b6
    0x26ea876: mov    rdi,r14
    0x26ea879: mov    rsi,rbx
    0x26ea87c: call   1e372b0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26ea881: lea    rsi,[rbx+0x10]
    0x26ea885: mov    rdi,r14
    0x26ea888: call   1e8fca0 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int> const&)@plt>
    0x26ea88d: lea    rsi,[rbx+0x20]
    0x26ea891: mov    rdi,r14
    0x26ea894: call   1e210e0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26ea899: lea    rsi,[rbx+0x30]
    0x26ea89d: mov    rdi,r14
    0x26ea8a0: call   1f70810 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> const&)@plt>
    0x26ea8a5: lea    rsi,[rbx+0x40]
    0x26ea8a9: mov    rdi,r14
    0x26ea8ac: call   1f70810 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> const&)@plt>
    0x26ea8b1: jmp    26ea347
    0x26ea8b6: mov    rax,QWORD PTR [rip+0x14332f3]        # 3b1dbb0 <GameCore::AI::BehaviorTree::NT_BUILDIMPROVEMENT-0xe3c98>
    0x26ea8bd: cmp    DWORD PTR [rax],ebp
    0x26ea8bf: jne    26ea91d
    0x26ea8c1: mov    rdi,r14
    0x26ea8c4: mov    rsi,rbx
    0x26ea8c7: call   1e610d0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26ea8cc: lea    rsi,[rbx+0x20]
    0x26ea8d0: mov    rdi,r14
    0x26ea8d3: call   1ea56e0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26ea8d8: lea    rsi,[rbx+0x10]
    0x26ea8dc: mov    rdi,r14
    0x26ea8df: call   1e58350 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const> const&)@plt>
    0x26ea8e4: lea    rsi,[rbx+0x30]
    0x26ea8e8: mov    rdi,r14
    0x26ea8eb: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea8f0: lea    rsi,[rbx+0x40]
    0x26ea8f4: mov    rdi,r14
    0x26ea8f7: call   1e58350 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const> const&)@plt>
    0x26ea8fc: lea    rsi,[rbx+0x50]
    0x26ea900: mov    rdi,r14
    0x26ea903: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ea908: lea    rsi,[rbx+0x54]
    0x26ea90c: mov    rdi,r14
    0x26ea90f: call   1f5a770 <void Serialization::EnumToStream<GameCore::ImprovementTypes>(Serialization::OStream&, GameCore::ImprovementTypes const&)@plt>
    0x26ea914: add    rbx,0x58
    0x26ea918: jmp    26ea1c4
    0x26ea91d: mov    rax,QWORD PTR [rip+0x1435e14]        # 3b20738 <GameCore::AI::BehaviorTree::NT_BUILDMILITARYIMPROVEMENT-0xe1114>
    0x26ea924: cmp    DWORD PTR [rax],ebp
    0x26ea926: jne    26ea965
    0x26ea928: mov    rdi,r14
    0x26ea92b: mov    rsi,rbx
    0x26ea92e: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea933: lea    rsi,[rbx+0x10]
    0x26ea937: mov    rdi,r14
    0x26ea93a: call   1e75620 <Serialization::OStream& Serialization::operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> const&)@plt>
    0x26ea93f: lea    rsi,[rbx+0x20]
    0x26ea943: mov    rdi,r14
    0x26ea946: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26ea94b: mov    ebx,DWORD PTR [rbx+0x24]
    0x26ea94e: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26ea953: mov    rdi,r14
    0x26ea956: mov    esi,ebx
    0x26ea958: mov    rdx,rax
    0x26ea95b: call   1ed4e60 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x26ea960: jmp    26ea15b
    0x26ea965: mov    rax,QWORD PTR [rip+0x141d264]        # 3b07bd0 <GameCore::AI::BehaviorTree::NT_BUILDPRODUCTION-0xf9c80>
    0x26ea96c: cmp    DWORD PTR [rax],ebp
    0x26ea96e: jne    26ea990
    0x26ea970: mov    rdi,r14
    0x26ea973: mov    rsi,rbx
    0x26ea976: call   1e58350 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const> const&)@plt>
    0x26ea97b: lea    rsi,[rbx+0x10]
    0x26ea97f: mov    rdi,r14
    0x26ea982: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea987: add    rbx,0x20
    0x26ea98b: jmp    26ea047
    0x26ea990: mov    rax,QWORD PTR [rip+0x142a099]        # 3b14a30 <GameCore::AI::BehaviorTree::NT_LOCK_UNITS-0xecebc>
    0x26ea997: cmp    DWORD PTR [rax],ebp
    0x26ea999: jne    26ea9af
    0x26ea99b: mov    rdi,r14
    0x26ea99e: mov    rsi,rbx
    0x26ea9a1: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea9a6: add    rbx,0x10
    0x26ea9aa: jmp    26ea458
    0x26ea9af: mov    rax,QWORD PTR [rip+0x142ae9a]        # 3b15850 <GameCore::AI::BehaviorTree::NT_MAKE_FORMATION-0xec058>
    0x26ea9b6: cmp    DWORD PTR [rax],ebp
    0x26ea9b8: jne    26ea9ee
    0x26ea9ba: mov    rdi,r14
    0x26ea9bd: mov    rsi,rbx
    0x26ea9c0: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ea9c5: lea    rsi,[rbx+0x10]
    0x26ea9c9: mov    rdi,r14
    0x26ea9cc: call   1e75620 <Serialization::OStream& Serialization::operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> const&)@plt>
    0x26ea9d1: lea    rsi,[rbx+0x20]
    0x26ea9d5: mov    rdi,r14
    0x26ea9d8: call   1e75620 <Serialization::OStream& Serialization::operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> const&)@plt>
    0x26ea9dd: lea    rsi,[rbx+0x30]
    0x26ea9e1: mov    rdi,r14
    0x26ea9e4: call   1e75620 <Serialization::OStream& Serialization::operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> const&)@plt>
    0x26ea9e9: jmp    26ea6b0
    0x26ea9ee: mov    rax,QWORD PTR [rip+0x142e53b]        # 3b18f30 <GameCore::AI::BehaviorTree::NT_MOVEUNIT-0xe8924>
    0x26ea9f5: cmp    DWORD PTR [rax],ebp
    0x26ea9f7: jne    26eaa3d
    0x26ea9f9: mov    rdi,r14
    0x26ea9fc: mov    rsi,rbx
    0x26ea9ff: call   1e610d0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26eaa04: lea    rsi,[rbx+0x10]
    0x26eaa08: mov    rdi,r14
    0x26eaa0b: call   1e58350 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const> const&)@plt>
    0x26eaa10: lea    rsi,[rbx+0x20]
    0x26eaa14: mov    rdi,r14
    0x26eaa17: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26eaa1c: lea    rsi,[rbx+0x30]
    0x26eaa20: mov    rdi,r14
    0x26eaa23: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26eaa28: lea    rsi,[rbx+0x50]
    0x26eaa2c: mov    rdi,r14
    0x26eaa2f: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26eaa34: add    rbx,0x40
    0x26eaa38: jmp    26ea6cf
    0x26eaa3d: mov    rax,QWORD PTR [rip+0x1435054]        # 3b1fa98 <GameCore::AI::BehaviorTree::NT_PROTECT_UNIT-0xe1e14>
    0x26eaa44: cmp    DWORD PTR [rax],ebp
    0x26eaa46: jne    26eaa64
    0x26eaa48: mov    rdi,r14
    0x26eaa4b: mov    rsi,rbx
    0x26eaa4e: call   1e610d0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26eaa53: lea    rsi,[rbx+0x10]
    0x26eaa57: mov    rdi,r14
    0x26eaa5a: call   1ef2f60 <Serialization::OStream& Serialization::operator<< <FixedPointT<8u> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const> const&)@plt>
    0x26eaa5f: jmp    26ea862
    0x26eaa64: mov    rax,QWORD PTR [rip+0x1431e2d]        # 3b1c898 <GameCore::AI::BehaviorTree::NT_PURCHASE_PLOT-0xe4fc8>
    0x26eaa6b: cmp    DWORD PTR [rax],ebp
    0x26eaa6d: jne    26eaabe
    0x26eaa6f: mov    rdi,r14
    0x26eaa72: mov    rsi,rbx
    0x26eaa75: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26eaa7a: lea    rsi,[rbx+0x10]
    0x26eaa7e: mov    rdi,r14
    0x26eaa81: call   1e58350 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const> const&)@plt>
    0x26eaa86: lea    rsi,[rbx+0x20]
    0x26eaa8a: mov    rdi,r14
    0x26eaa8d: call   1e8fca0 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int> const&)@plt>
    0x26eaa92: lea    rsi,[rbx+0x30]
    0x26eaa96: mov    rdi,r14
    0x26eaa99: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26eaa9e: lea    rsi,[rbx+0x34]
    0x26eaaa2: mov    rdi,r14
    0x26eaaa5: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x26eaaaa: add    rbx,0x38
    0x26eaaae: mov    rdi,r14
    0x26eaab1: mov    rsi,rbx
    0x26eaab4: call   1e8d360 <Serialization::operator<<(Serialization::OStream&, GameCore::PlayerTypes const&)@plt>
    0x26eaab9: jmp    26ea15b
    0x26eaabe: mov    rax,QWORD PTR [rip+0x141c8ab]        # 3b07370 <GameCore::AI::BehaviorTree::NT_NOT-0xfa4ec>
    0x26eaac5: cmp    DWORD PTR [rax],ebp
    0x26eaac7: je     26ea15b
    0x26eaacd: mov    rax,QWORD PTR [rip+0x141f61c]        # 3b0a0f0 <GameCore::AI::BehaviorTree::NT_TURNLIMIT_DECORATOR-0xf77a0>
    0x26eaad4: cmp    DWORD PTR [rax],ebp
    0x26eaad6: jne    26eab04
    0x26eaad8: mov    rdi,r14
    0x26eaadb: mov    rsi,rbx
    0x26eaade: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26eaae3: lea    rsi,[rbx+0x10]
    0x26eaae7: mov    rdi,r14
    0x26eaaea: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26eaaef: lea    rsi,[rbx+0x20]
    0x26eaaf3: mov    rdi,r14
    0x26eaaf6: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26eaafb: add    rbx,0x30
    0x26eaaff: jmp    26ea404
    0x26eab04: mov    rax,QWORD PTR [rip+0x142815d]        # 3b12c68 <GameCore::AI::BehaviorTree::NT_OPERATION_MOVE_ATTACK-0xeec00>
    0x26eab0b: cmp    DWORD PTR [rax],ebp
    0x26eab0d: jne    26eab4a
    0x26eab0f: mov    rdi,r14
    0x26eab12: mov    rsi,rbx
    0x26eab15: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26eab1a: lea    rsi,[rbx+0x10]
    0x26eab1e: mov    rdi,r14
    0x26eab21: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26eab26: lea    rsi,[rbx+0x20]
    0x26eab2a: mov    rdi,r14
    0x26eab2d: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26eab32: lea    rsi,[rbx+0x30]
    0x26eab36: mov    rdi,r14
    0x26eab39: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26eab3e: lea    rsi,[rbx+0x40]
    0x26eab42: mov    rdi,r14
    0x26eab45: jmp    26ea342
    0x26eab4a: mov    rax,QWORD PTR [rip+0x142b097]        # 3b15be8 <GameCore::AI::BehaviorTree::NT_CHOOSE_IMPROVEMENT-0xebc84>
    0x26eab51: cmp    DWORD PTR [rax],ebp
    0x26eab53: jne    26eab98
    0x26eab55: mov    rdi,r14
    0x26eab58: mov    rsi,rbx
    0x26eab5b: call   1ea56e0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26eab60: lea    rsi,[rbx+0x10]
    0x26eab64: mov    rdi,r14
    0x26eab67: call   1f5db70 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26eab6c: lea    rsi,[rbx+0x20]
    0x26eab70: mov    rdi,r14
    0x26eab73: call   1f70810 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> const&)@plt>
    0x26eab78: lea    rsi,[rbx+0x30]
    0x26eab7c: mov    rdi,r14
    0x26eab7f: call   1f36cd0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26eab84: add    rbx,0x40
    0x26eab88: mov    rdi,r14
    0x26eab8b: mov    rsi,rbx
    0x26eab8e: call   1faa960 <void Serialization::EnumToStream<GameCore::UnitTypes>(Serialization::OStream&, GameCore::UnitTypes const&)@plt>
    0x26eab93: jmp    26ea15b
    0x26eab98: mov    rax,QWORD PTR [rip+0x141cc81]        # 3b07820 <GameCore::AI::BehaviorTree::NT_CANCEL_CONTRACT-0xfa0c8>
    0x26eab9f: cmp    DWORD PTR [rax],ebp
    0x26eaba1: je     26ea666
    0x26eaba7: mov    rax,QWORD PTR [rip+0x142d582]        # 3b18130 <GameCore::AI::BehaviorTree::NT_DIFFICULTY_DECORATOR-0xe9744>
    0x26eabae: cmp    DWORD PTR [rax],ebp
    0x26eabb0: jne    26eac10
    0x26eabb2: mov    rdi,r14
    0x26eabb5: mov    rsi,rbx
    0x26eabb8: call   1e75620 <Serialization::OStream& Serialization::operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> const&)@plt>
    0x26eabbd: lea    rsi,[rbx+0x10]
    0x26eabc1: mov    rdi,r14
    0x26eabc4: call   1e75620 <Serialization::OStream& Serialization::operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> const&)@plt>
    0x26eabc9: lea    rsi,[rbx+0x20]
    0x26eabcd: mov    rdi,r14
    0x26eabd0: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26eabd5: lea    rsi,[rbx+0x30]
    0x26eabd9: mov    rdi,r14
    0x26eabdc: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26eabe1: mov    ebp,DWORD PTR [rbx+0x40]
    0x26eabe4: call   1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>
    0x26eabe9: mov    rdi,r14
    0x26eabec: mov    esi,ebp
    0x26eabee: mov    rdx,rax
    0x26eabf1: call   1e64da0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x26eabf6: mov    ebx,DWORD PTR [rbx+0x44]
    0x26eabf9: call   1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>
    0x26eabfe: mov    rdi,r14
    0x26eac01: mov    esi,ebx
    0x26eac03: mov    rdx,rax
    0x26eac06: call   1e64da0 <void Serialization::WriteIndexToHash<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(Serialization::OStream&, unsigned int, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x26eac0b: jmp    26ea15b
    0x26eac10: mov    rax,QWORD PTR [rip+0x1432851]        # 3b1d468 <GameCore::AI::BehaviorTree::NT_HAS_GREAT_PERSON-0xe4478>
    0x26eac17: cmp    DWORD PTR [rax],ebp
    0x26eac19: jne    26eac2c
    0x26eac1b: mov    rdi,r14
    0x26eac1e: mov    rsi,rbx
    0x26eac21: call   1e75620 <Serialization::OStream& Serialization::operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> const&)@plt>
    0x26eac26: add    rbx,0x10
    0x26eac2a: jmp    26eac37
    0x26eac2c: mov    rax,QWORD PTR [rip+0x142680d]        # 3b11440 <GameCore::AI::BehaviorTree::NT_USE_GREAT_PERSON-0xf04a4>
    0x26eac33: cmp    DWORD PTR [rax],ebp
    0x26eac35: jne    26eac47
    0x26eac37: mov    rdi,r14
    0x26eac3a: mov    rsi,rbx
    0x26eac3d: call   1f37b70 <void Serialization::EnumToStream<GameCore::GreatPersonClassTypes>(Serialization::OStream&, GameCore::GreatPersonClassTypes const&)@plt>
    0x26eac42: jmp    26ea15b
    0x26eac47: mov    rax,QWORD PTR [rip+0x1426e1a]        # 3b11a68 <GameCore::AI::BehaviorTree::NT_HAS_INQUISITION-0xefeb4>
    0x26eac4e: cmp    DWORD PTR [rax],ebp
    0x26eac50: je     26ea6cf
    0x26eac56: mov    rax,QWORD PTR [rip+0x142efd3]        # 3b19c30 <GameCore::AI::BehaviorTree::NT_LAUNCH_INQUISITION-0xe7cf0>
    0x26eac5d: cmp    DWORD PTR [rax],ebp
    0x26eac5f: jne    26eac71
    0x26eac61: mov    rdi,r14
    0x26eac64: mov    rsi,rbx
    0x26eac67: call   1e610d0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26eac6c: jmp    26ea15b
    0x26eac71: mov    rax,QWORD PTR [rip+0x1424790]        # 3b0f408 <GameCore::AI::BehaviorTree::NT_WILL_USE_NUKES-0xf251c>
    0x26eac78: cmp    DWORD PTR [rax],ebp
    0x26eac7a: je     26ea15b
    0x26eac80: mov    rax,QWORD PTR [rip+0x141e5c1]        # 3b09248 <GameCore::AI::BehaviorTree::NT_OPERATION_LAUNCH_NUKES-0xf86e0>
    0x26eac87: cmp    DWORD PTR [rax],ebp
    0x26eac89: je     26ea458
    0x26eac8f: mov    rax,QWORD PTR [rip+0x141e83a]        # 3b094d0 <GameCore::AI::BehaviorTree::NT_SETTLE_ACTION-0xf83a8>
    0x26eac96: cmp    DWORD PTR [rax],ebp
    0x26eac98: jne    26eacae
    0x26eac9a: mov    rdi,r14
    0x26eac9d: mov    rsi,rbx
    0x26eaca0: call   1e610d0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26eaca5: add    rbx,0x10
    0x26eaca9: jmp    26ea047
    0x26eacae: mov    rax,QWORD PTR [rip+0x1427733]        # 3b123e8 <GameCore::AI::BehaviorTree::NT_SPY_CHOOSE_MISSION-0xef518>
    0x26eacb5: cmp    DWORD PTR [rax],ebp
    0x26eacb7: jne    26eaccd
    0x26eacb9: mov    rdi,r14
    0x26eacbc: mov    rsi,rbx
    0x26eacbf: call   1e8fca0 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int> const&)@plt>
    0x26eacc4: add    rbx,0x10
    0x26eacc8: jmp    26ea6cf
    0x26eaccd: mov    rax,QWORD PTR [rip+0x142c1fc]        # 3b16ed0 <GameCore::AI::BehaviorTree::NT_SPY_DO_OPERATION-0xeaa34>
    0x26eacd4: cmp    DWORD PTR [rax],ebp
    0x26eacd6: jne    26ead10
    0x26eacd8: mov    rdi,r14
    0x26eacdb: mov    rsi,rbx
    0x26eacde: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26eace3: lea    rsi,[rbx+0x10]
    0x26eace7: mov    rdi,r14
    0x26eacea: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26eacef: lea    rsi,[rbx+0x20]
    0x26eacf3: mov    rdi,r14
    0x26eacf6: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26eacfb: lea    rsi,[rbx+0x30]
    0x26eacff: mov    rdi,r14
    0x26ead02: call   1e012a0 <Serialization::OStream& Serialization::OStream::operator<< <bool>(bool const&)@plt>
    0x26ead07: add    rbx,0x31
    0x26ead0b: jmp    26ea1c4
    0x26ead10: mov    rax,QWORD PTR [rip+0x141fcd1]        # 3b0a9e8 <GameCore::AI::BehaviorTree::NT_SPY_MOVE_TO_CITY-0xf6f20>
    0x26ead17: cmp    DWORD PTR [rax],ebp
    0x26ead19: jne    26ead37
    0x26ead1b: mov    rdi,r14
    0x26ead1e: mov    rsi,rbx
    0x26ead21: call   1e58350 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const> const&)@plt>
    0x26ead26: lea    rsi,[rbx+0x10]
    0x26ead2a: mov    rdi,r14
    0x26ead2d: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26ead32: jmp    26ea862
    0x26ead37: mov    rax,QWORD PTR [rip+0x1436882]        # 3b215c0 <GameCore::AI::BehaviorTree::NT_CHECK_PLOT-0xe02bc>
    0x26ead3e: cmp    DWORD PTR [rax],ebp
    0x26ead40: jne    26eadb5
    0x26ead42: mov    rdi,r14
    0x26ead45: mov    rsi,rbx
    0x26ead48: call   1e58350 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const> const&)@plt>
    0x26ead4d: lea    rsi,[rbx+0x10]
    0x26ead51: mov    rdi,r14
    0x26ead54: call   1e89f30 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26ead59: lea    rsi,[rbx+0x20]
    0x26ead5d: mov    rdi,r14
    0x26ead60: call   1e372b0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26ead65: lea    rsi,[rbx+0x30]
    0x26ead69: mov    rdi,r14
    0x26ead6c: call   1ea56e0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26ead71: lea    rsi,[rbx+0x40]
    0x26ead75: mov    rdi,r14
    0x26ead78: call   1ea5340 <Serialization::OStream& Serialization::operator<< <bool>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool> const&)@plt>
    0x26ead7d: lea    rsi,[rbx+0x50]
    0x26ead81: mov    rdi,r14
    0x26ead84: call   1f5db70 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26ead89: lea    rsi,[rbx+0x60]
    0x26ead8d: mov    rdi,r14
    0x26ead90: call   1f70810 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> const&)@plt>
    0x26ead95: lea    rsi,[rbx+0x70]
    0x26ead99: mov    rdi,r14
    0x26ead9c: call   1faa960 <void Serialization::EnumToStream<GameCore::UnitTypes>(Serialization::OStream&, GameCore::UnitTypes const&)@plt>
    0x26eada1: add    rbx,0x74
    0x26eada5: mov    rdi,r14
    0x26eada8: mov    rsi,rbx
    0x26eadab: call   1e1ae80 <void Serialization::EnumToStream<GameCore::FeatureTypes>(Serialization::OStream&, GameCore::FeatureTypes const&)@plt>
    0x26eadb0: jmp    26ea15b
    0x26eadb5: mov    rax,QWORD PTR [rip+0x141aecc]        # 3b05c88 <GameCore::AI::BehaviorTree::NT_CLEAR_PLOT-0xfbbf8>
    0x26eadbc: cmp    DWORD PTR [rax],ebp
    0x26eadbe: jne    26eadf8
    0x26eadc0: mov    rdi,r14
    0x26eadc3: mov    rsi,rbx
    0x26eadc6: call   1e610d0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const> const&)@plt>
    0x26eadcb: lea    rsi,[rbx+0x10]
    0x26eadcf: mov    rdi,r14
    0x26eadd2: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26eadd7: lea    rsi,[rbx+0x20]
    0x26eaddb: mov    rdi,r14
    0x26eadde: call   1e58350 <Serialization::OStream& Serialization::operator<< <GameCore::PlotCoord const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const> const&)@plt>
    0x26eade3: lea    rsi,[rbx+0x30]
    0x26eade7: mov    rdi,r14
    0x26eadea: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26eadef: add    rbx,0x40
    0x26eadf3: jmp    26ea047
    0x26eadf8: mov    rax,QWORD PTR [rip+0x141fc29]        # 3b0aa28 <GameCore::AI::BehaviorTree::NT_BARBARIAN_RECRUIT-0xf6e5c>
    0x26eadff: cmp    DWORD PTR [rax],ebp
    0x26eae01: jne    26eae47
    0x26eae03: mov    rdi,r14
    0x26eae06: mov    rsi,rbx
    0x26eae09: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26eae0e: lea    rsi,[rbx+0x10]
    0x26eae12: mov    rdi,r14
    0x26eae15: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26eae1a: lea    rsi,[rbx+0x20]
    0x26eae1e: mov    rdi,r14
    0x26eae21: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26eae26: lea    rsi,[rbx+0x30]
    0x26eae2a: mov    rdi,r14
    0x26eae2d: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26eae32: lea    rsi,[rbx+0x40]
    0x26eae36: mov    rdi,r14
    0x26eae39: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26eae3e: add    rbx,0x50
    0x26eae42: jmp    26ea458
    0x26eae47: mov    rax,QWORD PTR [rip+0x141cd72]        # 3b07bc0 <GameCore::AI::BehaviorTree::NT_INTERVAL_DECORATOR-0xf9cc8>
    0x26eae4e: cmp    DWORD PTR [rax],ebp
    0x26eae50: jne    26eae66
    0x26eae52: mov    rdi,r14
    0x26eae55: mov    rsi,rbx
    0x26eae58: call   1f72ef0 <Serialization::OStream& Serialization::operator<< <int const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int const> const&)@plt>
    0x26eae5d: add    rbx,0x10
    0x26eae61: jmp    26ea404
    0x26eae66: mov    rax,QWORD PTR [rip+0x142f69b]        # 3b1a508 <GameCore::AI::BehaviorTree::NT_CITY_ATTACK_UNITS-0xe73a8>
    0x26eae6d: cmp    DWORD PTR [rax],ebp
    0x26eae6f: jne    26eae9c
    0x26eae71: mov    rdi,r14
    0x26eae74: mov    rsi,rbx
    0x26eae77: call   1e75620 <Serialization::OStream& Serialization::operator<< <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> const&)@plt>
    0x26eae7c: lea    rsi,[rbx+0x10]
    0x26eae80: mov    rdi,r14
    0x26eae83: call   1e20270 <Serialization::OStream& Serialization::OStream::operator<< <unsigned int>(unsigned int const&)@plt>
    0x26eae88: add    rbx,0x14
    0x26eae8c: mov    rdi,r14
    0x26eae8f: mov    rsi,rbx
    0x26eae92: call   1ea6160 <Serialization::operator<<(Serialization::OStream&, GameCore::UnitTypes const&)@plt>
    0x26eae97: jmp    26ea15b
    0x26eae9c: mov    rax,QWORD PTR [rip+0x142af45]        # 3b15de8 <GameCore::AI::BehaviorTree::NT_IS_AT_WAR-0xebae8>
    0x26eaea3: cmp    DWORD PTR [rax],ebp
    0x26eaea5: jne    26eaedf
    0x26eaea7: mov    rdi,r14
    0x26eaeaa: mov    rsi,rbx
    0x26eaead: call   1e8fca0 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int> const&)@plt>
    0x26eaeb2: lea    rsi,[rbx+0x10]
    0x26eaeb6: mov    rdi,r14
    0x26eaeb9: call   1ea5340 <Serialization::OStream& Serialization::operator<< <bool>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool> const&)@plt>
    0x26eaebe: lea    rsi,[rbx+0x20]
    0x26eaec2: mov    rdi,r14
    0x26eaec5: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26eaeca: lea    rsi,[rbx+0x30]
    0x26eaece: mov    rdi,r14
    0x26eaed1: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26eaed6: add    rbx,0x40
    0x26eaeda: jmp    26ea404
    0x26eaedf: mov    rax,QWORD PTR [rip+0x141d82a]        # 3b08710 <GameCore::AI::BehaviorTree::NT_IS_NEAR_FALLOUT-0xf921c>
    0x26eaee6: cmp    DWORD PTR [rax],ebp
    0x26eaee8: je     26ea666
    0x26eaeee: mov    rax,QWORD PTR [rip+0x142c1b3]        # 3b170a8 <GameCore::AI::BehaviorTree::NT_LUA_SCRIPT-0xea888>
    0x26eaef5: cmp    DWORD PTR [rax],ebp
    0x26eaef7: je     26ea6b4
    0x26eaefd: mov    rax,QWORD PTR [rip+0x142d06c]        # 3b17f70 <GameCore::AI::BehaviorTree::NT_FIND_TARGETS-0xe9964>
    0x26eaf04: cmp    DWORD PTR [rax],ebp
    0x26eaf06: jne    26eaf40
    0x26eaf08: mov    rdi,r14
    0x26eaf0b: mov    rsi,rbx
    0x26eaf0e: call   1f68ec0 <Serialization::OStream& Serialization::operator<< <bool const>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<bool const> const&)@plt>
    0x26eaf13: lea    rsi,[rbx+0x10]
    0x26eaf17: mov    rdi,r14
    0x26eaf1a: call   1e210e0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26eaf1f: lea    rsi,[rbx+0x20]
    0x26eaf23: mov    rdi,r14
    0x26eaf26: call   1f7bbb0 <Serialization::OStream& Serialization::operator<< <Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > > const&)@plt>
    0x26eaf2b: lea    rsi,[rbx+0x30]
    0x26eaf2f: mov    rdi,r14
    0x26eaf32: call   1e8fca0 <Serialization::OStream& Serialization::operator<< <int>(Serialization::OStream&, GameCore::AI::BehaviorTree::SharedData<int> const&)@plt>
    0x26eaf37: add    rbx,0x40
    0x26eaf3b: jmp    26ea404
    0x26eaf40: mov    rax,QWORD PTR [rip+0x141c2b9]        # 3b07200 <GameCore::AI::BehaviorTree::NT_HAS_VALID_TARGET-0xfa6d8>
    0x26eaf47: cmp    DWORD PTR [rax],ebp
    0x26eaf49: je     26ea15b
    0x26eaf4f: mov    rax,QWORD PTR [rip+0x14241d2]        # 3b0f128 <GameCore::AI::BehaviorTree::NT_UPGRADE_UNITS-0xf27b4>
    0x26eaf56: cmp    DWORD PTR [rax],ebp
    0x26eaf58: je     26ea458
    0x26eaf5e: jmp    26ea15b
    */
    Simulation::MessageStream::Write(stream.bytes, 33);
    nodeFields(stream, node, value);
}

// Linux XP2 RVA 0x26eb070
void NodeData::ReadNodeData(Serialization::IStream & stream, GameCore::AI::BehaviorTree::NODE_TYPE node) {
    /* XP2 assembly
    0x26eb070: push   rbp
    0x26eb071: push   r15
    0x26eb073: push   r14
    0x26eb075: push   rbx
    0x26eb076: sub    rsp,0x18
    0x26eb07a: mov    ebp,edx
    0x26eb07c: mov    r14,rsi
    0x26eb07f: mov    r15,rdi
    0x26eb082: lea    rsi,[rsp+0x4]
    0x26eb087: mov    rdi,r14
    0x26eb08a: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26eb08f: mov    rax,QWORD PTR [rip+0x142dd5a]        # 3b18df0 <GameCore::AI::BehaviorTree::NT_CONCURRENT-0xe8a28>
    0x26eb096: cmp    DWORD PTR [rax],ebp
    0x26eb098: jne    26eb0f8
    0x26eb09a: mov    rdi,r14
    0x26eb09d: mov    rsi,r15
    0x26eb0a0: call   1f07350 <Serialization::IStream& Serialization::operator>><int>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int>&)@plt>
    0x26eb0a5: lea    rbp,[r15+0x10]
    0x26eb0a9: mov    ebx,DWORD PTR [rsp+0x4]
    0x26eb0ad: mov    DWORD PTR [rsp],0xd
    0x26eb0b4: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26eb0b9: mov    QWORD PTR [rsp+0x8],rax
    0x26eb0be: mov    QWORD PTR [rsp+0x10],rdx
    0x26eb0c3: mov    rcx,rsp
    0x26eb0c6: lea    r8,[rsp+0x8]
    0x26eb0cb: mov    rdi,r14
    0x26eb0ce: mov    rsi,rbp
    0x26eb0d1: mov    edx,ebx
    0x26eb0d3: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26eb0d8: lea    rsi,[r15+0x20]
    0x26eb0dc: mov    rdi,r14
    0x26eb0df: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26eb0e4: add    r15,0x24
    0x26eb0e8: mov    rdi,r14
    0x26eb0eb: mov    rsi,r15
    0x26eb0ee: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26eb0f3: jmp    26eb214
    0x26eb0f8: mov    rax,QWORD PTR [rip+0x142cc09]        # 3b17d08 <GameCore::AI::BehaviorTree::NT_PRIORITY-0xe9b14>
    0x26eb0ff: cmp    DWORD PTR [rax],ebp
    0x26eb101: je     26eb214
    0x26eb107: mov    rax,QWORD PTR [rip+0x142b27a]        # 3b16388 <GameCore::AI::BehaviorTree::NT_SEQUENCE-0xeb498>
    0x26eb10e: cmp    DWORD PTR [rax],ebp
    0x26eb110: jne    26eb122
    0x26eb112: mov    rdi,r14
    0x26eb115: mov    rsi,r15
    0x26eb118: call   1e05160 <Serialization::IStream& Serialization::operator>><bool>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool>&)@plt>
    0x26eb11d: jmp    26eb214
    0x26eb122: mov    rax,QWORD PTR [rip+0x141eb8f]        # 3b09cb8 <GameCore::AI::BehaviorTree::NT_ADDGOALTECH-0xf7b6c>
    0x26eb129: cmp    DWORD PTR [rax],ebp
    0x26eb12b: jne    26eb21f
    0x26eb131: mov    rdi,r14
    0x26eb134: mov    rsi,r15
    0x26eb137: call   1edef40 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26eb13c: lea    rsi,[r15+0x10]
    0x26eb140: mov    rdi,r14
    0x26eb143: call   1e5ba10 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26eb148: lea    rsi,[r15+0x20]
    0x26eb14c: mov    rdi,r14
    0x26eb14f: call   1ed5dd0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26eb154: lea    rsi,[r15+0x30]
    0x26eb158: mov    rdi,r14
    0x26eb15b: call   1f82b90 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>&)@plt>
    0x26eb160: lea    rsi,[r15+0x40]
    0x26eb164: mov    rdi,r14
    0x26eb167: call   1ebd140 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26eb16c: lea    rsi,[r15+0x50]
    0x26eb170: mov    rdi,r14
    0x26eb173: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26eb178: lea    rsi,[r15+0x60]
    0x26eb17c: mov    rdi,r14
    0x26eb17f: call   1ef8220 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26eb184: lea    rsi,[r15+0x70]
    0x26eb188: mov    rdi,r14
    0x26eb18b: call   1f482e0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26eb190: mov    rsi,r15
    0x26eb193: sub    rsi,0xffffffffffffff80
    0x26eb197: mov    rdi,r14
    0x26eb19a: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26eb19f: lea    rsi,[r15+0x90]
    0x26eb1a6: mov    edx,DWORD PTR [rsp+0x4]
    0x26eb1aa: mov    DWORD PTR [rsp+0x8],0x2
    0x26eb1b2: mov    BYTE PTR [rsp],0x0
    0x26eb1b6: lea    rcx,[rsp+0x8]
    0x26eb1bb: mov    r8,rsp
    0x26eb1be: mov    rdi,r14
    0x26eb1c1: call   1e5ab10 <Serialization::IStream& Serialization::ReadVersioned<bool, bool>(Serialization::IStream&, bool&, int, int&&, bool&&)@plt>
    0x26eb1c6: lea    rsi,[r15+0x94]
    0x26eb1cd: mov    rdi,r14
    0x26eb1d0: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26eb1d5: lea    rsi,[r15+0x98]
    0x26eb1dc: mov    rdi,r14
    0x26eb1df: call   1fb2830 <void Serialization::EnumFromStream<GameCore::TechTypes>(Serialization::IStream&, GameCore::TechTypes&)@plt>
    0x26eb1e4: lea    rsi,[r15+0x9c]
    0x26eb1eb: mov    rdi,r14
    0x26eb1ee: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26eb1f3: lea    rsi,[r15+0xa0]
    0x26eb1fa: mov    rdi,r14
    0x26eb1fd: call   1fb5d80 <void Serialization::EnumFromStream<GameCore::CivicTypes>(Serialization::IStream&, GameCore::CivicTypes&)@plt>
    0x26eb202: add    r15,0xa4
    0x26eb209: mov    rdi,r14
    0x26eb20c: mov    rsi,r15
    0x26eb20f: call   1e592e0 <void Serialization::EnumFromStream<GameCore::PlayerTypes>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x26eb214: add    rsp,0x18
    0x26eb218: pop    rbx
    0x26eb219: pop    r14
    0x26eb21b: pop    r15
    0x26eb21d: pop    rbp
    0x26eb21e: ret
    0x26eb21f: mov    rax,QWORD PTR [rip+0x1431bba]        # 3b1cde0 <GameCore::AI::BehaviorTree::NT_ARCHAEOLOGIST_DIG-0xe4b2c>
    0x26eb226: cmp    DWORD PTR [rax],ebp
    0x26eb228: jne    26eb23e
    0x26eb22a: mov    rdi,r14
    0x26eb22d: mov    rsi,r15
    0x26eb230: call   1f82b90 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>&)@plt>
    0x26eb235: add    r15,0x10
    0x26eb239: jmp    26eb0e8
    0x26eb23e: mov    rax,QWORD PTR [rip+0x143110b]        # 3b1c350 <GameCore::AI::BehaviorTree::NT_ARCHAEOLOGIST_DONATE-0xe55c0>
    0x26eb245: cmp    DWORD PTR [rax],ebp
    0x26eb247: je     26eb0e8
    0x26eb24d: mov    rax,QWORD PTR [rip+0x141bfe4]        # 3b07238 <GameCore::AI::BehaviorTree::NT_BARBARIAN_RAID-0xfa638>
    0x26eb254: cmp    DWORD PTR [rax],ebp
    0x26eb256: jne    26eb2ce
    0x26eb258: mov    rdi,r14
    0x26eb25b: mov    rsi,r15
    0x26eb25e: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26eb263: lea    rsi,[r15+0x10]
    0x26eb267: mov    rdi,r14
    0x26eb26a: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26eb26f: lea    rbx,[r15+0x20]
    0x26eb273: mov    ebp,DWORD PTR [rsp+0x4]
    0x26eb277: mov    DWORD PTR [rsp],0xe
    0x26eb27e: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26eb283: mov    QWORD PTR [rsp+0x8],rax
    0x26eb288: mov    QWORD PTR [rsp+0x10],rdx
    0x26eb28d: mov    rcx,rsp
    0x26eb290: lea    r8,[rsp+0x8]
    0x26eb295: mov    rdi,r14
    0x26eb298: mov    rsi,rbx
    0x26eb29b: mov    edx,ebp
    0x26eb29d: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26eb2a2: add    r15,0x30
    0x26eb2a6: mov    edx,DWORD PTR [rsp+0x4]
    0x26eb2aa: mov    DWORD PTR [rsp+0x8],0xe
    0x26eb2b2: mov    BYTE PTR [rsp],0x0
    0x26eb2b6: lea    rcx,[rsp+0x8]
    0x26eb2bb: mov    r8,rsp
    0x26eb2be: mov    rdi,r14
    0x26eb2c1: mov    rsi,r15
    0x26eb2c4: call   1e5ab10 <Serialization::IStream& Serialization::ReadVersioned<bool, bool>(Serialization::IStream&, bool&, int, int&&, bool&&)@plt>
    0x26eb2c9: jmp    26eb214
    0x26eb2ce: mov    rax,QWORD PTR [rip+0x141dbdb]        # 3b08eb0 <GameCore::AI::BehaviorTree::NT_BUILD_FROM_CITY-0xf8978>
    0x26eb2d5: cmp    DWORD PTR [rax],ebp
    0x26eb2d7: jne    26eb384
    0x26eb2dd: mov    rdi,r14
    0x26eb2e0: mov    rsi,r15
    0x26eb2e3: call   1edef40 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26eb2e8: lea    rsi,[r15+0x10]
    0x26eb2ec: mov    rdi,r14
    0x26eb2ef: call   1e5ba10 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26eb2f4: lea    rsi,[r15+0x60]
    0x26eb2f8: mov    rdi,r14
    0x26eb2fb: call   1f5a060 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26eb300: lea    rsi,[r15+0x70]
    0x26eb304: mov    rdi,r14
    0x26eb307: call   1f82b90 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>&)@plt>
    0x26eb30c: mov    rsi,r15
    0x26eb30f: sub    rsi,0xffffffffffffff80
    0x26eb313: mov    rdi,r14
    0x26eb316: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26eb31b: lea    rsi,[r15+0x20]
    0x26eb31f: mov    rdi,r14
    0x26eb322: call   1e73d00 <Serialization::IStream& Serialization::operator>><unsigned int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<unsigned int const>&)@plt>
    0x26eb327: lea    rsi,[r15+0x30]
    0x26eb32b: mov    rdi,r14
    0x26eb32e: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26eb333: lea    rsi,[r15+0x40]
    0x26eb337: mov    rdi,r14
    0x26eb33a: call   1f07350 <Serialization::IStream& Serialization::operator>><int>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int>&)@plt>
    0x26eb33f: lea    rsi,[r15+0x50]
    0x26eb343: mov    rdi,r14
    0x26eb346: call   1f07350 <Serialization::IStream& Serialization::operator>><int>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int>&)@plt>
    0x26eb34b: lea    rsi,[r15+0x90]
    0x26eb352: mov    rdi,r14
    0x26eb355: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26eb35a: lea    rsi,[r15+0x94]
    0x26eb361: mov    rdi,r14
    0x26eb364: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26eb369: lea    rsi,[r15+0x98]
    0x26eb370: mov    rdi,r14
    0x26eb373: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x26eb378: add    r15,0x9c
    0x26eb37f: jmp    26eb209
    0x26eb384: mov    rax,QWORD PTR [rip+0x141dcbd]        # 3b09048 <GameCore::AI::BehaviorTree::NT_CITY_THREATENED-0xf887c>
    0x26eb38b: cmp    DWORD PTR [rax],ebp
    0x26eb38d: je     26eb214
    0x26eb393: mov    rax,QWORD PTR [rip+0x142d65e]        # 3b189f8 <GameCore::AI::BehaviorTree::NT_CITY_CAN_ALPHA-0xe8ed0>
    0x26eb39a: cmp    DWORD PTR [rax],ebp
    0x26eb39c: je     26eb214
    0x26eb3a2: mov    rax,QWORD PTR [rip+0x141c07f]        # 3b07428 <GameCore::AI::BehaviorTree::NT_CITY_BUILD_RAILROAD-0xfa4a4>
    0x26eb3a9: cmp    DWORD PTR [rax],ebp
    0x26eb3ab: jne    26eb3cd
    0x26eb3ad: mov    rdi,r14
    0x26eb3b0: mov    rsi,r15
    0x26eb3b3: call   1f990c0 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>&)@plt>
    0x26eb3b8: lea    rsi,[r15+0x10]
    0x26eb3bc: mov    rdi,r14
    0x26eb3bf: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26eb3c4: add    r15,0x14
    0x26eb3c8: jmp    26eb0e8
    0x26eb3cd: mov    rax,QWORD PTR [rip+0x1435174]        # 3b20548 <GameCore::AI::BehaviorTree::NT_NAVAL_CHOOSE_TARGET-0xe13ac>
    0x26eb3d4: cmp    DWORD PTR [rax],ebp
    0x26eb3d6: jne    26eb404
    0x26eb3d8: mov    rdi,r14
    0x26eb3db: mov    rsi,r15
    0x26eb3de: call   1e15660 <Serialization::IStream& Serialization::operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&)@plt>
    0x26eb3e3: lea    rsi,[r15+0x10]
    0x26eb3e7: mov    rdi,r14
    0x26eb3ea: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26eb3ef: lea    rsi,[r15+0x20]
    0x26eb3f3: mov    rdi,r14
    0x26eb3f6: call   1e0ed10 <Serialization::operator>>(Serialization::IStream&, GameCore::DomainTypes&)@plt>
    0x26eb3fb: add    r15,0x24
    0x26eb3ff: jmp    26eb4f5
    0x26eb404: mov    rax,QWORD PTR [rip+0x14356cd]        # 3b20ad8 <GameCore::AI::BehaviorTree::NT_NAVAL_PATROL-0xe0e20>
    0x26eb40b: cmp    DWORD PTR [rax],ebp
    0x26eb40d: je     26eb214
    0x26eb413: mov    rax,QWORD PTR [rip+0x1426c4e]        # 3b12068 <GameCore::AI::BehaviorTree::NT_NAVAL_PILLAGE-0xef894>
    0x26eb41a: cmp    DWORD PTR [rax],ebp
    0x26eb41c: je     26eb214
    0x26eb422: mov    rax,QWORD PTR [rip+0x141bdbf]        # 3b071e8 <GameCore::AI::BehaviorTree::NT_OPERATION_ATTACK-0xfa670>
    0x26eb429: cmp    DWORD PTR [rax],ebp
    0x26eb42b: jne    26eb44d
    0x26eb42d: lea    rsi,[r15+0x10]
    0x26eb431: mov    rdi,r14
    0x26eb434: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26eb439: mov    rdi,r14
    0x26eb43c: mov    rsi,r15
    0x26eb43f: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26eb444: add    r15,0x50
    0x26eb448: jmp    26eb4f5
    0x26eb44d: mov    rax,QWORD PTR [rip+0x142905c]        # 3b144b0 <GameCore::AI::BehaviorTree::NT_OPERATION_CHANGE_TARGET-0xed3e4>
    0x26eb454: cmp    DWORD PTR [rax],ebp
    0x26eb456: jne    26eb505
    0x26eb45c: mov    rdi,r14
    0x26eb45f: mov    rsi,r15
    0x26eb462: call   1fb8450 <Serialization::IStream& Serialization::operator>><FixedPointT<8u> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>&)@plt>
    0x26eb467: lea    rsi,[r15+0x10]
    0x26eb46b: mov    rdi,r14
    0x26eb46e: call   1fb8450 <Serialization::IStream& Serialization::operator>><FixedPointT<8u> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>&)@plt>
    0x26eb473: lea    rsi,[r15+0x20]
    0x26eb477: mov    rdi,r14
    0x26eb47a: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26eb47f: lea    rbx,[r15+0x30]
    0x26eb483: mov    ebp,DWORD PTR [rsp+0x4]
    0x26eb487: mov    DWORD PTR [rsp],0x8
    0x26eb48e: call   1e31b60 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Zero()@plt>
    0x26eb493: mov    QWORD PTR [rsp+0x8],rax
    0x26eb498: mov    QWORD PTR [rsp+0x10],rdx
    0x26eb49d: mov    rcx,rsp
    0x26eb4a0: lea    r8,[rsp+0x8]
    0x26eb4a5: mov    rdi,r14
    0x26eb4a8: mov    rsi,rbx
    0x26eb4ab: mov    edx,ebp
    0x26eb4ad: call   1e3ea50 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&&)@plt>
    0x26eb4b2: lea    rbx,[r15+0x40]
    0x26eb4b6: mov    ebp,DWORD PTR [rsp+0x4]
    0x26eb4ba: mov    DWORD PTR [rsp],0x1f
    0x26eb4c1: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26eb4c6: mov    QWORD PTR [rsp+0x8],rax
    0x26eb4cb: mov    QWORD PTR [rsp+0x10],rdx
    0x26eb4d0: mov    rcx,rsp
    0x26eb4d3: lea    r8,[rsp+0x8]
    0x26eb4d8: mov    rdi,r14
    0x26eb4db: mov    rsi,rbx
    0x26eb4de: mov    edx,ebp
    0x26eb4e0: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26eb4e5: lea    rsi,[r15+0x50]
    0x26eb4e9: mov    rdi,r14
    0x26eb4ec: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x26eb4f1: add    r15,0x51
    0x26eb4f5: mov    rdi,r14
    0x26eb4f8: mov    rsi,r15
    0x26eb4fb: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x26eb500: jmp    26eb214
    0x26eb505: mov    rax,QWORD PTR [rip+0x1422c74]        # 3b0e180 <GameCore::AI::BehaviorTree::NT_OPERATION_IS_READY-0xf3718>
    0x26eb50c: cmp    DWORD PTR [rax],ebp
    0x26eb50e: je     26eb214
    0x26eb514: mov    rax,QWORD PTR [rip+0x1421405]        # 3b0c920 <GameCore::AI::BehaviorTree::NT_OPERATION_AIR_ATTACK-0xf4f80>
    0x26eb51b: cmp    DWORD PTR [rax],ebp
    0x26eb51d: jne    26eb56e
    0x26eb51f: lea    rsi,[r15+0x10]
    0x26eb523: mov    rdi,r14
    0x26eb526: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26eb52b: mov    rdi,r14
    0x26eb52e: mov    rsi,r15
    0x26eb531: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26eb536: lea    rsi,[r15+0x20]
    0x26eb53a: mov    rdi,r14
    0x26eb53d: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26eb542: lea    rsi,[r15+0x30]
    0x26eb546: mov    rdi,r14
    0x26eb549: call   1e15660 <Serialization::IStream& Serialization::operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&)@plt>
    0x26eb54e: lea    rsi,[r15+0x40]
    0x26eb552: mov    rdi,r14
    0x26eb555: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26eb55a: add    r15,0x50
    0x26eb55e: mov    rdi,r14
    0x26eb561: mov    rsi,r15
    0x26eb564: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26eb569: jmp    26eb214
    0x26eb56e: mov    rax,QWORD PTR [rip+0x14240a3]        # 3b0f618 <GameCore::AI::BehaviorTree::NT_OPERATION_CITY_ATTACK-0xf228c>
    0x26eb575: cmp    DWORD PTR [rax],ebp
    0x26eb577: je     26eb214
    0x26eb57d: mov    rax,QWORD PTR [rip+0x1434e0c]        # 3b20390 <GameCore::AI::BehaviorTree::NT_OPERATION_GARRISON_CITY-0xe1530>
    0x26eb584: cmp    DWORD PTR [rax],ebp
    0x26eb586: je     26eb214
    0x26eb58c: mov    rax,QWORD PTR [rip+0x142195d]        # 3b0cef0 <GameCore::AI::BehaviorTree::NT_OPERATION_PILLAGE-0xf49c8>
    0x26eb593: cmp    DWORD PTR [rax],ebp
    0x26eb595: jne    26eb635
    0x26eb59b: mov    ebx,DWORD PTR [rsp+0x4]
    0x26eb59f: mov    DWORD PTR [rsp],0xf
    0x26eb5a6: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26eb5ab: mov    QWORD PTR [rsp+0x8],rax
    0x26eb5b0: mov    QWORD PTR [rsp+0x10],rdx
    0x26eb5b5: mov    rcx,rsp
    0x26eb5b8: lea    r8,[rsp+0x8]
    0x26eb5bd: mov    rdi,r14
    0x26eb5c0: mov    rsi,r15
    0x26eb5c3: mov    edx,ebx
    0x26eb5c5: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26eb5ca: lea    rbx,[r15+0x10]
    0x26eb5ce: mov    ebp,DWORD PTR [rsp+0x4]
    0x26eb5d2: mov    DWORD PTR [rsp],0xf
    0x26eb5d9: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26eb5de: mov    QWORD PTR [rsp+0x8],rax
    0x26eb5e3: mov    QWORD PTR [rsp+0x10],rdx
    0x26eb5e8: mov    rcx,rsp
    0x26eb5eb: lea    r8,[rsp+0x8]
    0x26eb5f0: mov    rdi,r14
    0x26eb5f3: mov    rsi,rbx
    0x26eb5f6: mov    edx,ebp
    0x26eb5f8: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26eb5fd: add    r15,0x20
    0x26eb601: mov    ebx,DWORD PTR [rsp+0x4]
    0x26eb605: mov    DWORD PTR [rsp],0x1f
    0x26eb60c: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26eb611: mov    QWORD PTR [rsp+0x8],rax
    0x26eb616: mov    QWORD PTR [rsp+0x10],rdx
    0x26eb61b: mov    rcx,rsp
    0x26eb61e: lea    r8,[rsp+0x8]
    0x26eb623: mov    rdi,r14
    0x26eb626: mov    rsi,r15
    0x26eb629: mov    edx,ebx
    0x26eb62b: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26eb630: jmp    26eb214
    0x26eb635: mov    rax,QWORD PTR [rip+0x1425d5c]        # 3b11398 <GameCore::AI::BehaviorTree::NT_OPERATION_PROTECT-0xf04f4>
    0x26eb63c: cmp    DWORD PTR [rax],ebp
    0x26eb63e: jne    26eb6b7
    0x26eb640: mov    ebx,DWORD PTR [rsp+0x4]
    0x26eb644: mov    DWORD PTR [rsp],0x3
    0x26eb64b: call   1e6b840 <GameCore::AI::BehaviorTree::SharedData<int const>::Zero()@plt>
    0x26eb650: mov    QWORD PTR [rsp+0x8],rax
    0x26eb655: mov    QWORD PTR [rsp+0x10],rdx
    0x26eb65a: mov    rcx,rsp
    0x26eb65d: lea    r8,[rsp+0x8]
    0x26eb662: mov    rdi,r14
    0x26eb665: mov    rsi,r15
    0x26eb668: mov    edx,ebx
    0x26eb66a: call   1e8e330 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<int const>, GameCore::AI::BehaviorTree::SharedData<int const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<int const>&&)@plt>
    0x26eb66f: lea    rbx,[r15+0x10]
    0x26eb673: mov    ebp,DWORD PTR [rsp+0x4]
    0x26eb677: mov    DWORD PTR [rsp],0x1d
    0x26eb67e: call   1e6b840 <GameCore::AI::BehaviorTree::SharedData<int const>::Zero()@plt>
    0x26eb683: mov    QWORD PTR [rsp+0x8],rax
    0x26eb688: mov    QWORD PTR [rsp+0x10],rdx
    0x26eb68d: mov    rcx,rsp
    0x26eb690: lea    r8,[rsp+0x8]
    0x26eb695: mov    rdi,r14
    0x26eb698: mov    rsi,rbx
    0x26eb69b: mov    edx,ebp
    0x26eb69d: call   1e8e330 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<int const>, GameCore::AI::BehaviorTree::SharedData<int const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<int const>&&)@plt>
    0x26eb6a2: add    r15,0x20
    0x26eb6a6: mov    edx,DWORD PTR [rsp+0x4]
    0x26eb6aa: mov    DWORD PTR [rsp+0x8],0x3
    0x26eb6b2: jmp    26eb2b2
    0x26eb6b7: mov    rax,QWORD PTR [rip+0x142dc2a]        # 3b192e8 <GameCore::AI::BehaviorTree::NT_OPERATION_SIEGE_CITY-0xe85d4>
    0x26eb6be: cmp    DWORD PTR [rax],ebp
    0x26eb6c0: je     26eb214
    0x26eb6c6: mov    rax,QWORD PTR [rip+0x141d93b]        # 3b09008 <GameCore::AI::BehaviorTree::NT_OPERATION_MOVE-0xf8834>
    0x26eb6cd: cmp    DWORD PTR [rax],ebp
    0x26eb6cf: jne    26eb7b3
    0x26eb6d5: mov    rdi,r14
    0x26eb6d8: mov    rsi,r15
    0x26eb6db: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26eb6e0: lea    rsi,[r15+0x10]
    0x26eb6e4: mov    rdi,r14
    0x26eb6e7: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26eb6ec: lea    rsi,[r15+0x20]
    0x26eb6f0: mov    rdi,r14
    0x26eb6f3: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26eb6f8: lea    rsi,[r15+0x30]
    0x26eb6fc: mov    rdi,r14
    0x26eb6ff: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26eb704: lea    rsi,[r15+0x40]
    0x26eb708: mov    rdi,r14
    0x26eb70b: call   1e15660 <Serialization::IStream& Serialization::operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&)@plt>
    0x26eb710: lea    rbx,[r15+0x50]
    0x26eb714: mov    ebp,DWORD PTR [rsp+0x4]
    0x26eb718: mov    DWORD PTR [rsp],0x19
    0x26eb71f: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26eb724: mov    QWORD PTR [rsp+0x8],rax
    0x26eb729: mov    QWORD PTR [rsp+0x10],rdx
    0x26eb72e: mov    rcx,rsp
    0x26eb731: lea    r8,[rsp+0x8]
    0x26eb736: mov    rdi,r14
    0x26eb739: mov    rsi,rbx
    0x26eb73c: mov    edx,ebp
    0x26eb73e: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26eb743: lea    rbx,[r15+0x60]
    0x26eb747: mov    ebp,DWORD PTR [rsp+0x4]
    0x26eb74b: mov    DWORD PTR [rsp],0x20
    0x26eb752: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26eb757: mov    QWORD PTR [rsp+0x8],rax
    0x26eb75c: mov    QWORD PTR [rsp+0x10],rdx
    0x26eb761: mov    rcx,rsp
    0x26eb764: lea    r8,[rsp+0x8]
    0x26eb769: mov    rdi,r14
    0x26eb76c: mov    rsi,rbx
    0x26eb76f: mov    edx,ebp
    0x26eb771: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26eb776: lea    rsi,[r15+0x70]
    0x26eb77a: mov    rdi,r14
    0x26eb77d: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x26eb782: lea    rsi,[r15+0x74]
    0x26eb786: mov    rdi,r14
    0x26eb789: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26eb78e: lea    rsi,[r15+0x78]
    0x26eb792: mov    rdi,r14
    0x26eb795: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26eb79a: call   1ebab60 <GameCore::Definitions::GetUnitAiTypeDefinitions()@plt>
    0x26eb79f: mov    rdi,r14
    0x26eb7a2: mov    rsi,rax
    0x26eb7a5: call   1e35780 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::UnitAiType> const&)@plt>
    0x26eb7aa: mov    DWORD PTR [r15+0x7c],eax
    0x26eb7ae: jmp    26eb214
    0x26eb7b3: mov    rax,QWORD PTR [rip+0x142d4e6]        # 3b18ca0 <GameCore::AI::BehaviorTree::NT_OPERATION_NAVAL_ESCORT-0xe8c74>
    0x26eb7ba: cmp    DWORD PTR [rax],ebp
    0x26eb7bc: jne    26eb7de
    0x26eb7be: mov    rdi,r14
    0x26eb7c1: mov    rsi,r15
    0x26eb7c4: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26eb7c9: lea    rsi,[r15+0x10]
    0x26eb7cd: mov    rdi,r14
    0x26eb7d0: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26eb7d5: add    r15,0x14
    0x26eb7d9: jmp    26eb55e
    0x26eb7de: mov    rax,QWORD PTR [rip+0x143232b]        # 3b1db10 <GameCore::AI::BehaviorTree::NT_CONTRACT_DECORATOR-0xe3d8c>
    0x26eb7e5: cmp    DWORD PTR [rax],ebp
    0x26eb7e7: jne    26eb850
    0x26eb7e9: mov    rdi,r14
    0x26eb7ec: mov    rsi,r15
    0x26eb7ef: call   1f07350 <Serialization::IStream& Serialization::operator>><int>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int>&)@plt>
    0x26eb7f4: lea    rsi,[r15+0x10]
    0x26eb7f8: mov    rdi,r14
    0x26eb7fb: call   1f482e0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26eb800: lea    rsi,[r15+0x20]
    0x26eb804: mov    rdi,r14
    0x26eb807: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26eb80c: lea    rsi,[r15+0x30]
    0x26eb810: mov    rdi,r14
    0x26eb813: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26eb818: lea    rbx,[r15+0x40]
    0x26eb81c: mov    ebp,DWORD PTR [rsp+0x4]
    0x26eb820: mov    DWORD PTR [rsp],0x6
    0x26eb827: call   1e6b840 <GameCore::AI::BehaviorTree::SharedData<int const>::Zero()@plt>
    0x26eb82c: mov    QWORD PTR [rsp+0x8],rax
    0x26eb831: mov    QWORD PTR [rsp+0x10],rdx
    0x26eb836: mov    rcx,rsp
    0x26eb839: lea    r8,[rsp+0x8]
    0x26eb83e: mov    rdi,r14
    0x26eb841: mov    rsi,rbx
    0x26eb844: mov    edx,ebp
    0x26eb846: call   1e8e330 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<int const>, GameCore::AI::BehaviorTree::SharedData<int const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<int const>&&)@plt>
    0x26eb84b: jmp    26eb55a
    0x26eb850: mov    rax,QWORD PTR [rip+0x142b579]        # 3b16dd0 <GameCore::AI::BehaviorTree::NT_DECODE_TRIGGER-0xeaa70>
    0x26eb857: cmp    DWORD PTR [rax],ebp
    0x26eb859: jne    26eb8c0
    0x26eb85b: mov    rdi,r14
    0x26eb85e: mov    rsi,r15
    0x26eb861: call   1e0f050 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26eb866: lea    rsi,[r15+0x10]
    0x26eb86a: mov    rdi,r14
    0x26eb86d: call   1f7c630 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26eb872: lea    rsi,[r15+0x20]
    0x26eb876: mov    rdi,r14
    0x26eb879: call   1fb0300 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26eb87e: lea    rsi,[r15+0x30]
    0x26eb882: mov    rdi,r14
    0x26eb885: call   1e874a0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26eb88a: lea    rsi,[r15+0x40]
    0x26eb88e: mov    rdi,r14
    0x26eb891: call   1f42700 <Serialization::IStream& Serialization::operator>><unsigned int>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<unsigned int>&)@plt>
    0x26eb896: lea    rsi,[r15+0x50]
    0x26eb89a: mov    rdi,r14
    0x26eb89d: call   1f990c0 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>&)@plt>
    0x26eb8a2: lea    rsi,[r15+0x60]
    0x26eb8a6: mov    rdi,r14
    0x26eb8a9: call   1fb45e0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26eb8ae: lea    rsi,[r15+0x70]
    0x26eb8b2: mov    rdi,r14
    0x26eb8b5: call   1f923b0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26eb8ba: sub    r15,0xffffffffffffff80
    0x26eb8be: jmp    26eb90a
    0x26eb8c0: mov    rax,QWORD PTR [rip+0x142bd51]        # 3b17618 <GameCore::AI::BehaviorTree::NT_DIPLOMACY-0xea2d8>
    0x26eb8c7: cmp    DWORD PTR [rax],ebp
    0x26eb8c9: jne    26eb91a
    0x26eb8cb: mov    rdi,r14
    0x26eb8ce: mov    rsi,r15
    0x26eb8d1: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26eb8d6: lea    rsi,[r15+0x10]
    0x26eb8da: mov    rdi,r14
    0x26eb8dd: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26eb8e2: lea    rsi,[r15+0x20]
    0x26eb8e6: mov    rdi,r14
    0x26eb8e9: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26eb8ee: lea    rsi,[r15+0x30]
    0x26eb8f2: mov    rdi,r14
    0x26eb8f5: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26eb8fa: lea    rsi,[r15+0x40]
    0x26eb8fe: mov    rdi,r14
    0x26eb901: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26eb906: add    r15,0x50
    0x26eb90a: mov    rdi,r14
    0x26eb90d: mov    rsi,r15
    0x26eb910: call   1f07350 <Serialization::IStream& Serialization::operator>><int>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int>&)@plt>
    0x26eb915: jmp    26eb214
    0x26eb91a: mov    rax,QWORD PTR [rip+0x1424c6f]        # 3b10590 <GameCore::AI::BehaviorTree::NT_FINDUNIT-0xf129c>
    0x26eb921: cmp    DWORD PTR [rax],ebp
    0x26eb923: jne    26eb968
    0x26eb925: mov    rdi,r14
    0x26eb928: mov    rsi,r15
    0x26eb92b: call   1e0f050 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26eb930: lea    rsi,[r15+0x30]
    0x26eb934: mov    rdi,r14
    0x26eb937: call   1e05160 <Serialization::IStream& Serialization::operator>><bool>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool>&)@plt>
    0x26eb93c: lea    rsi,[r15+0x10]
    0x26eb940: mov    rdi,r14
    0x26eb943: call   1f82b90 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>&)@plt>
    0x26eb948: lea    rsi,[r15+0x20]
    0x26eb94c: mov    rdi,r14
    0x26eb94f: call   1f482e0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26eb954: add    r15,0x40
    0x26eb958: mov    rdi,r14
    0x26eb95b: mov    rsi,r15
    0x26eb95e: call   1e15660 <Serialization::IStream& Serialization::operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&)@plt>
    0x26eb963: jmp    26eb214
    0x26eb968: mov    rax,QWORD PTR [rip+0x142ab71]        # 3b164e0 <GameCore::AI::BehaviorTree::NT_NOTIFY_OWNER-0xeb350>
    0x26eb96f: cmp    DWORD PTR [rax],ebp
    0x26eb971: jne    26eb983
    0x26eb973: mov    rdi,r14
    0x26eb976: mov    rsi,r15
    0x26eb979: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26eb97e: jmp    26eb214
    0x26eb983: mov    rax,QWORD PTR [rip+0x143030e]        # 3b1bc98 <GameCore::AI::BehaviorTree::NT_BARBARIAN_SPAWN-0xe5b9c>
    0x26eb98a: cmp    DWORD PTR [rax],ebp
    0x26eb98c: jne    26eb9b9
    0x26eb98e: mov    rdi,r14
    0x26eb991: mov    rsi,r15
    0x26eb994: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26eb999: lea    rsi,[r15+0x10]
    0x26eb99d: mov    rdi,r14
    0x26eb9a0: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26eb9a5: add    r15,0x20
    0x26eb9a9: mov    ebx,DWORD PTR [rsp+0x4]
    0x26eb9ad: mov    DWORD PTR [rsp],0x15
    0x26eb9b4: jmp    26eb60c
    0x26eb9b9: mov    rax,QWORD PTR [rip+0x14301c0]        # 3b1bb80 <GameCore::AI::BehaviorTree::NT_PLAYER_ABILITY_DECORATOR-0xe5d98>
    0x26eb9c0: cmp    DWORD PTR [rax],ebp
    0x26eb9c2: jne    26eb9f0
    0x26eb9c4: mov    rdi,r14
    0x26eb9c7: mov    rsi,r15
    0x26eb9ca: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26eb9cf: lea    rsi,[r15+0x10]
    0x26eb9d3: mov    rdi,r14
    0x26eb9d6: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26eb9db: lea    rsi,[r15+0x20]
    0x26eb9df: mov    rdi,r14
    0x26eb9e2: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26eb9e7: add    r15,0x30
    0x26eb9eb: jmp    26eb4f5
    0x26eb9f0: mov    rax,QWORD PTR [rip+0x14256e9]        # 3b110e0 <GameCore::AI::BehaviorTree::NT_RECRUIT_UNITS-0xf0784>
    0x26eb9f7: cmp    DWORD PTR [rax],ebp
    0x26eb9f9: jne    26ebb91
    0x26eb9ff: mov    rdi,r14
    0x26eba02: mov    rsi,r15
    0x26eba05: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26eba0a: mov    rsi,r15
    0x26eba0d: sub    rsi,0xffffffffffffff80
    0x26eba11: mov    rdi,r14
    0x26eba14: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26eba19: lea    rsi,[r15+0x84]
    0x26eba20: mov    rdi,r14
    0x26eba23: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26eba28: lea    rsi,[r15+0x88]
    0x26eba2f: mov    rdi,r14
    0x26eba32: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x26eba37: lea    rsi,[r15+0x10]
    0x26eba3b: mov    rdi,r14
    0x26eba3e: call   1f07350 <Serialization::IStream& Serialization::operator>><int>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int>&)@plt>
    0x26eba43: lea    rbx,[r15+0x20]
    0x26eba47: mov    ebp,DWORD PTR [rsp+0x4]
    0x26eba4b: mov    DWORD PTR [rsp],0x3
    0x26eba52: call   1e6b840 <GameCore::AI::BehaviorTree::SharedData<int const>::Zero()@plt>
    0x26eba57: mov    QWORD PTR [rsp+0x8],rax
    0x26eba5c: mov    QWORD PTR [rsp+0x10],rdx
    0x26eba61: mov    rcx,rsp
    0x26eba64: lea    r8,[rsp+0x8]
    0x26eba69: mov    rdi,r14
    0x26eba6c: mov    rsi,rbx
    0x26eba6f: mov    edx,ebp
    0x26eba71: call   1e8e330 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<int const>, GameCore::AI::BehaviorTree::SharedData<int const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<int const>&&)@plt>
    0x26eba76: lea    rbx,[r15+0x30]
    0x26eba7a: mov    ebp,DWORD PTR [rsp+0x4]
    0x26eba7e: mov    DWORD PTR [rsp],0x6
    0x26eba85: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26eba8a: mov    QWORD PTR [rsp+0x8],rax
    0x26eba8f: mov    QWORD PTR [rsp+0x10],rdx
    0x26eba94: mov    rcx,rsp
    0x26eba97: lea    r8,[rsp+0x8]
    0x26eba9c: mov    rdi,r14
    0x26eba9f: mov    rsi,rbx
    0x26ebaa2: mov    edx,ebp
    0x26ebaa4: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26ebaa9: lea    rbx,[r15+0x40]
    0x26ebaad: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ebab1: mov    DWORD PTR [rsp],0x7
    0x26ebab8: call   1e6b840 <GameCore::AI::BehaviorTree::SharedData<int const>::Zero()@plt>
    0x26ebabd: mov    QWORD PTR [rsp+0x8],rax
    0x26ebac2: mov    QWORD PTR [rsp+0x10],rdx
    0x26ebac7: mov    rcx,rsp
    0x26ebaca: lea    r8,[rsp+0x8]
    0x26ebacf: mov    rdi,r14
    0x26ebad2: mov    rsi,rbx
    0x26ebad5: mov    edx,ebp
    0x26ebad7: call   1e8e330 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<int const>, GameCore::AI::BehaviorTree::SharedData<int const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<int const>&&)@plt>
    0x26ebadc: lea    rbx,[r15+0x50]
    0x26ebae0: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ebae4: mov    DWORD PTR [rsp],0x14
    0x26ebaeb: call   1e6b840 <GameCore::AI::BehaviorTree::SharedData<int const>::Zero()@plt>
    0x26ebaf0: mov    QWORD PTR [rsp+0x8],rax
    0x26ebaf5: mov    QWORD PTR [rsp+0x10],rdx
    0x26ebafa: mov    rcx,rsp
    0x26ebafd: lea    r8,[rsp+0x8]
    0x26ebb02: mov    rdi,r14
    0x26ebb05: mov    rsi,rbx
    0x26ebb08: mov    edx,ebp
    0x26ebb0a: call   1e8e330 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<int const>, GameCore::AI::BehaviorTree::SharedData<int const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<int const>&&)@plt>
    0x26ebb0f: lea    rbx,[r15+0x60]
    0x26ebb13: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ebb17: mov    DWORD PTR [rsp],0x16
    0x26ebb1e: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26ebb23: mov    QWORD PTR [rsp+0x8],rax
    0x26ebb28: mov    QWORD PTR [rsp+0x10],rdx
    0x26ebb2d: mov    rcx,rsp
    0x26ebb30: lea    r8,[rsp+0x8]
    0x26ebb35: mov    rdi,r14
    0x26ebb38: mov    rsi,rbx
    0x26ebb3b: mov    edx,ebp
    0x26ebb3d: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26ebb42: lea    rbx,[r15+0x70]
    0x26ebb46: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ebb4a: mov    DWORD PTR [rsp],0x1c
    0x26ebb51: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26ebb56: mov    QWORD PTR [rsp+0x8],rax
    0x26ebb5b: mov    QWORD PTR [rsp+0x10],rdx
    0x26ebb60: mov    rcx,rsp
    0x26ebb63: lea    r8,[rsp+0x8]
    0x26ebb68: mov    rdi,r14
    0x26ebb6b: mov    rsi,rbx
    0x26ebb6e: mov    edx,ebp
    0x26ebb70: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26ebb75: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x26ebb7a: mov    rdi,r14
    0x26ebb7d: mov    rsi,rax
    0x26ebb80: call   1f816b0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit> const&)@plt>
    0x26ebb85: mov    DWORD PTR [r15+0x8c],eax
    0x26ebb8c: jmp    26eb214
    0x26ebb91: mov    rax,QWORD PTR [rip+0x14340e8]        # 3b1fc80 <GameCore::AI::BehaviorTree::NT_RESERVE_PLOT-0xe1c34>
    0x26ebb98: cmp    DWORD PTR [rax],ebp
    0x26ebb9a: jne    26ebc32
    0x26ebba0: mov    rdi,r14
    0x26ebba3: mov    rsi,r15
    0x26ebba6: call   1f82b90 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>&)@plt>
    0x26ebbab: lea    rsi,[r15+0x10]
    0x26ebbaf: mov    rdi,r14
    0x26ebbb2: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26ebbb7: lea    rbx,[r15+0x20]
    0x26ebbbb: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ebbbf: mov    DWORD PTR [rsp],0x1a
    0x26ebbc6: call   1e6b840 <GameCore::AI::BehaviorTree::SharedData<int const>::Zero()@plt>
    0x26ebbcb: mov    QWORD PTR [rsp+0x8],rax
    0x26ebbd0: mov    QWORD PTR [rsp+0x10],rdx
    0x26ebbd5: mov    rcx,rsp
    0x26ebbd8: lea    r8,[rsp+0x8]
    0x26ebbdd: mov    rdi,r14
    0x26ebbe0: mov    rsi,rbx
    0x26ebbe3: mov    edx,ebp
    0x26ebbe5: call   1e8e330 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<int const>, GameCore::AI::BehaviorTree::SharedData<int const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<int const>&&)@plt>
    0x26ebbea: lea    rbx,[r15+0x30]
    0x26ebbee: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ebbf2: mov    DWORD PTR [rsp],0x1a
    0x26ebbf9: call   1e31b60 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Zero()@plt>
    0x26ebbfe: mov    QWORD PTR [rsp+0x8],rax
    0x26ebc03: mov    QWORD PTR [rsp+0x10],rdx
    0x26ebc08: mov    rcx,rsp
    0x26ebc0b: lea    r8,[rsp+0x8]
    0x26ebc10: mov    rdi,r14
    0x26ebc13: mov    rsi,rbx
    0x26ebc16: mov    edx,ebp
    0x26ebc18: call   1e3ea50 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&&)@plt>
    0x26ebc1d: lea    rsi,[r15+0x40]
    0x26ebc21: mov    rdi,r14
    0x26ebc24: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26ebc29: add    r15,0x44
    0x26ebc2d: jmp    26eb55e
    0x26ebc32: mov    rax,QWORD PTR [rip+0x141edbf]        # 3b0a9f8 <GameCore::AI::BehaviorTree::NT_RUNTREE-0xf6e40>
    0x26ebc39: cmp    DWORD PTR [rax],ebp
    0x26ebc3b: jne    26ebc69
    0x26ebc3d: mov    rdi,r14
    0x26ebc40: mov    rsi,r15
    0x26ebc43: call   1e15660 <Serialization::IStream& Serialization::operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&)@plt>
    0x26ebc48: lea    rsi,[r15+0x10]
    0x26ebc4c: mov    rdi,r14
    0x26ebc4f: call   1e15660 <Serialization::IStream& Serialization::operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&)@plt>
    0x26ebc54: lea    rsi,[r15+0x24]
    0x26ebc58: mov    rdi,r14
    0x26ebc5b: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x26ebc60: add    r15,0x20
    0x26ebc64: jmp    26eb55e
    0x26ebc69: mov    rax,QWORD PTR [rip+0x14324f0]        # 3b1e160 <GameCore::AI::BehaviorTree::NT_CHOOSE_CITY-0xe36e4>
    0x26ebc70: cmp    DWORD PTR [rax],ebp
    0x26ebc72: jne    26ebcb4
    0x26ebc74: mov    rdi,r14
    0x26ebc77: mov    rsi,r15
    0x26ebc7a: call   1e5ba10 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26ebc7f: lea    rsi,[r15+0x10]
    0x26ebc83: mov    rdi,r14
    0x26ebc86: call   1f07350 <Serialization::IStream& Serialization::operator>><int>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int>&)@plt>
    0x26ebc8b: lea    rsi,[r15+0x20]
    0x26ebc8f: mov    rdi,r14
    0x26ebc92: call   1e874a0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26ebc97: lea    rsi,[r15+0x30]
    0x26ebc9b: mov    rdi,r14
    0x26ebc9e: call   1f990c0 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>&)@plt>
    0x26ebca3: lea    rsi,[r15+0x40]
    0x26ebca7: mov    rdi,r14
    0x26ebcaa: call   1f990c0 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>&)@plt>
    0x26ebcaf: jmp    26eb444
    0x26ebcb4: mov    rax,QWORD PTR [rip+0x1431ef5]        # 3b1dbb0 <GameCore::AI::BehaviorTree::NT_BUILDIMPROVEMENT-0xe3c98>
    0x26ebcbb: cmp    DWORD PTR [rax],ebp
    0x26ebcbd: jne    26ebd46
    0x26ebcc3: mov    rdi,r14
    0x26ebcc6: mov    rsi,r15
    0x26ebcc9: call   1f73900 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26ebcce: lea    rsi,[r15+0x20]
    0x26ebcd2: mov    rdi,r14
    0x26ebcd5: call   1ed5dd0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26ebcda: lea    rsi,[r15+0x10]
    0x26ebcde: mov    rdi,r14
    0x26ebce1: call   1f82b90 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>&)@plt>
    0x26ebce6: lea    rsi,[r15+0x30]
    0x26ebcea: mov    rdi,r14
    0x26ebced: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26ebcf2: lea    rbx,[r15+0x40]
    0x26ebcf6: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ebcfa: mov    DWORD PTR [rsp],0x1b
    0x26ebd01: call   1e2fe10 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Zero()@plt>
    0x26ebd06: mov    QWORD PTR [rsp+0x8],rax
    0x26ebd0b: mov    QWORD PTR [rsp+0x10],rdx
    0x26ebd10: mov    rcx,rsp
    0x26ebd13: lea    r8,[rsp+0x8]
    0x26ebd18: mov    rdi,r14
    0x26ebd1b: mov    rsi,rbx
    0x26ebd1e: mov    edx,ebp
    0x26ebd20: call   1ece950 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>&&)@plt>
    0x26ebd25: lea    rsi,[r15+0x50]
    0x26ebd29: mov    rdi,r14
    0x26ebd2c: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26ebd31: lea    rsi,[r15+0x54]
    0x26ebd35: mov    rdi,r14
    0x26ebd38: call   1f4d0f0 <void Serialization::EnumFromStream<GameCore::ImprovementTypes>(Serialization::IStream&, GameCore::ImprovementTypes&)@plt>
    0x26ebd3d: add    r15,0x58
    0x26ebd41: jmp    26eb4f5
    0x26ebd46: mov    rax,QWORD PTR [rip+0x14349eb]        # 3b20738 <GameCore::AI::BehaviorTree::NT_BUILDMILITARYIMPROVEMENT-0xe1114>
    0x26ebd4d: cmp    DWORD PTR [rax],ebp
    0x26ebd4f: jne    26ebd8d
    0x26ebd51: mov    rdi,r14
    0x26ebd54: mov    rsi,r15
    0x26ebd57: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26ebd5c: lea    rsi,[r15+0x10]
    0x26ebd60: mov    rdi,r14
    0x26ebd63: call   1e15660 <Serialization::IStream& Serialization::operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&)@plt>
    0x26ebd68: lea    rsi,[r15+0x20]
    0x26ebd6c: mov    rdi,r14
    0x26ebd6f: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26ebd74: call   1ef55e0 <GameCore::Definitions::GetImprovementDefinitions()@plt>
    0x26ebd79: mov    rdi,r14
    0x26ebd7c: mov    rsi,rax
    0x26ebd7f: call   1eb9710 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Improvement> const&)@plt>
    0x26ebd84: mov    DWORD PTR [r15+0x24],eax
    0x26ebd88: jmp    26eb214
    0x26ebd8d: mov    rax,QWORD PTR [rip+0x141be3c]        # 3b07bd0 <GameCore::AI::BehaviorTree::NT_BUILDPRODUCTION-0xf9c80>
    0x26ebd94: cmp    DWORD PTR [rax],ebp
    0x26ebd96: jne    26ebdb8
    0x26ebd98: mov    rdi,r14
    0x26ebd9b: mov    rsi,r15
    0x26ebd9e: call   1f82b90 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>&)@plt>
    0x26ebda3: lea    rsi,[r15+0x10]
    0x26ebda7: mov    rdi,r14
    0x26ebdaa: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26ebdaf: add    r15,0x20
    0x26ebdb3: jmp    26eb0e8
    0x26ebdb8: mov    rax,QWORD PTR [rip+0x1428c71]        # 3b14a30 <GameCore::AI::BehaviorTree::NT_LOCK_UNITS-0xecebc>
    0x26ebdbf: cmp    DWORD PTR [rax],ebp
    0x26ebdc1: jne    26ebde2
    0x26ebdc3: mov    rdi,r14
    0x26ebdc6: mov    rsi,r15
    0x26ebdc9: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26ebdce: add    r15,0x10
    0x26ebdd2: mov    ebx,DWORD PTR [rsp+0x4]
    0x26ebdd6: mov    DWORD PTR [rsp],0xb
    0x26ebddd: jmp    26eb60c
    0x26ebde2: mov    rax,QWORD PTR [rip+0x1429a67]        # 3b15850 <GameCore::AI::BehaviorTree::NT_MAKE_FORMATION-0xec058>
    0x26ebde9: cmp    DWORD PTR [rax],ebp
    0x26ebdeb: jne    26ebe21
    0x26ebded: mov    rdi,r14
    0x26ebdf0: mov    rsi,r15
    0x26ebdf3: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26ebdf8: lea    rsi,[r15+0x10]
    0x26ebdfc: mov    rdi,r14
    0x26ebdff: call   1e15660 <Serialization::IStream& Serialization::operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&)@plt>
    0x26ebe04: lea    rsi,[r15+0x20]
    0x26ebe08: mov    rdi,r14
    0x26ebe0b: call   1e15660 <Serialization::IStream& Serialization::operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&)@plt>
    0x26ebe10: lea    rsi,[r15+0x30]
    0x26ebe14: mov    rdi,r14
    0x26ebe17: call   1e15660 <Serialization::IStream& Serialization::operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&)@plt>
    0x26ebe1c: jmp    26eb954
    0x26ebe21: mov    rax,QWORD PTR [rip+0x142d108]        # 3b18f30 <GameCore::AI::BehaviorTree::NT_MOVEUNIT-0xe8924>
    0x26ebe28: cmp    DWORD PTR [rax],ebp
    0x26ebe2a: jne    26ebe9f
    0x26ebe2c: mov    rdi,r14
    0x26ebe2f: mov    rsi,r15
    0x26ebe32: call   1f73900 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26ebe37: lea    rsi,[r15+0x10]
    0x26ebe3b: mov    rdi,r14
    0x26ebe3e: call   1f82b90 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>&)@plt>
    0x26ebe43: lea    rsi,[r15+0x20]
    0x26ebe47: mov    rdi,r14
    0x26ebe4a: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26ebe4f: lea    rsi,[r15+0x30]
    0x26ebe53: mov    rdi,r14
    0x26ebe56: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26ebe5b: lea    rsi,[r15+0x50]
    0x26ebe5f: mov    rdi,r14
    0x26ebe62: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26ebe67: add    r15,0x40
    0x26ebe6b: mov    ebx,DWORD PTR [rsp+0x4]
    0x26ebe6f: mov    DWORD PTR [rsp],0x5
    0x26ebe76: call   1e6b840 <GameCore::AI::BehaviorTree::SharedData<int const>::Zero()@plt>
    0x26ebe7b: mov    QWORD PTR [rsp+0x8],rax
    0x26ebe80: mov    QWORD PTR [rsp+0x10],rdx
    0x26ebe85: mov    rcx,rsp
    0x26ebe88: lea    r8,[rsp+0x8]
    0x26ebe8d: mov    rdi,r14
    0x26ebe90: mov    rsi,r15
    0x26ebe93: mov    edx,ebx
    0x26ebe95: call   1e8e330 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<int const>, GameCore::AI::BehaviorTree::SharedData<int const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<int const>&&)@plt>
    0x26ebe9a: jmp    26eb214
    0x26ebe9f: mov    rax,QWORD PTR [rip+0x1433bf2]        # 3b1fa98 <GameCore::AI::BehaviorTree::NT_PROTECT_UNIT-0xe1e14>
    0x26ebea6: cmp    DWORD PTR [rax],ebp
    0x26ebea8: jne    26ebeca
    0x26ebeaa: mov    rdi,r14
    0x26ebead: mov    rsi,r15
    0x26ebeb0: call   1f73900 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26ebeb5: lea    rsi,[r15+0x10]
    0x26ebeb9: mov    rdi,r14
    0x26ebebc: call   1fb8450 <Serialization::IStream& Serialization::operator>><FixedPointT<8u> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>&)@plt>
    0x26ebec1: add    r15,0x20
    0x26ebec5: jmp    26eb55e
    0x26ebeca: mov    rax,QWORD PTR [rip+0x14309c7]        # 3b1c898 <GameCore::AI::BehaviorTree::NT_PURCHASE_PLOT-0xe4fc8>
    0x26ebed1: cmp    DWORD PTR [rax],ebp
    0x26ebed3: jne    26ebf24
    0x26ebed5: mov    rdi,r14
    0x26ebed8: mov    rsi,r15
    0x26ebedb: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26ebee0: lea    rsi,[r15+0x10]
    0x26ebee4: mov    rdi,r14
    0x26ebee7: call   1f82b90 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>&)@plt>
    0x26ebeec: lea    rsi,[r15+0x20]
    0x26ebef0: mov    rdi,r14
    0x26ebef3: call   1f07350 <Serialization::IStream& Serialization::operator>><int>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int>&)@plt>
    0x26ebef8: lea    rsi,[r15+0x30]
    0x26ebefc: mov    rdi,r14
    0x26ebeff: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26ebf04: lea    rsi,[r15+0x34]
    0x26ebf08: mov    rdi,r14
    0x26ebf0b: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x26ebf10: add    r15,0x38
    0x26ebf14: mov    rdi,r14
    0x26ebf17: mov    rsi,r15
    0x26ebf1a: call   1faa940 <Serialization::operator>>(Serialization::IStream&, GameCore::PlayerTypes&)@plt>
    0x26ebf1f: jmp    26eb214
    0x26ebf24: mov    rax,QWORD PTR [rip+0x141b445]        # 3b07370 <GameCore::AI::BehaviorTree::NT_NOT-0xfa4ec>
    0x26ebf2b: cmp    DWORD PTR [rax],ebp
    0x26ebf2d: je     26eb214
    0x26ebf33: mov    rax,QWORD PTR [rip+0x141e1b6]        # 3b0a0f0 <GameCore::AI::BehaviorTree::NT_TURNLIMIT_DECORATOR-0xf77a0>
    0x26ebf3a: cmp    DWORD PTR [rax],ebp
    0x26ebf3c: jne    26ebf91
    0x26ebf3e: mov    rdi,r14
    0x26ebf41: mov    rsi,r15
    0x26ebf44: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26ebf49: lea    rsi,[r15+0x10]
    0x26ebf4d: mov    rdi,r14
    0x26ebf50: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26ebf55: lea    rbx,[r15+0x20]
    0x26ebf59: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ebf5d: mov    DWORD PTR [rsp],0x13
    0x26ebf64: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26ebf69: mov    QWORD PTR [rsp+0x8],rax
    0x26ebf6e: mov    QWORD PTR [rsp+0x10],rdx
    0x26ebf73: mov    rcx,rsp
    0x26ebf76: lea    r8,[rsp+0x8]
    0x26ebf7b: mov    rdi,r14
    0x26ebf7e: mov    rsi,rbx
    0x26ebf81: mov    edx,ebp
    0x26ebf83: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26ebf88: add    r15,0x30
    0x26ebf8c: jmp    26eb55e
    0x26ebf91: mov    rax,QWORD PTR [rip+0x1426cd0]        # 3b12c68 <GameCore::AI::BehaviorTree::NT_OPERATION_MOVE_ATTACK-0xeec00>
    0x26ebf98: cmp    DWORD PTR [rax],ebp
    0x26ebf9a: jne    26ec0b0
    0x26ebfa0: mov    ebx,DWORD PTR [rsp+0x4]
    0x26ebfa4: mov    DWORD PTR [rsp],0x4
    0x26ebfab: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26ebfb0: mov    QWORD PTR [rsp+0x8],rax
    0x26ebfb5: mov    QWORD PTR [rsp+0x10],rdx
    0x26ebfba: mov    rcx,rsp
    0x26ebfbd: lea    r8,[rsp+0x8]
    0x26ebfc2: mov    rdi,r14
    0x26ebfc5: mov    rsi,r15
    0x26ebfc8: mov    edx,ebx
    0x26ebfca: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26ebfcf: lea    rbx,[r15+0x10]
    0x26ebfd3: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ebfd7: mov    DWORD PTR [rsp],0x4
    0x26ebfde: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26ebfe3: mov    QWORD PTR [rsp+0x8],rax
    0x26ebfe8: mov    QWORD PTR [rsp+0x10],rdx
    0x26ebfed: mov    rcx,rsp
    0x26ebff0: lea    r8,[rsp+0x8]
    0x26ebff5: mov    rdi,r14
    0x26ebff8: mov    rsi,rbx
    0x26ebffb: mov    edx,ebp
    0x26ebffd: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26ec002: lea    rbx,[r15+0x20]
    0x26ec006: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ec00a: mov    DWORD PTR [rsp],0xa
    0x26ec011: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26ec016: mov    QWORD PTR [rsp+0x8],rax
    0x26ec01b: mov    QWORD PTR [rsp+0x10],rdx
    0x26ec020: mov    rcx,rsp
    0x26ec023: lea    r8,[rsp+0x8]
    0x26ec028: mov    rdi,r14
    0x26ec02b: mov    rsi,rbx
    0x26ec02e: mov    edx,ebp
    0x26ec030: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26ec035: lea    rbx,[r15+0x30]
    0x26ec039: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ec03d: mov    DWORD PTR [rsp],0x12
    0x26ec044: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26ec049: mov    QWORD PTR [rsp+0x8],rax
    0x26ec04e: mov    QWORD PTR [rsp+0x10],rdx
    0x26ec053: mov    rcx,rsp
    0x26ec056: lea    r8,[rsp+0x8]
    0x26ec05b: mov    rdi,r14
    0x26ec05e: mov    rsi,rbx
    0x26ec061: mov    edx,ebp
    0x26ec063: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26ec068: lea    rbx,[r15+0x40]
    0x26ec06c: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ec070: mov    DWORD PTR [rsp],0x17
    0x26ec077: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26ec07c: mov    QWORD PTR [rsp+0x8],rax
    0x26ec081: mov    QWORD PTR [rsp+0x10],rdx
    0x26ec086: mov    rcx,rsp
    0x26ec089: lea    r8,[rsp+0x8]
    0x26ec08e: mov    rdi,r14
    0x26ec091: mov    rsi,rbx
    0x26ec094: mov    edx,ebp
    0x26ec096: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26ec09b: add    r15,0x50
    0x26ec09f: mov    edx,DWORD PTR [rsp+0x4]
    0x26ec0a3: mov    DWORD PTR [rsp+0x8],0x4
    0x26ec0ab: jmp    26eb2b2
    0x26ec0b0: mov    rax,QWORD PTR [rip+0x1429b31]        # 3b15be8 <GameCore::AI::BehaviorTree::NT_CHOOSE_IMPROVEMENT-0xebc84>
    0x26ec0b7: cmp    DWORD PTR [rax],ebp
    0x26ec0b9: jne    26ec0fe
    0x26ec0bb: mov    rdi,r14
    0x26ec0be: mov    rsi,r15
    0x26ec0c1: call   1ed5dd0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26ec0c6: lea    rsi,[r15+0x10]
    0x26ec0ca: mov    rdi,r14
    0x26ec0cd: call   1e0f050 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26ec0d2: lea    rsi,[r15+0x20]
    0x26ec0d6: mov    rdi,r14
    0x26ec0d9: call   1f990c0 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>&)@plt>
    0x26ec0de: lea    rsi,[r15+0x30]
    0x26ec0e2: mov    rdi,r14
    0x26ec0e5: call   1fb0300 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26ec0ea: add    r15,0x40
    0x26ec0ee: mov    rdi,r14
    0x26ec0f1: mov    rsi,r15
    0x26ec0f4: call   1ea73c0 <void Serialization::EnumFromStream<GameCore::UnitTypes>(Serialization::IStream&, GameCore::UnitTypes&)@plt>
    0x26ec0f9: jmp    26eb214
    0x26ec0fe: mov    rax,QWORD PTR [rip+0x141b71b]        # 3b07820 <GameCore::AI::BehaviorTree::NT_CANCEL_CONTRACT-0xfa0c8>
    0x26ec105: cmp    DWORD PTR [rax],ebp
    0x26ec107: je     26eb90a
    0x26ec10d: mov    rax,QWORD PTR [rip+0x142c01c]        # 3b18130 <GameCore::AI::BehaviorTree::NT_DIFFICULTY_DECORATOR-0xe9744>
    0x26ec114: cmp    DWORD PTR [rax],ebp
    0x26ec116: jne    26ec174
    0x26ec118: mov    rdi,r14
    0x26ec11b: mov    rsi,r15
    0x26ec11e: call   1e15660 <Serialization::IStream& Serialization::operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&)@plt>
    0x26ec123: lea    rsi,[r15+0x10]
    0x26ec127: mov    rdi,r14
    0x26ec12a: call   1e15660 <Serialization::IStream& Serialization::operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&)@plt>
    0x26ec12f: lea    rsi,[r15+0x20]
    0x26ec133: mov    rdi,r14
    0x26ec136: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26ec13b: lea    rsi,[r15+0x30]
    0x26ec13f: mov    rdi,r14
    0x26ec142: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26ec147: call   1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>
    0x26ec14c: mov    rdi,r14
    0x26ec14f: mov    rsi,rax
    0x26ec152: call   1e125b0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x26ec157: mov    DWORD PTR [r15+0x40],eax
    0x26ec15b: call   1e9d690 <GameCore::Definitions::GetDifficultyDefinitions()@plt>
    0x26ec160: mov    rdi,r14
    0x26ec163: mov    rsi,rax
    0x26ec166: call   1e125b0 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Difficulty> const&)@plt>
    0x26ec16b: mov    DWORD PTR [r15+0x44],eax
    0x26ec16f: jmp    26eb214
    0x26ec174: mov    rax,QWORD PTR [rip+0x14312ed]        # 3b1d468 <GameCore::AI::BehaviorTree::NT_HAS_GREAT_PERSON-0xe4478>
    0x26ec17b: cmp    DWORD PTR [rax],ebp
    0x26ec17d: jne    26ec190
    0x26ec17f: mov    rdi,r14
    0x26ec182: mov    rsi,r15
    0x26ec185: call   1e15660 <Serialization::IStream& Serialization::operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&)@plt>
    0x26ec18a: add    r15,0x10
    0x26ec18e: jmp    26ec19b
    0x26ec190: mov    rax,QWORD PTR [rip+0x14252a9]        # 3b11440 <GameCore::AI::BehaviorTree::NT_USE_GREAT_PERSON-0xf04a4>
    0x26ec197: cmp    DWORD PTR [rax],ebp
    0x26ec199: jne    26ec1ab
    0x26ec19b: mov    rdi,r14
    0x26ec19e: mov    rsi,r15
    0x26ec1a1: call   1e4ea70 <void Serialization::EnumFromStream<GameCore::GreatPersonClassTypes>(Serialization::IStream&, GameCore::GreatPersonClassTypes&)@plt>
    0x26ec1a6: jmp    26eb214
    0x26ec1ab: mov    rax,QWORD PTR [rip+0x14258b6]        # 3b11a68 <GameCore::AI::BehaviorTree::NT_HAS_INQUISITION-0xefeb4>
    0x26ec1b2: cmp    DWORD PTR [rax],ebp
    0x26ec1b4: je     26eb973
    0x26ec1ba: mov    rax,QWORD PTR [rip+0x142da6f]        # 3b19c30 <GameCore::AI::BehaviorTree::NT_LAUNCH_INQUISITION-0xe7cf0>
    0x26ec1c1: cmp    DWORD PTR [rax],ebp
    0x26ec1c3: jne    26ec1d5
    0x26ec1c5: mov    rdi,r14
    0x26ec1c8: mov    rsi,r15
    0x26ec1cb: call   1f73900 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26ec1d0: jmp    26eb214
    0x26ec1d5: mov    rax,QWORD PTR [rip+0x142322c]        # 3b0f408 <GameCore::AI::BehaviorTree::NT_WILL_USE_NUKES-0xf251c>
    0x26ec1dc: cmp    DWORD PTR [rax],ebp
    0x26ec1de: je     26eb214
    0x26ec1e4: mov    rax,QWORD PTR [rip+0x141d05d]        # 3b09248 <GameCore::AI::BehaviorTree::NT_OPERATION_LAUNCH_NUKES-0xf86e0>
    0x26ec1eb: cmp    DWORD PTR [rax],ebp
    0x26ec1ed: jne    26ec1ff
    0x26ec1ef: mov    ebx,DWORD PTR [rsp+0x4]
    0x26ec1f3: mov    DWORD PTR [rsp],0x21
    0x26ec1fa: jmp    26eb60c
    0x26ec1ff: mov    rax,QWORD PTR [rip+0x141d2ca]        # 3b094d0 <GameCore::AI::BehaviorTree::NT_SETTLE_ACTION-0xf83a8>
    0x26ec206: cmp    DWORD PTR [rax],ebp
    0x26ec208: jne    26ec21e
    0x26ec20a: mov    rdi,r14
    0x26ec20d: mov    rsi,r15
    0x26ec210: call   1f73900 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26ec215: add    r15,0x10
    0x26ec219: jmp    26eb0e8
    0x26ec21e: mov    rax,QWORD PTR [rip+0x14261c3]        # 3b123e8 <GameCore::AI::BehaviorTree::NT_SPY_CHOOSE_MISSION-0xef518>
    0x26ec225: cmp    DWORD PTR [rax],ebp
    0x26ec227: jne    26ec23d
    0x26ec229: mov    rdi,r14
    0x26ec22c: mov    rsi,r15
    0x26ec22f: call   1f07350 <Serialization::IStream& Serialization::operator>><int>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int>&)@plt>
    0x26ec234: add    r15,0x10
    0x26ec238: jmp    26eb973
    0x26ec23d: mov    rax,QWORD PTR [rip+0x142ac8c]        # 3b16ed0 <GameCore::AI::BehaviorTree::NT_SPY_DO_OPERATION-0xeaa34>
    0x26ec244: cmp    DWORD PTR [rax],ebp
    0x26ec246: jne    26ec280
    0x26ec248: mov    rdi,r14
    0x26ec24b: mov    rsi,r15
    0x26ec24e: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26ec253: lea    rsi,[r15+0x10]
    0x26ec257: mov    rdi,r14
    0x26ec25a: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26ec25f: lea    rsi,[r15+0x20]
    0x26ec263: mov    rdi,r14
    0x26ec266: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26ec26b: lea    rsi,[r15+0x30]
    0x26ec26f: mov    rdi,r14
    0x26ec272: call   1f3f970 <Serialization::IStream& Serialization::IStream::operator>><bool>(bool&)@plt>
    0x26ec277: add    r15,0x31
    0x26ec27b: jmp    26eb4f5
    0x26ec280: mov    rax,QWORD PTR [rip+0x141e761]        # 3b0a9e8 <GameCore::AI::BehaviorTree::NT_SPY_MOVE_TO_CITY-0xf6f20>
    0x26ec287: cmp    DWORD PTR [rax],ebp
    0x26ec289: jne    26ec2d1
    0x26ec28b: mov    rdi,r14
    0x26ec28e: mov    rsi,r15
    0x26ec291: call   1f82b90 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>&)@plt>
    0x26ec296: lea    rsi,[r15+0x10]
    0x26ec29a: mov    rdi,r14
    0x26ec29d: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26ec2a2: add    r15,0x20
    0x26ec2a6: mov    edx,DWORD PTR [rsp+0x4]
    0x26ec2aa: mov    DWORD PTR [rsp+0x8],0xc
    0x26ec2b2: mov    DWORD PTR [rsp],0x0
    0x26ec2b9: lea    rcx,[rsp+0x8]
    0x26ec2be: mov    r8,rsp
    0x26ec2c1: mov    rdi,r14
    0x26ec2c4: mov    rsi,r15
    0x26ec2c7: call   1fb67c0 <Serialization::IStream& Serialization::ReadVersioned<int, int>(Serialization::IStream&, int&, int, int&&, int&&)@plt>
    0x26ec2cc: jmp    26eb214
    0x26ec2d1: mov    rax,QWORD PTR [rip+0x14352e8]        # 3b215c0 <GameCore::AI::BehaviorTree::NT_CHECK_PLOT-0xe02bc>
    0x26ec2d8: cmp    DWORD PTR [rax],ebp
    0x26ec2da: jne    26ec37a
    0x26ec2e0: mov    rdi,r14
    0x26ec2e3: mov    rsi,r15
    0x26ec2e6: call   1f82b90 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>&)@plt>
    0x26ec2eb: lea    rsi,[r15+0x10]
    0x26ec2ef: mov    rdi,r14
    0x26ec2f2: call   1f5a060 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26ec2f7: lea    rsi,[r15+0x20]
    0x26ec2fb: mov    rdi,r14
    0x26ec2fe: call   1e5ba10 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26ec303: lea    rsi,[r15+0x30]
    0x26ec307: mov    rdi,r14
    0x26ec30a: call   1ed5dd0 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26ec30f: lea    rsi,[r15+0x40]
    0x26ec313: mov    rdi,r14
    0x26ec316: call   1e05160 <Serialization::IStream& Serialization::operator>><bool>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool>&)@plt>
    0x26ec31b: lea    rsi,[r15+0x50]
    0x26ec31f: mov    rdi,r14
    0x26ec322: call   1e0f050 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >&)@plt>
    0x26ec327: lea    rbx,[r15+0x60]
    0x26ec32b: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ec32f: mov    DWORD PTR [rsp],0x1b
    0x26ec336: call   1e19ac0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Zero()@plt>
    0x26ec33b: mov    QWORD PTR [rsp+0x8],rax
    0x26ec340: mov    QWORD PTR [rsp+0x10],rdx
    0x26ec345: mov    rcx,rsp
    0x26ec348: lea    r8,[rsp+0x8]
    0x26ec34d: mov    rdi,r14
    0x26ec350: mov    rsi,rbx
    0x26ec353: mov    edx,ebp
    0x26ec355: call   1f4acd0 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>&&)@plt>
    0x26ec35a: lea    rsi,[r15+0x70]
    0x26ec35e: mov    rdi,r14
    0x26ec361: call   1ea73c0 <void Serialization::EnumFromStream<GameCore::UnitTypes>(Serialization::IStream&, GameCore::UnitTypes&)@plt>
    0x26ec366: add    r15,0x74
    0x26ec36a: mov    rdi,r14
    0x26ec36d: mov    rsi,r15
    0x26ec370: call   1e9f230 <void Serialization::EnumFromStream<GameCore::FeatureTypes>(Serialization::IStream&, GameCore::FeatureTypes&)@plt>
    0x26ec375: jmp    26eb214
    0x26ec37a: mov    rax,QWORD PTR [rip+0x1419907]        # 3b05c88 <GameCore::AI::BehaviorTree::NT_CLEAR_PLOT-0xfbbf8>
    0x26ec381: cmp    DWORD PTR [rax],ebp
    0x26ec383: jne    26ec3bd
    0x26ec385: mov    rdi,r14
    0x26ec388: mov    rsi,r15
    0x26ec38b: call   1f73900 <Serialization::IStream& Serialization::operator>><Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>&)@plt>
    0x26ec390: lea    rsi,[r15+0x10]
    0x26ec394: mov    rdi,r14
    0x26ec397: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26ec39c: lea    rsi,[r15+0x20]
    0x26ec3a0: mov    rdi,r14
    0x26ec3a3: call   1f82b90 <Serialization::IStream& Serialization::operator>><GameCore::PlotCoord const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>&)@plt>
    0x26ec3a8: lea    rsi,[r15+0x30]
    0x26ec3ac: mov    rdi,r14
    0x26ec3af: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26ec3b4: add    r15,0x40
    0x26ec3b8: jmp    26eb0e8
    0x26ec3bd: mov    rax,QWORD PTR [rip+0x141e664]        # 3b0aa28 <GameCore::AI::BehaviorTree::NT_BARBARIAN_RECRUIT-0xf6e5c>
    0x26ec3c4: cmp    DWORD PTR [rax],ebp
    0x26ec3c6: jne    26ec40c
    0x26ec3c8: mov    rdi,r14
    0x26ec3cb: mov    rsi,r15
    0x26ec3ce: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26ec3d3: lea    rsi,[r15+0x10]
    0x26ec3d7: mov    rdi,r14
    0x26ec3da: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26ec3df: lea    rsi,[r15+0x20]
    0x26ec3e3: mov    rdi,r14
    0x26ec3e6: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26ec3eb: lea    rsi,[r15+0x30]
    0x26ec3ef: mov    rdi,r14
    0x26ec3f2: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26ec3f7: lea    rsi,[r15+0x40]
    0x26ec3fb: mov    rdi,r14
    0x26ec3fe: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26ec403: add    r15,0x50
    0x26ec407: jmp    26eb9a9
    0x26ec40c: mov    rax,QWORD PTR [rip+0x141b7ad]        # 3b07bc0 <GameCore::AI::BehaviorTree::NT_INTERVAL_DECORATOR-0xf9cc8>
    0x26ec413: cmp    DWORD PTR [rax],ebp
    0x26ec415: jne    26ec42b
    0x26ec417: mov    rdi,r14
    0x26ec41a: mov    rsi,r15
    0x26ec41d: call   1e655a0 <Serialization::IStream& Serialization::operator>><int const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int const>&)@plt>
    0x26ec422: add    r15,0x10
    0x26ec426: jmp    26eb55e
    0x26ec42b: mov    rax,QWORD PTR [rip+0x142e0d6]        # 3b1a508 <GameCore::AI::BehaviorTree::NT_CITY_ATTACK_UNITS-0xe73a8>
    0x26ec432: cmp    DWORD PTR [rax],ebp
    0x26ec434: jne    26ec461
    0x26ec436: mov    rdi,r14
    0x26ec439: mov    rsi,r15
    0x26ec43c: call   1e15660 <Serialization::IStream& Serialization::operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&)@plt>
    0x26ec441: lea    rsi,[r15+0x10]
    0x26ec445: mov    rdi,r14
    0x26ec448: call   1e57840 <Serialization::IStream& Serialization::IStream::operator>><unsigned int>(unsigned int&)@plt>
    0x26ec44d: add    r15,0x14
    0x26ec451: mov    rdi,r14
    0x26ec454: mov    rsi,r15
    0x26ec457: call   1f0baa0 <Serialization::operator>>(Serialization::IStream&, GameCore::UnitTypes&)@plt>
    0x26ec45c: jmp    26eb214
    0x26ec461: mov    rax,QWORD PTR [rip+0x1429980]        # 3b15de8 <GameCore::AI::BehaviorTree::NT_IS_AT_WAR-0xebae8>
    0x26ec468: cmp    DWORD PTR [rax],ebp
    0x26ec46a: jne    26ec4f6
    0x26ec470: mov    rdi,r14
    0x26ec473: mov    rsi,r15
    0x26ec476: call   1f07350 <Serialization::IStream& Serialization::operator>><int>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int>&)@plt>
    0x26ec47b: lea    rsi,[r15+0x10]
    0x26ec47f: mov    rdi,r14
    0x26ec482: call   1e05160 <Serialization::IStream& Serialization::operator>><bool>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool>&)@plt>
    0x26ec487: lea    rbx,[r15+0x20]
    0x26ec48b: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ec48f: mov    DWORD PTR [rsp],0x10
    0x26ec496: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26ec49b: mov    QWORD PTR [rsp+0x8],rax
    0x26ec4a0: mov    QWORD PTR [rsp+0x10],rdx
    0x26ec4a5: mov    rcx,rsp
    0x26ec4a8: lea    r8,[rsp+0x8]
    0x26ec4ad: mov    rdi,r14
    0x26ec4b0: mov    rsi,rbx
    0x26ec4b3: mov    edx,ebp
    0x26ec4b5: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26ec4ba: lea    rbx,[r15+0x30]
    0x26ec4be: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ec4c2: mov    DWORD PTR [rsp],0x18
    0x26ec4c9: call   1f91a30 <GameCore::AI::BehaviorTree::SharedData<bool const>::Zero()@plt>
    0x26ec4ce: mov    QWORD PTR [rsp+0x8],rax
    0x26ec4d3: mov    QWORD PTR [rsp+0x10],rdx
    0x26ec4d8: mov    rcx,rsp
    0x26ec4db: lea    r8,[rsp+0x8]
    0x26ec4e0: mov    rdi,r14
    0x26ec4e3: mov    rsi,rbx
    0x26ec4e6: mov    edx,ebp
    0x26ec4e8: call   1f4ef80 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<bool const>, GameCore::AI::BehaviorTree::SharedData<bool const> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<bool const>&&)@plt>
    0x26ec4ed: add    r15,0x40
    0x26ec4f1: jmp    26eb55e
    0x26ec4f6: mov    rax,QWORD PTR [rip+0x141c213]        # 3b08710 <GameCore::AI::BehaviorTree::NT_IS_NEAR_FALLOUT-0xf921c>
    0x26ec4fd: cmp    DWORD PTR [rax],ebp
    0x26ec4ff: je     26eb90a
    0x26ec505: mov    rax,QWORD PTR [rip+0x142ab9c]        # 3b170a8 <GameCore::AI::BehaviorTree::NT_LUA_SCRIPT-0xea888>
    0x26ec50c: cmp    DWORD PTR [rax],ebp
    0x26ec50e: je     26eb958
    0x26ec514: mov    rax,QWORD PTR [rip+0x142ba55]        # 3b17f70 <GameCore::AI::BehaviorTree::NT_FIND_TARGETS-0xe9964>
    0x26ec51b: cmp    DWORD PTR [rax],ebp
    0x26ec51d: jne    26ec60a
    0x26ec523: mov    rdi,r14
    0x26ec526: mov    rsi,r15
    0x26ec529: call   1f476b0 <Serialization::IStream& Serialization::operator>><bool const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<bool const>&)@plt>
    0x26ec52e: cmp    DWORD PTR [rsp+0x4],0x8
    0x26ec533: jg     26ec542
    0x26ec535: lea    rsi,[rsp+0x8]
    0x26ec53a: mov    rdi,r14
    0x26ec53d: call   1e15660 <Serialization::IStream& Serialization::operator>><String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>&)@plt>
    0x26ec542: lea    rbx,[r15+0x10]
    0x26ec546: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ec54a: mov    DWORD PTR [rsp],0x9
    0x26ec551: call   1e48060 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Zero()@plt>
    0x26ec556: mov    QWORD PTR [rsp+0x8],rax
    0x26ec55b: mov    QWORD PTR [rsp+0x10],rdx
    0x26ec560: mov    rcx,rsp
    0x26ec563: lea    r8,[rsp+0x8]
    0x26ec568: mov    rdi,r14
    0x26ec56b: mov    rsi,rbx
    0x26ec56e: mov    edx,ebp
    0x26ec570: call   1e8afa0 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > > >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >&, int, int&&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >&&)@plt>
    0x26ec575: lea    rbx,[r15+0x20]
    0x26ec579: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ec57d: mov    DWORD PTR [rsp],0x9
    0x26ec584: call   1e8da50 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Zero()@plt>
    0x26ec589: mov    QWORD PTR [rsp+0x8],rax
    0x26ec58e: mov    QWORD PTR [rsp+0x10],rdx
    0x26ec593: mov    rcx,rsp
    0x26ec596: lea    r8,[rsp+0x8]
    0x26ec59b: mov    rdi,r14
    0x26ec59e: mov    rsi,rbx
    0x26ec5a1: mov    edx,ebp
    0x26ec5a3: call   1eabc70 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > > >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >&, int, int&&, GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >&&)@plt>
    0x26ec5a8: lea    rbx,[r15+0x30]
    0x26ec5ac: mov    ebp,DWORD PTR [rsp+0x4]
    0x26ec5b0: mov    DWORD PTR [rsp],0x9
    0x26ec5b7: call   1e54d50 <GameCore::AI::BehaviorTree::SharedData<int>::Zero()@plt>
    0x26ec5bc: mov    QWORD PTR [rsp+0x8],rax
    0x26ec5c1: mov    QWORD PTR [rsp+0x10],rdx
    0x26ec5c6: mov    rcx,rsp
    0x26ec5c9: lea    r8,[rsp+0x8]
    0x26ec5ce: mov    rdi,r14
    0x26ec5d1: mov    rsi,rbx
    0x26ec5d4: mov    edx,ebp
    0x26ec5d6: call   1e49460 <Serialization::IStream& Serialization::ReadVersioned<GameCore::AI::BehaviorTree::SharedData<int>, GameCore::AI::BehaviorTree::SharedData<int> >(Serialization::IStream&, GameCore::AI::BehaviorTree::SharedData<int>&, int, int&&, GameCore::AI::BehaviorTree::SharedData<int>&&)@plt>
    0x26ec5db: add    r15,0x40
    0x26ec5df: mov    rdi,r14
    0x26ec5e2: mov    rsi,r15
    0x26ec5e5: call   1e757d0 <Serialization::IStream& Serialization::IStream::operator>><int>(int&)@plt>
    0x26ec5ea: cmp    DWORD PTR [rsp+0x4],0x8
    0x26ec5ef: jg     26eb214
    0x26ec5f5: call   1f23800 <GameCore::Definitions::GetDistrictDefinitions()@plt>
    0x26ec5fa: mov    rdi,r14
    0x26ec5fd: mov    rsi,rax
    0x26ec600: call   1f84e50 <int Serialization::ReadHashToIndex<GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> >(Serialization::IStream&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::District> const&)@plt>
    0x26ec605: jmp    26eb214
    0x26ec60a: mov    rax,QWORD PTR [rip+0x141abef]        # 3b07200 <GameCore::AI::BehaviorTree::NT_HAS_VALID_TARGET-0xfa6d8>
    0x26ec611: cmp    DWORD PTR [rax],ebp
    0x26ec613: je     26eb214
    0x26ec619: mov    rax,QWORD PTR [rip+0x1422b08]        # 3b0f128 <GameCore::AI::BehaviorTree::NT_UPGRADE_UNITS-0xf27b4>
    0x26ec620: cmp    DWORD PTR [rax],ebp
    0x26ec622: jne    26eb214
    0x26ec628: mov    ebx,DWORD PTR [rsp+0x4]
    0x26ec62c: mov    DWORD PTR [rsp],0x11
    0x26ec633: jmp    26eb60c
    */
    int version;
    Simulation::MessageStream::Read(stream.bytes, version);
    if (version != 33) throw std::invalid_argument("unsupported XP2 node data version");
    nodeFields(stream, node, value);
}

// XP2 pending 0x26ec780
AutoVariableString NodeData::ToStringNodeData(GameCore::AI::BehaviorTree::NODE_TYPE node) const {
    /* XP2 assembly
    0x26ec780: push   rbp
    0x26ec781: push   r15
    0x26ec783: push   r14
    0x26ec785: push   r12
    0x26ec787: push   rbx
    0x26ec788: sub    rsp,0x20
    0x26ec78c: mov    ebp,edx
    0x26ec78e: mov    r12,rsi
    0x26ec791: mov    r14,rdi
    0x26ec794: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x26ec799: mov    esi,0x40
    0x26ec79e: mov    rdi,r14
    0x26ec7a1: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x26ec7a6: mov    rax,QWORD PTR [rip+0x142c643]        # 3b18df0 <GameCore::AI::BehaviorTree::NT_CONCURRENT-0xe8a28>
    0x26ec7ad: cmp    DWORD PTR [rax],ebp
    0x26ec7af: jne    26ec7cb
    0x26ec7b1: mov    rdi,r12
    0x26ec7b4: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26ec7b9: test   rax,rax
    0x26ec7bc: je     26ec831
    0x26ec7be: mov    rdi,r12
    0x26ec7c1: call   1e76f80 <GameCore::AI::BehaviorTree::SharedData<int>::Get() const@plt>
    0x26ec7c6: mov    r15d,DWORD PTR [rax]
    0x26ec7c9: jmp    26ec837
    0x26ec7cb: mov    rax,QWORD PTR [rip+0x1422e46]        # 3b0f618 <GameCore::AI::BehaviorTree::NT_OPERATION_CITY_ATTACK-0xf228c>
    0x26ec7d2: cmp    DWORD PTR [rax],ebp
    0x26ec7d4: jne    26ec7fd
    0x26ec7d6: lea    rsi,[rip+0x8197c7]        # 2f05fa4 <RecycledIDContainerVersion_Current+0x80>
    0x26ec7dd: mov    rdi,rsp
    0x26ec7e0: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x26ec7e5: mov    rsi,rsp
    0x26ec7e8: mov    rdi,r14
    0x26ec7eb: call   1f1c8b0 <AutoVariableString::operator=(AutoVariableString const&)@plt>
    0x26ec7f0: mov    rdi,rsp
    0x26ec7f3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26ec7f8: jmp    26ec8f1
    0x26ec7fd: mov    rax,QWORD PTR [rip+0x142dd04]        # 3b1a508 <GameCore::AI::BehaviorTree::NT_CITY_ATTACK_UNITS-0xe73a8>
    0x26ec804: cmp    DWORD PTR [rax],ebp
    0x26ec806: jne    26ec878
    0x26ec808: mov    rdi,r12
    0x26ec80b: call   1e8d5f0 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get() const@plt>
    0x26ec810: test   rax,rax
    0x26ec813: je     26ec8cf
    0x26ec819: mov    rdi,r12
    0x26ec81c: call   1e8d5f0 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Get() const@plt>
    0x26ec821: mov    rdi,rax
    0x26ec824: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26ec829: mov    rdx,rax
    0x26ec82c: jmp    26ec8d6
    0x26ec831: mov    r15d,0xffffffff
    0x26ec837: lea    rbp,[r12+0x10]
    0x26ec83c: mov    rdi,rbp
    0x26ec83f: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26ec844: test   rax,rax
    0x26ec847: je     26ec856
    0x26ec849: mov    rdi,rbp
    0x26ec84c: call   1ea6110 <GameCore::AI::BehaviorTree::SharedData<bool const>::Get() const@plt>
    0x26ec851: movzx  ecx,BYTE PTR [rax]
    0x26ec854: jmp    26ec858
    0x26ec856: xor    ecx,ecx
    0x26ec858: mov    r8d,DWORD PTR [r12+0x20]
    0x26ec85d: mov    r9d,DWORD PTR [r12+0x24]
    0x26ec862: lea    rsi,[rip+0x8196f3]        # 2f05f5c <RecycledIDContainerVersion_Current+0x38>
    0x26ec869: xor    eax,eax
    0x26ec86b: mov    rdi,r14
    0x26ec86e: mov    edx,r15d
    0x26ec871: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x26ec876: jmp    26ec8f1
    0x26ec878: lea    rsi,[rip+0x819762]        # 2f05fe1 <RecycledIDContainerVersion_Current+0xbd>
    0x26ec87f: xor    eax,eax
    0x26ec881: mov    rdi,r14
    0x26ec884: mov    edx,ebp
    0x26ec886: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x26ec88b: mov    ebx,0x90
    0x26ec890: lea    r15,[rip+0x819757]        # 2f05fee <RecycledIDContainerVersion_Current+0xca>
    0x26ec897: nop    WORD PTR [rax+rax*1+0x0]
    0x26ec8a0: mov    rdi,r12
    0x26ec8a3: call   1f05910 <GameCore::AI::BehaviorTree::SharedData<void*>::DataType() const@plt>
    0x26ec8a8: mov    ebp,eax
    0x26ec8aa: mov    rdi,r12
    0x26ec8ad: call   1e90b00 <GameCore::AI::BehaviorTree::SharedData<void*>::Index() const@plt>
    0x26ec8b2: mov    ecx,eax
    0x26ec8b4: xor    eax,eax
    0x26ec8b6: mov    rdi,r14
    0x26ec8b9: mov    rsi,r15
    0x26ec8bc: mov    edx,ebp
    0x26ec8be: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x26ec8c3: add    r12,0x10
    0x26ec8c7: add    rbx,0xfffffffffffffff0
    0x26ec8cb: jne    26ec8a0
    0x26ec8cd: jmp    26ec8f1
    0x26ec8cf: lea    rdx,[rip+0x819703]        # 2f05fd9 <RecycledIDContainerVersion_Current+0xb5>
    0x26ec8d6: mov    ecx,DWORD PTR [r12+0x10]
    0x26ec8db: mov    r8d,DWORD PTR [r12+0x14]
    0x26ec8e0: lea    rsi,[rip+0x8196c5]        # 2f05fac <RecycledIDContainerVersion_Current+0x88>
    0x26ec8e7: xor    eax,eax
    0x26ec8e9: mov    rdi,r14
    0x26ec8ec: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x26ec8f1: mov    rax,r14
    0x26ec8f4: add    rsp,0x20
    0x26ec8f8: pop    rbx
    0x26ec8f9: pop    r12
    0x26ec8fb: pop    r14
    0x26ec8fd: pop    r15
    0x26ec8ff: pop    rbp
    0x26ec900: ret
    0x26ec901: jmp    26ec918
    0x26ec903: mov    rbx,rax
    0x26ec906: mov    rdi,rsp
    0x26ec909: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26ec90e: jmp    26ec91b
    0x26ec910: jmp    26ec918
    0x26ec912: jmp    26ec918
    0x26ec914: jmp    26ec918
    0x26ec916: jmp    26ec918
    0x26ec918: mov    rbx,rax
    0x26ec91b: mov    rdi,r14
    0x26ec91e: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26ec923: mov    rdi,rbx
    0x26ec926: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x26ec780);
}

// Linux XP2 RVA 0x26ec930
void NodeData::SyncNodeData(GameCore::AI::BehaviorTree::NODE_TYPE node, GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    /* XP2 assembly
    0x26ec930: push   r14
    0x26ec932: push   rbx
    0x26ec933: push   rax
    0x26ec934: mov    r14,rdx
    0x26ec937: mov    rbx,rdi
    0x26ec93a: mov    rax,QWORD PTR [rip+0x142c4af]        # 3b18df0 <GameCore::AI::BehaviorTree::NT_CONCURRENT-0xe8a28>
    0x26ec941: cmp    DWORD PTR [rax],esi
    0x26ec943: jne    26ec966
    0x26ec945: mov    rdi,rbx
    0x26ec948: mov    rsi,r14
    0x26ec94b: call   1f1e630 <GameCore::AI::BehaviorTree::SharedData<int>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ec950: add    rbx,0x10
    0x26ec954: mov    rdi,rbx
    0x26ec957: mov    rsi,r14
    0x26ec95a: add    rsp,0x8
    0x26ec95e: pop    rbx
    0x26ec95f: pop    r14
    0x26ec961: jmp    1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ec966: mov    rax,QWORD PTR [rip+0x142b39b]        # 3b17d08 <GameCore::AI::BehaviorTree::NT_PRIORITY-0xe9b14>
    0x26ec96d: cmp    DWORD PTR [rax],esi
    0x26ec96f: jne    26ec979
    0x26ec971: add    rsp,0x8
    0x26ec975: pop    rbx
    0x26ec976: pop    r14
    0x26ec978: ret
    0x26ec979: mov    rax,QWORD PTR [rip+0x1429a08]        # 3b16388 <GameCore::AI::BehaviorTree::NT_SEQUENCE-0xeb498>
    0x26ec980: cmp    DWORD PTR [rax],esi
    0x26ec982: jne    26ec996
    0x26ec984: mov    rdi,rbx
    0x26ec987: mov    rsi,r14
    0x26ec98a: add    rsp,0x8
    0x26ec98e: pop    rbx
    0x26ec98f: pop    r14
    0x26ec991: jmp    1f6f390 <GameCore::AI::BehaviorTree::SharedData<bool>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ec996: mov    rax,QWORD PTR [rip+0x141d31b]        # 3b09cb8 <GameCore::AI::BehaviorTree::NT_ADDGOALTECH-0xf7b6c>
    0x26ec99d: cmp    DWORD PTR [rax],esi
    0x26ec99f: jne    26eca16
    0x26ec9a1: mov    rdi,rbx
    0x26ec9a4: mov    rsi,r14
    0x26ec9a7: call   1e90f40 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ec9ac: lea    rdi,[rbx+0x10]
    0x26ec9b0: mov    rsi,r14
    0x26ec9b3: call   1f57730 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ec9b8: lea    rdi,[rbx+0x20]
    0x26ec9bc: mov    rsi,r14
    0x26ec9bf: call   1e22670 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ec9c4: lea    rdi,[rbx+0x30]
    0x26ec9c8: mov    rsi,r14
    0x26ec9cb: call   1fa9420 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ec9d0: lea    rdi,[rbx+0x40]
    0x26ec9d4: mov    rsi,r14
    0x26ec9d7: call   1e1f6c0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ec9dc: lea    rdi,[rbx+0x50]
    0x26ec9e0: mov    rsi,r14
    0x26ec9e3: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ec9e8: lea    rdi,[rbx+0x60]
    0x26ec9ec: mov    rsi,r14
    0x26ec9ef: call   1e6afc0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ec9f4: lea    rdi,[rbx+0x70]
    0x26ec9f8: mov    rsi,r14
    0x26ec9fb: call   1ecda80 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26eca00: sub    rbx,0xffffffffffffff80
    0x26eca04: mov    rdi,rbx
    0x26eca07: mov    rsi,r14
    0x26eca0a: add    rsp,0x8
    0x26eca0e: pop    rbx
    0x26eca0f: pop    r14
    0x26eca11: jmp    1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26eca16: mov    rax,QWORD PTR [rip+0x14303c3]        # 3b1cde0 <GameCore::AI::BehaviorTree::NT_ARCHAEOLOGIST_DIG-0xe4b2c>
    0x26eca1d: cmp    DWORD PTR [rax],esi
    0x26eca1f: jne    26eca33
    0x26eca21: mov    rdi,rbx
    0x26eca24: mov    rsi,r14
    0x26eca27: add    rsp,0x8
    0x26eca2b: pop    rbx
    0x26eca2c: pop    r14
    0x26eca2e: jmp    1fa9420 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26eca33: mov    rax,QWORD PTR [rip+0x142f916]        # 3b1c350 <GameCore::AI::BehaviorTree::NT_ARCHAEOLOGIST_DONATE-0xe55c0>
    0x26eca3a: cmp    DWORD PTR [rax],esi
    0x26eca3c: je     26ec971
    0x26eca42: mov    rax,QWORD PTR [rip+0x141a7ef]        # 3b07238 <GameCore::AI::BehaviorTree::NT_BARBARIAN_RAID-0xfa638>
    0x26eca49: cmp    DWORD PTR [rax],esi
    0x26eca4b: jne    26eca6d
    0x26eca4d: mov    rdi,rbx
    0x26eca50: mov    rsi,r14
    0x26eca53: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26eca58: lea    rdi,[rbx+0x10]
    0x26eca5c: mov    rsi,r14
    0x26eca5f: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26eca64: add    rbx,0x20
    0x26eca68: jmp    26ec954
    0x26eca6d: mov    rax,QWORD PTR [rip+0x141c43c]        # 3b08eb0 <GameCore::AI::BehaviorTree::NT_BUILD_FROM_CITY-0xf8978>
    0x26eca74: cmp    DWORD PTR [rax],esi
    0x26eca76: jne    26ecaf0
    0x26eca78: mov    rdi,rbx
    0x26eca7b: mov    rsi,r14
    0x26eca7e: call   1e90f40 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26eca83: lea    rdi,[rbx+0x10]
    0x26eca87: mov    rsi,r14
    0x26eca8a: call   1f57730 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26eca8f: lea    rdi,[rbx+0x60]
    0x26eca93: mov    rsi,r14
    0x26eca96: call   1e85a40 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26eca9b: lea    rdi,[rbx+0x70]
    0x26eca9f: mov    rsi,r14
    0x26ecaa2: call   1fa9420 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecaa7: mov    rdi,rbx
    0x26ecaaa: sub    rdi,0xffffffffffffff80
    0x26ecaae: mov    rsi,r14
    0x26ecab1: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecab6: lea    rdi,[rbx+0x20]
    0x26ecaba: mov    rsi,r14
    0x26ecabd: call   1eed260 <GameCore::AI::BehaviorTree::SharedData<unsigned int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecac2: lea    rdi,[rbx+0x30]
    0x26ecac6: mov    rsi,r14
    0x26ecac9: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecace: lea    rdi,[rbx+0x40]
    0x26ecad2: mov    rsi,r14
    0x26ecad5: call   1f1e630 <GameCore::AI::BehaviorTree::SharedData<int>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecada: add    rbx,0x50
    0x26ecade: mov    rdi,rbx
    0x26ecae1: mov    rsi,r14
    0x26ecae4: add    rsp,0x8
    0x26ecae8: pop    rbx
    0x26ecae9: pop    r14
    0x26ecaeb: jmp    1f1e630 <GameCore::AI::BehaviorTree::SharedData<int>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecaf0: mov    rax,QWORD PTR [rip+0x141c551]        # 3b09048 <GameCore::AI::BehaviorTree::NT_CITY_THREATENED-0xf887c>
    0x26ecaf7: cmp    DWORD PTR [rax],esi
    0x26ecaf9: je     26ec971
    0x26ecaff: mov    rax,QWORD PTR [rip+0x142bef2]        # 3b189f8 <GameCore::AI::BehaviorTree::NT_CITY_CAN_ALPHA-0xe8ed0>
    0x26ecb06: cmp    DWORD PTR [rax],esi
    0x26ecb08: je     26ec971
    0x26ecb0e: mov    rax,QWORD PTR [rip+0x141a913]        # 3b07428 <GameCore::AI::BehaviorTree::NT_CITY_BUILD_RAILROAD-0xfa4a4>
    0x26ecb15: cmp    DWORD PTR [rax],esi
    0x26ecb17: jne    26ecb2b
    0x26ecb19: mov    rdi,rbx
    0x26ecb1c: mov    rsi,r14
    0x26ecb1f: add    rsp,0x8
    0x26ecb23: pop    rbx
    0x26ecb24: pop    r14
    0x26ecb26: jmp    1e25110 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecb2b: mov    rax,QWORD PTR [rip+0x1433a16]        # 3b20548 <GameCore::AI::BehaviorTree::NT_NAVAL_CHOOSE_TARGET-0xe13ac>
    0x26ecb32: cmp    DWORD PTR [rax],esi
    0x26ecb34: jne    26ecb46
    0x26ecb36: mov    rdi,rbx
    0x26ecb39: mov    rsi,r14
    0x26ecb3c: call   1ef1970 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecb41: jmp    26ec950
    0x26ecb46: mov    rax,QWORD PTR [rip+0x1433f8b]        # 3b20ad8 <GameCore::AI::BehaviorTree::NT_NAVAL_PATROL-0xe0e20>
    0x26ecb4d: cmp    DWORD PTR [rax],esi
    0x26ecb4f: je     26ec971
    0x26ecb55: mov    rax,QWORD PTR [rip+0x142550c]        # 3b12068 <GameCore::AI::BehaviorTree::NT_NAVAL_PILLAGE-0xef894>
    0x26ecb5c: cmp    DWORD PTR [rax],esi
    0x26ecb5e: je     26ec971
    0x26ecb64: mov    rax,QWORD PTR [rip+0x141a67d]        # 3b071e8 <GameCore::AI::BehaviorTree::NT_OPERATION_ATTACK-0xfa670>
    0x26ecb6b: cmp    DWORD PTR [rax],esi
    0x26ecb6d: jne    26ecb80
    0x26ecb6f: lea    rdi,[rbx+0x10]
    0x26ecb73: mov    rsi,r14
    0x26ecb76: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecb7b: jmp    26ec954
    0x26ecb80: mov    rax,QWORD PTR [rip+0x1427929]        # 3b144b0 <GameCore::AI::BehaviorTree::NT_OPERATION_CHANGE_TARGET-0xed3e4>
    0x26ecb87: cmp    DWORD PTR [rax],esi
    0x26ecb89: jne    26ecbc3
    0x26ecb8b: mov    rdi,rbx
    0x26ecb8e: mov    rsi,r14
    0x26ecb91: call   1ecf9e0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecb96: lea    rdi,[rbx+0x10]
    0x26ecb9a: mov    rsi,r14
    0x26ecb9d: call   1ecf9e0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecba2: lea    rdi,[rbx+0x20]
    0x26ecba6: mov    rsi,r14
    0x26ecba9: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecbae: lea    rdi,[rbx+0x30]
    0x26ecbb2: mov    rsi,r14
    0x26ecbb5: call   1ef1970 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecbba: add    rbx,0x40
    0x26ecbbe: jmp    26ec954
    0x26ecbc3: mov    rax,QWORD PTR [rip+0x14215b6]        # 3b0e180 <GameCore::AI::BehaviorTree::NT_OPERATION_IS_READY-0xf3718>
    0x26ecbca: cmp    DWORD PTR [rax],esi
    0x26ecbcc: je     26ec971
    0x26ecbd2: mov    rax,QWORD PTR [rip+0x141fd47]        # 3b0c920 <GameCore::AI::BehaviorTree::NT_OPERATION_AIR_ATTACK-0xf4f80>
    0x26ecbd9: cmp    DWORD PTR [rax],esi
    0x26ecbdb: jne    26ecc15
    0x26ecbdd: lea    rdi,[rbx+0x10]
    0x26ecbe1: mov    rsi,r14
    0x26ecbe4: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecbe9: mov    rdi,rbx
    0x26ecbec: mov    rsi,r14
    0x26ecbef: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecbf4: lea    rdi,[rbx+0x20]
    0x26ecbf8: mov    rsi,r14
    0x26ecbfb: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecc00: lea    rdi,[rbx+0x30]
    0x26ecc04: mov    rsi,r14
    0x26ecc07: call   1ef1970 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecc0c: add    rbx,0x40
    0x26ecc10: jmp    26eca04
    0x26ecc15: mov    rax,QWORD PTR [rip+0x14229fc]        # 3b0f618 <GameCore::AI::BehaviorTree::NT_OPERATION_CITY_ATTACK-0xf228c>
    0x26ecc1c: cmp    DWORD PTR [rax],esi
    0x26ecc1e: je     26ec971
    0x26ecc24: mov    rax,QWORD PTR [rip+0x1433765]        # 3b20390 <GameCore::AI::BehaviorTree::NT_OPERATION_GARRISON_CITY-0xe1530>
    0x26ecc2b: cmp    DWORD PTR [rax],esi
    0x26ecc2d: je     26ec971
    0x26ecc33: mov    rax,QWORD PTR [rip+0x14202b6]        # 3b0cef0 <GameCore::AI::BehaviorTree::NT_OPERATION_PILLAGE-0xf49c8>
    0x26ecc3a: cmp    DWORD PTR [rax],esi
    0x26ecc3c: jne    26ecc5e
    0x26ecc3e: mov    rdi,rbx
    0x26ecc41: mov    rsi,r14
    0x26ecc44: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecc49: lea    rdi,[rbx+0x10]
    0x26ecc4d: mov    rsi,r14
    0x26ecc50: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecc55: add    rbx,0x20
    0x26ecc59: jmp    26ec954
    0x26ecc5e: mov    rax,QWORD PTR [rip+0x1424733]        # 3b11398 <GameCore::AI::BehaviorTree::NT_OPERATION_PROTECT-0xf04f4>
    0x26ecc65: cmp    DWORD PTR [rax],esi
    0x26ecc67: jne    26ecc7d
    0x26ecc69: mov    rdi,rbx
    0x26ecc6c: mov    rsi,r14
    0x26ecc6f: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecc74: add    rbx,0x10
    0x26ecc78: jmp    26eca04
    0x26ecc7d: mov    rax,QWORD PTR [rip+0x142c664]        # 3b192e8 <GameCore::AI::BehaviorTree::NT_OPERATION_SIEGE_CITY-0xe85d4>
    0x26ecc84: cmp    DWORD PTR [rax],esi
    0x26ecc86: je     26ec971
    0x26ecc8c: mov    rax,QWORD PTR [rip+0x141c375]        # 3b09008 <GameCore::AI::BehaviorTree::NT_OPERATION_MOVE-0xf8834>
    0x26ecc93: cmp    DWORD PTR [rax],esi
    0x26ecc95: jne    26ecce7
    0x26ecc97: mov    rdi,rbx
    0x26ecc9a: mov    rsi,r14
    0x26ecc9d: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecca2: lea    rdi,[rbx+0x10]
    0x26ecca6: mov    rsi,r14
    0x26ecca9: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26eccae: lea    rdi,[rbx+0x20]
    0x26eccb2: mov    rsi,r14
    0x26eccb5: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26eccba: lea    rdi,[rbx+0x30]
    0x26eccbe: mov    rsi,r14
    0x26eccc1: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26eccc6: lea    rdi,[rbx+0x40]
    0x26eccca: mov    rsi,r14
    0x26ecccd: call   1ef1970 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26eccd2: lea    rdi,[rbx+0x50]
    0x26eccd6: mov    rsi,r14
    0x26eccd9: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26eccde: add    rbx,0x60
    0x26ecce2: jmp    26ec954
    0x26ecce7: mov    rax,QWORD PTR [rip+0x142bfb2]        # 3b18ca0 <GameCore::AI::BehaviorTree::NT_OPERATION_NAVAL_ESCORT-0xe8c74>
    0x26eccee: cmp    DWORD PTR [rax],esi
    0x26eccf0: je     26eca04
    0x26eccf6: mov    rax,QWORD PTR [rip+0x1430e13]        # 3b1db10 <GameCore::AI::BehaviorTree::NT_CONTRACT_DECORATOR-0xe3d8c>
    0x26eccfd: cmp    DWORD PTR [rax],esi
    0x26eccff: jne    26ecd39
    0x26ecd01: mov    rdi,rbx
    0x26ecd04: mov    rsi,r14
    0x26ecd07: call   1f1e630 <GameCore::AI::BehaviorTree::SharedData<int>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecd0c: lea    rdi,[rbx+0x10]
    0x26ecd10: mov    rsi,r14
    0x26ecd13: call   1ecda80 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecd18: lea    rdi,[rbx+0x20]
    0x26ecd1c: mov    rsi,r14
    0x26ecd1f: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecd24: lea    rdi,[rbx+0x30]
    0x26ecd28: mov    rsi,r14
    0x26ecd2b: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecd30: add    rbx,0x40
    0x26ecd34: jmp    26eca04
    0x26ecd39: mov    rax,QWORD PTR [rip+0x142a090]        # 3b16dd0 <GameCore::AI::BehaviorTree::NT_DECODE_TRIGGER-0xeaa70>
    0x26ecd40: cmp    DWORD PTR [rax],esi
    0x26ecd42: jne    26ecdac
    0x26ecd44: mov    rdi,rbx
    0x26ecd47: mov    rsi,r14
    0x26ecd4a: call   1efaeb0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecd4f: lea    rdi,[rbx+0x10]
    0x26ecd53: mov    rsi,r14
    0x26ecd56: call   1f893c0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecd5b: lea    rdi,[rbx+0x20]
    0x26ecd5f: mov    rsi,r14
    0x26ecd62: call   1e84070 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecd67: lea    rdi,[rbx+0x30]
    0x26ecd6b: mov    rsi,r14
    0x26ecd6e: call   1f22430 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecd73: lea    rdi,[rbx+0x40]
    0x26ecd77: mov    rsi,r14
    0x26ecd7a: call   1f0ac80 <GameCore::AI::BehaviorTree::SharedData<unsigned int>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecd7f: lea    rdi,[rbx+0x50]
    0x26ecd83: mov    rsi,r14
    0x26ecd86: call   1e25110 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecd8b: lea    rdi,[rbx+0x60]
    0x26ecd8f: mov    rsi,r14
    0x26ecd92: call   1e6cec0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecd97: lea    rdi,[rbx+0x70]
    0x26ecd9b: mov    rsi,r14
    0x26ecd9e: call   1f42690 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecda3: sub    rbx,0xffffffffffffff80
    0x26ecda7: jmp    26ecade
    0x26ecdac: mov    rax,QWORD PTR [rip+0x142a865]        # 3b17618 <GameCore::AI::BehaviorTree::NT_DIPLOMACY-0xea2d8>
    0x26ecdb3: cmp    DWORD PTR [rax],esi
    0x26ecdb5: jne    26ecdf7
    0x26ecdb7: mov    rdi,rbx
    0x26ecdba: mov    rsi,r14
    0x26ecdbd: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecdc2: lea    rdi,[rbx+0x10]
    0x26ecdc6: mov    rsi,r14
    0x26ecdc9: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecdce: lea    rdi,[rbx+0x20]
    0x26ecdd2: mov    rsi,r14
    0x26ecdd5: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecdda: lea    rdi,[rbx+0x30]
    0x26ecdde: mov    rsi,r14
    0x26ecde1: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecde6: lea    rdi,[rbx+0x40]
    0x26ecdea: mov    rsi,r14
    0x26ecded: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecdf2: jmp    26ecada
    0x26ecdf7: mov    rax,QWORD PTR [rip+0x1423792]        # 3b10590 <GameCore::AI::BehaviorTree::NT_FINDUNIT-0xf129c>
    0x26ecdfe: cmp    DWORD PTR [rax],esi
    0x26ece00: jne    26ece47
    0x26ece02: mov    rdi,rbx
    0x26ece05: mov    rsi,r14
    0x26ece08: call   1efaeb0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ece0d: lea    rdi,[rbx+0x30]
    0x26ece11: mov    rsi,r14
    0x26ece14: call   1f6f390 <GameCore::AI::BehaviorTree::SharedData<bool>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ece19: lea    rdi,[rbx+0x10]
    0x26ece1d: mov    rsi,r14
    0x26ece20: call   1fa9420 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ece25: lea    rdi,[rbx+0x20]
    0x26ece29: mov    rsi,r14
    0x26ece2c: call   1ecda80 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ece31: add    rbx,0x40
    0x26ece35: mov    rdi,rbx
    0x26ece38: mov    rsi,r14
    0x26ece3b: add    rsp,0x8
    0x26ece3f: pop    rbx
    0x26ece40: pop    r14
    0x26ece42: jmp    1ef1970 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ece47: mov    rax,QWORD PTR [rip+0x1429692]        # 3b164e0 <GameCore::AI::BehaviorTree::NT_NOTIFY_OWNER-0xeb350>
    0x26ece4e: cmp    DWORD PTR [rax],esi
    0x26ece50: je     26eca04
    0x26ece56: mov    rax,QWORD PTR [rip+0x142ee3b]        # 3b1bc98 <GameCore::AI::BehaviorTree::NT_BARBARIAN_SPAWN-0xe5b9c>
    0x26ece5d: cmp    DWORD PTR [rax],esi
    0x26ece5f: je     26eca4d
    0x26ece65: mov    rax,QWORD PTR [rip+0x142ed14]        # 3b1bb80 <GameCore::AI::BehaviorTree::NT_PLAYER_ABILITY_DECORATOR-0xe5d98>
    0x26ece6c: cmp    DWORD PTR [rax],esi
    0x26ece6e: je     26ecc3e
    0x26ece74: mov    rax,QWORD PTR [rip+0x1424265]        # 3b110e0 <GameCore::AI::BehaviorTree::NT_RECRUIT_UNITS-0xf0784>
    0x26ece7b: cmp    DWORD PTR [rax],esi
    0x26ece7d: jne    26ecedb
    0x26ece7f: mov    rdi,rbx
    0x26ece82: mov    rsi,r14
    0x26ece85: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ece8a: lea    rdi,[rbx+0x10]
    0x26ece8e: mov    rsi,r14
    0x26ece91: call   1f1e630 <GameCore::AI::BehaviorTree::SharedData<int>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ece96: lea    rdi,[rbx+0x20]
    0x26ece9a: mov    rsi,r14
    0x26ece9d: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecea2: lea    rdi,[rbx+0x30]
    0x26ecea6: mov    rsi,r14
    0x26ecea9: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26eceae: lea    rdi,[rbx+0x40]
    0x26eceb2: mov    rsi,r14
    0x26eceb5: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26eceba: lea    rdi,[rbx+0x50]
    0x26ecebe: mov    rsi,r14
    0x26ecec1: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecec6: lea    rdi,[rbx+0x60]
    0x26ececa: mov    rsi,r14
    0x26ececd: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26eced2: add    rbx,0x70
    0x26eced6: jmp    26ec954
    0x26ecedb: mov    rax,QWORD PTR [rip+0x1432d9e]        # 3b1fc80 <GameCore::AI::BehaviorTree::NT_RESERVE_PLOT-0xe1c34>
    0x26ecee2: cmp    DWORD PTR [rax],esi
    0x26ecee4: jne    26ecf12
    0x26ecee6: mov    rdi,rbx
    0x26ecee9: mov    rsi,r14
    0x26eceec: call   1fa9420 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecef1: lea    rdi,[rbx+0x10]
    0x26ecef5: mov    rsi,r14
    0x26ecef8: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecefd: lea    rdi,[rbx+0x20]
    0x26ecf01: mov    rsi,r14
    0x26ecf04: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecf09: add    rbx,0x30
    0x26ecf0d: jmp    26ece35
    0x26ecf12: mov    rax,QWORD PTR [rip+0x141dadf]        # 3b0a9f8 <GameCore::AI::BehaviorTree::NT_RUNTREE-0xf6e40>
    0x26ecf19: cmp    DWORD PTR [rax],esi
    0x26ecf1b: jne    26ecf31
    0x26ecf1d: mov    rdi,rbx
    0x26ecf20: mov    rsi,r14
    0x26ecf23: call   1ef1970 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecf28: add    rbx,0x10
    0x26ecf2c: jmp    26ece35
    0x26ecf31: mov    rax,QWORD PTR [rip+0x1431228]        # 3b1e160 <GameCore::AI::BehaviorTree::NT_CHOOSE_CITY-0xe36e4>
    0x26ecf38: cmp    DWORD PTR [rax],esi
    0x26ecf3a: jne    26ecf74
    0x26ecf3c: mov    rdi,rbx
    0x26ecf3f: mov    rsi,r14
    0x26ecf42: call   1f57730 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecf47: lea    rdi,[rbx+0x10]
    0x26ecf4b: mov    rsi,r14
    0x26ecf4e: call   1f1e630 <GameCore::AI::BehaviorTree::SharedData<int>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecf53: lea    rdi,[rbx+0x20]
    0x26ecf57: mov    rsi,r14
    0x26ecf5a: call   1f22430 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecf5f: lea    rdi,[rbx+0x30]
    0x26ecf63: mov    rsi,r14
    0x26ecf66: call   1e25110 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecf6b: add    rbx,0x40
    0x26ecf6f: jmp    26ecb19
    0x26ecf74: mov    rax,QWORD PTR [rip+0x1430c35]        # 3b1dbb0 <GameCore::AI::BehaviorTree::NT_BUILDIMPROVEMENT-0xe3c98>
    0x26ecf7b: cmp    DWORD PTR [rax],esi
    0x26ecf7d: jne    26ecfb7
    0x26ecf7f: mov    rdi,rbx
    0x26ecf82: mov    rsi,r14
    0x26ecf85: call   1e3c360 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecf8a: lea    rdi,[rbx+0x20]
    0x26ecf8e: mov    rsi,r14
    0x26ecf91: call   1e22670 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecf96: lea    rdi,[rbx+0x10]
    0x26ecf9a: mov    rsi,r14
    0x26ecf9d: call   1fa9420 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecfa2: lea    rdi,[rbx+0x30]
    0x26ecfa6: mov    rsi,r14
    0x26ecfa9: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecfae: add    rbx,0x40
    0x26ecfb2: jmp    26eca21
    0x26ecfb7: mov    rax,QWORD PTR [rip+0x143377a]        # 3b20738 <GameCore::AI::BehaviorTree::NT_BUILDMILITARYIMPROVEMENT-0xe1114>
    0x26ecfbe: cmp    DWORD PTR [rax],esi
    0x26ecfc0: jne    26ecfd2
    0x26ecfc2: mov    rdi,rbx
    0x26ecfc5: mov    rsi,r14
    0x26ecfc8: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecfcd: jmp    26ecf28
    0x26ecfd2: mov    rax,QWORD PTR [rip+0x141abf7]        # 3b07bd0 <GameCore::AI::BehaviorTree::NT_BUILDPRODUCTION-0xf9c80>
    0x26ecfd9: cmp    DWORD PTR [rax],esi
    0x26ecfdb: jne    26ecfed
    0x26ecfdd: mov    rdi,rbx
    0x26ecfe0: mov    rsi,r14
    0x26ecfe3: call   1fa9420 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ecfe8: jmp    26ec950
    0x26ecfed: mov    rax,QWORD PTR [rip+0x1427a3c]        # 3b14a30 <GameCore::AI::BehaviorTree::NT_LOCK_UNITS-0xecebc>
    0x26ecff4: cmp    DWORD PTR [rax],esi
    0x26ecff6: jne    26ed008
    0x26ecff8: mov    rdi,rbx
    0x26ecffb: mov    rsi,r14
    0x26ecffe: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed003: jmp    26ec950
    0x26ed008: mov    rax,QWORD PTR [rip+0x1428841]        # 3b15850 <GameCore::AI::BehaviorTree::NT_MAKE_FORMATION-0xec058>
    0x26ed00f: cmp    DWORD PTR [rax],esi
    0x26ed011: jne    26ed047
    0x26ed013: mov    rdi,rbx
    0x26ed016: mov    rsi,r14
    0x26ed019: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed01e: lea    rdi,[rbx+0x10]
    0x26ed022: mov    rsi,r14
    0x26ed025: call   1ef1970 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed02a: lea    rdi,[rbx+0x20]
    0x26ed02e: mov    rsi,r14
    0x26ed031: call   1ef1970 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed036: lea    rdi,[rbx+0x30]
    0x26ed03a: mov    rsi,r14
    0x26ed03d: call   1ef1970 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed042: jmp    26ece31
    0x26ed047: mov    rax,QWORD PTR [rip+0x142bee2]        # 3b18f30 <GameCore::AI::BehaviorTree::NT_MOVEUNIT-0xe8924>
    0x26ed04e: cmp    DWORD PTR [rax],esi
    0x26ed050: jne    26ed07a
    0x26ed052: mov    rdi,rbx
    0x26ed055: mov    rsi,r14
    0x26ed058: call   1e3c360 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed05d: lea    rdi,[rbx+0x10]
    0x26ed061: mov    rsi,r14
    0x26ed064: call   1fa9420 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed069: lea    rdi,[rbx+0x20]
    0x26ed06d: mov    rsi,r14
    0x26ed070: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed075: jmp    26ecd24
    0x26ed07a: mov    rax,QWORD PTR [rip+0x1432a17]        # 3b1fa98 <GameCore::AI::BehaviorTree::NT_PROTECT_UNIT-0xe1e14>
    0x26ed081: cmp    DWORD PTR [rax],esi
    0x26ed083: jne    26ed0a6
    0x26ed085: mov    rdi,rbx
    0x26ed088: mov    rsi,r14
    0x26ed08b: call   1e3c360 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed090: add    rbx,0x10
    0x26ed094: mov    rdi,rbx
    0x26ed097: mov    rsi,r14
    0x26ed09a: add    rsp,0x8
    0x26ed09e: pop    rbx
    0x26ed09f: pop    r14
    0x26ed0a1: jmp    1ecf9e0 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed0a6: mov    rax,QWORD PTR [rip+0x142f7eb]        # 3b1c898 <GameCore::AI::BehaviorTree::NT_PURCHASE_PLOT-0xe4fc8>
    0x26ed0ad: cmp    DWORD PTR [rax],esi
    0x26ed0af: jne    26ed0d1
    0x26ed0b1: mov    rdi,rbx
    0x26ed0b4: mov    rsi,r14
    0x26ed0b7: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed0bc: lea    rdi,[rbx+0x10]
    0x26ed0c0: mov    rsi,r14
    0x26ed0c3: call   1fa9420 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed0c8: add    rbx,0x20
    0x26ed0cc: jmp    26ecade
    0x26ed0d1: mov    rax,QWORD PTR [rip+0x141a298]        # 3b07370 <GameCore::AI::BehaviorTree::NT_NOT-0xfa4ec>
    0x26ed0d8: cmp    DWORD PTR [rax],esi
    0x26ed0da: je     26ec971
    0x26ed0e0: mov    rax,QWORD PTR [rip+0x141d009]        # 3b0a0f0 <GameCore::AI::BehaviorTree::NT_TURNLIMIT_DECORATOR-0xf77a0>
    0x26ed0e7: cmp    DWORD PTR [rax],esi
    0x26ed0e9: jne    26ed0fb
    0x26ed0eb: mov    rdi,rbx
    0x26ed0ee: mov    rsi,r14
    0x26ed0f1: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed0f6: jmp    26ecc49
    0x26ed0fb: mov    rax,QWORD PTR [rip+0x1425b66]        # 3b12c68 <GameCore::AI::BehaviorTree::NT_OPERATION_MOVE_ATTACK-0xeec00>
    0x26ed102: cmp    DWORD PTR [rax],esi
    0x26ed104: jne    26ed13e
    0x26ed106: mov    rdi,rbx
    0x26ed109: mov    rsi,r14
    0x26ed10c: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed111: lea    rdi,[rbx+0x10]
    0x26ed115: mov    rsi,r14
    0x26ed118: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed11d: lea    rdi,[rbx+0x20]
    0x26ed121: mov    rsi,r14
    0x26ed124: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed129: lea    rdi,[rbx+0x30]
    0x26ed12d: mov    rsi,r14
    0x26ed130: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed135: add    rbx,0x40
    0x26ed139: jmp    26ec954
    0x26ed13e: mov    rax,QWORD PTR [rip+0x1428aa3]        # 3b15be8 <GameCore::AI::BehaviorTree::NT_CHOOSE_IMPROVEMENT-0xebc84>
    0x26ed145: cmp    DWORD PTR [rax],esi
    0x26ed147: jne    26ed182
    0x26ed149: mov    rdi,rbx
    0x26ed14c: mov    rsi,r14
    0x26ed14f: call   1e22670 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed154: lea    rdi,[rbx+0x10]
    0x26ed158: mov    rsi,r14
    0x26ed15b: call   1efaeb0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed160: lea    rdi,[rbx+0x20]
    0x26ed164: mov    rsi,r14
    0x26ed167: call   1e25110 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed16c: add    rbx,0x30
    0x26ed170: mov    rdi,rbx
    0x26ed173: mov    rsi,r14
    0x26ed176: add    rsp,0x8
    0x26ed17a: pop    rbx
    0x26ed17b: pop    r14
    0x26ed17d: jmp    1e84070 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed182: mov    rax,QWORD PTR [rip+0x141a697]        # 3b07820 <GameCore::AI::BehaviorTree::NT_CANCEL_CONTRACT-0xfa0c8>
    0x26ed189: cmp    DWORD PTR [rax],esi
    0x26ed18b: je     26ecade
    0x26ed191: mov    rax,QWORD PTR [rip+0x142af98]        # 3b18130 <GameCore::AI::BehaviorTree::NT_DIFFICULTY_DECORATOR-0xe9744>
    0x26ed198: cmp    DWORD PTR [rax],esi
    0x26ed19a: jne    26ed1c8
    0x26ed19c: mov    rdi,rbx
    0x26ed19f: mov    rsi,r14
    0x26ed1a2: call   1ef1970 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed1a7: lea    rdi,[rbx+0x10]
    0x26ed1ab: mov    rsi,r14
    0x26ed1ae: call   1ef1970 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed1b3: lea    rdi,[rbx+0x20]
    0x26ed1b7: mov    rsi,r14
    0x26ed1ba: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed1bf: add    rbx,0x30
    0x26ed1c3: jmp    26ec954
    0x26ed1c8: mov    rax,QWORD PTR [rip+0x1430299]        # 3b1d468 <GameCore::AI::BehaviorTree::NT_HAS_GREAT_PERSON-0xe4478>
    0x26ed1cf: cmp    DWORD PTR [rax],esi
    0x26ed1d1: je     26ece35
    0x26ed1d7: mov    rax,QWORD PTR [rip+0x1424262]        # 3b11440 <GameCore::AI::BehaviorTree::NT_USE_GREAT_PERSON-0xf04a4>
    0x26ed1de: cmp    DWORD PTR [rax],esi
    0x26ed1e0: je     26ec971
    0x26ed1e6: mov    rax,QWORD PTR [rip+0x142487b]        # 3b11a68 <GameCore::AI::BehaviorTree::NT_HAS_INQUISITION-0xefeb4>
    0x26ed1ed: cmp    DWORD PTR [rax],esi
    0x26ed1ef: je     26eca04
    0x26ed1f5: mov    rax,QWORD PTR [rip+0x142ca34]        # 3b19c30 <GameCore::AI::BehaviorTree::NT_LAUNCH_INQUISITION-0xe7cf0>
    0x26ed1fc: cmp    DWORD PTR [rax],esi
    0x26ed1fe: jne    26ed212
    0x26ed200: mov    rdi,rbx
    0x26ed203: mov    rsi,r14
    0x26ed206: add    rsp,0x8
    0x26ed20a: pop    rbx
    0x26ed20b: pop    r14
    0x26ed20d: jmp    1e3c360 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed212: mov    rax,QWORD PTR [rip+0x14221ef]        # 3b0f408 <GameCore::AI::BehaviorTree::NT_WILL_USE_NUKES-0xf251c>
    0x26ed219: cmp    DWORD PTR [rax],esi
    0x26ed21b: je     26ec971
    0x26ed221: mov    rax,QWORD PTR [rip+0x141c020]        # 3b09248 <GameCore::AI::BehaviorTree::NT_OPERATION_LAUNCH_NUKES-0xf86e0>
    0x26ed228: cmp    DWORD PTR [rax],esi
    0x26ed22a: je     26ec954
    0x26ed230: mov    rax,QWORD PTR [rip+0x141c299]        # 3b094d0 <GameCore::AI::BehaviorTree::NT_SETTLE_ACTION-0xf83a8>
    0x26ed237: cmp    DWORD PTR [rax],esi
    0x26ed239: je     26ed200
    0x26ed23b: mov    rax,QWORD PTR [rip+0x14251a6]        # 3b123e8 <GameCore::AI::BehaviorTree::NT_SPY_CHOOSE_MISSION-0xef518>
    0x26ed242: cmp    DWORD PTR [rax],esi
    0x26ed244: jne    26ed25a
    0x26ed246: mov    rdi,rbx
    0x26ed249: mov    rsi,r14
    0x26ed24c: call   1f1e630 <GameCore::AI::BehaviorTree::SharedData<int>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed251: add    rbx,0x10
    0x26ed255: jmp    26eca04
    0x26ed25a: mov    rax,QWORD PTR [rip+0x1429c6f]        # 3b16ed0 <GameCore::AI::BehaviorTree::NT_SPY_DO_OPERATION-0xeaa34>
    0x26ed261: cmp    DWORD PTR [rax],esi
    0x26ed263: jne    26ed285
    0x26ed265: mov    rdi,rbx
    0x26ed268: mov    rsi,r14
    0x26ed26b: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed270: lea    rdi,[rbx+0x10]
    0x26ed274: mov    rsi,r14
    0x26ed277: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed27c: add    rbx,0x20
    0x26ed280: jmp    26eca04
    0x26ed285: mov    rax,QWORD PTR [rip+0x141d75c]        # 3b0a9e8 <GameCore::AI::BehaviorTree::NT_SPY_MOVE_TO_CITY-0xf6f20>
    0x26ed28c: cmp    DWORD PTR [rax],esi
    0x26ed28e: je     26ecfdd
    0x26ed294: mov    rax,QWORD PTR [rip+0x1434325]        # 3b215c0 <GameCore::AI::BehaviorTree::NT_CHECK_PLOT-0xe02bc>
    0x26ed29b: cmp    DWORD PTR [rax],esi
    0x26ed29d: jne    26ed2ef
    0x26ed29f: mov    rdi,rbx
    0x26ed2a2: mov    rsi,r14
    0x26ed2a5: call   1fa9420 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed2aa: lea    rdi,[rbx+0x10]
    0x26ed2ae: mov    rsi,r14
    0x26ed2b1: call   1e85a40 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed2b6: lea    rdi,[rbx+0x20]
    0x26ed2ba: mov    rsi,r14
    0x26ed2bd: call   1f57730 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed2c2: lea    rdi,[rbx+0x30]
    0x26ed2c6: mov    rsi,r14
    0x26ed2c9: call   1e22670 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed2ce: lea    rdi,[rbx+0x40]
    0x26ed2d2: mov    rsi,r14
    0x26ed2d5: call   1f6f390 <GameCore::AI::BehaviorTree::SharedData<bool>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed2da: lea    rdi,[rbx+0x50]
    0x26ed2de: mov    rsi,r14
    0x26ed2e1: call   1efaeb0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed2e6: add    rbx,0x60
    0x26ed2ea: jmp    26ecb19
    0x26ed2ef: mov    rax,QWORD PTR [rip+0x1418992]        # 3b05c88 <GameCore::AI::BehaviorTree::NT_CLEAR_PLOT-0xfbbf8>
    0x26ed2f6: cmp    DWORD PTR [rax],esi
    0x26ed2f8: jne    26ed326
    0x26ed2fa: mov    rdi,rbx
    0x26ed2fd: mov    rsi,r14
    0x26ed300: call   1e3c360 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed305: lea    rdi,[rbx+0x10]
    0x26ed309: mov    rsi,r14
    0x26ed30c: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed311: lea    rdi,[rbx+0x20]
    0x26ed315: mov    rsi,r14
    0x26ed318: call   1fa9420 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed31d: add    rbx,0x30
    0x26ed321: jmp    26ec954
    0x26ed326: mov    rax,QWORD PTR [rip+0x141d6fb]        # 3b0aa28 <GameCore::AI::BehaviorTree::NT_BARBARIAN_RECRUIT-0xf6e5c>
    0x26ed32d: cmp    DWORD PTR [rax],esi
    0x26ed32f: jne    26ed375
    0x26ed331: mov    rdi,rbx
    0x26ed334: mov    rsi,r14
    0x26ed337: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed33c: lea    rdi,[rbx+0x10]
    0x26ed340: mov    rsi,r14
    0x26ed343: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed348: lea    rdi,[rbx+0x20]
    0x26ed34c: mov    rsi,r14
    0x26ed34f: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed354: lea    rdi,[rbx+0x30]
    0x26ed358: mov    rsi,r14
    0x26ed35b: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed360: lea    rdi,[rbx+0x40]
    0x26ed364: mov    rsi,r14
    0x26ed367: call   1e6aef0 <GameCore::AI::BehaviorTree::SharedData<int const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed36c: add    rbx,0x50
    0x26ed370: jmp    26ec954
    0x26ed375: mov    rax,QWORD PTR [rip+0x141a844]        # 3b07bc0 <GameCore::AI::BehaviorTree::NT_INTERVAL_DECORATOR-0xf9cc8>
    0x26ed37c: cmp    DWORD PTR [rax],esi
    0x26ed37e: je     26eca04
    0x26ed384: mov    rax,QWORD PTR [rip+0x142d17d]        # 3b1a508 <GameCore::AI::BehaviorTree::NT_CITY_ATTACK_UNITS-0xe73a8>
    0x26ed38b: cmp    DWORD PTR [rax],esi
    0x26ed38d: je     26ece35
    0x26ed393: mov    rax,QWORD PTR [rip+0x1428a4e]        # 3b15de8 <GameCore::AI::BehaviorTree::NT_IS_AT_WAR-0xebae8>
    0x26ed39a: cmp    DWORD PTR [rax],esi
    0x26ed39c: jne    26ed3ba
    0x26ed39e: mov    rdi,rbx
    0x26ed3a1: mov    rsi,r14
    0x26ed3a4: call   1f1e630 <GameCore::AI::BehaviorTree::SharedData<int>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed3a9: lea    rdi,[rbx+0x10]
    0x26ed3ad: mov    rsi,r14
    0x26ed3b0: call   1f6f390 <GameCore::AI::BehaviorTree::SharedData<bool>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed3b5: jmp    26ed1b3
    0x26ed3ba: mov    rax,QWORD PTR [rip+0x141b34f]        # 3b08710 <GameCore::AI::BehaviorTree::NT_IS_NEAR_FALLOUT-0xf921c>
    0x26ed3c1: cmp    DWORD PTR [rax],esi
    0x26ed3c3: je     26ecade
    0x26ed3c9: mov    rax,QWORD PTR [rip+0x1429cd8]        # 3b170a8 <GameCore::AI::BehaviorTree::NT_LUA_SCRIPT-0xea888>
    0x26ed3d0: cmp    DWORD PTR [rax],esi
    0x26ed3d2: je     26ece35
    0x26ed3d8: mov    rax,QWORD PTR [rip+0x142ab91]        # 3b17f70 <GameCore::AI::BehaviorTree::NT_FIND_TARGETS-0xe9964>
    0x26ed3df: cmp    DWORD PTR [rax],esi
    0x26ed3e1: jne    26ed40f
    0x26ed3e3: mov    rdi,rbx
    0x26ed3e6: mov    rsi,r14
    0x26ed3e9: call   1ef4620 <GameCore::AI::BehaviorTree::SharedData<bool const>::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed3ee: lea    rdi,[rbx+0x10]
    0x26ed3f2: mov    rsi,r14
    0x26ed3f5: call   1f22430 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed3fa: lea    rdi,[rbx+0x20]
    0x26ed3fe: mov    rsi,r14
    0x26ed401: call   1f893c0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Reinit(GameCore::AI::BehaviorTree::Blackboard&)@plt>
    0x26ed406: add    rbx,0x30
    0x26ed40a: jmp    26ecade
    0x26ed40f: mov    rax,QWORD PTR [rip+0x1419dea]        # 3b07200 <GameCore::AI::BehaviorTree::NT_HAS_VALID_TARGET-0xfa6d8>
    0x26ed416: cmp    DWORD PTR [rax],esi
    0x26ed418: je     26ec971
    0x26ed41e: mov    rax,QWORD PTR [rip+0x1421d03]        # 3b0f128 <GameCore::AI::BehaviorTree::NT_UPGRADE_UNITS-0xf27b4>
    0x26ed425: cmp    DWORD PTR [rax],esi
    0x26ed427: je     26ec954
    0x26ed42d: jmp    26ec971
    */
    using enum NODE_TYPE;
    auto rebind = [&](auto&... fields) { (fields.Reinit(blackboard), ...); };
    switch (node) {
    case NT_ARCHAEOLOGIST_DIG: {
        auto& d = get<ArcheologistDigData>();
        return rebind(d.GoalPlot);
    }
    case NT_ARCHAEOLOGIST_DONATE: return;
    case NT_CITY_BUILD_RAILROAD: {
        auto& d = get<CityBuildRailroadData>();
        return rebind(d.NextPlot);
    }
    case NT_OPERATION_AIR_ATTACK: {
        auto& d = get<OperationAirAssaultData>();
        return rebind(d.CombatDistrictPriority, d.ImprovementPriority, d.PassiveDistrictPriority,
                      d.AirBomberUnitType, d.PresentValue);
    }
    case NT_OPERATION_NAVAL_ESCORT: {
        auto& d = get<OperationNavalEscortData>();
        return rebind(d.MovePosition);
    }
    case NT_DIPLOMACY: {
        auto& d = get<DiplomacyData>();
        return rebind(d.DesiresDenouncement, d.HasDenounced, d.DesiresWarDeclaration, d.IsAtWar, d.PresentValue,
                      d.Contract);
    }
    case NT_CHOOSE_CITY: {
        auto& d = get<ChooseCityData>();
        return rebind(d.BuildingList, d.ChosenCityId, d.NeededDistrict, d.DistrictLocation, d.WonderLocation);
    }
    case NT_BUILDMILITARYIMPROVEMENT: {
        auto& d = get<BuildMilitaryImprovementData>();
        return rebind(d.DefensiveBuilding, d.ImprovementName);
    }
    case NT_HAS_GREAT_PERSON: {
        auto& d = get<HasGreatPersonData>();
        return rebind(d.GreatPerson);
    }
    case NT_USE_GREAT_PERSON: return;
    case NT_OPERATION_LAUNCH_NUKES: {
        auto& d = get<LaunchNukesData>();
        return rebind(d.TargetUnits);
    }
    case NT_SETTLE_ACTION: {
        auto& d = get<SettleActionData>();
        return rebind(d.SettlerUnit);
    }
    case NT_WILL_USE_NUKES: case NT_HAS_VALID_TARGET: return;
    case NT_SPY_CHOOSE_MISSION: {
        auto& d = get<SpyChooseMissionData>();
        return rebind(d.SpyOperation, d.MinimumOdds);
    }
    case NT_SPY_DO_OPERATION: {
        auto& d = get<SpyDoOperationData>();
        return rebind(d.SpyOperation, d.AllowGainSources, d.MinimumOdds);
    }
    case NT_SPY_MOVE_TO_CITY: {
        auto& d = get<SpyMoveToCityData>();
        return rebind(d.CityLocation, d.GoHome);
    }
    case NT_PRIORITY: case NT_NOT: case NT_CITY_CAN_ALPHA: case NT_OPERATION_GARRISON_CITY: case NT_CITY_THREATENED: case NT_NAVAL_PATROL:
    case NT_NAVAL_PILLAGE: case NT_OPERATION_IS_READY: case NT_OPERATION_CITY_ATTACK:
    case NT_OPERATION_SIEGE_CITY:
        return;
    case NT_INTERVAL_DECORATOR: return rebind(get<IntervalData>().IntervalDuration);
    case NT_SEQUENCE: return rebind(get<SequenceNodeData>().Looping);
    case NT_CONCURRENT: {
        auto& d = get<ConcurrentNodeData>();
        return rebind(d.MaxFailures, d.ExitOnSuccess);
    }
    case NT_NOTIFY_OWNER: return rebind(get<NotifyOwnerData>().ExtraData);
    case NT_BARBARIAN_SPAWN: {
        auto& d = get<BarbarianSpawnRateData>();
        return rebind(d.TribeNumber, d.NewRate, d.RaidingForce);
    }
    case NT_DECODE_TRIGGER: {
        auto& d = get<DecodeTriggerData>();
        return rebind(d.OutputUnits, d.OutputBuildings, d.OutputImprovements, d.OutputDistricts,
                      d.OutputCity, d.OutputLocation, d.OutputTech, d.OutputCivic,
                      d.OutputPresentValue);
    }
    case NT_BARBARIAN_RAID: {
        auto& d = get<BarbarianRaidingScoreData>();
        return rebind(d.TribeNumber, d.NeededScore, d.SignalAtStart);
    }
    case NT_DIFFICULTY_DECORATOR: {
        auto& d = get<InDifficultyData>();
        return rebind(d.LowEndDifficulty, d.HighEndDifficulty, d.ApplyToOpponent, d.FailIfOutside);
    }
    case NT_BARBARIAN_RECRUIT: {
        auto& d = get<BarbarianRecruitData>();
        return rebind(d.TribeNumber, d.NumMelee, d.NumRanged, d.NumSiege, d.NumSupport, d.RaidingParty);
    }
    case NT_OPERATION_PROTECT: {
        auto& d = get<OperationProtectUnitsData>();
        return rebind(d.ProtectPercent, d.ProtectOutsideRange);
    }
    case NT_CONTRACT_DECORATOR: {
        auto& d = get<ContractData>();
        return rebind(d.Contract, d.MultiContracts, d.TurnsUntilRun, d.BlockWhileRunning,
                      d.TurnsRemaining);
    }
    case NT_OPERATION_CHANGE_TARGET: {
        auto& d = get<OperationChangeTargetData>();
        return rebind(d.StrengthWithBackup, d.StrengthForFailure, d.FailOnInvalid, d.RequiredAiTag,
                      d.AlwaysSwap);
    }
    case NT_FINDUNIT: {
        auto& d = get<FindUnitsData>();
        return rebind(d.NeededUnits, d.UpgradeableUnits, d.GoalLocation, d.LocatedUnits,
                      d.UnitTypeName);
    }
    case NT_MOVEUNIT: {
        auto& d = get<MoveUnitData>();
        return rebind(d.UnitList, d.Location, d.Release, d.AllowDanger, d.Range);
    }
    case NT_FIND_TARGETS: {
        auto& d = get<FindTargetsData>();
        return rebind(d.NearestOwnedCity, d.District, d.Buildings, d.ContractValue);
    }
    case NT_UPGRADE_UNITS: return rebind(get<UpgradeUnitsData>().CanDelete);
    case NT_LOCK_UNITS: {
        auto& d = get<LockUnitsData>();
        return rebind(d.Lock, d.SendReadySignal);
    }
    case NT_PURCHASE_PLOT: {
        auto& d = get<PurchasePlotData>();
        return rebind(d.ActualCity, d.Position, d.Contract);
    }
    case NT_CANCEL_CONTRACT: return rebind(get<CancelContractData>().ContractId);
    case NT_PLAYER_ABILITY_DECORATOR: {
        auto& d = get<HasPlayerAbilityData>();
        return rebind(d.FailIfNone, d.BuildersMakeWonders, d.BuildersMakeDistricts);
    }
    case NT_BUILD_FROM_CITY: {
        auto& d = get<BuildFromCityData>();
        return rebind(d.DesiredUnits, d.DesiredBuildings, d.DesiredDistricts, d.DesiredLocation,
                      d.PresentValue, d.RequiredCity, d.ReleaseUnitWhenBuilt, d.ContractId,
                      d.ContractPriority);
    }
    case NT_PROTECT_UNIT: {
        auto& d = get<ProtectUnitData>();
        return rebind(d.UnitList, d.DamagePercentage);
    }
    case NT_ADDGOALTECH: {
        auto& d = get<AddGoalTechData>();
        return rebind(d.GoalUnits, d.GoalBuildings, d.GoalImprovements, d.GoalPlot, d.GoalTechs,
                      d.PassAll, d.GoalCivics, d.ContractIds, d.PresentValue);
    }
    case NT_BUILDIMPROVEMENT: {
        auto& d = get<BuildImprovementData>();
        return rebind(d.WorkerList, d.ImprovementList, d.ImprovementLocation, d.Release,
                      d.BuilderLocation);
    }
    case NT_BUILDPRODUCTION: {
        auto& d = get<BuildProductionData>();
        return rebind(d.Location, d.Release);
    }
    case NT_CHECK_PLOT: {
        auto& d = get<CheckPlotData>();
        return rebind(d.PlotToCheck, d.DistrictToCheck, d.BuildingsToCheck, d.ImprovementsToCheck,
                      d.HarvestResource, d.BuilderList, d.PlotToMove);
    }
    case NT_CITY_ATTACK_UNITS: return rebind(get<CityAttackUnitsData>().PreferredTag);
    case NT_CLEAR_PLOT: {
        auto& d = get<ClearPlotData>();
        return rebind(d.BuilderUnit, d.ReleaseWhenDone, d.PlotToClear, d.ResourceHarvesting);
    }
    case NT_RESERVE_PLOT: {
        auto& d = get<ReservePlotData>();
        return rebind(d.PlotToCheck, d.ActualCity, d.ReservationValue, d.ReservationTag);
    }
    case NT_IS_AT_WAR: {
        auto& d = get<IsAtWarData>();
        return rebind(d.MinimumNeeded, d.IncludeBarbarians, d.WithOperationTarget, d.SkipMinors);
    }
    case NT_MAKE_FORMATION: {
        auto& d = get<MakeFormationData>();
        return rebind(d.DestroyFormation, d.CombatUnitTag, d.CivilianUnitTag, d.SupportUnitTag,
                      d.NavalUnitTag);
    }
    case NT_TURNLIMIT_DECORATOR: {
        auto& d = get<TurnLimitData>();
        return rebind(d.TurnLimit, d.FailAtLimit, d.TurnLimitIsMinimum);
    }
    case NT_RECRUIT_UNITS: {
        auto& d = get<RecruitUnitsData>();
        return rebind(d.OperationInProgress, d.UnitContract, d.AllowedRange, d.AllowCreation,
                      d.RecruitValue, d.TimeLimit, d.AllowStealing, d.AllowLevying);
    }
    case NT_OPERATION_MOVE: {
        auto& d = get<OperationMoveData>();
        return rebind(d.MovePosition, d.NearestUnit, d.IgnoreNewRecruits, d.InterUnitDistance,
                      d.LeaderUnitTag, d.AlwaysRunning, d.CanExplore);
    }
    case NT_OPERATION_ATTACK: {
        // 0x26ecb6f visits the second flag before tail-calling on the first.
        auto& d = get<OperationAttackUnitsData>();
        return rebind(d.LineOfMarch, d.NearbyUnits);
    }
    case NT_OPERATION_MOVE_ATTACK: {
        auto& d = get<OperationAttackUnitsData>();
        return rebind(d.NearbyUnits, d.LineOfMarch, d.AllowUnequalAttacks, d.AlwaysRunning,
                      d.NearTarget);
    }
    case NT_NAVAL_CHOOSE_TARGET: {
        auto& d = get<NavalChooseTargetData>();
        return rebind(d.DomainString, d.FailIfNoTarget);
    }
    case NT_OPERATION_PILLAGE: {
        auto& d = get<OperationPillageData>();
        return rebind(d.PillageDistricts, d.PillageImprovements, d.GoodyHuts);
    }
    default: throw std::logic_error("unsupported behavior tree node synchronization");
    }
}

// Linux XP2 RVA 0x26ed440
void NodeData::UninitializeData(NODE_TYPE node) {
    /* XP2 assembly
    0x26ed440: push   rbx
    0x26ed441: mov    rbx,rdi
    0x26ed444: mov    rax,QWORD PTR [rip+0x142b9a5]        # 3b18df0 <GameCore::AI::BehaviorTree::NT_CONCURRENT-0xe8a28>
    0x26ed44b: cmp    DWORD PTR [rax],esi
    0x26ed44d: jne    26ed464
    0x26ed44f: mov    rdi,rbx
    0x26ed452: call   1e7f6a0 <GameCore::AI::BehaviorTree::SharedData<int>::Release()@plt>
    0x26ed457: add    rbx,0x10
    0x26ed45b: mov    rdi,rbx
    0x26ed45e: pop    rbx
    0x26ed45f: jmp    1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed464: mov    rax,QWORD PTR [rip+0x142a89d]        # 3b17d08 <GameCore::AI::BehaviorTree::NT_PRIORITY-0xe9b14>
    0x26ed46b: cmp    DWORD PTR [rax],esi
    0x26ed46d: jne    26ed471
    0x26ed46f: pop    rbx
    0x26ed470: ret
    0x26ed471: mov    rax,QWORD PTR [rip+0x1428f10]        # 3b16388 <GameCore::AI::BehaviorTree::NT_SEQUENCE-0xeb498>
    0x26ed478: cmp    DWORD PTR [rax],esi
    0x26ed47a: jne    26ed485
    0x26ed47c: mov    rdi,rbx
    0x26ed47f: pop    rbx
    0x26ed480: jmp    1f61080 <GameCore::AI::BehaviorTree::SharedData<bool>::Release()@plt>
    0x26ed485: mov    rax,QWORD PTR [rip+0x141c82c]        # 3b09cb8 <GameCore::AI::BehaviorTree::NT_ADDGOALTECH-0xf7b6c>
    0x26ed48c: cmp    DWORD PTR [rax],esi
    0x26ed48e: jne    26ed4e4
    0x26ed490: mov    rdi,rbx
    0x26ed493: call   1f59780 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26ed498: lea    rdi,[rbx+0x10]
    0x26ed49c: call   1e9cee0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26ed4a1: lea    rdi,[rbx+0x20]
    0x26ed4a5: call   1f427e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26ed4aa: lea    rdi,[rbx+0x30]
    0x26ed4ae: call   1e11fa0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Release()@plt>
    0x26ed4b3: lea    rdi,[rbx+0x40]
    0x26ed4b7: call   1e377e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26ed4bc: lea    rdi,[rbx+0x50]
    0x26ed4c0: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed4c5: lea    rdi,[rbx+0x60]
    0x26ed4c9: call   1f71c00 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26ed4ce: lea    rdi,[rbx+0x70]
    0x26ed4d2: call   1e3fd60 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Release()@plt>
    0x26ed4d7: sub    rbx,0xffffffffffffff80
    0x26ed4db: mov    rdi,rbx
    0x26ed4de: pop    rbx
    0x26ed4df: jmp    1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed4e4: mov    rax,QWORD PTR [rip+0x142f8f5]        # 3b1cde0 <GameCore::AI::BehaviorTree::NT_ARCHAEOLOGIST_DIG-0xe4b2c>
    0x26ed4eb: cmp    DWORD PTR [rax],esi
    0x26ed4ed: jne    26ed4f8
    0x26ed4ef: mov    rdi,rbx
    0x26ed4f2: pop    rbx
    0x26ed4f3: jmp    1e11fa0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Release()@plt>
    0x26ed4f8: mov    rax,QWORD PTR [rip+0x142ee51]        # 3b1c350 <GameCore::AI::BehaviorTree::NT_ARCHAEOLOGIST_DONATE-0xe55c0>
    0x26ed4ff: cmp    DWORD PTR [rax],esi
    0x26ed501: je     26ed46f
    0x26ed507: mov    rax,QWORD PTR [rip+0x1419d2a]        # 3b07238 <GameCore::AI::BehaviorTree::NT_BARBARIAN_RAID-0xfa638>
    0x26ed50e: cmp    DWORD PTR [rax],esi
    0x26ed510: jne    26ed52c
    0x26ed512: mov    rdi,rbx
    0x26ed515: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed51a: lea    rdi,[rbx+0x10]
    0x26ed51e: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed523: add    rbx,0x20
    0x26ed527: jmp    26ed45b
    0x26ed52c: mov    rax,QWORD PTR [rip+0x141b97d]        # 3b08eb0 <GameCore::AI::BehaviorTree::NT_BUILD_FROM_CITY-0xf8978>
    0x26ed533: cmp    DWORD PTR [rax],esi
    0x26ed535: jne    26ed58e
    0x26ed537: mov    rdi,rbx
    0x26ed53a: call   1f59780 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26ed53f: lea    rdi,[rbx+0x10]
    0x26ed543: call   1e9cee0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26ed548: lea    rdi,[rbx+0x60]
    0x26ed54c: call   1e52df0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26ed551: lea    rdi,[rbx+0x70]
    0x26ed555: call   1e11fa0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Release()@plt>
    0x26ed55a: mov    rdi,rbx
    0x26ed55d: sub    rdi,0xffffffffffffff80
    0x26ed561: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed566: lea    rdi,[rbx+0x20]
    0x26ed56a: call   1e9e960 <GameCore::AI::BehaviorTree::SharedData<unsigned int const>::Release()@plt>
    0x26ed56f: lea    rdi,[rbx+0x30]
    0x26ed573: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed578: lea    rdi,[rbx+0x40]
    0x26ed57c: call   1e7f6a0 <GameCore::AI::BehaviorTree::SharedData<int>::Release()@plt>
    0x26ed581: add    rbx,0x50
    0x26ed585: mov    rdi,rbx
    0x26ed588: pop    rbx
    0x26ed589: jmp    1e7f6a0 <GameCore::AI::BehaviorTree::SharedData<int>::Release()@plt>
    0x26ed58e: mov    rax,QWORD PTR [rip+0x141bab3]        # 3b09048 <GameCore::AI::BehaviorTree::NT_CITY_THREATENED-0xf887c>
    0x26ed595: cmp    DWORD PTR [rax],esi
    0x26ed597: je     26ed46f
    0x26ed59d: mov    rax,QWORD PTR [rip+0x142b454]        # 3b189f8 <GameCore::AI::BehaviorTree::NT_CITY_CAN_ALPHA-0xe8ed0>
    0x26ed5a4: cmp    DWORD PTR [rax],esi
    0x26ed5a6: je     26ed46f
    0x26ed5ac: mov    rax,QWORD PTR [rip+0x1419e75]        # 3b07428 <GameCore::AI::BehaviorTree::NT_CITY_BUILD_RAILROAD-0xfa4a4>
    0x26ed5b3: cmp    DWORD PTR [rax],esi
    0x26ed5b5: jne    26ed5c0
    0x26ed5b7: mov    rdi,rbx
    0x26ed5ba: pop    rbx
    0x26ed5bb: jmp    1e92de0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Release()@plt>
    0x26ed5c0: mov    rax,QWORD PTR [rip+0x1432f81]        # 3b20548 <GameCore::AI::BehaviorTree::NT_NAVAL_CHOOSE_TARGET-0xe13ac>
    0x26ed5c7: cmp    DWORD PTR [rax],esi
    0x26ed5c9: jne    26ed5d8
    0x26ed5cb: mov    rdi,rbx
    0x26ed5ce: call   1f53e90 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Release()@plt>
    0x26ed5d3: jmp    26ed457
    0x26ed5d8: mov    rax,QWORD PTR [rip+0x14334f9]        # 3b20ad8 <GameCore::AI::BehaviorTree::NT_NAVAL_PATROL-0xe0e20>
    0x26ed5df: cmp    DWORD PTR [rax],esi
    0x26ed5e1: je     26ed46f
    0x26ed5e7: mov    rax,QWORD PTR [rip+0x1424a7a]        # 3b12068 <GameCore::AI::BehaviorTree::NT_NAVAL_PILLAGE-0xef894>
    0x26ed5ee: cmp    DWORD PTR [rax],esi
    0x26ed5f0: je     26ed46f
    0x26ed5f6: mov    rax,QWORD PTR [rip+0x1419beb]        # 3b071e8 <GameCore::AI::BehaviorTree::NT_OPERATION_ATTACK-0xfa670>
    0x26ed5fd: cmp    DWORD PTR [rax],esi
    0x26ed5ff: jne    26ed60f
    0x26ed601: lea    rdi,[rbx+0x10]
    0x26ed605: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed60a: jmp    26ed45b
    0x26ed60f: mov    rax,QWORD PTR [rip+0x1426e9a]        # 3b144b0 <GameCore::AI::BehaviorTree::NT_OPERATION_CHANGE_TARGET-0xed3e4>
    0x26ed616: cmp    DWORD PTR [rax],esi
    0x26ed618: jne    26ed646
    0x26ed61a: mov    rdi,rbx
    0x26ed61d: call   1e18b20 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Release()@plt>
    0x26ed622: lea    rdi,[rbx+0x10]
    0x26ed626: call   1e18b20 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Release()@plt>
    0x26ed62b: lea    rdi,[rbx+0x20]
    0x26ed62f: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed634: lea    rdi,[rbx+0x30]
    0x26ed638: call   1f53e90 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Release()@plt>
    0x26ed63d: add    rbx,0x40
    0x26ed641: jmp    26ed45b
    0x26ed646: mov    rax,QWORD PTR [rip+0x1420b33]        # 3b0e180 <GameCore::AI::BehaviorTree::NT_OPERATION_IS_READY-0xf3718>
    0x26ed64d: cmp    DWORD PTR [rax],esi
    0x26ed64f: je     26ed46f
    0x26ed655: mov    rax,QWORD PTR [rip+0x141f2c4]        # 3b0c920 <GameCore::AI::BehaviorTree::NT_OPERATION_AIR_ATTACK-0xf4f80>
    0x26ed65c: cmp    DWORD PTR [rax],esi
    0x26ed65e: jne    26ed68c
    0x26ed660: lea    rdi,[rbx+0x10]
    0x26ed664: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed669: mov    rdi,rbx
    0x26ed66c: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed671: lea    rdi,[rbx+0x20]
    0x26ed675: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed67a: lea    rdi,[rbx+0x30]
    0x26ed67e: call   1f53e90 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Release()@plt>
    0x26ed683: add    rbx,0x40
    0x26ed687: jmp    26ed4db
    0x26ed68c: mov    rax,QWORD PTR [rip+0x1421f85]        # 3b0f618 <GameCore::AI::BehaviorTree::NT_OPERATION_CITY_ATTACK-0xf228c>
    0x26ed693: cmp    DWORD PTR [rax],esi
    0x26ed695: je     26ed46f
    0x26ed69b: mov    rax,QWORD PTR [rip+0x1432cee]        # 3b20390 <GameCore::AI::BehaviorTree::NT_OPERATION_GARRISON_CITY-0xe1530>
    0x26ed6a2: cmp    DWORD PTR [rax],esi
    0x26ed6a4: je     26ed46f
    0x26ed6aa: mov    rax,QWORD PTR [rip+0x141f83f]        # 3b0cef0 <GameCore::AI::BehaviorTree::NT_OPERATION_PILLAGE-0xf49c8>
    0x26ed6b1: cmp    DWORD PTR [rax],esi
    0x26ed6b3: jne    26ed6cf
    0x26ed6b5: mov    rdi,rbx
    0x26ed6b8: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed6bd: lea    rdi,[rbx+0x10]
    0x26ed6c1: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed6c6: add    rbx,0x20
    0x26ed6ca: jmp    26ed45b
    0x26ed6cf: mov    rax,QWORD PTR [rip+0x1423cc2]        # 3b11398 <GameCore::AI::BehaviorTree::NT_OPERATION_PROTECT-0xf04f4>
    0x26ed6d6: cmp    DWORD PTR [rax],esi
    0x26ed6d8: jne    26ed6eb
    0x26ed6da: mov    rdi,rbx
    0x26ed6dd: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed6e2: add    rbx,0x10
    0x26ed6e6: jmp    26ed4db
    0x26ed6eb: mov    rax,QWORD PTR [rip+0x142bbf6]        # 3b192e8 <GameCore::AI::BehaviorTree::NT_OPERATION_SIEGE_CITY-0xe85d4>
    0x26ed6f2: cmp    DWORD PTR [rax],esi
    0x26ed6f4: je     26ed46f
    0x26ed6fa: mov    rax,QWORD PTR [rip+0x141b907]        # 3b09008 <GameCore::AI::BehaviorTree::NT_OPERATION_MOVE-0xf8834>
    0x26ed701: cmp    DWORD PTR [rax],esi
    0x26ed703: jne    26ed743
    0x26ed705: mov    rdi,rbx
    0x26ed708: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed70d: lea    rdi,[rbx+0x10]
    0x26ed711: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed716: lea    rdi,[rbx+0x20]
    0x26ed71a: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed71f: lea    rdi,[rbx+0x30]
    0x26ed723: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed728: lea    rdi,[rbx+0x40]
    0x26ed72c: call   1f53e90 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Release()@plt>
    0x26ed731: lea    rdi,[rbx+0x50]
    0x26ed735: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed73a: add    rbx,0x60
    0x26ed73e: jmp    26ed45b
    0x26ed743: mov    rax,QWORD PTR [rip+0x142b556]        # 3b18ca0 <GameCore::AI::BehaviorTree::NT_OPERATION_NAVAL_ESCORT-0xe8c74>
    0x26ed74a: cmp    DWORD PTR [rax],esi
    0x26ed74c: je     26ed4db
    0x26ed752: mov    rax,QWORD PTR [rip+0x14303b7]        # 3b1db10 <GameCore::AI::BehaviorTree::NT_CONTRACT_DECORATOR-0xe3d8c>
    0x26ed759: cmp    DWORD PTR [rax],esi
    0x26ed75b: jne    26ed789
    0x26ed75d: mov    rdi,rbx
    0x26ed760: call   1e7f6a0 <GameCore::AI::BehaviorTree::SharedData<int>::Release()@plt>
    0x26ed765: lea    rdi,[rbx+0x10]
    0x26ed769: call   1e3fd60 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Release()@plt>
    0x26ed76e: lea    rdi,[rbx+0x20]
    0x26ed772: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed777: lea    rdi,[rbx+0x30]
    0x26ed77b: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed780: add    rbx,0x40
    0x26ed784: jmp    26ed4db
    0x26ed789: mov    rax,QWORD PTR [rip+0x1429640]        # 3b16dd0 <GameCore::AI::BehaviorTree::NT_DECODE_TRIGGER-0xeaa70>
    0x26ed790: cmp    DWORD PTR [rax],esi
    0x26ed792: jne    26ed7e4
    0x26ed794: mov    rdi,rbx
    0x26ed797: call   1f6dfc0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Release()@plt>
    0x26ed79c: lea    rdi,[rbx+0x10]
    0x26ed7a0: call   1e47480 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Release()@plt>
    0x26ed7a5: lea    rdi,[rbx+0x20]
    0x26ed7a9: call   1fb7ee0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Release()@plt>
    0x26ed7ae: lea    rdi,[rbx+0x30]
    0x26ed7b2: call   1ecf5d0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Release()@plt>
    0x26ed7b7: lea    rdi,[rbx+0x40]
    0x26ed7bb: call   1fa3200 <GameCore::AI::BehaviorTree::SharedData<unsigned int>::Release()@plt>
    0x26ed7c0: lea    rdi,[rbx+0x50]
    0x26ed7c4: call   1e92de0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Release()@plt>
    0x26ed7c9: lea    rdi,[rbx+0x60]
    0x26ed7cd: call   1e46dc0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::TechTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Release()@plt>
    0x26ed7d2: lea    rdi,[rbx+0x70]
    0x26ed7d6: call   1f8e4a0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::CivicTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Release()@plt>
    0x26ed7db: sub    rbx,0xffffffffffffff80
    0x26ed7df: jmp    26ed585
    0x26ed7e4: mov    rax,QWORD PTR [rip+0x1429e2d]        # 3b17618 <GameCore::AI::BehaviorTree::NT_DIPLOMACY-0xea2d8>
    0x26ed7eb: cmp    DWORD PTR [rax],esi
    0x26ed7ed: jne    26ed820
    0x26ed7ef: mov    rdi,rbx
    0x26ed7f2: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed7f7: lea    rdi,[rbx+0x10]
    0x26ed7fb: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed800: lea    rdi,[rbx+0x20]
    0x26ed804: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed809: lea    rdi,[rbx+0x30]
    0x26ed80d: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed812: lea    rdi,[rbx+0x40]
    0x26ed816: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed81b: jmp    26ed581
    0x26ed820: mov    rax,QWORD PTR [rip+0x1422d69]        # 3b10590 <GameCore::AI::BehaviorTree::NT_FINDUNIT-0xf129c>
    0x26ed827: cmp    DWORD PTR [rax],esi
    0x26ed829: jne    26ed85b
    0x26ed82b: mov    rdi,rbx
    0x26ed82e: call   1f6dfc0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Release()@plt>
    0x26ed833: lea    rdi,[rbx+0x30]
    0x26ed837: call   1f61080 <GameCore::AI::BehaviorTree::SharedData<bool>::Release()@plt>
    0x26ed83c: lea    rdi,[rbx+0x10]
    0x26ed840: call   1e11fa0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Release()@plt>
    0x26ed845: lea    rdi,[rbx+0x20]
    0x26ed849: call   1e3fd60 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > >::Release()@plt>
    0x26ed84e: add    rbx,0x40
    0x26ed852: mov    rdi,rbx
    0x26ed855: pop    rbx
    0x26ed856: jmp    1f53e90 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Release()@plt>
    0x26ed85b: mov    rax,QWORD PTR [rip+0x1428c7e]        # 3b164e0 <GameCore::AI::BehaviorTree::NT_NOTIFY_OWNER-0xeb350>
    0x26ed862: cmp    DWORD PTR [rax],esi
    0x26ed864: je     26ed4db
    0x26ed86a: mov    rax,QWORD PTR [rip+0x142e427]        # 3b1bc98 <GameCore::AI::BehaviorTree::NT_BARBARIAN_SPAWN-0xe5b9c>
    0x26ed871: cmp    DWORD PTR [rax],esi
    0x26ed873: je     26ed512
    0x26ed879: mov    rax,QWORD PTR [rip+0x142e300]        # 3b1bb80 <GameCore::AI::BehaviorTree::NT_PLAYER_ABILITY_DECORATOR-0xe5d98>
    0x26ed880: cmp    DWORD PTR [rax],esi
    0x26ed882: je     26ed6b5
    0x26ed888: mov    rax,QWORD PTR [rip+0x1423851]        # 3b110e0 <GameCore::AI::BehaviorTree::NT_RECRUIT_UNITS-0xf0784>
    0x26ed88f: cmp    DWORD PTR [rax],esi
    0x26ed891: jne    26ed8da
    0x26ed893: mov    rdi,rbx
    0x26ed896: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed89b: lea    rdi,[rbx+0x10]
    0x26ed89f: call   1e7f6a0 <GameCore::AI::BehaviorTree::SharedData<int>::Release()@plt>
    0x26ed8a4: lea    rdi,[rbx+0x20]
    0x26ed8a8: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed8ad: lea    rdi,[rbx+0x30]
    0x26ed8b1: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed8b6: lea    rdi,[rbx+0x40]
    0x26ed8ba: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed8bf: lea    rdi,[rbx+0x50]
    0x26ed8c3: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed8c8: lea    rdi,[rbx+0x60]
    0x26ed8cc: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed8d1: add    rbx,0x70
    0x26ed8d5: jmp    26ed45b
    0x26ed8da: mov    rax,QWORD PTR [rip+0x143239f]        # 3b1fc80 <GameCore::AI::BehaviorTree::NT_RESERVE_PLOT-0xe1c34>
    0x26ed8e1: cmp    DWORD PTR [rax],esi
    0x26ed8e3: jne    26ed908
    0x26ed8e5: mov    rdi,rbx
    0x26ed8e8: call   1e11fa0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Release()@plt>
    0x26ed8ed: lea    rdi,[rbx+0x10]
    0x26ed8f1: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed8f6: lea    rdi,[rbx+0x20]
    0x26ed8fa: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26ed8ff: add    rbx,0x30
    0x26ed903: jmp    26ed852
    0x26ed908: mov    rax,QWORD PTR [rip+0x141d0e9]        # 3b0a9f8 <GameCore::AI::BehaviorTree::NT_RUNTREE-0xf6e40>
    0x26ed90f: cmp    DWORD PTR [rax],esi
    0x26ed911: jne    26ed924
    0x26ed913: mov    rdi,rbx
    0x26ed916: call   1f53e90 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Release()@plt>
    0x26ed91b: add    rbx,0x10
    0x26ed91f: jmp    26ed852
    0x26ed924: mov    rax,QWORD PTR [rip+0x1430835]        # 3b1e160 <GameCore::AI::BehaviorTree::NT_CHOOSE_CITY-0xe36e4>
    0x26ed92b: cmp    DWORD PTR [rax],esi
    0x26ed92d: jne    26ed95b
    0x26ed92f: mov    rdi,rbx
    0x26ed932: call   1e9cee0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26ed937: lea    rdi,[rbx+0x10]
    0x26ed93b: call   1e7f6a0 <GameCore::AI::BehaviorTree::SharedData<int>::Release()@plt>
    0x26ed940: lea    rdi,[rbx+0x20]
    0x26ed944: call   1ecf5d0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Release()@plt>
    0x26ed949: lea    rdi,[rbx+0x30]
    0x26ed94d: call   1e92de0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Release()@plt>
    0x26ed952: add    rbx,0x40
    0x26ed956: jmp    26ed5b7
    0x26ed95b: mov    rax,QWORD PTR [rip+0x143024e]        # 3b1dbb0 <GameCore::AI::BehaviorTree::NT_BUILDIMPROVEMENT-0xe3c98>
    0x26ed962: cmp    DWORD PTR [rax],esi
    0x26ed964: jne    26ed992
    0x26ed966: mov    rdi,rbx
    0x26ed969: call   1e3b100 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26ed96e: lea    rdi,[rbx+0x20]
    0x26ed972: call   1f427e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26ed977: lea    rdi,[rbx+0x10]
    0x26ed97b: call   1e11fa0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Release()@plt>
    0x26ed980: lea    rdi,[rbx+0x30]
    0x26ed984: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed989: add    rbx,0x40
    0x26ed98d: jmp    26ed4ef
    0x26ed992: mov    rax,QWORD PTR [rip+0x1432d9f]        # 3b20738 <GameCore::AI::BehaviorTree::NT_BUILDMILITARYIMPROVEMENT-0xe1114>
    0x26ed999: cmp    DWORD PTR [rax],esi
    0x26ed99b: jne    26ed9aa
    0x26ed99d: mov    rdi,rbx
    0x26ed9a0: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed9a5: jmp    26ed91b
    0x26ed9aa: mov    rax,QWORD PTR [rip+0x141a21f]        # 3b07bd0 <GameCore::AI::BehaviorTree::NT_BUILDPRODUCTION-0xf9c80>
    0x26ed9b1: cmp    DWORD PTR [rax],esi
    0x26ed9b3: jne    26ed9c2
    0x26ed9b5: mov    rdi,rbx
    0x26ed9b8: call   1e11fa0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Release()@plt>
    0x26ed9bd: jmp    26ed457
    0x26ed9c2: mov    rax,QWORD PTR [rip+0x1427067]        # 3b14a30 <GameCore::AI::BehaviorTree::NT_LOCK_UNITS-0xecebc>
    0x26ed9c9: cmp    DWORD PTR [rax],esi
    0x26ed9cb: jne    26ed9da
    0x26ed9cd: mov    rdi,rbx
    0x26ed9d0: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed9d5: jmp    26ed457
    0x26ed9da: mov    rax,QWORD PTR [rip+0x1427e6f]        # 3b15850 <GameCore::AI::BehaviorTree::NT_MAKE_FORMATION-0xec058>
    0x26ed9e1: cmp    DWORD PTR [rax],esi
    0x26ed9e3: jne    26eda0d
    0x26ed9e5: mov    rdi,rbx
    0x26ed9e8: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26ed9ed: lea    rdi,[rbx+0x10]
    0x26ed9f1: call   1f53e90 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Release()@plt>
    0x26ed9f6: lea    rdi,[rbx+0x20]
    0x26ed9fa: call   1f53e90 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Release()@plt>
    0x26ed9ff: lea    rdi,[rbx+0x30]
    0x26eda03: call   1f53e90 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Release()@plt>
    0x26eda08: jmp    26ed84e
    0x26eda0d: mov    rax,QWORD PTR [rip+0x142b51c]        # 3b18f30 <GameCore::AI::BehaviorTree::NT_MOVEUNIT-0xe8924>
    0x26eda14: cmp    DWORD PTR [rax],esi
    0x26eda16: jne    26eda37
    0x26eda18: mov    rdi,rbx
    0x26eda1b: call   1e3b100 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26eda20: lea    rdi,[rbx+0x10]
    0x26eda24: call   1e11fa0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Release()@plt>
    0x26eda29: lea    rdi,[rbx+0x20]
    0x26eda2d: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26eda32: jmp    26ed777
    0x26eda37: mov    rax,QWORD PTR [rip+0x143205a]        # 3b1fa98 <GameCore::AI::BehaviorTree::NT_PROTECT_UNIT-0xe1e14>
    0x26eda3e: cmp    DWORD PTR [rax],esi
    0x26eda40: jne    26eda57
    0x26eda42: mov    rdi,rbx
    0x26eda45: call   1e3b100 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26eda4a: add    rbx,0x10
    0x26eda4e: mov    rdi,rbx
    0x26eda51: pop    rbx
    0x26eda52: jmp    1e18b20 <GameCore::AI::BehaviorTree::SharedData<FixedPointT<8u> const>::Release()@plt>
    0x26eda57: mov    rax,QWORD PTR [rip+0x142ee3a]        # 3b1c898 <GameCore::AI::BehaviorTree::NT_PURCHASE_PLOT-0xe4fc8>
    0x26eda5e: cmp    DWORD PTR [rax],esi
    0x26eda60: jne    26eda7c
    0x26eda62: mov    rdi,rbx
    0x26eda65: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26eda6a: lea    rdi,[rbx+0x10]
    0x26eda6e: call   1e11fa0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Release()@plt>
    0x26eda73: add    rbx,0x20
    0x26eda77: jmp    26ed585
    0x26eda7c: mov    rax,QWORD PTR [rip+0x14198ed]        # 3b07370 <GameCore::AI::BehaviorTree::NT_NOT-0xfa4ec>
    0x26eda83: cmp    DWORD PTR [rax],esi
    0x26eda85: je     26ed46f
    0x26eda8b: mov    rax,QWORD PTR [rip+0x141c65e]        # 3b0a0f0 <GameCore::AI::BehaviorTree::NT_TURNLIMIT_DECORATOR-0xf77a0>
    0x26eda92: cmp    DWORD PTR [rax],esi
    0x26eda94: jne    26edaa3
    0x26eda96: mov    rdi,rbx
    0x26eda99: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26eda9e: jmp    26ed6bd
    0x26edaa3: mov    rax,QWORD PTR [rip+0x14251be]        # 3b12c68 <GameCore::AI::BehaviorTree::NT_OPERATION_MOVE_ATTACK-0xeec00>
    0x26edaaa: cmp    DWORD PTR [rax],esi
    0x26edaac: jne    26edada
    0x26edaae: mov    rdi,rbx
    0x26edab1: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26edab6: lea    rdi,[rbx+0x10]
    0x26edaba: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26edabf: lea    rdi,[rbx+0x20]
    0x26edac3: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26edac8: lea    rdi,[rbx+0x30]
    0x26edacc: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26edad1: add    rbx,0x40
    0x26edad5: jmp    26ed45b
    0x26edada: mov    rax,QWORD PTR [rip+0x1428107]        # 3b15be8 <GameCore::AI::BehaviorTree::NT_CHOOSE_IMPROVEMENT-0xebc84>
    0x26edae1: cmp    DWORD PTR [rax],esi
    0x26edae3: jne    26edb0c
    0x26edae5: mov    rdi,rbx
    0x26edae8: call   1f427e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26edaed: lea    rdi,[rbx+0x10]
    0x26edaf1: call   1f6dfc0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Release()@plt>
    0x26edaf6: lea    rdi,[rbx+0x20]
    0x26edafa: call   1e92de0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord>::Release()@plt>
    0x26edaff: add    rbx,0x30
    0x26edb03: mov    rdi,rbx
    0x26edb06: pop    rbx
    0x26edb07: jmp    1fb7ee0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Release()@plt>
    0x26edb0c: mov    rax,QWORD PTR [rip+0x1419d0d]        # 3b07820 <GameCore::AI::BehaviorTree::NT_CANCEL_CONTRACT-0xfa0c8>
    0x26edb13: cmp    DWORD PTR [rax],esi
    0x26edb15: je     26ed585
    0x26edb1b: mov    rax,QWORD PTR [rip+0x142a60e]        # 3b18130 <GameCore::AI::BehaviorTree::NT_DIFFICULTY_DECORATOR-0xe9744>
    0x26edb22: cmp    DWORD PTR [rax],esi
    0x26edb24: jne    26edb49
    0x26edb26: mov    rdi,rbx
    0x26edb29: call   1f53e90 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Release()@plt>
    0x26edb2e: lea    rdi,[rbx+0x10]
    0x26edb32: call   1f53e90 <GameCore::AI::BehaviorTree::SharedData<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const>::Release()@plt>
    0x26edb37: lea    rdi,[rbx+0x20]
    0x26edb3b: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26edb40: add    rbx,0x30
    0x26edb44: jmp    26ed45b
    0x26edb49: mov    rax,QWORD PTR [rip+0x142f918]        # 3b1d468 <GameCore::AI::BehaviorTree::NT_HAS_GREAT_PERSON-0xe4478>
    0x26edb50: cmp    DWORD PTR [rax],esi
    0x26edb52: je     26ed852
    0x26edb58: mov    rax,QWORD PTR [rip+0x14238e1]        # 3b11440 <GameCore::AI::BehaviorTree::NT_USE_GREAT_PERSON-0xf04a4>
    0x26edb5f: cmp    DWORD PTR [rax],esi
    0x26edb61: je     26ed46f
    0x26edb67: mov    rax,QWORD PTR [rip+0x1423efa]        # 3b11a68 <GameCore::AI::BehaviorTree::NT_HAS_INQUISITION-0xefeb4>
    0x26edb6e: cmp    DWORD PTR [rax],esi
    0x26edb70: je     26ed4db
    0x26edb76: mov    rax,QWORD PTR [rip+0x142c0b3]        # 3b19c30 <GameCore::AI::BehaviorTree::NT_LAUNCH_INQUISITION-0xe7cf0>
    0x26edb7d: cmp    DWORD PTR [rax],esi
    0x26edb7f: jne    26edb8a
    0x26edb81: mov    rdi,rbx
    0x26edb84: pop    rbx
    0x26edb85: jmp    1e3b100 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26edb8a: mov    rax,QWORD PTR [rip+0x1421877]        # 3b0f408 <GameCore::AI::BehaviorTree::NT_WILL_USE_NUKES-0xf251c>
    0x26edb91: cmp    DWORD PTR [rax],esi
    0x26edb93: je     26ed46f
    0x26edb99: mov    rax,QWORD PTR [rip+0x141b6a8]        # 3b09248 <GameCore::AI::BehaviorTree::NT_OPERATION_LAUNCH_NUKES-0xf86e0>
    0x26edba0: cmp    DWORD PTR [rax],esi
    0x26edba2: je     26ed45b
    0x26edba8: mov    rax,QWORD PTR [rip+0x141b921]        # 3b094d0 <GameCore::AI::BehaviorTree::NT_SETTLE_ACTION-0xf83a8>
    0x26edbaf: cmp    DWORD PTR [rax],esi
    0x26edbb1: je     26edb81
    0x26edbb3: mov    rax,QWORD PTR [rip+0x142482e]        # 3b123e8 <GameCore::AI::BehaviorTree::NT_SPY_CHOOSE_MISSION-0xef518>
    0x26edbba: cmp    DWORD PTR [rax],esi
    0x26edbbc: jne    26edbcf
    0x26edbbe: mov    rdi,rbx
    0x26edbc1: call   1e7f6a0 <GameCore::AI::BehaviorTree::SharedData<int>::Release()@plt>
    0x26edbc6: add    rbx,0x10
    0x26edbca: jmp    26ed4db
    0x26edbcf: mov    rax,QWORD PTR [rip+0x14292fa]        # 3b16ed0 <GameCore::AI::BehaviorTree::NT_SPY_DO_OPERATION-0xeaa34>
    0x26edbd6: cmp    DWORD PTR [rax],esi
    0x26edbd8: jne    26edbf4
    0x26edbda: mov    rdi,rbx
    0x26edbdd: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26edbe2: lea    rdi,[rbx+0x10]
    0x26edbe6: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26edbeb: add    rbx,0x20
    0x26edbef: jmp    26ed4db
    0x26edbf4: mov    rax,QWORD PTR [rip+0x141cded]        # 3b0a9e8 <GameCore::AI::BehaviorTree::NT_SPY_MOVE_TO_CITY-0xf6f20>
    0x26edbfb: cmp    DWORD PTR [rax],esi
    0x26edbfd: je     26ed9b5
    0x26edc03: mov    rax,QWORD PTR [rip+0x14339b6]        # 3b215c0 <GameCore::AI::BehaviorTree::NT_CHECK_PLOT-0xe02bc>
    0x26edc0a: cmp    DWORD PTR [rax],esi
    0x26edc0c: jne    26edc4c
    0x26edc0e: mov    rdi,rbx
    0x26edc11: call   1e11fa0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Release()@plt>
    0x26edc16: lea    rdi,[rbx+0x10]
    0x26edc1a: call   1e52df0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26edc1f: lea    rdi,[rbx+0x20]
    0x26edc23: call   1e9cee0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26edc28: lea    rdi,[rbx+0x30]
    0x26edc2c: call   1f427e0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::ImprovementTypes>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26edc31: lea    rdi,[rbx+0x40]
    0x26edc35: call   1f61080 <GameCore::AI::BehaviorTree::SharedData<bool>::Release()@plt>
    0x26edc3a: lea    rdi,[rbx+0x50]
    0x26edc3e: call   1f6dfc0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::UnitTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Release()@plt>
    0x26edc43: add    rbx,0x60
    0x26edc47: jmp    26ed5b7
    0x26edc4c: mov    rax,QWORD PTR [rip+0x1418035]        # 3b05c88 <GameCore::AI::BehaviorTree::NT_CLEAR_PLOT-0xfbbf8>
    0x26edc53: cmp    DWORD PTR [rax],esi
    0x26edc55: jne    26edc7a
    0x26edc57: mov    rdi,rbx
    0x26edc5a: call   1e3b100 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<unsigned int>, Types::LinearAlloc::Default<1u, 0u> > const>::Release()@plt>
    0x26edc5f: lea    rdi,[rbx+0x10]
    0x26edc63: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26edc68: lea    rdi,[rbx+0x20]
    0x26edc6c: call   1e11fa0 <GameCore::AI::BehaviorTree::SharedData<GameCore::PlotCoord const>::Release()@plt>
    0x26edc71: add    rbx,0x30
    0x26edc75: jmp    26ed45b
    0x26edc7a: mov    rax,QWORD PTR [rip+0x141cda7]        # 3b0aa28 <GameCore::AI::BehaviorTree::NT_BARBARIAN_RECRUIT-0xf6e5c>
    0x26edc81: cmp    DWORD PTR [rax],esi
    0x26edc83: jne    26edcba
    0x26edc85: mov    rdi,rbx
    0x26edc88: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26edc8d: lea    rdi,[rbx+0x10]
    0x26edc91: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26edc96: lea    rdi,[rbx+0x20]
    0x26edc9a: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26edc9f: lea    rdi,[rbx+0x30]
    0x26edca3: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26edca8: lea    rdi,[rbx+0x40]
    0x26edcac: call   1e97e50 <GameCore::AI::BehaviorTree::SharedData<int const>::Release()@plt>
    0x26edcb1: add    rbx,0x50
    0x26edcb5: jmp    26ed45b
    0x26edcba: mov    rax,QWORD PTR [rip+0x1419eff]        # 3b07bc0 <GameCore::AI::BehaviorTree::NT_INTERVAL_DECORATOR-0xf9cc8>
    0x26edcc1: cmp    DWORD PTR [rax],esi
    0x26edcc3: je     26ed4db
    0x26edcc9: mov    rax,QWORD PTR [rip+0x142c838]        # 3b1a508 <GameCore::AI::BehaviorTree::NT_CITY_ATTACK_UNITS-0xe73a8>
    0x26edcd0: cmp    DWORD PTR [rax],esi
    0x26edcd2: je     26ed852
    0x26edcd8: mov    rax,QWORD PTR [rip+0x1428109]        # 3b15de8 <GameCore::AI::BehaviorTree::NT_IS_AT_WAR-0xebae8>
    0x26edcdf: cmp    DWORD PTR [rax],esi
    0x26edce1: jne    26edcf9
    0x26edce3: mov    rdi,rbx
    0x26edce6: call   1e7f6a0 <GameCore::AI::BehaviorTree::SharedData<int>::Release()@plt>
    0x26edceb: lea    rdi,[rbx+0x10]
    0x26edcef: call   1f61080 <GameCore::AI::BehaviorTree::SharedData<bool>::Release()@plt>
    0x26edcf4: jmp    26edb37
    0x26edcf9: mov    rax,QWORD PTR [rip+0x141aa10]        # 3b08710 <GameCore::AI::BehaviorTree::NT_IS_NEAR_FALLOUT-0xf921c>
    0x26edd00: cmp    DWORD PTR [rax],esi
    0x26edd02: je     26ed585
    0x26edd08: mov    rax,QWORD PTR [rip+0x1429399]        # 3b170a8 <GameCore::AI::BehaviorTree::NT_LUA_SCRIPT-0xea888>
    0x26edd0f: cmp    DWORD PTR [rax],esi
    0x26edd11: je     26ed852
    0x26edd17: mov    rax,QWORD PTR [rip+0x142a252]        # 3b17f70 <GameCore::AI::BehaviorTree::NT_FIND_TARGETS-0xe9964>
    0x26edd1e: cmp    DWORD PTR [rax],esi
    0x26edd20: jne    26edd45
    0x26edd22: mov    rdi,rbx
    0x26edd25: call   1e51d80 <GameCore::AI::BehaviorTree::SharedData<bool const>::Release()@plt>
    0x26edd2a: lea    rdi,[rbx+0x10]
    0x26edd2e: call   1ecf5d0 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::DistrictTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Release()@plt>
    0x26edd33: lea    rdi,[rbx+0x20]
    0x26edd37: call   1e47480 <GameCore::AI::BehaviorTree::SharedData<Types::Vector<GameCore::AI::BehaviorTree::BehaviorTreePriority<GameCore::BuildingTypes>, Types::LinearAlloc::Default<1u, 0u> > >::Release()@plt>
    0x26edd3c: add    rbx,0x30
    0x26edd40: jmp    26ed585
    0x26edd45: mov    rax,QWORD PTR [rip+0x14194b4]        # 3b07200 <GameCore::AI::BehaviorTree::NT_HAS_VALID_TARGET-0xfa6d8>
    0x26edd4c: cmp    DWORD PTR [rax],esi
    0x26edd4e: je     26ed46f
    0x26edd54: mov    rax,QWORD PTR [rip+0x14213cd]        # 3b0f128 <GameCore::AI::BehaviorTree::NT_UPGRADE_UNITS-0xf27b4>
    0x26edd5b: cmp    DWORD PTR [rax],esi
    0x26edd5d: je     26ed45b
    0x26edd63: jmp    26ed46f
    */
    using enum NODE_TYPE;
    switch (node) {
    case NT_ARCHAEOLOGIST_DIG: {
        auto& d = get<ArcheologistDigData>();
        d.GoalPlot.Release();
        break;
    }
    case NT_ARCHAEOLOGIST_DONATE: return;
    case NT_CITY_BUILD_RAILROAD: {
        auto& d = get<CityBuildRailroadData>();
        d.NextPlot.Release();
        break;
    }
    case NT_OPERATION_AIR_ATTACK: {
        auto& d = get<OperationAirAssaultData>();
        d.CombatDistrictPriority.Release();
        d.ImprovementPriority.Release();
        d.PassiveDistrictPriority.Release();
        d.AirBomberUnitType.Release();
        d.PresentValue.Release();
        break;
    }
    case NT_OPERATION_NAVAL_ESCORT: {
        auto& d = get<OperationNavalEscortData>();
        d.MovePosition.Release();
        break;
    }
    case NT_DIPLOMACY: {
        auto& d = get<DiplomacyData>();
        d.DesiresDenouncement.Release();
        d.HasDenounced.Release();
        d.DesiresWarDeclaration.Release();
        d.IsAtWar.Release();
        d.PresentValue.Release();
        d.Contract.Release();
        break;
    }
    case NT_CHOOSE_CITY: {
        auto& d = get<ChooseCityData>();
        d.BuildingList.Release();
        d.ChosenCityId.Release();
        d.NeededDistrict.Release();
        d.DistrictLocation.Release();
        d.WonderLocation.Release();
        break;
    }
    case NT_BUILDMILITARYIMPROVEMENT: {
        auto& d = get<BuildMilitaryImprovementData>();
        d.DefensiveBuilding.Release();
        d.ImprovementName.Release();
        break;
    }
    case NT_HAS_GREAT_PERSON: {
        auto& d = get<HasGreatPersonData>();
        d.GreatPerson.Release();
        break;
    }
    case NT_USE_GREAT_PERSON: return;
    case NT_OPERATION_LAUNCH_NUKES: {
        auto& d = get<LaunchNukesData>();
        d.TargetUnits.Release();
        break;
    }
    case NT_SETTLE_ACTION: {
        auto& d = get<SettleActionData>();
        d.SettlerUnit.Release();
        break;
    }
    case NT_WILL_USE_NUKES: case NT_HAS_VALID_TARGET: return;
    case NT_SPY_CHOOSE_MISSION: {
        auto& d = get<SpyChooseMissionData>();
        d.SpyOperation.Release();
        d.MinimumOdds.Release();
        break;
    }
    case NT_SPY_DO_OPERATION: {
        auto& d = get<SpyDoOperationData>();
        d.SpyOperation.Release();
        d.AllowGainSources.Release();
        d.MinimumOdds.Release();
        break;
    }
    case NT_SPY_MOVE_TO_CITY: {
        auto& d = get<SpyMoveToCityData>();
        d.CityLocation.Release();
        d.GoHome.Release();
        break;
    }
    case NT_CITY_CAN_ALPHA: case NT_OPERATION_GARRISON_CITY: case NT_CITY_THREATENED: case NT_NAVAL_PATROL: case NT_NAVAL_PILLAGE: return;
    case NT_NAVAL_CHOOSE_TARGET:
        get<NavalChooseTargetData>().DomainString.Release();
        get<NavalChooseTargetData>().FailIfNoTarget.Release();
        break;
    case NT_DECODE_TRIGGER: {
        auto& data = get<DecodeTriggerData>();
        data.OutputUnits.Release();
        data.OutputBuildings.Release();
        data.OutputImprovements.Release();
        data.OutputDistricts.Release();
        data.OutputCity.Release();
        data.OutputLocation.Release();
        data.OutputTech.Release();
        data.OutputCivic.Release();
        data.OutputPresentValue.Release();
        break;
    }
    case NT_CONCURRENT:
        get<ConcurrentNodeData>().MaxFailures.Release();
        get<ConcurrentNodeData>().ExitOnSuccess.Release();
        break;
    case NT_SEQUENCE: get<SequenceNodeData>().Looping.Release(); break;
    case NT_RECRUIT_UNITS: {
        auto& data = get<RecruitUnitsData>();
        data.OperationInProgress.Release();
        data.UnitContract.Release();
        data.AllowedRange.Release();
        data.AllowCreation.Release();
        data.RecruitValue.Release();
        data.TimeLimit.Release();
        data.AllowStealing.Release();
        data.AllowLevying.Release();
        break;
    }
    case NT_BARBARIAN_RECRUIT: {
        auto& data = get<BarbarianRecruitData>();
        data.TribeNumber.Release();
        data.NumMelee.Release();
        data.NumRanged.Release();
        data.NumSiege.Release();
        data.NumSupport.Release();
        data.RaidingParty.Release();
        break;
    }
    case NT_FIND_TARGETS: {
        auto& data = get<FindTargetsData>();
        data.NearestOwnedCity.Release();
        data.District.Release();
        data.Buildings.Release();
        data.ContractValue.Release();
        break;
    }
    case NT_FINDUNIT: {
        auto& data = get<FindUnitsData>();
        data.NeededUnits.Release();
        data.UpgradeableUnits.Release();
        data.GoalLocation.Release();
        data.LocatedUnits.Release();
        data.UnitTypeName.Release();
        break;
    }
    case NT_CONTRACT_DECORATOR: {
        auto& data = get<ContractData>();
        data.Contract.Release();
        data.MultiContracts.Release();
        data.TurnsUntilRun.Release();
        data.BlockWhileRunning.Release();
        data.TurnsRemaining.Release();
        break;
    }
    case NT_OPERATION_CHANGE_TARGET: {
        auto& data = get<OperationChangeTargetData>();
        data.StrengthWithBackup.Release();
        data.StrengthForFailure.Release();
        data.FailOnInvalid.Release();
        data.RequiredAiTag.Release();
        data.AlwaysSwap.Release();
        break;
    }
    case NT_BUILD_FROM_CITY: {
        auto& data = get<BuildFromCityData>();
        data.DesiredUnits.Release();
        data.DesiredBuildings.Release();
        data.DesiredDistricts.Release();
        data.DesiredLocation.Release();
        data.PresentValue.Release();
        data.RequiredCity.Release();
        data.ReleaseUnitWhenBuilt.Release();
        data.ContractId.Release();
        data.ContractPriority.Release();
        break;
    }
    case NT_BARBARIAN_SPAWN:
        get<BarbarianSpawnRateData>().TribeNumber.Release();
        get<BarbarianSpawnRateData>().NewRate.Release();
        get<BarbarianSpawnRateData>().RaidingForce.Release();
        break;
    case NT_BARBARIAN_RAID:
        get<BarbarianRaidingScoreData>().TribeNumber.Release();
        get<BarbarianRaidingScoreData>().NeededScore.Release();
        get<BarbarianRaidingScoreData>().SignalAtStart.Release();
        break;
    case NT_PROTECT_UNIT: {
        auto& data = get<ProtectUnitData>();
        data.UnitList.Release();
        data.DamagePercentage.Release();
        break;
    }
    case NT_OPERATION_PILLAGE: {
        auto& data = get<OperationPillageData>();
        data.PillageDistricts.Release();
        data.PillageImprovements.Release();
        data.GoodyHuts.Release();
        break;
    }
    case NT_OPERATION_PROTECT: {
        auto& data = get<OperationProtectUnitsData>();
        data.ProtectPercent.Release();
        data.ProtectOutsideRange.Release();
        break;
    }
    case NT_OPERATION_ATTACK: {
        // Operation Attack uses only the first two handles of this arm.
        auto& data = get<OperationAttackUnitsData>();
        data.LineOfMarch.Release();
        data.NearbyUnits.Release();
        break;
    }
    case NT_OPERATION_MOVE_ATTACK: {
        auto& data = get<OperationAttackUnitsData>();
        data.NearbyUnits.Release();
        data.LineOfMarch.Release();
        data.AllowUnequalAttacks.Release();
        data.AlwaysRunning.Release();
        data.NearTarget.Release();
        break;
    }
    case NT_OPERATION_MOVE: {
        auto& data = get<OperationMoveData>();
        data.MovePosition.Release();
        data.NearestUnit.Release();
        data.IgnoreNewRecruits.Release();
        data.InterUnitDistance.Release();
        data.LeaderUnitTag.Release();
        data.AlwaysRunning.Release();
        data.CanExplore.Release();
        break;
    }
    case NT_MOVEUNIT: {
        auto& data = get<MoveUnitData>();
        data.UnitList.Release();
        data.Location.Release();
        data.Release.Release();
        data.AllowDanger.Release();
        data.Range.Release();
        break;
    }
    case NT_LOCK_UNITS: {
        auto& data = get<LockUnitsData>();
        data.Lock.Release();
        data.SendReadySignal.Release();
        break;
    }
    case NT_PURCHASE_PLOT: {
        auto& data = get<PurchasePlotData>();
        data.ActualCity.Release();
        data.Position.Release();
        data.Contract.Release();
        break;
    }
    case NT_CANCEL_CONTRACT: get<CancelContractData>().ContractId.Release(); break;
    case NT_PLAYER_ABILITY_DECORATOR: {
        auto& data = get<HasPlayerAbilityData>();
        data.FailIfNone.Release();
        data.BuildersMakeWonders.Release();
        data.BuildersMakeDistricts.Release();
        break;
    }
    case NT_ADDGOALTECH: {
        auto& data = get<AddGoalTechData>();
        data.GoalUnits.Release();
        data.GoalBuildings.Release();
        data.GoalImprovements.Release();
        data.GoalPlot.Release();
        data.GoalTechs.Release();
        data.PassAll.Release();
        data.GoalCivics.Release();
        data.ContractIds.Release();
        data.PresentValue.Release();
        break;
    }
    case NT_BUILDIMPROVEMENT: {
        auto& data = get<BuildImprovementData>();
        data.WorkerList.Release();
        data.ImprovementLocation.Release();
        data.ImprovementList.Release();
        data.Release.Release();
        data.BuilderLocation.Release();
        break;
    }
    case NT_BUILDPRODUCTION: {
        auto& data = get<BuildProductionData>();
        data.Location.Release();
        data.Release.Release();
        break;
    }
    case NT_CHECK_PLOT: {
        auto& data = get<CheckPlotData>();
        data.PlotToCheck.Release();
        data.DistrictToCheck.Release();
        data.BuildingsToCheck.Release();
        data.ImprovementsToCheck.Release();
        data.HarvestResource.Release();
        data.BuilderList.Release();
        data.PlotToMove.Release();
        break;
    }
    case NT_CITY_ATTACK_UNITS:
        get<CityAttackUnitsData>().PreferredTag.Release();
        break;
    case NT_CLEAR_PLOT: {
        auto& data = get<ClearPlotData>();
        data.BuilderUnit.Release();
        data.ReleaseWhenDone.Release();
        data.PlotToClear.Release();
        data.ResourceHarvesting.Release();
        break;
    }
    case NT_RESERVE_PLOT: {
        auto& data = get<ReservePlotData>();
        data.PlotToCheck.Release();
        data.ActualCity.Release();
        data.ReservationValue.Release();
        data.ReservationTag.Release();
        break;
    }
    case NT_IS_AT_WAR: {
        auto& data = get<IsAtWarData>();
        data.MinimumNeeded.Release();
        data.IncludeBarbarians.Release();
        data.WithOperationTarget.Release();
        data.SkipMinors.Release();
        break;
    }
    case NT_MAKE_FORMATION: {
        auto& data = get<MakeFormationData>();
        data.DestroyFormation.Release();
        data.CombatUnitTag.Release();
        data.CivilianUnitTag.Release();
        data.SupportUnitTag.Release();
        data.NavalUnitTag.Release();
        break;
    }
    case NT_UPGRADE_UNITS: get<UpgradeUnitsData>().CanDelete.Release(); break;
    case NT_NOTIFY_OWNER: get<NotifyOwnerData>().ExtraData.Release(); break;
    case NT_TURNLIMIT_DECORATOR:
        get<TurnLimitData>().TurnLimit.Release();
        get<TurnLimitData>().FailAtLimit.Release();
        get<TurnLimitData>().TurnLimitIsMinimum.Release();
        break;
    case NT_DIFFICULTY_DECORATOR:
        get<InDifficultyData>().LowEndDifficulty.Release();
        get<InDifficultyData>().HighEndDifficulty.Release();
        get<InDifficultyData>().ApplyToOpponent.Release();
        get<InDifficultyData>().FailIfOutside.Release();
        break;
    case NT_INTERVAL_DECORATOR: get<IntervalData>().IntervalDuration.Release(); break;
    default: break;
    }
}

} // namespace GameCore::AI::BehaviorTree
