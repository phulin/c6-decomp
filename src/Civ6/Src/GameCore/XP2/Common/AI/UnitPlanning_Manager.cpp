#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Archaeology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/EnvironmentalResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ConductRaid.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WallAttack.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/WMDBlastResistance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/DamageReduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/ForceRetreat.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperationEnd.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscape.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageEscaping.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/EspionageOperation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/AttackRangeModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/CombatModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthReligionModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/MovementModifiers.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Reconstruction/inc/AutoVariable/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"

#include "Reconstruction/inc/Libraries.hpp"

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI::Planning {

using PlannerInUseVector = ::Types::Vector<std::int64_t, ::Types::LinearAlloc::Default<1, 0> >;

} // namespace GameCore::AI::Planning

#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::AI::Planning {

class UnitPlanningJob : public ::Platform::Job {
    GameCore::AI::Planning::InstanceArray * m_planners;
    GameCore::AI::Planning::PlannerInUseVector * m_availablePlanners;
public:
    // XP2 declaration 0x21bc630
    UnitPlanningJob();
    // XP2 declaration 0x21b9ce0
    void Intialize(GameCore::AI::Planning::InstanceArray * planners, GameCore::AI::Planning::PlannerInUseVector * availablePlanners);
    // XP2 declaration 0x21bc710
    virtual void Execute(const uint32 nThreadID);
};

// Linux XP2 RVA 0x21b9ce0
inline void UnitPlanningJob::Intialize(InstanceArray * planners, PlannerInUseVector * availablePlanners) {
    m_planners = planners;
    m_availablePlanners = availablePlanners;
}

} // namespace GameCore::AI::Planning

#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.h"
#include "Reconstruction/inc/GameCore/Game/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Reconstruction/inc/GameCore/Interfaces/ILoggingManager1.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.h"
#include "Reconstruction/src/GameCore/Message/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/ProtoSignal.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Movement.h"
#include "Civ6/Src/GameCore/Shared/Base/Rules_Player_Shared.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_Fortify.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include <algorithm>
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AiScoutUse.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/CultureTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/DistrictsList.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/GrowthCity.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceYieldAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Population.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceLiberator.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/MovementAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ContinentAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/GeographyAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/FeatureAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/LandmassAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RiverAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/ImprovementOwner.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/TerrainAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/UnitCount.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/RouteType.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_SparseAttributeTable.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/TreasuryAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceID.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditDiplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/CultureAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditReligion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditTreasury.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceEditEspionage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Alive.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/FormationsAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/BoostSupportAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ErasAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/EspionageAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate2.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"

namespace GameCore::AI::Planning {
inline UnitPlanningJob::UnitPlanningJob() : m_planners(nullptr), m_availablePlanners(nullptr) {}
}

#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueue.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueNode.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.parts/Buildings.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CInstance.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Citizens.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Combat.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.parts/CulturalIdentity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Culture.parts/Culture.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Gold.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.parts/Growth.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/City_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/CityOperations/City_Operations_Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TargetType.parts/TargetType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Movement.parts/Movement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelations.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Route_Instance.parts/Portal_Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include "Reconstruction/src/Platform/CompareExchange.hpp"

namespace Serialization {

// Linux XP2 RVA 0x21b7420
OStream& operator<<(OStream& stream, const GameCore::AI::Planning::Instance& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.m_unit->GetOwner();
    stream << value.m_unit->GetID();
    stream << value.m_turnsToSearch;
    stream << value.m_combatRange;
    stream << value.m_hasKill;
    return stream;
}

// Linux XP2 RVA 0x21b74b0
IStream& operator>>(IStream& stream, GameCore::AI::Planning::Instance& value) {
    unsigned int version;
    stream >> version;
    GameCore::PlayerTypes player;
    ReadVersioned(stream, player, version, 2, GameCore::PlayerTypes(-1));
    int unitId;
    stream >> unitId;
    if (player != GameCore::PlayerTypes(-1)) {
        value.m_unit = GameCore::Unit::CManager::EditUnit(
            GameCore::Player::ComponentID(player, unitId, GameCore::Player::ComponentID::UNIT));
    }
    stream >> value.m_turnsToSearch;
    stream >> value.m_combatRange;
    stream >> value.m_hasKill;
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"

namespace Serialization {

// Linux XP2 RVA 0x21b7560
OStream& operator<<(OStream& stream, const GameCore::AI::Planning::Manager& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.m_player->GetID();
    return stream;
}

// Linux XP2 RVA 0x21b75b0
IStream& operator>>(IStream& stream, GameCore::AI::Planning::Manager& value) {
    unsigned int version;
    stream >> version;
    int player;
    stream >> player;
    value.m_player = &GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes(player));
    value.InitializeSignals();
    value.InitArchive();
    value.m_Initialized = true;
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Types/Types_Vector.parts/VectorLifetime.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitPlanning_Manager.parts/PlotsOnly.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21b78d0
void PlotsOnly::Initialize(const GameCore::Unit::Instance* unit, bool requireMovesRemaining, int numTurns) {
    m_mustHaveMovesRemaining = requireMovesRemaining;
    unit->GetRange();
    const int moves = unit->GetMaxMoves() * numTurns;
    m_plots.reserve(3 * moves * (moves + 1) + 1);
}

// Linux XP2 RVA 0x21b7910
void PlotsOnly::AddReachablePosition(const GameCore::PlotCoord& location, const GameCore::PlotCoord&,
                                     uint, GameCore::FixedPoint movesRemaining, bool combatOnly) {
    if (combatOnly) return;
    if (m_mustHaveMovesRemaining) {
        const GameCore::FixedPoint zero(0);
        if (movesRemaining == zero) return;
    }

    bool exists = false;
    for (const auto& plot : m_plots) {
        if (plot == location) {
            exists = true;
            break;
        }
    }
    if (!exists) m_plots.push_back(location);
}

PlotsOnly::PlotsOnly() = default;
}

namespace GameCore::AI::Planning {
PlotsOnly::~PlotsOnly() = default;
}

#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/AttackType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.inl"
#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/MemberDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsFinalDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/ResultsDamage.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/AiTarget.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Member.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Combat_Results.parts/Results.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"
#include <algorithm>
#include <utility>

namespace GameCore::AI {
extern AiTargetType TARGET_CIVILIAN;
extern AiTargetType TARGET_ENEMY_COMBAT_DISTRICT;
extern AiTargetType TARGET_HIGH_PRIORITY_UNIT;
extern AiTargetType TARGET_LOW_PRIORITY_UNIT;
extern AiTargetType TARGET_RELIGIOUS_UNIT;
extern AiTargetType TARGET_TRADER;
} // namespace GameCore::AI

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21b9870
Instance::TargetInformation::TargetInformation() : NumAttackPositions(0) {
}

// Linux XP2 RVA 0x21b7a90
void Instance::SetupTargets(const GameCore::AI::Targets & targets) {
    const int range = m_unit->GetMaxMoves() * m_turnsToSearch;
    const int maxTargetDistance = range + m_unit->GetRange();
    const GameCore::Map::Instance & map = GameCore::Map::GetInstance();
    const GameCore::PlotCoord unitLocation(m_unit->GetLocation());

    m_availableTargets.clear();
    const uint uiSourceListSize = targets.GetTargetList().size();
    if (!uiSourceListSize) return;

    uint uiAvailableTargetCount = 0;
    auto target = targets.begin();
    const auto targetEnd = targets.end();
    for (; target != targetEnd; ++target) {
        if (map.GetPlotDistance(unitLocation, target->Location) <= maxTargetDistance)
            ++uiAvailableTargetCount;
    }
    if (!uiAvailableTargetCount) return;

    m_availableTargets.reserve(uiAvailableTargetCount);
    target = targets.begin();
    const auto end = targets.end();
    for (; target != end; ++target) {
        if (map.GetPlotDistance(unitLocation, target->Location) > maxTargetDistance) continue;
        GameCore::AI::Planning::Instance::TargetInformation targetInfo;
        m_availableTargets.push_back(std::move(targetInfo));
        m_availableTargets.back().TargetType = target->TargetType;
        m_availableTargets.back().TargetLocation = target->Location;
        m_availableTargets.back().TargetId = target->TargetId;
    }
}

// Linux XP2 RVA 0x21b7c50
void Instance::UpdateCachedValues() {
    m_uiUnitLayerID = m_unit->GetLocationLayer();
    m_eUnitDomain = m_unit->GetDomain();
    m_kUnitLocation = m_unit->GetLocation();
    m_eUnitOwner = m_unit->GetOwner();
    m_iUnitRange = m_unit->GetRange();
    m_bUnitCanAttackAfterMoving = m_unit->GetCanAttackAfterMoving();
    m_bUnitIsCombat = m_unit->IsCombat();
    m_bHasReligiousStrength = m_unit->GetReligion().GetReligiousStrength() > 0;
}

// Linux XP2 RVA 0x21b7d20
void Instance::DoCombatSimulations() {
    uint uiTotal = 0;
    for (GameCore::AI::Planning::Instance::TargetInformation & targetInfo : m_availableTargets)
        uiTotal += targetInfo.NumAttackPositions;
    if (!uiTotal) return;

    for (TargetPlanning::iterator itr = m_availableTargets.begin(); itr != m_availableTargets.end(); ++itr) {
        GameCore::AI::Planning::Instance::TargetInformation & targetInfo = *itr;
        if (targetInfo.NumAttackPositions <= 0) continue;

        for (uint uiPosition = 0; uiPosition < static_cast<uint>(targetInfo.NumAttackPositions); ++uiPosition) {
            targetInfo.ExpectedDamage[uiPosition] = 0;
            targetInfo.ExpectedSelfDamage[uiPosition] = 0;
            targetInfo.IsKillAttack[uiPosition] = false;
            targetInfo.ExpectedReturnDamage[uiPosition] = 0;
            targetInfo.ExpectedTargetReturnDamage[uiPosition] = 0;
        }

        GameCore::Combat::Results simulatedCombat;
        simulatedCombat.SetUnit(GameCore::Combat::MEMBER_ATTACKER, m_unit);

        int hitPointsToKill;
        if (targetInfo.TargetType >= GameCore::AI::TARGET_CIVILIAN &&
            targetInfo.TargetType <= GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) {
            GameCore::Unit::Instance * defendingUnit = GameCore::Unit::CManager::EditUnit(targetInfo.TargetId);
            if (!defendingUnit) continue;
            if (defendingUnit->IsDelayedDeath()) continue;
            simulatedCombat.SetUnit(GameCore::Combat::MEMBER_DEFENDER, defendingUnit);
            hitPointsToKill = defendingUnit->GetMaxDamage() - defendingUnit->GetDamage();
        } else if (targetInfo.TargetType == GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT) {
            GameCore::District::Instance * defendingDistrict =
                GameCore::City::CManager::EditDistrict(targetInfo.TargetId);
            if (!defendingDistrict) continue;
            simulatedCombat.SetDistrict(GameCore::Combat::MEMBER_DEFENDER, defendingDistrict);
            hitPointsToKill = defendingDistrict->GetMaxDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON) -
                defendingDistrict->GetDamage(GameCore::DefenseTypes::DISTRICT_DEFENSE_GARRISON);
        } else {
            continue;
        }

        simulatedCombat.SetLocation(targetInfo.TargetLocation);
        GameCore::Combat::Manager::SetCombatTypeFromMembers(&simulatedCombat);
        GameCore::Combat::Manager::AddSupportMembers(&simulatedCombat, 0x40);
        GameCore::Combat::Manager::GenerateCombatResults(&simulatedCombat, true, true);

        int attackDamage = std::max(
            simulatedCombat.GetDamageTo(GameCore::Combat::MEMBER_DEFENDER),
            simulatedCombat.GetDefenseDamageTo(GameCore::Combat::MEMBER_DEFENDER));
        if (targetInfo.TargetType == GameCore::AI::TARGET_CIVILIAN || targetInfo.TargetType == GameCore::AI::TARGET_TRADER) attackDamage = 150;

        const int attackSelfDamage = simulatedCombat.GetDamageTo(GameCore::Combat::MEMBER_ATTACKER);
        const bool simulatedReligiousCombat = simulatedCombat.GetType() == GameCore::CombatTypes::COMBAT_RELIGIOUS;
        if (!simulatedReligiousCombat) {
            if (targetInfo.TargetType == GameCore::AI::TARGET_RELIGIOUS_UNIT || targetInfo.TargetType == GameCore::AI::TARGET_TRADER) attackDamage = static_cast<int>(static_cast<float>(hitPointsToKill) * 1.5f);
        }

        targetInfo.ExpectedDamage[0] = attackDamage;
        targetInfo.ExpectedSelfDamage[0] = attackSelfDamage;
        targetInfo.IsKillAttack[0] = attackDamage >= hitPointsToKill;
        if (attackDamage > hitPointsToKill) m_hasKill = true;
        for (uint uiTargetIndex = 1; uiTargetIndex < static_cast<uint>(targetInfo.NumAttackPositions); ++uiTargetIndex) {
            targetInfo.ExpectedDamage[uiTargetIndex] = targetInfo.ExpectedDamage[uiTargetIndex - 1];
            targetInfo.ExpectedSelfDamage[uiTargetIndex] = targetInfo.ExpectedSelfDamage[uiTargetIndex - 1];
            targetInfo.IsKillAttack[uiTargetIndex] = targetInfo.IsKillAttack[uiTargetIndex - 1];
        }

        const bool isReligiousCombat = targetInfo.TargetType == GameCore::AI::TARGET_RELIGIOUS_UNIT &&
            m_unit->GetReligion().GetReligiousStrength() > 0;
        if ((targetInfo.TargetType >= GameCore::AI::TARGET_LOW_PRIORITY_UNIT &&
             targetInfo.TargetType <= GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) || isReligiousCombat) {
            simulatedCombat.SetUnit(GameCore::Combat::MEMBER_ATTACKER,
                simulatedCombat.GetUnit(GameCore::Combat::MEMBER_DEFENDER));
        } else {
            if (targetInfo.TargetType != GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT) continue;
            if (simulatedCombat.GetDistrict(GameCore::Combat::MEMBER_DEFENDER)->GetAttackStrength(false) ==
                GameCore::FixedPoint(0)) continue;
            simulatedCombat.SetDistrict(GameCore::Combat::MEMBER_ATTACKER,
                simulatedCombat.GetDistrict(GameCore::Combat::MEMBER_DEFENDER));
        }
        simulatedCombat.SetUnit(GameCore::Combat::MEMBER_DEFENDER, m_unit);
        for (uint uiPosition = 0; uiPosition < static_cast<uint>(targetInfo.NumAttackPositions); ++uiPosition) {
            simulatedCombat.SetLocation(targetInfo.AttackPositions[uiPosition]);
            GameCore::Combat::Manager::SetCombatTypeFromMembers(&simulatedCombat);
            GameCore::Combat::Manager::AddSupportMembers(&simulatedCombat, 0x40);
            GameCore::Combat::Manager::GenerateCombatResults(&simulatedCombat, true, true);
            targetInfo.ExpectedReturnDamage[uiPosition] =
                simulatedCombat.GetDamageTo(GameCore::Combat::MEMBER_DEFENDER);
            targetInfo.ExpectedTargetReturnDamage[uiPosition] =
                simulatedCombat.GetDamageTo(GameCore::Combat::MEMBER_ATTACKER);
        }
    }
}

// Linux XP2 RVA 0x21b8200
void Instance::AddReachablePosition(const GameCore::PlotCoord & location, const GameCore::PlotCoord & parent,
                                    uint numTurns, GameCore::FixedPoint movesRemaining, bool combatOnly) {
    if (!combatOnly && m_availablePlots.size() >= m_availablePlots.capacity()) return;

    const GameCore::Map::Instance * map = GameCore::Context::Globals::GetMap();
    const int mapWidth = map->GetGridWidth();
    const GameCore::Map::Plot::Instance * plot = map->GetPlot(location);
    if (!GameCore::Unit::Placement::IsValidLocation(m_unit->GetFormation(), location, 1, nullptr, INT32_MAX, {})) return;

    if (!combatOnly) {
        bool alreadyOnList = false;
        for (MoveInformation & move : m_availablePlots) {
            if (move.ReachablePosition == location) {
                if (move.NumTurns - 1u >= numTurns ||
                    (move.NumTurns == numTurns && movesRemaining > move.MovesRemaining)) {
                    move.NumTurns = numTurns;
                    move.MovesRemaining = movesRemaining;
                }
                alreadyOnList = true;
                break;
            }
        }

        if (!alreadyOnList) {
            m_availablePlots.push_back();
            m_availablePlots.back().ReachablePosition = location;
            m_availablePlots.back().NumTurns = numTurns;
            m_availablePlots.back().MovesRemaining = movesRemaining;
        }
    } else {
        const bool bPlotIsWater = plot->IsWater();
        const bool bPlotIsCity = plot->IsCity();
        for (GameCore::AI::Planning::Instance::TargetInformation & targetInfo : m_availableTargets) {
            GameCore::PlotCoord moveLocation(location);
            GameCore::PlotCoord targetLocation(targetInfo.TargetLocation);
            int distance = map->GetPlotDistance(moveLocation, targetInfo.TargetLocation);
            int attackTurn = static_cast<int>(numTurns);
            if (targetInfo.TargetType == GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT ||
                (targetInfo.TargetType >= GameCore::AI::TARGET_CIVILIAN &&
                 targetInfo.TargetType <= GameCore::AI::TARGET_HIGH_PRIORITY_UNIT)) {
                bool checkForNextTurnAttack = true;
                if (!m_combatRange || (targetInfo.TargetType == GameCore::AI::TARGET_CIVILIAN && !distance)) {
                    switch (distance) {
                    case 0:
                        if (m_eUnitDomain == static_cast<GameCore::DomainTypes>(2) && bPlotIsWater) continue;
                        if (m_eUnitDomain == static_cast<GameCore::DomainTypes>(0) && !bPlotIsWater && !bPlotIsCity)
                            continue;
                        moveLocation = parent;
                        checkForNextTurnAttack = false;
                        break;
                    case 1:
                        if (movesRemaining == GameCore::FixedPoint(0) || moveLocation == m_kUnitLocation) {
                            bool canMoveAndAttack = true;
                            const GameCore::Map::ComponentIDFixedVector & mapLayerUnits =
                                map->GetUnits().GetUnits(targetLocation, m_uiUnitLayerID);
                            for (const GameCore::Player::ComponentID & plotUnit : mapLayerUnits) {
                                if (plotUnit.GetOwner() != m_eUnitOwner) {
                                    canMoveAndAttack = false;
                                    break;
                                }
                            }
                            if (canMoveAndAttack) {
                                distance = 0;
                                checkForNextTurnAttack = movesRemaining == GameCore::FixedPoint(0);
                            }
                        }
                        break;
                    }
                }
                if (checkForNextTurnAttack && (movesRemaining == GameCore::FixedPoint(0) ||
                    (moveLocation != m_kUnitLocation && !m_bUnitCanAttackAfterMoving)))
                    ++attackTurn;
            }

            if (distance <= m_combatRange && targetInfo.NumAttackPositions <
                GameCore::AI::Planning::Instance::TargetInformation::MAX_NUMBER_ATTACK_POSITIONS) {
                if (m_eUnitDomain == static_cast<GameCore::DomainTypes>(2)) {
                    if (!m_iUnitRange && map->GetPlotUnchecked(targetLocation)->IsWater()) continue;
                    if (m_iUnitRange > 0 && map->GetPlotUnchecked(moveLocation)->IsWater()) continue;
                }
                if (distance > 0 && (targetInfo.TargetType == GameCore::AI::TARGET_CIVILIAN ||
                                     targetInfo.TargetType == GameCore::AI::TARGET_RELIGIOUS_UNIT ||
                                     targetInfo.TargetType == GameCore::AI::TARGET_TRADER)) continue;

                bool alreadyOnList = false;
                for (int i = 0; i < targetInfo.NumAttackPositions; ++i) {
                    if (targetInfo.AttackPositions[i] == moveLocation) {
                        alreadyOnList = true;
                        break;
                    }
                }
                if (!alreadyOnList) {
                    const bool isReligiousCombat = targetInfo.TargetType == GameCore::AI::TARGET_RELIGIOUS_UNIT &&
                        m_bHasReligiousStrength;
                    if (!m_bUnitIsCombat && !isReligiousCombat) continue;
                    if (targetInfo.TargetType == GameCore::AI::TARGET_RELIGIOUS_UNIT &&
                        !isReligiousCombat && m_bUnitIsCombat) {
                        if (GameCore::Game::DiplomaticRelations::Get().GetWarType(
                                m_eUnitOwner, targetInfo.TargetId.GetOwner()) == static_cast<GameCore::WarTypes>(-1))
                            continue;
                    }
                    if (targetInfo.TargetType >= GameCore::AI::TARGET_CIVILIAN &&
                        targetInfo.TargetType <= GameCore::AI::TARGET_HIGH_PRIORITY_UNIT) {
                        const GameCore::Unit::Instance * defendingUnit =
                            GameCore::Unit::CManager::GetUnit(targetInfo.TargetId);
                        if (!defendingUnit || defendingUnit->IsDelayedDeath()) continue;
                    } else if (targetInfo.TargetType == GameCore::AI::TARGET_ENEMY_COMBAT_DISTRICT) {
                        GameCore::District::Instance * defendingDistrict =
                            GameCore::City::CManager::EditDistrict(targetInfo.TargetId);
                        if (!defendingDistrict) continue;
                    } else {
                        continue;
                    }
                    if (m_combatRange > 1 && distance > 1) {
                        if (!GameCore::Unit::Sight::Manager::CanSeePlot(
                                m_unit, m_eUnitOwner, distance, moveLocation, targetLocation)) continue;
                    }

                    targetInfo.AttackPositions[targetInfo.NumAttackPositions] = moveLocation;
                    targetInfo.AttackTurn[targetInfo.NumAttackPositions] = attackTurn;
                    targetInfo.ExpectedDamage[targetInfo.NumAttackPositions] = 0;
                    targetInfo.ExpectedSelfDamage[targetInfo.NumAttackPositions] = 0;
                    targetInfo.ExpectedReturnDamage[targetInfo.NumAttackPositions] = 0;
                    targetInfo.ExpectedTargetReturnDamage[targetInfo.NumAttackPositions] = 0;
                    targetInfo.IsKillAttack[targetInfo.NumAttackPositions] = false;
                    ++targetInfo.NumAttackPositions;
                }
            }
        }
    }
    (void)mapWidth;
}

} // namespace GameCore::AI::Planning

// Linux XP2 RVA 0x21b77d0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Planning::Instance & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

// XP2 sees these before their callers, which then need no unwind path.
namespace Types {
// (conversion instantiation removed)
template void Vector<GameCore::AI::Planning::Instance::MoveInformation, LinearAlloc::Default<1, 0>>::Destroy(
    GameCore::AI::Planning::Instance::MoveInformation*, unsigned);
} // namespace Types

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21b8910
bool Instance::CanReach(const GameCore::PlotCoord & location, uint numTurns, bool movesRemain,
                        uint distance, GameCore::PlotCoord * goodLocation) const {
    // Linux XP2 RVA 0x21b9530
    const auto exact = [&location, &numTurns, &movesRemain](const MoveInformation & move) {
        if (!(move.ReachablePosition == location)) return false;
        if (move.NumTurns > numTurns) return false;
        if (movesRemain) { if (move.MovesRemaining > GameCore::FixedPoint(0)) return true; return false; }
        return true;
    };
    if (!distance) {
        const auto move = std::find_if(m_availablePlots.begin(), m_availablePlots.end(), exact);
        if (move != m_availablePlots.end()) {
            if (goodLocation) *goodLocation = move->ReachablePosition;
            return true;
        }
    } else {
        const auto * map = GameCore::Context::Globals::GetMap();
        // Linux XP2 RVA 0x21b9590
        const auto atDistance = [&](const MoveInformation & move) {
            return static_cast<uint>(map->GetPlotDistance(move.ReachablePosition, location)) == distance &&
                   move.NumTurns <= numTurns &&
                   (!movesRemain || move.MovesRemaining > GameCore::FixedPoint(0)) &&
                   (Unit::Placement::GetFriendlyUnitsOfTypeCount(
                        m_unit->GetFormation(),
                        map->GetUnits().GetUnits(move.ReachablePosition, m_unit->GetLocationLayer()),
                        false) == 0 ||
                    move.ReachablePosition == m_unit->GetLocation());
        };
        const auto move = std::find_if(m_availablePlots.begin(), m_availablePlots.end(), atDistance);
        if (move != m_availablePlots.end()) {
            if (goodLocation) *goodLocation = move->ReachablePosition;
            return true;
        }
    }
    return false;
}

// Linux XP2 RVA 0x21b8a70
bool Instance::TurnsTo(const GameCore::PlotCoord & location, uint & numTurns,
                       GameCore::FixedPoint & movesLeft) const {
    // Linux XP2 RVA 0x21b9680
    const auto matches = [&location](const MoveInformation & move) {
        return move.ReachablePosition == location;
    };
    const auto move = std::find_if(m_availablePlots.begin(), m_availablePlots.end(), matches);
    if (move != m_availablePlots.end()) {
        numTurns = move->NumTurns;
        movesLeft = move->MovesRemaining;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x21b8b00
const GameCore::AI::Planning::Instance::TargetInformation * Instance::TargetInfo(GameCore::Player::ComponentID id, GameCore::AI::AiTargetType targetType) const {
    // Linux XP2 RVA 0x21b9690
    const auto matches = [&id, targetType](const TargetInformation & target) {
        return target.TargetId == id && (targetType == static_cast<AiTargetType>(-1) || target.TargetType == targetType);
    };
    const auto target = std::find_if(m_availableTargets.begin(), m_availableTargets.end(), matches);
    if (target != m_availableTargets.end()) return &*target;
    return nullptr;
}

} // namespace GameCore::AI::Planning

// Linux XP2 RVA 0x21b8d60
void GameCore::AI::Planning::Manager::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_syncArchive.SetID(UINT32_MAX);
    if (m_player) {
        m_player->GetSignals().OnTurnActivate.Unsubscribe(m_turnActivatedSignal);
        m_player->GetSignals().OnDoTurnDeactivate.Unsubscribe(m_turnDeactivatedSignal);
    }
    m_unitPlanners.edit().clear();
}

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21b8d20
bool Manager::Initialize(GameCore::Player::Instance * player) {
    if (!m_Initialized) {
        m_player = player;
        InitArchive();
        InitializeSignals();
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x21b8b80
Manager::Manager()
    : m_syncArchive(*this, AutoVariableString("AI::Planning::Manager"),
                    AutoVariable::GetSyncManager()),
      m_Initialized(false),
      m_player(nullptr),
      m_priority("m_priority", m_syncArchive, static_cast<Control::ControlPriority>(3), false),
      m_unitPlanners("m_unitPlanners", m_syncArchive) {}

// Linux XP2 RVA 0x21b7600
void Manager::InitializeSignals() {
    m_turnActivatedSignal = m_player->GetSignals().OnTurnActivate.Subscribe(
        Message::Slot(this, &Manager::DoTurnActivate));
    m_turnDeactivatedSignal = m_player->GetSignals().OnDoTurnDeactivate.Subscribe(
        Message::Slot(this, &Manager::DoTurnDeactivate));
}

// Linux XP2 RVA 0x21b9040
void Manager::LogPlanningOutput() const {
    Interfaces::ILogFile1* log = Context::Globals::GetLogging()->GetLogFile(0x5a8a30ceu);
    if (!log || !log->IsEnabled()) return;
    Context::Globals::GetMap();
    const int gameTurn = Context::Globals::GetGame()->GetCurrentGameTurn();
    for (const Instance& planner : m_unitPlanners.get()) {
        const Unit::Instance* unit = planner.GetUnit();
        if (unit) {
            ::String::Basic plots;
            ::String::Basic text;
            for (const auto& plan : planner) {
                text.Format(", %d:%d(%d/%d)", plan.ReachablePosition.x, plan.ReachablePosition.y, plan.NumTurns, plan.MovesRemaining.AsInt());
                plots.Append(text.c_str());
            }
            ::String::Basic line;
            line.Format("%d, %d, %s, %d", gameTurn, m_player->GetID(), unit->GetDefinition()->GetUnitType(),
                        planner.size());
            line.Append(plots);
            log->Message(line.c_str());
        }
    }
}

// Linux XP2 RVA 0x21b94b0
void Manager::OnWarDeclared() {
    const auto& targets = m_player->GetTargets();
    for (auto& planner : m_unitPlanners.edit()) planner.Reinitialize(targets, 2);
    RunPlanningJobs();
}

// Linux XP2 RVA 0x21b7720
void Manager::InitArchive() {
    if (m_player->IsParticipant()) {
        m_syncArchive.SetID(Player::ComponentID{m_player->GetID(), 0,
                                                Player::ComponentID::AI_UNIT_PLANNING_MANAGER}.GetBits());
    } else {
        m_syncArchive.SetID(UINT32_MAX);
    }
    Context::Globals::GetLogging()->SetLogFileName(
        AI_PLANNING_LOG, L"AI_Planning.csv", 0,
        "Game Turn, Player, Unit, Num Spots, Locations");
    GameCore::Interfaces::ILoggingManager1 * logging = Context::Globals::GetLogging();
    logging->SetTypeEnabled(AI_PLANNING_LOG,
                            Context::Globals::GetLogging()->IsEnabled(0x10b39140u));
}

// Linux XP2 RVA 0x21b9280
void Manager::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool) {
    if (!(m_priority == priority) || !m_player) return;

    {
        const Instance empty;
        m_unitPlanners.edit().push_back_copy(empty, m_player->GetUnits().GetList().Size());
    }

    auto planner = m_unitPlanners.edit().begin();
    auto& units = m_player->EditUnits();
    for (auto unit = units.Begin(); unit != units.End(); ++planner, ++unit) {
        unit->SetAiPlanner(planner);
        planner->Initialize(&*unit, m_player->GetTargets(), 2);
    }
    RunPlanningJobs();
}

// Linux XP2 RVA 0x21b9400
void Manager::DoTurnDeactivate(GameCore::AI::Control::ControlPriority) {
    m_unitPlanners.edit().clear();
    auto& units = m_player->EditUnits();
    for (auto unit = units.Begin(); unit != units.End(); ++unit)
        unit->SetAiPlanner(nullptr);
}

// Linux XP2 RVA 0x21b8de0
void Manager::RunPlanningJobs() {
    uint uiWorkSize = m_unitPlanners.get().size();
    if (!uiWorkSize) return;

    Game::Instance::Edit().IncrementGameStateLock();
    uint uiThreadCount = std::min(
        uiWorkSize, Formation::Movement::GetInstance().GetMaxPathFinders());
    if (uiThreadCount <= 1) {
        for (auto& job : m_unitPlanners.edit()) job.Execute();
    } else {
        PlannerInUseVector aPlannersInUse;
        aPlannersInUse.resize(m_unitPlanners.get().size(), 0);
        ::Types::Vector<UnitPlanningJob, ::Types::LinearAlloc::Default<1, 0> > kPlanningJobs;
        kPlanningJobs.resize(uiThreadCount);

        auto* pPlanners = &m_unitPlanners.edit();
        for (auto& kJob : kPlanningJobs) kJob.Intialize(pPlanners, &aPlannersInUse);

        auto& globalAi = Game::GetInstance().GetGlobalAi();
        for (uint uiJobInstance = 1; uiJobInstance < kPlanningJobs.size(); ++uiJobInstance)
            globalAi.SubmitJob(kPlanningJobs[uiJobInstance], "AI Unit Planning");
        globalAi.RunJobs();
        kPlanningJobs[0].Execute(0);
        globalAi.WaitForJobs();
    }

    for (auto& planner : m_unitPlanners.edit()) planner.DoCombatSimulations();
    Game::Instance::Edit().DecrementGameStateLock();
    LogPlanningOutput();
}

} // namespace GameCore::AI::Planning

#include "Reconstruction/inc/AutoVariableBodies.hpp"

namespace GameCore::AI::Planning {
Manager::~Manager() = default;
}

namespace GameCore::AI::Planning {

// Linux XP2 RVA 0x21bc710
void UnitPlanningJob::Execute(const uint32) {
    const uint uiPlannerCount = m_availablePlanners->size();
    for (uint uiIndex = 0; uiIndex < uiPlannerCount; ++uiIndex) {
        if (Platform::CompareExchange(
                reinterpret_cast<volatile int *>(&m_availablePlanners->at(uiIndex)), 1, 0) == 0)
            m_planners->at(uiIndex).Execute();
    }
}

// Linux XP2 RVA 0x21b7820
AutoVariableString Instance::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("Unit %i:%i, %i plots, %i targets",
        m_unit->GetType(), m_unit->GetID(), m_availablePlots.size(), m_availableTargets.size());
    return text;
}

// Linux XP2 RVA 0x21b7a30
void Instance::Initialize(GameCore::Unit::Instance * unit, const GameCore::AI::Targets & targets, int numTurns) {
    m_unit = unit;
    m_combatRange = unit->GetRange();
    m_hasKill = false;
    m_turnsToSearch = numTurns;
    const int radius = m_unit->GetMaxMoves() * numTurns;
    m_availablePlots.reserve(1 + 3 * radius * (radius + 1));
    SetupTargets(targets);
}

// Linux XP2 RVA 0x21b7c20
void Instance::Reinitialize(const GameCore::AI::Targets & targets, int) {
    // XP2 retains the original search horizon and allocation.
    m_availablePlots.clear();
    SetupTargets(targets);
}

// Linux XP2 RVA 0x21b7cc0
void Instance::Execute() {
    if (!m_unit || m_unit->IsDelayedDeath() || m_unit->GetDomain() == static_cast<GameCore::DomainTypes>(1)) return;
    UpdateCachedValues();
    if (m_unit->GetFormation())
        GameCore::Formation::Movement::BreadthFirstSearch(m_unit->GetFormation(), *this, true, m_turnsToSearch, 0x115);
}

// Linux XP2 RVA 0x21b88f0
bool Instance::IsUnit(GameCore::IDType id) const {
    return m_unit->GetID() == id;
}

} // namespace GameCore::AI::Planning

// Linux XP2 RVA 0x21b8d50
bool GameCore::AI::Planning::Manager::IsInitialized() const {
    return m_Initialized;
}
