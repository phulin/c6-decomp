#include "GameCore/AI/BehaviorTree/NodeDefinition.hpp"
#include <stdexcept>

namespace GameCore::AI::BehaviorTree {

namespace {
// Visit the SharedData members of the supported union arms in native slot order.
// Runtime counters following them are plain data, never handles.
template<class Data, class F>
void visitHandles(Data& node, F visit) {
    std::visit([&]<class Payload>(Payload& d) {
        using T = std::remove_const_t<Payload>;
        if constexpr (std::is_same_v<T, ConcurrentNodeData>) {
            visit(d.MaxFailures);
            visit(d.ExitOnSuccess);
        } else if constexpr (std::is_same_v<T, RunBehaviorTreeData>) {
            visit(d.BehaviorTreeName);
            visit(d.BehaviorTreeDataTag);
        } else if constexpr (std::is_same_v<T, ChooseImprovementData>) {
            visit(d.ImprovementList);
            visit(d.BuilderList);
            visit(d.ImprovementLocation);
            visit(d.Improvement);
        } else if constexpr (std::is_same_v<T, HasInquisitionData>) {
            visit(d.Unused);
        } else if constexpr (std::is_same_v<T, LaunchInquisitionData>) {
            visit(d.Units);
        } else if constexpr (std::is_same_v<T, IsNearFalloutData>) {
            visit(d.Range);
        } else if constexpr (std::is_same_v<T, LuaScriptData>) {
            visit(d.FunctionName);
        } else if constexpr (std::is_same_v<T, ArcheologistDigData>) {
            visit(d.GoalPlot);
        } else if constexpr (std::is_same_v<T, ArcheologistDonateData>) {
            // Scalar payload only.
        } else if constexpr (std::is_same_v<T, CityBuildRailroadData>) {
            visit(d.NextPlot);
        } else if constexpr (std::is_same_v<T, OperationAirAssaultData>) {
            visit(d.ImprovementPriority);
            visit(d.CombatDistrictPriority);
            visit(d.PassiveDistrictPriority);
            visit(d.AirBomberUnitType);
            visit(d.PresentValue);
        } else if constexpr (std::is_same_v<T, OperationNavalEscortData>) {
            visit(d.MovePosition);
        } else if constexpr (std::is_same_v<T, DiplomacyData>) {
            visit(d.DesiresDenouncement);
            visit(d.HasDenounced);
            visit(d.DesiresWarDeclaration);
            visit(d.IsAtWar);
            visit(d.PresentValue);
            visit(d.Contract);
        } else if constexpr (std::is_same_v<T, ChooseCityData>) {
            visit(d.BuildingList);
            visit(d.ChosenCityId);
            visit(d.NeededDistrict);
            visit(d.DistrictLocation);
            visit(d.WonderLocation);
        } else if constexpr (std::is_same_v<T, BuildMilitaryImprovementData>) {
            visit(d.DefensiveBuilding);
            visit(d.ImprovementName);
        } else if constexpr (std::is_same_v<T, HasGreatPersonData>) {
            visit(d.GreatPerson);
        } else if constexpr (std::is_same_v<T, UseGreatPersonData>) {
            // Scalar payload only.
        } else if constexpr (std::is_same_v<T, LaunchNukesData>) {
            visit(d.TargetUnits);
        } else if constexpr (std::is_same_v<T, SettleActionData>) {
            visit(d.SettlerUnit);
        } else if constexpr (std::is_same_v<T, SpyChooseMissionData>) {
            visit(d.SpyOperation);
            visit(d.MinimumOdds);
        } else if constexpr (std::is_same_v<T, SpyDoOperationData>) {
            visit(d.SpyOperation);
            visit(d.AllowGainSources);
            visit(d.MinimumOdds);
        } else if constexpr (std::is_same_v<T, SpyMoveToCityData>) {
            visit(d.CityLocation);
            visit(d.GoHome);
        } else if constexpr (std::is_same_v<T, ContractData>) {
            visit(d.Contract);
            visit(d.MultiContracts);
            visit(d.TurnsUntilRun);
            visit(d.BlockWhileRunning);
            visit(d.TurnsRemaining);
        } else if constexpr (std::is_same_v<T, DecodeTriggerData>) {
            visit(d.OutputUnits);
            visit(d.OutputBuildings);
            visit(d.OutputImprovements);
            visit(d.OutputDistricts);
            visit(d.OutputCity);
            visit(d.OutputLocation);
            visit(d.OutputTech);
            visit(d.OutputCivic);
            visit(d.OutputPresentValue);
        } else if constexpr (std::is_same_v<T, SequenceNodeData>) {
            visit(d.Looping);
        } else if constexpr (std::is_same_v<T, InDifficultyData>) {
            visit(d.LowEndDifficulty);
            visit(d.HighEndDifficulty);
            visit(d.ApplyToOpponent);
            visit(d.FailIfOutside);
        } else if constexpr (std::is_same_v<T, TurnLimitData>) {
            visit(d.TurnLimit);
            visit(d.FailAtLimit);
            visit(d.TurnLimitIsMinimum);
        } else if constexpr (std::is_same_v<T, IntervalData>) {
            visit(d.IntervalDuration);
        } else if constexpr (std::is_same_v<T, UpgradeUnitsData>) {
            visit(d.CanDelete);
        } else if constexpr (std::is_same_v<T, ProtectUnitData>) {
            visit(d.UnitList);
            visit(d.DamagePercentage);
        } else if constexpr (std::is_same_v<T, NavalChooseTargetData>) {
            visit(d.DomainString);
            visit(d.FailIfNoTarget);
        } else if constexpr (std::is_same_v<T, SharedData<const String::Basic>>) {
            visit(d);
        } else if constexpr (std::is_same_v<T, OperationPillageData>) {
            visit(d.PillageDistricts);
            visit(d.PillageImprovements);
            visit(d.GoodyHuts);
        } else if constexpr (std::is_same_v<T, OperationProtectUnitsData>) {
            visit(d.ProtectPercent);
            visit(d.ProtectOutsideRange);
        } else if constexpr (std::is_same_v<T, OperationAttackUnitsData>) {
            visit(d.NearbyUnits);
            visit(d.LineOfMarch);
            visit(d.AllowUnequalAttacks);
            visit(d.AlwaysRunning);
            visit(d.NearTarget);
        } else if constexpr (std::is_same_v<T, OperationMoveData>) {
            visit(d.MovePosition);
            visit(d.NearestUnit);
            visit(d.IgnoreNewRecruits);
            visit(d.InterUnitDistance);
            visit(d.LeaderUnitTag);
            visit(d.AlwaysRunning);
            visit(d.CanExplore);
        } else if constexpr (std::is_same_v<T, MoveUnitData>) {
            visit(d.UnitList);
            visit(d.Location);
            visit(d.Release);
            visit(d.AllowDanger);
            visit(d.Range);
        } else if constexpr (std::is_same_v<T, LockUnitsData>) {
            visit(d.Lock);
            visit(d.SendReadySignal);
        } else if constexpr (std::is_same_v<T, PurchasePlotData>) {
            visit(d.ActualCity);
            visit(d.Position);
            visit(d.Contract);
        } else if constexpr (std::is_same_v<T, CancelContractData>) {
            visit(d.ContractId);
        } else if constexpr (std::is_same_v<T, HasPlayerAbilityData>) {
            visit(d.FailIfNone);
            visit(d.BuildersMakeWonders);
            visit(d.BuildersMakeDistricts);
        } else if constexpr (std::is_same_v<T, AddGoalTechData>) {
            visit(d.GoalUnits);
            visit(d.GoalBuildings);
            visit(d.GoalImprovements);
            visit(d.GoalPlot);
            visit(d.GoalTechs);
            visit(d.PassAll);
            visit(d.GoalCivics);
            visit(d.ContractIds);
            visit(d.PresentValue);
        } else if constexpr (std::is_same_v<T, BuildImprovementData>) {
            visit(d.WorkerList);
            visit(d.ImprovementLocation);
            visit(d.ImprovementList);
            visit(d.Release);
            visit(d.BuilderLocation);
        } else if constexpr (std::is_same_v<T, BuildProductionData>) {
            visit(d.Location);
            visit(d.Release);
        } else if constexpr (std::is_same_v<T, CheckPlotData>) {
            visit(d.PlotToCheck);
            visit(d.DistrictToCheck);
            visit(d.BuildingsToCheck);
            visit(d.ImprovementsToCheck);
            visit(d.HarvestResource);
            visit(d.BuilderList);
            visit(d.PlotToMove);
        } else if constexpr (std::is_same_v<T, CityAttackUnitsData>) {
            visit(d.PreferredTag);
        } else if constexpr (std::is_same_v<T, ClearPlotData>) {
            visit(d.BuilderUnit);
            visit(d.ReleaseWhenDone);
            visit(d.PlotToClear);
            visit(d.ResourceHarvesting);
        } else if constexpr (std::is_same_v<T, ReservePlotData>) {
            visit(d.PlotToCheck);
            visit(d.ActualCity);
            visit(d.ReservationValue);
            visit(d.ReservationTag);
        } else if constexpr (std::is_same_v<T, IsAtWarData>) {
            visit(d.MinimumNeeded);
            visit(d.IncludeBarbarians);
            visit(d.WithOperationTarget);
            visit(d.SkipMinors);
        } else if constexpr (std::is_same_v<T, MakeFormationData>) {
            visit(d.DestroyFormation);
            visit(d.CombatUnitTag);
            visit(d.CivilianUnitTag);
            visit(d.SupportUnitTag);
            visit(d.NavalUnitTag);
        } else if constexpr (std::is_same_v<T, NotifyOwnerData>) {
            visit(d.ExtraData);
        } else if constexpr (std::is_same_v<T, FindTargetsData>) {
            visit(d.NearestOwnedCity);
            visit(d.District);
            visit(d.Buildings);
            visit(d.ContractValue);
        } else if constexpr (std::is_same_v<T, FindUnitsData>) {
            visit(d.NeededUnits);
            visit(d.GoalLocation);
            visit(d.LocatedUnits);
            visit(d.UpgradeableUnits);
            visit(d.UnitTypeName);
        } else if constexpr (std::is_same_v<T, OperationChangeTargetData>) {
            visit(d.StrengthWithBackup);
            visit(d.StrengthForFailure);
            visit(d.FailOnInvalid);
            visit(d.RequiredAiTag);
            visit(d.AlwaysSwap);
        } else if constexpr (std::is_same_v<T, BuildFromCityData>) {
            visit(d.DesiredUnits);
            visit(d.DesiredBuildings);
            visit(d.RequiredCity);
            visit(d.ReleaseUnitWhenBuilt);
            visit(d.ContractId);
            visit(d.ContractPriority);
            visit(d.DesiredDistricts);
            visit(d.DesiredLocation);
            visit(d.PresentValue);
        } else if constexpr (std::is_same_v<T, RecruitUnitsData>) {
            visit(d.OperationInProgress);
            visit(d.UnitContract);
            visit(d.AllowedRange);
            visit(d.AllowCreation);
            visit(d.RecruitValue);
            visit(d.TimeLimit);
            visit(d.AllowStealing);
            visit(d.AllowLevying);
        } else if constexpr (std::is_same_v<T, BarbarianRecruitData>) {
            visit(d.TribeNumber);
            visit(d.NumMelee);
            visit(d.NumRanged);
            visit(d.NumSiege);
            visit(d.NumSupport);
            visit(d.RaidingParty);
        } else if constexpr (std::is_same_v<T, BarbarianSpawnRateData>) {
            visit(d.TribeNumber);
            visit(d.NewRate);
            visit(d.RaidingForce);
        } else if constexpr (std::is_same_v<T, BarbarianRaidingScoreData>) {
            visit(d.TribeNumber);
            visit(d.NeededScore);
            visit(d.SignalAtStart);
        } else static_assert(std::is_same_v<T, std::monostate>);
    }, node.value);
}

template<class T>
constexpr DataTypes fieldKind() {
    using enum DataTypes;
    if constexpr (std::is_same_v<T, int>) return INT_DATA;
    else if constexpr (std::is_same_v<T, bool>) return BOOL_DATA;
    else if constexpr (std::is_same_v<T, String::Basic>) return STRING_DATA;
    else if constexpr (std::is_same_v<T, PlotCoord>) return MAP_POINT_DATA;
    else if constexpr (std::is_same_v<T, FixedPointT<8>>) return FIXED_POINT_DATA;
    else if constexpr (std::is_same_v<T, PriorityList<UnitTypes>>) return UNIT_LIST;
    else if constexpr (std::is_same_v<T, PriorityList<TechTypes>>) return TECH_LIST;
    else if constexpr (std::is_same_v<T, PriorityList<BuildingTypes>>) return BUILDING_LIST;
    else if constexpr (std::is_same_v<T, PriorityList<ImprovementTypes>>) return IMPROVEMENT_LIST;
    else if constexpr (std::is_same_v<T, PriorityList<unsigned>>) return ID_LIST;
    else if constexpr (std::is_same_v<T, PriorityList<DistrictTypes>>) return DISTRICT_LIST;
    else {
        static_assert(std::is_same_v<T, PriorityList<CivicTypes>>);
        return CIVICS_LIST;
    }
}

} // namespace

void NodeDefinition::validateSharedTypes() const {
    // Reinit casts through the blackboard's untyped list index. Check the
    // serialized type before binding any handles, including sparse slots.
    visitHandles(Data, [&]<class T>(const SharedData<T>& field) {
        if (field.Index() != UINT32_MAX && field.DataType() != int(fieldKind<StoredValue<T>>()))
            throw std::invalid_argument("incorrect XP2 blackboard type");
    });
}

std::array<NodeDefinition::Slot, 9> NodeDefinition::sharedSlots() const {
    std::array<Slot, 9> slots{};
    unsigned i = 0;
    visitHandles(Data, [&]<class T>(const SharedData<T>& field) {
        auto& slot = slots.at(i++);
        slot.kind = fieldKind<StoredValue<T>>();
        if (field.fields().m_storage) {
            slot.type = field.DataType();
            slot.index = field.Index();
        }
    });
    return slots;
}

// XP2 addresses Data + 16*i directly. Only the active variant's SharedData
// prefix is addressable here, including unbound slots and sparse DefnIds.
// Linux XP2 template NodeDefinition.Get
template<class T>
SharedData<T>& NodeDefinition::Get(unsigned i) {
    SharedData<T>* result = nullptr;
    unsigned slot = 0;
    visitHandles(Data, [&]<class U>(SharedData<U>& field) {
        if (slot++ != i) return;
        if constexpr (std::is_same_v<T, StoredValue<U>>) result = &field.handle();
        else throw std::bad_variant_access{};
    });
    if (!result) throw std::out_of_range("behavior tree shared data slot");
    return *result;
}

template SharedData<PriorityList<UnitTypes>>& NodeDefinition::Get<PriorityList<UnitTypes>>(unsigned);
template SharedData<PriorityList<TechTypes>>& NodeDefinition::Get<PriorityList<TechTypes>>(unsigned);
template SharedData<PriorityList<BuildingTypes>>& NodeDefinition::Get<PriorityList<BuildingTypes>>(unsigned);
template SharedData<int>& NodeDefinition::Get<int>(unsigned);
template SharedData<bool>& NodeDefinition::Get<bool>(unsigned);
template SharedData<PlotCoord>& NodeDefinition::Get<PlotCoord>(unsigned);
template SharedData<String::Basic>& NodeDefinition::Get<String::Basic>(unsigned);
template SharedData<PriorityList<ImprovementTypes>>& NodeDefinition::Get<PriorityList<ImprovementTypes>>(unsigned);
template SharedData<PriorityList<unsigned>>& NodeDefinition::Get<PriorityList<unsigned>>(unsigned);
template SharedData<FixedPointT<8>>& NodeDefinition::Get<FixedPointT<8>>(unsigned);
template SharedData<PriorityList<DistrictTypes>>& NodeDefinition::Get<PriorityList<DistrictTypes>>(unsigned);
template SharedData<PriorityList<CivicTypes>>& NodeDefinition::Get<PriorityList<CivicTypes>>(unsigned);

} // namespace GameCore::AI::BehaviorTree
