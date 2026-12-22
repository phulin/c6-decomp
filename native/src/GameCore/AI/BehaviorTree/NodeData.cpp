#include "GameCore/AI/BehaviorTree/NodeData.hpp"
#include "GameCore/AI/BehaviorTree/NodeTypes.hpp"
#include "GameCore/AI/BehaviorTree/SharedData.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26ec930
void NodeData::SyncNodeData(NODE_TYPE node, Blackboard& blackboard) {
    if (node == NT_CONCURRENT) {
        ConcurrentNode.MaxFailures.Reinit(blackboard);
        ConcurrentNode.ExitOnSuccess.Reinit(blackboard);
        return;
    }
    if (node == NT_PRIORITY) return;
    if (node == NT_SEQUENCE) return SequenceNode.Looping.Reinit(blackboard);
    if (node == NT_ADDGOALTECH) {
        AddGoalTech.GoalUnits.Reinit(blackboard);
        AddGoalTech.GoalBuildings.Reinit(blackboard);
        AddGoalTech.GoalImprovements.Reinit(blackboard);
        AddGoalTech.GoalPlot.Reinit(blackboard);
        AddGoalTech.GoalTechs.Reinit(blackboard);
        AddGoalTech.PassAll.Reinit(blackboard);
        AddGoalTech.GoalCivics.Reinit(blackboard);
        AddGoalTech.ContractIds.Reinit(blackboard);
        AddGoalTech.PresentValue.Reinit(blackboard);
        return;
    }
    if (node == NT_ARCHAEOLOGIST_DIG) return ArchaeologistDig.GoalPlot.Reinit(blackboard);
    if (node == NT_ARCHAEOLOGIST_DONATE) return;
    if (node == NT_BARBARIAN_RAID) {
        BarbarianRaiding.TribeNumber.Reinit(blackboard);
        BarbarianRaiding.NeededScore.Reinit(blackboard);
        BarbarianRaiding.SignalAtStart.Reinit(blackboard);
        return;
    }
    if (node == NT_BUILD_FROM_CITY) {
        BuildFromCity.DesiredUnits.Reinit(blackboard);
        BuildFromCity.DesiredBuildings.Reinit(blackboard);
        BuildFromCity.DesiredDistricts.Reinit(blackboard);
        BuildFromCity.DesiredLocation.Reinit(blackboard);
        BuildFromCity.PresentValue.Reinit(blackboard);
        BuildFromCity.RequiredCity.Reinit(blackboard);
        BuildFromCity.ReleaseUnitWhenBuilt.Reinit(blackboard);
        BuildFromCity.ContractId.Reinit(blackboard);
        BuildFromCity.ContractPriority.Reinit(blackboard);
        return;
    }
    if (node == NT_CITY_THREATENED) return;
    if (node == NT_CITY_CAN_ALPHA) return;
    if (node == NT_CITY_BUILD_RAILROAD) return CityBuildRailroad.NextPlot.Reinit(blackboard);
    if (node == NT_NAVAL_CHOOSE_TARGET) {
        NavalChooseTarget.DomainString.Reinit(blackboard);
        NavalChooseTarget.FailIfNoTarget.Reinit(blackboard);
        return;
    }
    if (node == NT_NAVAL_PATROL) return;
    if (node == NT_NAVAL_PILLAGE) return;
    if (node == NT_OPERATION_ATTACK) {
        OperationAttackUnits.LineOfMarch.Reinit(blackboard);
        OperationAttackUnits.NearbyUnits.Reinit(blackboard);
        return;
    }
    if (node == NT_OPERATION_CHANGE_TARGET) {
        OperationChangeTarget.StrengthWithBackup.Reinit(blackboard);
        OperationChangeTarget.StrengthForFailure.Reinit(blackboard);
        OperationChangeTarget.FailOnInvalid.Reinit(blackboard);
        OperationChangeTarget.RequiredAiTag.Reinit(blackboard);
        OperationChangeTarget.AlwaysSwap.Reinit(blackboard);
        return;
    }
    if (node == NT_OPERATION_IS_READY) return;
    if (node == NT_OPERATION_AIR_ATTACK) {
        OperationAirAssault.CombatDistrictPriority.Reinit(blackboard);
        OperationAirAssault.ImprovementPriority.Reinit(blackboard);
        OperationAirAssault.PassiveDistrictPriority.Reinit(blackboard);
        OperationAirAssault.AirBomberUnitType.Reinit(blackboard);
        OperationAirAssault.PresentValue.Reinit(blackboard);
        return;
    }
    if (node == NT_OPERATION_CITY_ATTACK) return;
    if (node == NT_OPERATION_GARRISON_CITY) return;
    if (node == NT_OPERATION_PILLAGE) {
        OperationPillage.PillageDistricts.Reinit(blackboard);
        OperationPillage.PillageImprovements.Reinit(blackboard);
        OperationPillage.GoodyHuts.Reinit(blackboard);
        return;
    }
    if (node == NT_OPERATION_PROTECT) {
        OperationProtectUnits.ProtectPercent.Reinit(blackboard);
        OperationProtectUnits.ProtectOutsideRange.Reinit(blackboard);
        return;
    }
    if (node == NT_OPERATION_SIEGE_CITY) return;
    if (node == NT_OPERATION_MOVE) {
        OperationMove.MovePosition.Reinit(blackboard);
        OperationMove.NearestUnit.Reinit(blackboard);
        OperationMove.IgnoreNewRecruits.Reinit(blackboard);
        OperationMove.InterUnitDistance.Reinit(blackboard);
        OperationMove.LeaderUnitTag.Reinit(blackboard);
        OperationMove.AlwaysRunning.Reinit(blackboard);
        OperationMove.CanExplore.Reinit(blackboard);
        return;
    }
    if (node == NT_OPERATION_NAVAL_ESCORT) return OperationNavalEscort.MovePosition.Reinit(blackboard);
    if (node == NT_CONTRACT_DECORATOR) {
        Contracts.Contract.Reinit(blackboard);
        Contracts.MultiContracts.Reinit(blackboard);
        Contracts.TurnsUntilRun.Reinit(blackboard);
        Contracts.BlockWhileRunning.Reinit(blackboard);
        Contracts.TurnsRemaining.Reinit(blackboard);
        return;
    }
    if (node == NT_DECODE_TRIGGER) {
        DecodeTrigger.OutputUnits.Reinit(blackboard);
        DecodeTrigger.OutputBuildings.Reinit(blackboard);
        DecodeTrigger.OutputImprovements.Reinit(blackboard);
        DecodeTrigger.OutputDistricts.Reinit(blackboard);
        DecodeTrigger.OutputCity.Reinit(blackboard);
        DecodeTrigger.OutputLocation.Reinit(blackboard);
        DecodeTrigger.OutputTech.Reinit(blackboard);
        DecodeTrigger.OutputCivic.Reinit(blackboard);
        DecodeTrigger.OutputPresentValue.Reinit(blackboard);
        return;
    }
    if (node == NT_DIPLOMACY) {
        Diplomacy.DesiresDenouncement.Reinit(blackboard);
        Diplomacy.HasDenounced.Reinit(blackboard);
        Diplomacy.DesiresWarDeclaration.Reinit(blackboard);
        Diplomacy.IsAtWar.Reinit(blackboard);
        Diplomacy.PresentValue.Reinit(blackboard);
        Diplomacy.Contract.Reinit(blackboard);
        return;
    }
    if (node == NT_FINDUNIT) {
        FindUnits.NeededUnits.Reinit(blackboard);
        FindUnits.UpgradeableUnits.Reinit(blackboard);
        FindUnits.GoalLocation.Reinit(blackboard);
        FindUnits.LocatedUnits.Reinit(blackboard);
        FindUnits.UnitTypeName.Reinit(blackboard);
        return;
    }
    if (node == NT_NOTIFY_OWNER) return NotifyOwner.ExtraData.Reinit(blackboard);
    if (node == NT_BARBARIAN_SPAWN) {
        BarbarianSpawn.TribeNumber.Reinit(blackboard);
        BarbarianSpawn.NewRate.Reinit(blackboard);
        BarbarianSpawn.RaidingForce.Reinit(blackboard);
        return;
    }
    if (node == NT_PLAYER_ABILITY_DECORATOR) {
        HasPlayerAbility.FailIfNone.Reinit(blackboard);
        HasPlayerAbility.BuildersMakeWonders.Reinit(blackboard);
        HasPlayerAbility.BuildersMakeDistricts.Reinit(blackboard);
        return;
    }
    if (node == NT_RECRUIT_UNITS) {
        RecruitUnits.OperationInProgress.Reinit(blackboard);
        RecruitUnits.UnitContract.Reinit(blackboard);
        RecruitUnits.AllowedRange.Reinit(blackboard);
        RecruitUnits.AllowCreation.Reinit(blackboard);
        RecruitUnits.RecruitValue.Reinit(blackboard);
        RecruitUnits.TimeLimit.Reinit(blackboard);
        RecruitUnits.AllowStealing.Reinit(blackboard);
        RecruitUnits.AllowLevying.Reinit(blackboard);
        return;
    }
    if (node == NT_RESERVE_PLOT) {
        ReservePlot.PlotToCheck.Reinit(blackboard);
        ReservePlot.ActualCity.Reinit(blackboard);
        ReservePlot.ReservationValue.Reinit(blackboard);
        ReservePlot.ReservationTag.Reinit(blackboard);
        return;
    }
    if (node == NT_RUNTREE) {
        RunBehaviorTree.BehaviorTreeName.Reinit(blackboard);
        RunBehaviorTree.BehaviorTreeDataTag.Reinit(blackboard);
        return;
    }
    if (node == NT_CHOOSE_CITY) {
        ChooseCity.BuildingList.Reinit(blackboard);
        ChooseCity.ChosenCityId.Reinit(blackboard);
        ChooseCity.NeededDistrict.Reinit(blackboard);
        ChooseCity.DistrictLocation.Reinit(blackboard);
        ChooseCity.WonderLocation.Reinit(blackboard);
        return;
    }
    if (node == NT_BUILDIMPROVEMENT) {
        BuildImprovement.WorkerList.Reinit(blackboard);
        BuildImprovement.ImprovementList.Reinit(blackboard);
        BuildImprovement.ImprovementLocation.Reinit(blackboard);
        BuildImprovement.Release.Reinit(blackboard);
        BuildImprovement.BuilderLocation.Reinit(blackboard);
        return;
    }
    if (node == NT_BUILDMILITARYIMPROVEMENT) {
        BuildMilitaryImprovement.DefensiveBuilding.Reinit(blackboard);
        BuildMilitaryImprovement.ImprovementName.Reinit(blackboard);
        return;
    }
    if (node == NT_BUILDPRODUCTION) {
        BuildProduction.Location.Reinit(blackboard);
        BuildProduction.Release.Reinit(blackboard);
        return;
    }
    if (node == NT_LOCK_UNITS) {
        LockUnits.Lock.Reinit(blackboard);
        LockUnits.SendReadySignal.Reinit(blackboard);
        return;
    }
    if (node == NT_MAKE_FORMATION) {
        MakeFormation.DestroyFormation.Reinit(blackboard);
        MakeFormation.CombatUnitTag.Reinit(blackboard);
        MakeFormation.CivilianUnitTag.Reinit(blackboard);
        MakeFormation.SupportUnitTag.Reinit(blackboard);
        MakeFormation.NavalUnitTag.Reinit(blackboard);
        return;
    }
    if (node == NT_MOVEUNIT) {
        MoveUnit.UnitList.Reinit(blackboard);
        MoveUnit.Location.Reinit(blackboard);
        MoveUnit.Release.Reinit(blackboard);
        MoveUnit.AllowDanger.Reinit(blackboard);
        MoveUnit.Range.Reinit(blackboard);
        return;
    }
    if (node == NT_PROTECT_UNIT) {
        ProtectUnit.UnitList.Reinit(blackboard);
        ProtectUnit.DamagePercentage.Reinit(blackboard);
        return;
    }
    if (node == NT_PURCHASE_PLOT) {
        PurchasePlot.ActualCity.Reinit(blackboard);
        PurchasePlot.Position.Reinit(blackboard);
        PurchasePlot.Contract.Reinit(blackboard);
        return;
    }
    if (node == NT_NOT) return;
    if (node == NT_TURNLIMIT_DECORATOR) {
        TurnLimit.TurnLimit.Reinit(blackboard);
        TurnLimit.FailAtLimit.Reinit(blackboard);
        TurnLimit.TurnLimitIsMinimum.Reinit(blackboard);
        return;
    }
    if (node == NT_OPERATION_MOVE_ATTACK) {
        OperationAttackUnits.NearbyUnits.Reinit(blackboard);
        OperationAttackUnits.LineOfMarch.Reinit(blackboard);
        OperationAttackUnits.AllowUnequalAttacks.Reinit(blackboard);
        OperationAttackUnits.AlwaysRunning.Reinit(blackboard);
        OperationAttackUnits.NearTarget.Reinit(blackboard);
        return;
    }
    if (node == NT_CHOOSE_IMPROVEMENT) {
        ChooseImprovement.ImprovementList.Reinit(blackboard);
        ChooseImprovement.BuilderList.Reinit(blackboard);
        ChooseImprovement.ImprovementLocation.Reinit(blackboard);
        ChooseImprovement.Improvement.Reinit(blackboard);
        return;
    }
    if (node == NT_CANCEL_CONTRACT) return CancelContract.ContractId.Reinit(blackboard);
    if (node == NT_DIFFICULTY_DECORATOR) {
        InDifficulty.LowEndDifficulty.Reinit(blackboard);
        InDifficulty.HighEndDifficulty.Reinit(blackboard);
        InDifficulty.ApplyToOpponent.Reinit(blackboard);
        InDifficulty.FailIfOutside.Reinit(blackboard);
        return;
    }
    if (node == NT_HAS_GREAT_PERSON) return HasGreatPerson.GreatPerson.Reinit(blackboard);
    if (node == NT_USE_GREAT_PERSON) return;
    if (node == NT_HAS_INQUISITION) return HasInquisition.Unused.Reinit(blackboard);
    if (node == NT_LAUNCH_INQUISITION) return LaunchInquisition.Units.Reinit(blackboard);
    if (node == NT_WILL_USE_NUKES) return;
    if (node == NT_OPERATION_LAUNCH_NUKES) return LaunchNukes.TargetUnits.Reinit(blackboard);
    if (node == NT_SETTLE_ACTION) return SettleAction.SettlerUnit.Reinit(blackboard);
    if (node == NT_SPY_CHOOSE_MISSION) {
        SpyChooseMission.SpyOperation.Reinit(blackboard);
        SpyChooseMission.MinimumOdds.Reinit(blackboard);
        return;
    }
    if (node == NT_SPY_DO_OPERATION) {
        SpyDoOperation.SpyOperation.Reinit(blackboard);
        SpyDoOperation.AllowGainSources.Reinit(blackboard);
        SpyDoOperation.MinimumOdds.Reinit(blackboard);
        return;
    }
    if (node == NT_SPY_MOVE_TO_CITY) {
        SpyMoveToCity.CityLocation.Reinit(blackboard);
        SpyMoveToCity.GoHome.Reinit(blackboard);
        return;
    }
    if (node == NT_CHECK_PLOT) {
        CheckPlot.PlotToCheck.Reinit(blackboard);
        CheckPlot.DistrictToCheck.Reinit(blackboard);
        CheckPlot.BuildingsToCheck.Reinit(blackboard);
        CheckPlot.ImprovementsToCheck.Reinit(blackboard);
        CheckPlot.HarvestResource.Reinit(blackboard);
        CheckPlot.BuilderList.Reinit(blackboard);
        CheckPlot.PlotToMove.Reinit(blackboard);
        return;
    }
    if (node == NT_CLEAR_PLOT) {
        ClearPlot.BuilderUnit.Reinit(blackboard);
        ClearPlot.ReleaseWhenDone.Reinit(blackboard);
        ClearPlot.PlotToClear.Reinit(blackboard);
        ClearPlot.ResourceHarvesting.Reinit(blackboard);
        return;
    }
    if (node == NT_BARBARIAN_RECRUIT) {
        BarbarianRecruit.TribeNumber.Reinit(blackboard);
        BarbarianRecruit.NumMelee.Reinit(blackboard);
        BarbarianRecruit.NumRanged.Reinit(blackboard);
        BarbarianRecruit.NumSiege.Reinit(blackboard);
        BarbarianRecruit.NumSupport.Reinit(blackboard);
        BarbarianRecruit.RaidingParty.Reinit(blackboard);
        return;
    }
    if (node == NT_INTERVAL_DECORATOR) return Interval.IntervalDuration.Reinit(blackboard);
    if (node == NT_CITY_ATTACK_UNITS) return CityAttackUnits.PreferredTag.Reinit(blackboard);
    if (node == NT_IS_AT_WAR) {
        IsAtWar.MinimumNeeded.Reinit(blackboard);
        IsAtWar.IncludeBarbarians.Reinit(blackboard);
        IsAtWar.WithOperationTarget.Reinit(blackboard);
        IsAtWar.SkipMinors.Reinit(blackboard);
        return;
    }
    if (node == NT_IS_NEAR_FALLOUT) return IsNearFallout.Range.Reinit(blackboard);
    if (node == NT_LUA_SCRIPT) return LuaScript.FunctionName.Reinit(blackboard);
    if (node == NT_FIND_TARGETS) {
        FindTargets.NearestOwnedCity.Reinit(blackboard);
        FindTargets.District.Reinit(blackboard);
        FindTargets.Buildings.Reinit(blackboard);
        FindTargets.ContractValue.Reinit(blackboard);
        return;
    }
    if (node == NT_HAS_VALID_TARGET) return;
    if (node == NT_UPGRADE_UNITS) return UpgradeUnits.CanDelete.Reinit(blackboard);
}

// Linux XP2 RVA 0x26ed440
void NodeData::UninitializeData(NODE_TYPE node) {
    if (node == NT_CONCURRENT) {
        ConcurrentNode.MaxFailures.Release();
        ConcurrentNode.ExitOnSuccess.Release();
        return;
    }
    if (node == NT_PRIORITY) return;
    if (node == NT_SEQUENCE) return SequenceNode.Looping.Release();
    if (node == NT_ADDGOALTECH) {
        AddGoalTech.GoalUnits.Release();
        AddGoalTech.GoalBuildings.Release();
        AddGoalTech.GoalImprovements.Release();
        AddGoalTech.GoalPlot.Release();
        AddGoalTech.GoalTechs.Release();
        AddGoalTech.PassAll.Release();
        AddGoalTech.GoalCivics.Release();
        AddGoalTech.ContractIds.Release();
        AddGoalTech.PresentValue.Release();
        return;
    }
    if (node == NT_ARCHAEOLOGIST_DIG) return ArchaeologistDig.GoalPlot.Release();
    if (node == NT_ARCHAEOLOGIST_DONATE) return;
    if (node == NT_BARBARIAN_RAID) {
        BarbarianRaiding.TribeNumber.Release();
        BarbarianRaiding.NeededScore.Release();
        BarbarianRaiding.SignalAtStart.Release();
        return;
    }
    if (node == NT_BUILD_FROM_CITY) {
        BuildFromCity.DesiredUnits.Release();
        BuildFromCity.DesiredBuildings.Release();
        BuildFromCity.DesiredDistricts.Release();
        BuildFromCity.DesiredLocation.Release();
        BuildFromCity.PresentValue.Release();
        BuildFromCity.RequiredCity.Release();
        BuildFromCity.ReleaseUnitWhenBuilt.Release();
        BuildFromCity.ContractId.Release();
        BuildFromCity.ContractPriority.Release();
        return;
    }
    if (node == NT_CITY_THREATENED) return;
    if (node == NT_CITY_CAN_ALPHA) return;
    if (node == NT_CITY_BUILD_RAILROAD) return CityBuildRailroad.NextPlot.Release();
    if (node == NT_NAVAL_CHOOSE_TARGET) {
        NavalChooseTarget.DomainString.Release();
        NavalChooseTarget.FailIfNoTarget.Release();
        return;
    }
    if (node == NT_NAVAL_PATROL) return;
    if (node == NT_NAVAL_PILLAGE) return;
    if (node == NT_OPERATION_ATTACK) {
        OperationAttackUnits.LineOfMarch.Release();
        OperationAttackUnits.NearbyUnits.Release();
        return;
    }
    if (node == NT_OPERATION_CHANGE_TARGET) {
        OperationChangeTarget.StrengthWithBackup.Release();
        OperationChangeTarget.StrengthForFailure.Release();
        OperationChangeTarget.FailOnInvalid.Release();
        OperationChangeTarget.RequiredAiTag.Release();
        OperationChangeTarget.AlwaysSwap.Release();
        return;
    }
    if (node == NT_OPERATION_IS_READY) return;
    if (node == NT_OPERATION_AIR_ATTACK) {
        OperationAirAssault.CombatDistrictPriority.Release();
        OperationAirAssault.ImprovementPriority.Release();
        OperationAirAssault.PassiveDistrictPriority.Release();
        OperationAirAssault.AirBomberUnitType.Release();
        OperationAirAssault.PresentValue.Release();
        return;
    }
    if (node == NT_OPERATION_CITY_ATTACK) return;
    if (node == NT_OPERATION_GARRISON_CITY) return;
    if (node == NT_OPERATION_PILLAGE) {
        OperationPillage.PillageDistricts.Release();
        OperationPillage.PillageImprovements.Release();
        OperationPillage.GoodyHuts.Release();
        return;
    }
    if (node == NT_OPERATION_PROTECT) {
        OperationProtectUnits.ProtectPercent.Release();
        OperationProtectUnits.ProtectOutsideRange.Release();
        return;
    }
    if (node == NT_OPERATION_SIEGE_CITY) return;
    if (node == NT_OPERATION_MOVE) {
        OperationMove.MovePosition.Release();
        OperationMove.NearestUnit.Release();
        OperationMove.IgnoreNewRecruits.Release();
        OperationMove.InterUnitDistance.Release();
        OperationMove.LeaderUnitTag.Release();
        OperationMove.AlwaysRunning.Release();
        OperationMove.CanExplore.Release();
        return;
    }
    if (node == NT_OPERATION_NAVAL_ESCORT) return OperationNavalEscort.MovePosition.Release();
    if (node == NT_CONTRACT_DECORATOR) {
        Contracts.Contract.Release();
        Contracts.MultiContracts.Release();
        Contracts.TurnsUntilRun.Release();
        Contracts.BlockWhileRunning.Release();
        Contracts.TurnsRemaining.Release();
        return;
    }
    if (node == NT_DECODE_TRIGGER) {
        DecodeTrigger.OutputUnits.Release();
        DecodeTrigger.OutputBuildings.Release();
        DecodeTrigger.OutputImprovements.Release();
        DecodeTrigger.OutputDistricts.Release();
        DecodeTrigger.OutputCity.Release();
        DecodeTrigger.OutputLocation.Release();
        DecodeTrigger.OutputTech.Release();
        DecodeTrigger.OutputCivic.Release();
        DecodeTrigger.OutputPresentValue.Release();
        return;
    }
    if (node == NT_DIPLOMACY) {
        Diplomacy.DesiresDenouncement.Release();
        Diplomacy.HasDenounced.Release();
        Diplomacy.DesiresWarDeclaration.Release();
        Diplomacy.IsAtWar.Release();
        Diplomacy.PresentValue.Release();
        Diplomacy.Contract.Release();
        return;
    }
    if (node == NT_FINDUNIT) {
        FindUnits.NeededUnits.Release();
        FindUnits.UpgradeableUnits.Release();
        FindUnits.GoalLocation.Release();
        FindUnits.LocatedUnits.Release();
        FindUnits.UnitTypeName.Release();
        return;
    }
    if (node == NT_NOTIFY_OWNER) return NotifyOwner.ExtraData.Release();
    if (node == NT_BARBARIAN_SPAWN) {
        BarbarianSpawn.TribeNumber.Release();
        BarbarianSpawn.NewRate.Release();
        BarbarianSpawn.RaidingForce.Release();
        return;
    }
    if (node == NT_PLAYER_ABILITY_DECORATOR) {
        HasPlayerAbility.FailIfNone.Release();
        HasPlayerAbility.BuildersMakeWonders.Release();
        HasPlayerAbility.BuildersMakeDistricts.Release();
        return;
    }
    if (node == NT_RECRUIT_UNITS) {
        RecruitUnits.OperationInProgress.Release();
        RecruitUnits.UnitContract.Release();
        RecruitUnits.AllowedRange.Release();
        RecruitUnits.AllowCreation.Release();
        RecruitUnits.RecruitValue.Release();
        RecruitUnits.TimeLimit.Release();
        RecruitUnits.AllowStealing.Release();
        RecruitUnits.AllowLevying.Release();
        return;
    }
    if (node == NT_RESERVE_PLOT) {
        ReservePlot.PlotToCheck.Release();
        ReservePlot.ActualCity.Release();
        ReservePlot.ReservationValue.Release();
        ReservePlot.ReservationTag.Release();
        return;
    }
    if (node == NT_RUNTREE) {
        RunBehaviorTree.BehaviorTreeName.Release();
        RunBehaviorTree.BehaviorTreeDataTag.Release();
        return;
    }
    if (node == NT_CHOOSE_CITY) {
        ChooseCity.BuildingList.Release();
        ChooseCity.ChosenCityId.Release();
        ChooseCity.NeededDistrict.Release();
        ChooseCity.DistrictLocation.Release();
        ChooseCity.WonderLocation.Release();
        return;
    }
    if (node == NT_BUILDIMPROVEMENT) {
        BuildImprovement.WorkerList.Release();
        BuildImprovement.ImprovementList.Release();
        BuildImprovement.ImprovementLocation.Release();
        BuildImprovement.Release.Release();
        BuildImprovement.BuilderLocation.Release();
        return;
    }
    if (node == NT_BUILDMILITARYIMPROVEMENT) {
        BuildMilitaryImprovement.DefensiveBuilding.Release();
        BuildMilitaryImprovement.ImprovementName.Release();
        return;
    }
    if (node == NT_BUILDPRODUCTION) {
        BuildProduction.Location.Release();
        BuildProduction.Release.Release();
        return;
    }
    if (node == NT_LOCK_UNITS) {
        LockUnits.Lock.Release();
        LockUnits.SendReadySignal.Release();
        return;
    }
    if (node == NT_MAKE_FORMATION) {
        MakeFormation.DestroyFormation.Release();
        MakeFormation.CombatUnitTag.Release();
        MakeFormation.CivilianUnitTag.Release();
        MakeFormation.SupportUnitTag.Release();
        MakeFormation.NavalUnitTag.Release();
        return;
    }
    if (node == NT_MOVEUNIT) {
        MoveUnit.UnitList.Release();
        MoveUnit.Location.Release();
        MoveUnit.Release.Release();
        MoveUnit.AllowDanger.Release();
        MoveUnit.Range.Release();
        return;
    }
    if (node == NT_PROTECT_UNIT) {
        ProtectUnit.UnitList.Release();
        ProtectUnit.DamagePercentage.Release();
        return;
    }
    if (node == NT_PURCHASE_PLOT) {
        PurchasePlot.ActualCity.Release();
        PurchasePlot.Position.Release();
        PurchasePlot.Contract.Release();
        return;
    }
    if (node == NT_NOT) return;
    if (node == NT_TURNLIMIT_DECORATOR) {
        TurnLimit.TurnLimit.Release();
        TurnLimit.FailAtLimit.Release();
        TurnLimit.TurnLimitIsMinimum.Release();
        return;
    }
    if (node == NT_OPERATION_MOVE_ATTACK) {
        OperationAttackUnits.NearbyUnits.Release();
        OperationAttackUnits.LineOfMarch.Release();
        OperationAttackUnits.AllowUnequalAttacks.Release();
        OperationAttackUnits.AlwaysRunning.Release();
        OperationAttackUnits.NearTarget.Release();
        return;
    }
    if (node == NT_CHOOSE_IMPROVEMENT) {
        ChooseImprovement.ImprovementList.Release();
        ChooseImprovement.BuilderList.Release();
        ChooseImprovement.ImprovementLocation.Release();
        ChooseImprovement.Improvement.Release();
        return;
    }
    if (node == NT_CANCEL_CONTRACT) return CancelContract.ContractId.Release();
    if (node == NT_DIFFICULTY_DECORATOR) {
        InDifficulty.LowEndDifficulty.Release();
        InDifficulty.HighEndDifficulty.Release();
        InDifficulty.ApplyToOpponent.Release();
        InDifficulty.FailIfOutside.Release();
        return;
    }
    if (node == NT_HAS_GREAT_PERSON) return HasGreatPerson.GreatPerson.Release();
    if (node == NT_USE_GREAT_PERSON) return;
    if (node == NT_HAS_INQUISITION) return HasInquisition.Unused.Release();
    if (node == NT_LAUNCH_INQUISITION) return LaunchInquisition.Units.Release();
    if (node == NT_WILL_USE_NUKES) return;
    if (node == NT_OPERATION_LAUNCH_NUKES) return LaunchNukes.TargetUnits.Release();
    if (node == NT_SETTLE_ACTION) return SettleAction.SettlerUnit.Release();
    if (node == NT_SPY_CHOOSE_MISSION) {
        SpyChooseMission.SpyOperation.Release();
        SpyChooseMission.MinimumOdds.Release();
        return;
    }
    if (node == NT_SPY_DO_OPERATION) {
        SpyDoOperation.SpyOperation.Release();
        SpyDoOperation.AllowGainSources.Release();
        SpyDoOperation.MinimumOdds.Release();
        return;
    }
    if (node == NT_SPY_MOVE_TO_CITY) {
        SpyMoveToCity.CityLocation.Release();
        SpyMoveToCity.GoHome.Release();
        return;
    }
    if (node == NT_CHECK_PLOT) {
        CheckPlot.PlotToCheck.Release();
        CheckPlot.DistrictToCheck.Release();
        CheckPlot.BuildingsToCheck.Release();
        CheckPlot.ImprovementsToCheck.Release();
        CheckPlot.HarvestResource.Release();
        CheckPlot.BuilderList.Release();
        CheckPlot.PlotToMove.Release();
        return;
    }
    if (node == NT_CLEAR_PLOT) {
        ClearPlot.BuilderUnit.Release();
        ClearPlot.ReleaseWhenDone.Release();
        ClearPlot.PlotToClear.Release();
        ClearPlot.ResourceHarvesting.Release();
        return;
    }
    if (node == NT_BARBARIAN_RECRUIT) {
        BarbarianRecruit.TribeNumber.Release();
        BarbarianRecruit.NumMelee.Release();
        BarbarianRecruit.NumRanged.Release();
        BarbarianRecruit.NumSiege.Release();
        BarbarianRecruit.NumSupport.Release();
        BarbarianRecruit.RaidingParty.Release();
        return;
    }
    if (node == NT_INTERVAL_DECORATOR) return Interval.IntervalDuration.Release();
    if (node == NT_CITY_ATTACK_UNITS) return CityAttackUnits.PreferredTag.Release();
    if (node == NT_IS_AT_WAR) {
        IsAtWar.MinimumNeeded.Release();
        IsAtWar.IncludeBarbarians.Release();
        IsAtWar.WithOperationTarget.Release();
        IsAtWar.SkipMinors.Release();
        return;
    }
    if (node == NT_IS_NEAR_FALLOUT) return IsNearFallout.Range.Release();
    if (node == NT_LUA_SCRIPT) return LuaScript.FunctionName.Release();
    if (node == NT_FIND_TARGETS) {
        FindTargets.NearestOwnedCity.Release();
        FindTargets.District.Release();
        FindTargets.Buildings.Release();
        FindTargets.ContractValue.Release();
        return;
    }
    if (node == NT_HAS_VALID_TARGET) return;
    if (node == NT_UPGRADE_UNITS) return UpgradeUnits.CanDelete.Release();
}

} // namespace GameCore::AI::BehaviorTree
