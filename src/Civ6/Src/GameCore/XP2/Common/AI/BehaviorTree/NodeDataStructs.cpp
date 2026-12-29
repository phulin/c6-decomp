#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Reconstruction/src/GameCore/AI/BehaviorTree/NodeTypes.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"

#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.parts/UnitAiType.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.parts/Difficulty.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiType.parts/UnitAiType.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

OStream& operator<<(OStream&, const GameCore::DomainTypes&);
IStream& operator>>(IStream&, GameCore::DomainTypes&);
OStream& operator<<(OStream&, const GameCore::PlayerTypes&);
IStream& operator>>(IStream&, GameCore::PlayerTypes&);
OStream& operator<<(OStream&, const GameCore::UnitTypes&);
IStream& operator>>(IStream&, GameCore::UnitTypes&);

template<class T>
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::SharedData<T>& field) {
    field.Write(stream);
    return stream;
}

template<class T>
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::SharedData<T>& field) {
    field.Read(stream);
    return stream;
}

} // namespace Serialization

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26e9ff0
void NodeData::WriteNodeData(Serialization::OStream& stream, NODE_TYPE node) const {
    const int version = 33;
    stream << version;
    if (node == NT_CONCURRENT) {
        stream << ConcurrentNode.MaxFailures;
        stream << ConcurrentNode.ExitOnSuccess;
        stream << ConcurrentNode.CurrentFailures;
        stream << ConcurrentNode.LastChildIndex;
        return;
    }
    if (node == NT_PRIORITY) return;
    if (node == NT_SEQUENCE) {
        stream << SequenceNode.Looping;
        return;
    }
    if (node == NT_ADDGOALTECH) {
        stream << AddGoalTech.GoalUnits;
        stream << AddGoalTech.GoalBuildings;
        stream << AddGoalTech.GoalImprovements;
        stream << AddGoalTech.GoalPlot;
        stream << AddGoalTech.GoalTechs;
        stream << AddGoalTech.PassAll;
        stream << AddGoalTech.GoalCivics;
        stream << AddGoalTech.ContractIds;
        stream << AddGoalTech.PresentValue;
        stream << AddGoalTech.PresentValueAlreadyIncluded;
        stream << AddGoalTech.TechContract;
        Serialization::EnumToStream(stream, AddGoalTech.TechToResearch);
        stream << AddGoalTech.CivicContract;
        Serialization::EnumToStream(stream, AddGoalTech.CivicToResearch);
        Serialization::EnumToStream(stream, AddGoalTech.ContractOwner);
        return;
    }
    if (node == NT_ARCHAEOLOGIST_DIG) {
        stream << ArchaeologistDig.GoalPlot;
        stream << ArchaeologistDig.ChosenUnit;
        return;
    }
    if (node == NT_ARCHAEOLOGIST_DONATE) {
        stream << ArchaeologistDonate.ChosenUnit;
        return;
    }
    if (node == NT_BARBARIAN_RAID) {
        stream << BarbarianRaiding.TribeNumber;
        stream << BarbarianRaiding.NeededScore;
        stream << BarbarianRaiding.SignalAtStart;
        stream << BarbarianRaiding.HasSignaled;
        return;
    }
    if (node == NT_BUILD_FROM_CITY) {
        stream << BuildFromCity.DesiredUnits;
        stream << BuildFromCity.DesiredBuildings;
        stream << BuildFromCity.DesiredDistricts;
        stream << BuildFromCity.DesiredLocation;
        stream << BuildFromCity.PresentValue;
        stream << BuildFromCity.RequiredCity;
        stream << BuildFromCity.ReleaseUnitWhenBuilt;
        stream << BuildFromCity.ContractId;
        stream << BuildFromCity.ContractPriority;
        stream << BuildFromCity.UnitContract;
        stream << BuildFromCity.ChosenCity;
        stream << BuildFromCity.MakeContract;
        Serialization::EnumToStream(stream, BuildFromCity.ContractOwner);
        return;
    }
    if (node == NT_CITY_THREATENED) return;
    if (node == NT_CITY_CAN_ALPHA) return;
    if (node == NT_CITY_BUILD_RAILROAD) {
        stream << CityBuildRailroad.NextPlot;
        stream << CityBuildRailroad.OriginCity;
        stream << CityBuildRailroad.DestinationCity;
        return;
    }
    if (node == NT_NAVAL_CHOOSE_TARGET) {
        stream << NavalChooseTarget.DomainString;
        stream << NavalChooseTarget.FailIfNoTarget;
        stream << NavalChooseTarget.ActualDomain;
        stream << NavalChooseTarget.FoundValidTarget;
        return;
    }
    if (node == NT_NAVAL_PATROL) return;
    if (node == NT_NAVAL_PILLAGE) return;
    if (node == NT_OPERATION_ATTACK) {
        stream << OperationAttackUnits.LineOfMarch;
        stream << OperationAttackUnits.NearbyUnits;
        stream << OperationAttackUnits.EnemiesNear;
        return;
    }
    if (node == NT_OPERATION_CHANGE_TARGET) {
        stream << OperationChangeTarget.StrengthWithBackup;
        stream << OperationChangeTarget.StrengthForFailure;
        stream << OperationChangeTarget.FailOnInvalid;
        stream << OperationChangeTarget.RequiredAiTag;
        stream << OperationChangeTarget.AlwaysSwap;
        stream << OperationChangeTarget.Fighting;
        stream << OperationChangeTarget.SwapTarget;
        return;
    }
    if (node == NT_OPERATION_IS_READY) return;
    if (node == NT_OPERATION_AIR_ATTACK) {
        stream << OperationAirAssault.CombatDistrictPriority;
        stream << OperationAirAssault.ImprovementPriority;
        stream << OperationAirAssault.PassiveDistrictPriority;
        stream << OperationAirAssault.AirBomberUnitType;
        stream << OperationAirAssault.PresentValue;
        stream << OperationAirAssault.ContractId;
        return;
    }
    if (node == NT_OPERATION_CITY_ATTACK) return;
    if (node == NT_OPERATION_GARRISON_CITY) return;
    if (node == NT_OPERATION_PILLAGE) {
        stream << OperationPillage.PillageDistricts;
        stream << OperationPillage.PillageImprovements;
        stream << OperationPillage.GoodyHuts;
        return;
    }
    if (node == NT_OPERATION_PROTECT) {
        stream << OperationProtectUnits.ProtectPercent;
        stream << OperationProtectUnits.ProtectOutsideRange;
        stream << OperationProtectUnits.EndangeredUnits;
        return;
    }
    if (node == NT_OPERATION_SIEGE_CITY) return;
    if (node == NT_OPERATION_MOVE) {
        stream << OperationMove.MovePosition;
        stream << OperationMove.NearestUnit;
        stream << OperationMove.IgnoreNewRecruits;
        stream << OperationMove.InterUnitDistance;
        stream << OperationMove.LeaderUnitTag;
        stream << OperationMove.AlwaysRunning;
        stream << OperationMove.CanExplore;
        stream << OperationMove.GoodPosition;
        stream << OperationMove.RequestId;
        stream << OperationMove.VerifyRequestId;
        Serialization::WriteIndexToHash(stream, static_cast<uint>(OperationMove.LeaderAiType), Definitions::GetUnitAiTypeDefinitions());
        return;
    }
    if (node == NT_OPERATION_NAVAL_ESCORT) {
        stream << OperationNavalEscort.MovePosition;
        stream << OperationNavalEscort.EscortsNeeded;
        stream << OperationNavalEscort.EscortsRecruited;
        return;
    }
    if (node == NT_CONTRACT_DECORATOR) {
        stream << Contracts.Contract;
        stream << Contracts.MultiContracts;
        stream << Contracts.TurnsUntilRun;
        stream << Contracts.BlockWhileRunning;
        stream << Contracts.TurnsRemaining;
        stream << Contracts.TurnsRunning;
        return;
    }
    if (node == NT_DECODE_TRIGGER) {
        stream << DecodeTrigger.OutputUnits;
        stream << DecodeTrigger.OutputBuildings;
        stream << DecodeTrigger.OutputImprovements;
        stream << DecodeTrigger.OutputDistricts;
        stream << DecodeTrigger.OutputCity;
        stream << DecodeTrigger.OutputLocation;
        stream << DecodeTrigger.OutputTech;
        stream << DecodeTrigger.OutputCivic;
        stream << DecodeTrigger.OutputPresentValue;
        return;
    }
    if (node == NT_DIPLOMACY) {
        stream << Diplomacy.DesiresDenouncement;
        stream << Diplomacy.HasDenounced;
        stream << Diplomacy.DesiresWarDeclaration;
        stream << Diplomacy.IsAtWar;
        stream << Diplomacy.PresentValue;
        stream << Diplomacy.Contract;
        return;
    }
    if (node == NT_FINDUNIT) {
        stream << FindUnits.NeededUnits;
        stream << FindUnits.UpgradeableUnits;
        stream << FindUnits.GoalLocation;
        stream << FindUnits.LocatedUnits;
        stream << FindUnits.UnitTypeName;
        return;
    }
    if (node == NT_NOTIFY_OWNER) {
        stream << NotifyOwner.ExtraData;
        return;
    }
    if (node == NT_BARBARIAN_SPAWN) {
        stream << BarbarianSpawn.TribeNumber;
        stream << BarbarianSpawn.NewRate;
        stream << BarbarianSpawn.RaidingForce;
        return;
    }
    if (node == NT_PLAYER_ABILITY_DECORATOR) {
        stream << HasPlayerAbility.FailIfNone;
        stream << HasPlayerAbility.BuildersMakeWonders;
        stream << HasPlayerAbility.BuildersMakeDistricts;
        stream << HasPlayerAbility.HasPassed;
        return;
    }
    if (node == NT_RECRUIT_UNITS) {
        stream << RecruitUnits.OperationInProgress;
        stream << RecruitUnits.LastNumUnits;
        stream << RecruitUnits.CurNumUnits;
        stream << RecruitUnits.RecruitedToReady;
        stream << RecruitUnits.UnitContract;
        stream << RecruitUnits.AllowedRange;
        stream << RecruitUnits.AllowCreation;
        stream << RecruitUnits.RecruitValue;
        stream << RecruitUnits.TimeLimit;
        stream << RecruitUnits.AllowStealing;
        stream << RecruitUnits.AllowLevying;
        Serialization::WriteIndexToHash(stream, static_cast<uint>(RecruitUnits.UnitToMake), Definitions::GetUnitDefinitions());
        return;
    }
    if (node == NT_RESERVE_PLOT) {
        stream << ReservePlot.PlotToCheck;
        stream << ReservePlot.ActualCity;
        stream << ReservePlot.ReservationValue;
        stream << ReservePlot.ReservationTag;
        stream << ReservePlot.CityId;
        stream << ReservePlot.ReservedLoc;
        return;
    }
    if (node == NT_RUNTREE) {
        stream << RunBehaviorTree.BehaviorTreeName;
        stream << RunBehaviorTree.BehaviorTreeDataTag;
        stream << RunBehaviorTree.Initialized;
        stream << RunBehaviorTree.ChildTree;
        return;
    }
    if (node == NT_CHOOSE_CITY) {
        stream << ChooseCity.BuildingList;
        stream << ChooseCity.ChosenCityId;
        stream << ChooseCity.NeededDistrict;
        stream << ChooseCity.DistrictLocation;
        stream << ChooseCity.WonderLocation;
        stream << ChooseCity.NoTech;
        return;
    }
    if (node == NT_BUILDIMPROVEMENT) {
        stream << BuildImprovement.WorkerList;
        stream << BuildImprovement.ImprovementList;
        stream << BuildImprovement.ImprovementLocation;
        stream << BuildImprovement.Release;
        stream << BuildImprovement.BuilderLocation;
        stream << BuildImprovement.ChosenBuilder;
        Serialization::EnumToStream(stream, BuildImprovement.ChosenImprovement);
        stream << BuildImprovement.Repairing;
        return;
    }
    if (node == NT_BUILDMILITARYIMPROVEMENT) {
        stream << BuildMilitaryImprovement.DefensiveBuilding;
        stream << BuildMilitaryImprovement.ImprovementName;
        stream << BuildMilitaryImprovement.SpecificWorker;
        Serialization::WriteIndexToHash(stream, static_cast<uint>(BuildMilitaryImprovement.SpecificImprovement), Definitions::GetImprovementDefinitions());
        return;
    }
    if (node == NT_BUILDPRODUCTION) {
        stream << BuildProduction.Location;
        stream << BuildProduction.Release;
        stream << BuildProduction.ChosenBuilder;
        return;
    }
    if (node == NT_LOCK_UNITS) {
        stream << LockUnits.Lock;
        stream << LockUnits.SendReadySignal;
        return;
    }
    if (node == NT_MAKE_FORMATION) {
        stream << MakeFormation.DestroyFormation;
        stream << MakeFormation.CombatUnitTag;
        stream << MakeFormation.CivilianUnitTag;
        stream << MakeFormation.SupportUnitTag;
        stream << MakeFormation.NavalUnitTag;
        return;
    }
    if (node == NT_MOVEUNIT) {
        stream << MoveUnit.UnitList;
        stream << MoveUnit.Location;
        stream << MoveUnit.Release;
        stream << MoveUnit.AllowDanger;
        stream << MoveUnit.ChosenUnit;
        stream << MoveUnit.Range;
        return;
    }
    if (node == NT_PROTECT_UNIT) {
        stream << ProtectUnit.UnitList;
        stream << ProtectUnit.DamagePercentage;
        stream << ProtectUnit.NumUnitsToProtect;
        return;
    }
    if (node == NT_PURCHASE_PLOT) {
        stream << PurchasePlot.ActualCity;
        stream << PurchasePlot.Position;
        stream << PurchasePlot.Contract;
        stream << PurchasePlot.PlotContract;
        stream << PurchasePlot.MakeContract;
        stream << PurchasePlot.ContractOwner;
        return;
    }
    if (node == NT_NOT) return;
    if (node == NT_TURNLIMIT_DECORATOR) {
        stream << TurnLimit.TurnLimit;
        stream << TurnLimit.FailAtLimit;
        stream << TurnLimit.TurnLimitIsMinimum;
        stream << TurnLimit.NumTurns;
        return;
    }
    if (node == NT_OPERATION_MOVE_ATTACK) {
        stream << OperationAttackUnits.NearbyUnits;
        stream << OperationAttackUnits.LineOfMarch;
        stream << OperationAttackUnits.AllowUnequalAttacks;
        stream << OperationAttackUnits.AlwaysRunning;
        stream << OperationAttackUnits.NearTarget;
        stream << OperationAttackUnits.EnemiesNear;
        return;
    }
    if (node == NT_CHOOSE_IMPROVEMENT) {
        stream << ChooseImprovement.ImprovementList;
        stream << ChooseImprovement.BuilderList;
        stream << ChooseImprovement.ImprovementLocation;
        stream << ChooseImprovement.Improvement;
        Serialization::EnumToStream(stream, ChooseImprovement.BuilderType);
        return;
    }
    if (node == NT_CANCEL_CONTRACT) {
        stream << CancelContract.ContractId;
        return;
    }
    if (node == NT_DIFFICULTY_DECORATOR) {
        stream << InDifficulty.LowEndDifficulty;
        stream << InDifficulty.HighEndDifficulty;
        stream << InDifficulty.ApplyToOpponent;
        stream << InDifficulty.FailIfOutside;
        Serialization::WriteIndexToHash(stream, static_cast<uint>(InDifficulty.LowDifficulty), Definitions::GetDifficultyDefinitions());
        Serialization::WriteIndexToHash(stream, static_cast<uint>(InDifficulty.HighDifficulty), Definitions::GetDifficultyDefinitions());
        return;
    }
    if (node == NT_HAS_GREAT_PERSON) {
        stream << HasGreatPerson.GreatPerson;
        Serialization::EnumToStream(stream, HasGreatPerson.GreatPersonClass);
        return;
    }
    if (node == NT_USE_GREAT_PERSON) {
        Serialization::EnumToStream(stream, UseGreatPerson.GreatPersonClass);
        return;
    }
    if (node == NT_HAS_INQUISITION) {
        stream << HasInquisition.Unused;
        return;
    }
    if (node == NT_LAUNCH_INQUISITION) {
        stream << LaunchInquisition.Units;
        return;
    }
    if (node == NT_WILL_USE_NUKES) return;
    if (node == NT_OPERATION_LAUNCH_NUKES) {
        stream << LaunchNukes.TargetUnits;
        return;
    }
    if (node == NT_SETTLE_ACTION) {
        stream << SettleAction.SettlerUnit;
        stream << SettleAction.ChosenSettler;
        return;
    }
    if (node == NT_SPY_CHOOSE_MISSION) {
        stream << SpyChooseMission.SpyOperation;
        stream << SpyChooseMission.MinimumOdds;
        return;
    }
    if (node == NT_SPY_DO_OPERATION) {
        stream << SpyDoOperation.SpyOperation;
        stream << SpyDoOperation.AllowGainSources;
        stream << SpyDoOperation.MinimumOdds;
        stream << SpyDoOperation.HasStartedOp;
        stream << SpyDoOperation.GainingSources;
        return;
    }
    if (node == NT_SPY_MOVE_TO_CITY) {
        stream << SpyMoveToCity.CityLocation;
        stream << SpyMoveToCity.GoHome;
        stream << SpyMoveToCity.ReturnTurn;
        return;
    }
    if (node == NT_CHECK_PLOT) {
        stream << CheckPlot.PlotToCheck;
        stream << CheckPlot.DistrictToCheck;
        stream << CheckPlot.BuildingsToCheck;
        stream << CheckPlot.ImprovementsToCheck;
        stream << CheckPlot.HarvestResource;
        stream << CheckPlot.BuilderList;
        stream << CheckPlot.PlotToMove;
        Serialization::EnumToStream(stream, CheckPlot.BuilderType);
        Serialization::EnumToStream(stream, CheckPlot.BlockingFeature);
        return;
    }
    if (node == NT_CLEAR_PLOT) {
        stream << ClearPlot.BuilderUnit;
        stream << ClearPlot.ReleaseWhenDone;
        stream << ClearPlot.PlotToClear;
        stream << ClearPlot.ResourceHarvesting;
        stream << ClearPlot.ChosenBuilder;
        return;
    }
    if (node == NT_BARBARIAN_RECRUIT) {
        stream << BarbarianRecruit.TribeNumber;
        stream << BarbarianRecruit.NumMelee;
        stream << BarbarianRecruit.NumRanged;
        stream << BarbarianRecruit.NumSiege;
        stream << BarbarianRecruit.NumSupport;
        stream << BarbarianRecruit.RaidingParty;
        return;
    }
    if (node == NT_INTERVAL_DECORATOR) {
        stream << Interval.IntervalDuration;
        stream << Interval.LastGoodUpdate;
        return;
    }
    if (node == NT_CITY_ATTACK_UNITS) {
        stream << CityAttackUnits.PreferredTag;
        stream << CityAttackUnits.TagHash;
        stream << CityAttackUnits.AttackedUnit;
        return;
    }
    if (node == NT_IS_AT_WAR) {
        stream << IsAtWar.MinimumNeeded;
        stream << IsAtWar.IncludeBarbarians;
        stream << IsAtWar.WithOperationTarget;
        stream << IsAtWar.SkipMinors;
        stream << IsAtWar.CurrentWars;
        return;
    }
    if (node == NT_IS_NEAR_FALLOUT) {
        stream << IsNearFallout.Range;
        return;
    }
    if (node == NT_LUA_SCRIPT) {
        stream << LuaScript.FunctionName;
        return;
    }
    if (node == NT_FIND_TARGETS) {
        stream << FindTargets.NearestOwnedCity;
        stream << FindTargets.District;
        stream << FindTargets.Buildings;
        stream << FindTargets.ContractValue;
        stream << FindTargets.JobNumber;
        return;
    }
    if (node == NT_HAS_VALID_TARGET) return;
    if (node == NT_UPGRADE_UNITS) {
        stream << UpgradeUnits.CanDelete;
        return;
    }
}

// Linux XP2 RVA 0x26eb070
void NodeData::ReadNodeData(Serialization::IStream& stream, NODE_TYPE node) {
    int version;
    stream >> version;
    if (node == NT_CONCURRENT) {
        stream >> ConcurrentNode.MaxFailures;
        Serialization::ReadVersioned(stream, ConcurrentNode.ExitOnSuccess, version, 13, decltype(ConcurrentNode.ExitOnSuccess)::Zero());
        stream >> ConcurrentNode.CurrentFailures;
        stream >> ConcurrentNode.LastChildIndex;
        return;
    }
    if (node == NT_PRIORITY) return;
    if (node == NT_SEQUENCE) {
        stream >> SequenceNode.Looping;
        return;
    }
    if (node == NT_ADDGOALTECH) {
        stream >> AddGoalTech.GoalUnits;
        stream >> AddGoalTech.GoalBuildings;
        stream >> AddGoalTech.GoalImprovements;
        stream >> AddGoalTech.GoalPlot;
        stream >> AddGoalTech.GoalTechs;
        stream >> AddGoalTech.PassAll;
        stream >> AddGoalTech.GoalCivics;
        stream >> AddGoalTech.ContractIds;
        stream >> AddGoalTech.PresentValue;
        Serialization::ReadVersioned(stream, AddGoalTech.PresentValueAlreadyIncluded, version, 2, false);
        stream >> AddGoalTech.TechContract;
        Serialization::EnumFromStream(stream, AddGoalTech.TechToResearch);
        stream >> AddGoalTech.CivicContract;
        Serialization::EnumFromStream(stream, AddGoalTech.CivicToResearch);
        Serialization::EnumFromStream(stream, AddGoalTech.ContractOwner);
        return;
    }
    if (node == NT_ARCHAEOLOGIST_DIG) {
        stream >> ArchaeologistDig.GoalPlot;
        stream >> ArchaeologistDig.ChosenUnit;
        return;
    }
    if (node == NT_ARCHAEOLOGIST_DONATE) {
        stream >> ArchaeologistDonate.ChosenUnit;
        return;
    }
    if (node == NT_BARBARIAN_RAID) {
        stream >> BarbarianRaiding.TribeNumber;
        stream >> BarbarianRaiding.NeededScore;
        Serialization::ReadVersioned(stream, BarbarianRaiding.SignalAtStart, version, 14, decltype(BarbarianRaiding.SignalAtStart)::Zero());
        Serialization::ReadVersioned(stream, BarbarianRaiding.HasSignaled, version, 14, false);
        return;
    }
    if (node == NT_BUILD_FROM_CITY) {
        stream >> BuildFromCity.DesiredUnits;
        stream >> BuildFromCity.DesiredBuildings;
        stream >> BuildFromCity.DesiredDistricts;
        stream >> BuildFromCity.DesiredLocation;
        stream >> BuildFromCity.PresentValue;
        stream >> BuildFromCity.RequiredCity;
        stream >> BuildFromCity.ReleaseUnitWhenBuilt;
        stream >> BuildFromCity.ContractId;
        stream >> BuildFromCity.ContractPriority;
        stream >> BuildFromCity.UnitContract;
        stream >> BuildFromCity.ChosenCity;
        stream >> BuildFromCity.MakeContract;
        Serialization::EnumFromStream(stream, BuildFromCity.ContractOwner);
        return;
    }
    if (node == NT_CITY_THREATENED) return;
    if (node == NT_CITY_CAN_ALPHA) return;
    if (node == NT_CITY_BUILD_RAILROAD) {
        stream >> CityBuildRailroad.NextPlot;
        stream >> CityBuildRailroad.OriginCity;
        stream >> CityBuildRailroad.DestinationCity;
        return;
    }
    if (node == NT_NAVAL_CHOOSE_TARGET) {
        stream >> NavalChooseTarget.DomainString;
        stream >> NavalChooseTarget.FailIfNoTarget;
        stream >> NavalChooseTarget.ActualDomain;
        stream >> NavalChooseTarget.FoundValidTarget;
        return;
    }
    if (node == NT_NAVAL_PATROL) return;
    if (node == NT_NAVAL_PILLAGE) return;
    if (node == NT_OPERATION_ATTACK) {
        stream >> OperationAttackUnits.LineOfMarch;
        stream >> OperationAttackUnits.NearbyUnits;
        stream >> OperationAttackUnits.EnemiesNear;
        return;
    }
    if (node == NT_OPERATION_CHANGE_TARGET) {
        stream >> OperationChangeTarget.StrengthWithBackup;
        stream >> OperationChangeTarget.StrengthForFailure;
        stream >> OperationChangeTarget.FailOnInvalid;
        Serialization::ReadVersioned(stream, OperationChangeTarget.RequiredAiTag, version, 8, decltype(OperationChangeTarget.RequiredAiTag)::Zero());
        Serialization::ReadVersioned(stream, OperationChangeTarget.AlwaysSwap, version, 31, decltype(OperationChangeTarget.AlwaysSwap)::Zero());
        stream >> OperationChangeTarget.Fighting;
        stream >> OperationChangeTarget.SwapTarget;
        return;
    }
    if (node == NT_OPERATION_IS_READY) return;
    if (node == NT_OPERATION_AIR_ATTACK) {
        stream >> OperationAirAssault.CombatDistrictPriority;
        stream >> OperationAirAssault.ImprovementPriority;
        stream >> OperationAirAssault.PassiveDistrictPriority;
        stream >> OperationAirAssault.AirBomberUnitType;
        stream >> OperationAirAssault.PresentValue;
        stream >> OperationAirAssault.ContractId;
        return;
    }
    if (node == NT_OPERATION_CITY_ATTACK) return;
    if (node == NT_OPERATION_GARRISON_CITY) return;
    if (node == NT_OPERATION_PILLAGE) {
        Serialization::ReadVersioned(stream, OperationPillage.PillageDistricts, version, 15, decltype(OperationPillage.PillageDistricts)::Zero());
        Serialization::ReadVersioned(stream, OperationPillage.PillageImprovements, version, 15, decltype(OperationPillage.PillageImprovements)::Zero());
        Serialization::ReadVersioned(stream, OperationPillage.GoodyHuts, version, 31, decltype(OperationPillage.GoodyHuts)::Zero());
        return;
    }
    if (node == NT_OPERATION_PROTECT) {
        Serialization::ReadVersioned(stream, OperationProtectUnits.ProtectPercent, version, 3, decltype(OperationProtectUnits.ProtectPercent)::Zero());
        Serialization::ReadVersioned(stream, OperationProtectUnits.ProtectOutsideRange, version, 29, decltype(OperationProtectUnits.ProtectOutsideRange)::Zero());
        Serialization::ReadVersioned(stream, OperationProtectUnits.EndangeredUnits, version, 3, false);
        return;
    }
    if (node == NT_OPERATION_SIEGE_CITY) return;
    if (node == NT_OPERATION_MOVE) {
        stream >> OperationMove.MovePosition;
        stream >> OperationMove.NearestUnit;
        stream >> OperationMove.IgnoreNewRecruits;
        stream >> OperationMove.InterUnitDistance;
        stream >> OperationMove.LeaderUnitTag;
        Serialization::ReadVersioned(stream, OperationMove.AlwaysRunning, version, 25, decltype(OperationMove.AlwaysRunning)::Zero());
        Serialization::ReadVersioned(stream, OperationMove.CanExplore, version, 32, decltype(OperationMove.CanExplore)::Zero());
        stream >> OperationMove.GoodPosition;
        stream >> OperationMove.RequestId;
        stream >> OperationMove.VerifyRequestId;
        OperationMove.LeaderAiType = static_cast<decltype(OperationMove.LeaderAiType)>(Serialization::ReadHashToIndex(stream, Definitions::GetUnitAiTypeDefinitions()));
        return;
    }
    if (node == NT_OPERATION_NAVAL_ESCORT) {
        stream >> OperationNavalEscort.MovePosition;
        stream >> OperationNavalEscort.EscortsNeeded;
        stream >> OperationNavalEscort.EscortsRecruited;
        return;
    }
    if (node == NT_CONTRACT_DECORATOR) {
        stream >> Contracts.Contract;
        stream >> Contracts.MultiContracts;
        stream >> Contracts.TurnsUntilRun;
        stream >> Contracts.BlockWhileRunning;
        Serialization::ReadVersioned(stream, Contracts.TurnsRemaining, version, 6, decltype(Contracts.TurnsRemaining)::Zero());
        stream >> Contracts.TurnsRunning;
        return;
    }
    if (node == NT_DECODE_TRIGGER) {
        stream >> DecodeTrigger.OutputUnits;
        stream >> DecodeTrigger.OutputBuildings;
        stream >> DecodeTrigger.OutputImprovements;
        stream >> DecodeTrigger.OutputDistricts;
        stream >> DecodeTrigger.OutputCity;
        stream >> DecodeTrigger.OutputLocation;
        stream >> DecodeTrigger.OutputTech;
        stream >> DecodeTrigger.OutputCivic;
        stream >> DecodeTrigger.OutputPresentValue;
        return;
    }
    if (node == NT_DIPLOMACY) {
        stream >> Diplomacy.DesiresDenouncement;
        stream >> Diplomacy.HasDenounced;
        stream >> Diplomacy.DesiresWarDeclaration;
        stream >> Diplomacy.IsAtWar;
        stream >> Diplomacy.PresentValue;
        stream >> Diplomacy.Contract;
        return;
    }
    if (node == NT_FINDUNIT) {
        stream >> FindUnits.NeededUnits;
        stream >> FindUnits.UpgradeableUnits;
        stream >> FindUnits.GoalLocation;
        stream >> FindUnits.LocatedUnits;
        stream >> FindUnits.UnitTypeName;
        return;
    }
    if (node == NT_NOTIFY_OWNER) {
        stream >> NotifyOwner.ExtraData;
        return;
    }
    if (node == NT_BARBARIAN_SPAWN) {
        stream >> BarbarianSpawn.TribeNumber;
        stream >> BarbarianSpawn.NewRate;
        Serialization::ReadVersioned(stream, BarbarianSpawn.RaidingForce, version, 21, decltype(BarbarianSpawn.RaidingForce)::Zero());
        return;
    }
    if (node == NT_PLAYER_ABILITY_DECORATOR) {
        stream >> HasPlayerAbility.FailIfNone;
        stream >> HasPlayerAbility.BuildersMakeWonders;
        stream >> HasPlayerAbility.BuildersMakeDistricts;
        stream >> HasPlayerAbility.HasPassed;
        return;
    }
    if (node == NT_RECRUIT_UNITS) {
        stream >> RecruitUnits.OperationInProgress;
        stream >> RecruitUnits.LastNumUnits;
        stream >> RecruitUnits.CurNumUnits;
        stream >> RecruitUnits.RecruitedToReady;
        stream >> RecruitUnits.UnitContract;
        Serialization::ReadVersioned(stream, RecruitUnits.AllowedRange, version, 3, decltype(RecruitUnits.AllowedRange)::Zero());
        Serialization::ReadVersioned(stream, RecruitUnits.AllowCreation, version, 6, decltype(RecruitUnits.AllowCreation)::Zero());
        Serialization::ReadVersioned(stream, RecruitUnits.RecruitValue, version, 7, decltype(RecruitUnits.RecruitValue)::Zero());
        Serialization::ReadVersioned(stream, RecruitUnits.TimeLimit, version, 20, decltype(RecruitUnits.TimeLimit)::Zero());
        Serialization::ReadVersioned(stream, RecruitUnits.AllowStealing, version, 22, decltype(RecruitUnits.AllowStealing)::Zero());
        Serialization::ReadVersioned(stream, RecruitUnits.AllowLevying, version, 28, decltype(RecruitUnits.AllowLevying)::Zero());
        RecruitUnits.UnitToMake = static_cast<decltype(RecruitUnits.UnitToMake)>(Serialization::ReadHashToIndex(stream, Definitions::GetUnitDefinitions()));
        return;
    }
    if (node == NT_RESERVE_PLOT) {
        stream >> ReservePlot.PlotToCheck;
        stream >> ReservePlot.ActualCity;
        Serialization::ReadVersioned(stream, ReservePlot.ReservationValue, version, 26, decltype(ReservePlot.ReservationValue)::Zero());
        Serialization::ReadVersioned(stream, ReservePlot.ReservationTag, version, 26, decltype(ReservePlot.ReservationTag)::Zero());
        stream >> ReservePlot.CityId;
        stream >> ReservePlot.ReservedLoc;
        return;
    }
    if (node == NT_RUNTREE) {
        stream >> RunBehaviorTree.BehaviorTreeName;
        stream >> RunBehaviorTree.BehaviorTreeDataTag;
        stream >> RunBehaviorTree.Initialized;
        stream >> RunBehaviorTree.ChildTree;
        return;
    }
    if (node == NT_CHOOSE_CITY) {
        stream >> ChooseCity.BuildingList;
        stream >> ChooseCity.ChosenCityId;
        stream >> ChooseCity.NeededDistrict;
        stream >> ChooseCity.DistrictLocation;
        stream >> ChooseCity.WonderLocation;
        stream >> ChooseCity.NoTech;
        return;
    }
    if (node == NT_BUILDIMPROVEMENT) {
        stream >> BuildImprovement.WorkerList;
        stream >> BuildImprovement.ImprovementList;
        stream >> BuildImprovement.ImprovementLocation;
        stream >> BuildImprovement.Release;
        Serialization::ReadVersioned(stream, BuildImprovement.BuilderLocation, version, 27, decltype(BuildImprovement.BuilderLocation)::Zero());
        stream >> BuildImprovement.ChosenBuilder;
        Serialization::EnumFromStream(stream, BuildImprovement.ChosenImprovement);
        stream >> BuildImprovement.Repairing;
        return;
    }
    if (node == NT_BUILDMILITARYIMPROVEMENT) {
        stream >> BuildMilitaryImprovement.DefensiveBuilding;
        stream >> BuildMilitaryImprovement.ImprovementName;
        stream >> BuildMilitaryImprovement.SpecificWorker;
        BuildMilitaryImprovement.SpecificImprovement = static_cast<decltype(BuildMilitaryImprovement.SpecificImprovement)>(Serialization::ReadHashToIndex(stream, Definitions::GetImprovementDefinitions()));
        return;
    }
    if (node == NT_BUILDPRODUCTION) {
        stream >> BuildProduction.Location;
        stream >> BuildProduction.Release;
        stream >> BuildProduction.ChosenBuilder;
        return;
    }
    if (node == NT_LOCK_UNITS) {
        stream >> LockUnits.Lock;
        Serialization::ReadVersioned(stream, LockUnits.SendReadySignal, version, 11, decltype(LockUnits.SendReadySignal)::Zero());
        return;
    }
    if (node == NT_MAKE_FORMATION) {
        stream >> MakeFormation.DestroyFormation;
        stream >> MakeFormation.CombatUnitTag;
        stream >> MakeFormation.CivilianUnitTag;
        stream >> MakeFormation.SupportUnitTag;
        stream >> MakeFormation.NavalUnitTag;
        return;
    }
    if (node == NT_MOVEUNIT) {
        stream >> MoveUnit.UnitList;
        stream >> MoveUnit.Location;
        stream >> MoveUnit.Release;
        stream >> MoveUnit.AllowDanger;
        stream >> MoveUnit.ChosenUnit;
        Serialization::ReadVersioned(stream, MoveUnit.Range, version, 5, decltype(MoveUnit.Range)::Zero());
        return;
    }
    if (node == NT_PROTECT_UNIT) {
        stream >> ProtectUnit.UnitList;
        stream >> ProtectUnit.DamagePercentage;
        stream >> ProtectUnit.NumUnitsToProtect;
        return;
    }
    if (node == NT_PURCHASE_PLOT) {
        stream >> PurchasePlot.ActualCity;
        stream >> PurchasePlot.Position;
        stream >> PurchasePlot.Contract;
        stream >> PurchasePlot.PlotContract;
        stream >> PurchasePlot.MakeContract;
        stream >> PurchasePlot.ContractOwner;
        return;
    }
    if (node == NT_NOT) return;
    if (node == NT_TURNLIMIT_DECORATOR) {
        stream >> TurnLimit.TurnLimit;
        stream >> TurnLimit.FailAtLimit;
        Serialization::ReadVersioned(stream, TurnLimit.TurnLimitIsMinimum, version, 19, decltype(TurnLimit.TurnLimitIsMinimum)::Zero());
        stream >> TurnLimit.NumTurns;
        return;
    }
    if (node == NT_OPERATION_MOVE_ATTACK) {
        Serialization::ReadVersioned(stream, OperationAttackUnits.NearbyUnits, version, 4, decltype(OperationAttackUnits.NearbyUnits)::Zero());
        Serialization::ReadVersioned(stream, OperationAttackUnits.LineOfMarch, version, 4, decltype(OperationAttackUnits.LineOfMarch)::Zero());
        Serialization::ReadVersioned(stream, OperationAttackUnits.AllowUnequalAttacks, version, 10, decltype(OperationAttackUnits.AllowUnequalAttacks)::Zero());
        Serialization::ReadVersioned(stream, OperationAttackUnits.AlwaysRunning, version, 18, decltype(OperationAttackUnits.AlwaysRunning)::Zero());
        Serialization::ReadVersioned(stream, OperationAttackUnits.NearTarget, version, 23, decltype(OperationAttackUnits.NearTarget)::Zero());
        Serialization::ReadVersioned(stream, OperationAttackUnits.EnemiesNear, version, 4, false);
        return;
    }
    if (node == NT_CHOOSE_IMPROVEMENT) {
        stream >> ChooseImprovement.ImprovementList;
        stream >> ChooseImprovement.BuilderList;
        stream >> ChooseImprovement.ImprovementLocation;
        stream >> ChooseImprovement.Improvement;
        Serialization::EnumFromStream(stream, ChooseImprovement.BuilderType);
        return;
    }
    if (node == NT_CANCEL_CONTRACT) {
        stream >> CancelContract.ContractId;
        return;
    }
    if (node == NT_DIFFICULTY_DECORATOR) {
        stream >> InDifficulty.LowEndDifficulty;
        stream >> InDifficulty.HighEndDifficulty;
        stream >> InDifficulty.ApplyToOpponent;
        stream >> InDifficulty.FailIfOutside;
        InDifficulty.LowDifficulty = static_cast<decltype(InDifficulty.LowDifficulty)>(Serialization::ReadHashToIndex(stream, Definitions::GetDifficultyDefinitions()));
        InDifficulty.HighDifficulty = static_cast<decltype(InDifficulty.HighDifficulty)>(Serialization::ReadHashToIndex(stream, Definitions::GetDifficultyDefinitions()));
        return;
    }
    if (node == NT_HAS_GREAT_PERSON) {
        stream >> HasGreatPerson.GreatPerson;
        Serialization::EnumFromStream(stream, HasGreatPerson.GreatPersonClass);
        return;
    }
    if (node == NT_USE_GREAT_PERSON) {
        Serialization::EnumFromStream(stream, UseGreatPerson.GreatPersonClass);
        return;
    }
    if (node == NT_HAS_INQUISITION) {
        stream >> HasInquisition.Unused;
        return;
    }
    if (node == NT_LAUNCH_INQUISITION) {
        stream >> LaunchInquisition.Units;
        return;
    }
    if (node == NT_WILL_USE_NUKES) return;
    if (node == NT_OPERATION_LAUNCH_NUKES) {
        Serialization::ReadVersioned(stream, LaunchNukes.TargetUnits, version, 33, decltype(LaunchNukes.TargetUnits)::Zero());
        return;
    }
    if (node == NT_SETTLE_ACTION) {
        stream >> SettleAction.SettlerUnit;
        stream >> SettleAction.ChosenSettler;
        return;
    }
    if (node == NT_SPY_CHOOSE_MISSION) {
        stream >> SpyChooseMission.SpyOperation;
        stream >> SpyChooseMission.MinimumOdds;
        return;
    }
    if (node == NT_SPY_DO_OPERATION) {
        stream >> SpyDoOperation.SpyOperation;
        stream >> SpyDoOperation.AllowGainSources;
        stream >> SpyDoOperation.MinimumOdds;
        stream >> SpyDoOperation.HasStartedOp;
        stream >> SpyDoOperation.GainingSources;
        return;
    }
    if (node == NT_SPY_MOVE_TO_CITY) {
        stream >> SpyMoveToCity.CityLocation;
        stream >> SpyMoveToCity.GoHome;
        Serialization::ReadVersioned(stream, SpyMoveToCity.ReturnTurn, version, 12, 0);
        return;
    }
    if (node == NT_CHECK_PLOT) {
        stream >> CheckPlot.PlotToCheck;
        stream >> CheckPlot.DistrictToCheck;
        stream >> CheckPlot.BuildingsToCheck;
        stream >> CheckPlot.ImprovementsToCheck;
        stream >> CheckPlot.HarvestResource;
        stream >> CheckPlot.BuilderList;
        Serialization::ReadVersioned(stream, CheckPlot.PlotToMove, version, 27, decltype(CheckPlot.PlotToMove)::Zero());
        Serialization::EnumFromStream(stream, CheckPlot.BuilderType);
        Serialization::EnumFromStream(stream, CheckPlot.BlockingFeature);
        return;
    }
    if (node == NT_CLEAR_PLOT) {
        stream >> ClearPlot.BuilderUnit;
        stream >> ClearPlot.ReleaseWhenDone;
        stream >> ClearPlot.PlotToClear;
        stream >> ClearPlot.ResourceHarvesting;
        stream >> ClearPlot.ChosenBuilder;
        return;
    }
    if (node == NT_BARBARIAN_RECRUIT) {
        stream >> BarbarianRecruit.TribeNumber;
        stream >> BarbarianRecruit.NumMelee;
        stream >> BarbarianRecruit.NumRanged;
        stream >> BarbarianRecruit.NumSiege;
        stream >> BarbarianRecruit.NumSupport;
        Serialization::ReadVersioned(stream, BarbarianRecruit.RaidingParty, version, 21, decltype(BarbarianRecruit.RaidingParty)::Zero());
        return;
    }
    if (node == NT_INTERVAL_DECORATOR) {
        stream >> Interval.IntervalDuration;
        stream >> Interval.LastGoodUpdate;
        return;
    }
    if (node == NT_CITY_ATTACK_UNITS) {
        stream >> CityAttackUnits.PreferredTag;
        stream >> CityAttackUnits.TagHash;
        stream >> CityAttackUnits.AttackedUnit;
        return;
    }
    if (node == NT_IS_AT_WAR) {
        stream >> IsAtWar.MinimumNeeded;
        stream >> IsAtWar.IncludeBarbarians;
        Serialization::ReadVersioned(stream, IsAtWar.WithOperationTarget, version, 16, decltype(IsAtWar.WithOperationTarget)::Zero());
        Serialization::ReadVersioned(stream, IsAtWar.SkipMinors, version, 24, decltype(IsAtWar.SkipMinors)::Zero());
        stream >> IsAtWar.CurrentWars;
        return;
    }
    if (node == NT_IS_NEAR_FALLOUT) {
        stream >> IsNearFallout.Range;
        return;
    }
    if (node == NT_LUA_SCRIPT) {
        stream >> LuaScript.FunctionName;
        return;
    }
    if (node == NT_FIND_TARGETS) {
        stream >> FindTargets.NearestOwnedCity;
        if (version < 9) {
            SharedData<const String::Basic> legacyTag;
            stream >> legacyTag;
        }
        Serialization::ReadVersioned(stream, FindTargets.District, version, 9, decltype(FindTargets.District)::Zero());
        Serialization::ReadVersioned(stream, FindTargets.Buildings, version, 9, decltype(FindTargets.Buildings)::Zero());
        Serialization::ReadVersioned(stream, FindTargets.ContractValue, version, 9, decltype(FindTargets.ContractValue)::Zero());
        stream >> FindTargets.JobNumber;
        if (version < 9) (void)Serialization::ReadHashToIndex(stream, Definitions::GetDistrictDefinitions());
        return;
    }
    if (node == NT_HAS_VALID_TARGET) return;
    if (node == NT_UPGRADE_UNITS) {
        Serialization::ReadVersioned(stream, UpgradeUnits.CanDelete, version, 17, decltype(UpgradeUnits.CanDelete)::Zero());
        return;
    }
}

// Linux XP2 RVA 0x26ec780
AutoVariableString NodeData::ToStringNodeData(NODE_TYPE node) const {
    AutoVariableString result;
    result.reserve(64);
    if (node == NT_CONCURRENT) {
        int maxFailures = ConcurrentNode.MaxFailures.Get() ? *ConcurrentNode.MaxFailures.Get() : -1;
        bool exitOnSuccess = ConcurrentNode.ExitOnSuccess.Get() ? *ConcurrentNode.ExitOnSuccess.Get() : false;
        result.append_sprintf("MaxFailures=%i, ExitOnSuccess=%i, CurrentFailures=%i, LastChildIndex=%i",
                              maxFailures, exitOnSuccess, ConcurrentNode.CurrentFailures, ConcurrentNode.LastChildIndex);
    } else if (node == NT_OPERATION_CITY_ATTACK) {
        result = "No Data";
    } else if (node == NT_CITY_ATTACK_UNITS) {
        result.append_sprintf("PreferredTag=%s, TagHash=%u, AttackedUnit=%i",
                              CityAttackUnits.PreferredTag.Get() ? CityAttackUnits.PreferredTag.Get()->c_str() : "nullptr",
                              CityAttackUnits.TagHash, static_cast<int>(CityAttackUnits.AttackedUnit));
    } else {
        int nodeType = static_cast<int>(node);
        result.append_sprintf("NodeType=%d,", nodeType);
        for (const auto& item : GetData.Get)
            result.append_sprintf("Share %d:%d,", item.DataType(), static_cast<int>(item.Index()));
    }
    return result;
}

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

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x26e9e90
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::ACTION_STATE& state) {
    EnumToStream(stream, state);
    return stream;
}

// Linux XP2 RVA 0x26e9ea0
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::ACTION_STATE& state) {
    EnumFromStream(stream, state);
    return stream;
}

// Linux XP2 RVA 0x26e9eb0
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::DecisionState& value) {
    const int version = 1;
    stream << version;
    stream << value.FirstChild;
    stream << value.Jump;
    stream << value.LastChild;
    stream << value.Parent;
    stream << value.StartAt;
    return stream;
}

// Linux XP2 RVA 0x26e9f20
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::DecisionState& value) {
    int version;
    stream >> version;
    stream >> value.FirstChild;
    stream >> value.Jump;
    stream >> value.LastChild;
    stream >> value.Parent;
    stream >> value.StartAt;
    return stream;
}

// Linux XP2 RVA 0x26e9f80
OStream& operator<<(OStream& stream, const GameCore::AI::BehaviorTree::NodeDefinition& value) {
    const int version = 3;
    stream << version;
    EnumToStream(stream, value.NodeShape);
    WriteIndexToHash(stream, static_cast<uint>(value.NodeType), GameCore::Definitions::GetNodeDefinitionDefinitions());
    value.Data.WriteNodeData(stream, value.NodeType);
    stream << value.NumSharedData;
    return stream;
}

// Linux XP2 RVA 0x26eaf70
IStream& operator>>(IStream& stream, GameCore::AI::BehaviorTree::NodeDefinition& value) {
    int version;
    stream >> version;
    std::memset(&value.Data, 0, sizeof(value.Data));
    EnumFromStream(stream, value.NodeShape);
    if (version < 2) EnumFromStream(stream, value.NodeType);
    value.NodeType = static_cast<GameCore::AI::BehaviorTree::NODE_TYPE>(
        ReadHashToIndexVersioned(stream, GameCore::Definitions::GetNodeDefinitionDefinitions(),
                                 version, 2, static_cast<int>(value.NodeType)));
    value.Data.ReadNodeData(stream, value.NodeType);
    ReadVersioned(stream, value.NumSharedData, version, 3, 0);
    return stream;
}

} // namespace Serialization

// Linux XP2 RVA 0x26ec640
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BehaviorTree::ACTION_STATE & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("%s", GameCore::AI::BehaviorTree::ACTION_STATE_NAMES[static_cast<int>(readFrom)]);
    return saveTo;
}

// Linux XP2 RVA 0x26ec690
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BehaviorTree::DecisionState & readFrom) {
    saveTo.reserve(saveTo.size() + 32);
    saveTo.append_sprintf("State %d:%d:%d:%d:%d", readFrom.FirstChild, readFrom.LastChild, readFrom.Jump, readFrom.Parent, readFrom.StartAt);
    return saveTo;
}

// Linux XP2 RVA 0x26ec6e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::BehaviorTree::NodeDefinition & readFrom) {
    saveTo.reserve(saveTo.size() + 64);
    saveTo.append_sprintf("Def %d:%s %d shared, NodeData=", readFrom.NodeShape,
        GameCore::Definitions::GetNodeDefinitionDefinitions().At(static_cast<uint>(readFrom.NodeType))->GetNodeType(), readFrom.NumSharedData);
    saveTo << readFrom.Data.ToStringNodeData(readFrom.NodeType);
    return saveTo;
}
