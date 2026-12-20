#include "GameCore/AI/BehaviorTree/Factory.hpp"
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
#include <string>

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
    case NT_OPERATION_MILITARY_FORMATION: case NT_USE_SCRIPTED_COMMAND: return;
    case NT_RUNTREE: {
        auto& d = nodeArm<RunBehaviorTreeData>(payload);
        return fields(d.BehaviorTreeName, d.BehaviorTreeDataTag, d.Initialized, d.ChildTree);
    }
    case NT_CHOOSE_IMPROVEMENT: {
        auto& d = nodeArm<ChooseImprovementData>(payload);
        fields(d.ImprovementList, d.BuilderList, d.ImprovementLocation, d.Improvement);
        return hash(d.BuilderType, Definitions::GetUnitDefinitions());
    }
    case NT_HAS_INQUISITION: {
        auto& d = nodeArm<HasInquisitionData>(payload);
        return fields(d.Unused);
    }
    case NT_LAUNCH_INQUISITION: {
        auto& d = nodeArm<LaunchInquisitionData>(payload);
        return fields(d.Units);
    }
    case NT_IS_NEAR_FALLOUT: {
        auto& d = nodeArm<IsNearFalloutData>(payload);
        return fields(d.Range);
    }
    case NT_LUA_SCRIPT: {
        auto& d = nodeArm<LuaScriptData>(payload);
        return fields(d.FunctionName);
    }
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
    Simulation::MessageStream::Write(stream.bytes, 33);
    nodeFields(stream, node, value);
}

// Linux XP2 RVA 0x26eb070
void NodeData::ReadNodeData(Serialization::IStream & stream, GameCore::AI::BehaviorTree::NODE_TYPE node) {
    int version;
    Simulation::MessageStream::Read(stream.bytes, version);
    if (version != 33) throw std::invalid_argument("unsupported XP2 node data version");
    nodeFields(stream, node, value);
}

// Linux XP2 RVA 0x26ec780
AutoVariableString NodeData::ToStringNodeData(NODE_TYPE node) const {
    using enum NODE_TYPE;
    std::string result;
    result.reserve(64);
    if (node == NT_CONCURRENT) {
        const auto& d = std::get<ConcurrentNodeData>(value);
        const auto* failures = d.MaxFailures.Get();
        const auto* exit = d.ExitOnSuccess.Get();
        result = "MaxFailures=" + std::to_string(failures ? *failures : -1) +
                 ", ExitOnSuccess=" + std::to_string(exit && *exit) +
                 ", CurrentFailures=" + std::to_string(d.CurrentFailures) +
                 ", LastChildIndex=" + std::to_string(int(d.LastChildIndex));
    } else if (node == NT_OPERATION_CITY_ATTACK) {
        result = "No Data";
    } else if (node == NT_CITY_ATTACK_UNITS) {
        const auto& d = std::get<CityAttackUnitsData>(value);
        const auto* tag = d.PreferredTag.Get();
        result = "PreferredTag=";
        result += tag ? tag->c_str() : "nullptr";
        result += ", TagHash=" + std::to_string(d.TagHash) + ", AttackedUnit=" + std::to_string(int(d.AttackedUnit));
    } else {
        result = "NodeType=" + std::to_string(Factory::Get().definitionIndex(node)) + ",";
        for (const auto& slot : NodeDefinition{.Data = *this}.sharedSlots())
            result += "Share " + std::to_string(slot.type) + ":" + std::to_string(int(slot.index)) + ",";
    }
    return AutoVariableString(result.c_str());
}

// Linux XP2 RVA 0x26ec930
void NodeData::SyncNodeData(GameCore::AI::BehaviorTree::NODE_TYPE node, GameCore::AI::BehaviorTree::Blackboard & blackboard) {
    using enum NODE_TYPE;
    auto rebind = [&](auto&... fields) { (fields.Reinit(blackboard), ...); };
    switch (node) {
    case NT_OPERATION_MILITARY_FORMATION: case NT_USE_SCRIPTED_COMMAND: return;
    case NT_RUNTREE: {
        auto& d = get<RunBehaviorTreeData>();
        return rebind(d.BehaviorTreeName, d.BehaviorTreeDataTag);
    }
    case NT_CHOOSE_IMPROVEMENT: {
        auto& d = get<ChooseImprovementData>();
        return rebind(d.ImprovementList, d.BuilderList, d.ImprovementLocation, d.Improvement);
    }
    case NT_HAS_INQUISITION: {
        auto& d = get<HasInquisitionData>();
        return rebind(d.Unused);
    }
    case NT_LAUNCH_INQUISITION: {
        auto& d = get<LaunchInquisitionData>();
        return rebind(d.Units);
    }
    case NT_IS_NEAR_FALLOUT: {
        auto& d = get<IsNearFalloutData>();
        return rebind(d.Range);
    }
    case NT_LUA_SCRIPT: {
        auto& d = get<LuaScriptData>();
        return rebind(d.FunctionName);
    }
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
    using enum NODE_TYPE;
    switch (node) {
    case NT_OPERATION_MILITARY_FORMATION: case NT_USE_SCRIPTED_COMMAND: return;
    case NT_RUNTREE: {
        auto& d = get<RunBehaviorTreeData>();
        d.BehaviorTreeName.Release();
        d.BehaviorTreeDataTag.Release();
        return;
    }
    case NT_CHOOSE_IMPROVEMENT: {
        auto& d = get<ChooseImprovementData>();
        d.ImprovementList.Release();
        d.BuilderList.Release();
        d.ImprovementLocation.Release();
        d.Improvement.Release();
        return;
    }
    case NT_HAS_INQUISITION: {
        auto& d = get<HasInquisitionData>();
        d.Unused.Release();
        return;
    }
    case NT_LAUNCH_INQUISITION: {
        auto& d = get<LaunchInquisitionData>();
        d.Units.Release();
        return;
    }
    case NT_IS_NEAR_FALLOUT: {
        auto& d = get<IsNearFalloutData>();
        d.Range.Release();
        return;
    }
    case NT_LUA_SCRIPT: {
        auto& d = get<LuaScriptData>();
        d.FunctionName.Release();
        return;
    }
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
