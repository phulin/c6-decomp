#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore { struct PlotCoord; }
namespace GameCore::Unit { class Instance; }

#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI::BehaviorTree {

class FindUnitsEvaluator : public GameCore::AI::Control::UnitEvaluator {
    const GameCore::AI::BehaviorTree::UnitPriorityList & m_list;
    const GameCore::PlotCoord & m_location;
    bool m_getUpgradeable;
public:
    // XP2 declaration 0x26d7280
    FindUnitsEvaluator(const GameCore::AI::BehaviorTree::UnitPriorityList & list, const GameCore::PlotCoord & location, bool getUpgradeable);
    // XP2 declaration 0x26d5220
    virtual bool ChooseUnitsFrom(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits);
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d7280
inline FindUnitsEvaluator::FindUnitsEvaluator(
    const UnitPriorityList & list, const GameCore::PlotCoord & location,
    bool getUpgradeable)
    : m_list(list),
      m_location(location),
      m_getUpgradeable(getUpgradeable) {}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Core/Common/Map_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Upgrade_Manager.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Reconstruction/src/GameCore/Definition/DefinitionCollectionWithTypeIndexIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstanceIsPlot.inl"
#include "Reconstruction/src/GameCore/Map/PlotIndex.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstancePlotXY.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Map_UnitContainer.parts/UnitContainer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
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
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/Types/Types_FastDelegate.parts/FastDelegate1.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_MapComponentIDVector.inl"
#include "Civ6/Src/GameCore/Core/Common/Map_IInstance.parts/IInstance.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Plot_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/SharedData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtFindAvailableUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NodeDataStructs.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Definitions/GetUnitDefinitions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTargetPoint.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationEnemyPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTree.parts/BehaviorTree.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Blackboard.h"
#include "CivTech/Libs/Serialization/Common/StreamOperators/Stream_TypesContainers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/Operation.auto.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NodeDefinition.h"
#include "Reconstruction/src/AutoVariable/ToString.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamMovement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtAddGoalTech.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtChooseCityForBuilding.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtNotDecorator.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtRunBehaviorTree.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BuildFromCity.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/ChooseImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/ClearPlots.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/ArchaeologistNodes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BarbarianManagement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtBuildImprovement.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationCityAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/ChooseDistrict.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NuclearNodes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BtMoveUnit.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/NavalSupport.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/OperationAttack.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/SpyNodes.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAiInfo.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/GatherBuildings.h"
#include "CivTech/Libs/String/Common/String_Basic.h"
#include "Reconstruction/inc/GameCore/Interfaces/ILogFile1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.h"
#include "Civ6/Src/GameCore/Shared/Lua_Args_Handle.h"
#include "Reconstruction/inc/GameCore/Lua/Utility/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeamIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingExclusions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingRegionalRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/BuildingTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/CivicReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPlacement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictOnePerCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTravel.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictHolyCity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/DistrictCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureRemovalTech.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/FeatureHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClassName.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTerritory.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementBuild.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/ImprovementTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyCosts.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/TechnologyReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.parts/DiplomaticRelationship.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_Eras.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.parts/CivicResearchContract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Contract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.parts/TechResearchContract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Contracts.parts/UnitRequestContract.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Operation.parts/OperationTeam.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.parts/Building.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.parts/Civic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Difficulty.parts/Difficulty.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.parts/District.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature.parts/Feature.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.parts/GreatPersonClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement.parts/Improvement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.parts/Technology.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Interfaces.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

namespace GameCore::Player { class Instance; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDType.h"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.h"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::AI::BehaviorTree {

class NearestCityJob : public ::Platform::Job {
    GameCore::PlayerTypes m_ownerId;
    GameCore::IDType m_unitId;
    GameCore::DistrictTypes m_goalDistrict;
    GameCore::PlotCoord m_bestLocation;
    bool m_needsGreatWorkBuilding;
    GameCore::DistrictTypes m_neededDistrict;
public:
    // XP2 declaration 0x26d8130
    NearestCityJob();
    // XP2 declaration 0x26d7400
    void Initialize(const GameCore::Player::Instance & owner, GameCore::IDType unitId, GameCore::DistrictTypes goal);
    // XP2 declaration 0x26d7700
    virtual void Execute(const uint32 nThreadID);
    // XP2 declaration 0x26d74c0
    GameCore::IDType GetUnit() const;
    // XP2 declaration 0x26d74d0
    GameCore::PlotCoord GetPlot() const;
    // XP2 declaration 0x26d7510
    bool GetNeedsGreatWorkBuilding() const;
    // XP2 declaration 0x26d7500
    GameCore::DistrictTypes GetNeededDistrict() const;
};

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d74c0
inline GameCore::IDType NearestCityJob::GetUnit() const { return m_unitId; }

// Linux XP2 RVA 0x26d7500
inline GameCore::DistrictTypes NearestCityJob::GetNeededDistrict() const { return m_neededDistrict; }

// Linux XP2 RVA 0x26d7510
inline bool NearestCityJob::GetNeedsGreatWorkBuilding() const {
    return m_needsGreatWorkBuilding;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/Shared/Utilities.parts/CachedValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_BuildQueue.parts/BuildQueueCity.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceFounded.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.parts/InstanceCulturalIdentity.inl"
#include "Civ6/Src/GameCore/Shared/Base/CityOperations/City_Operations_Build.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Power.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionCombatBonus.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualReferences.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividualDistrict.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWorkIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"

#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.h"
namespace GameCore::AI::BehaviorTree {
inline GameCore::PlotCoord NearestCityJob::GetPlot() const { return m_bestLocation; }
}
namespace GameCore::AI::BehaviorTree {
inline void NearestCityJob::Initialize(
    const GameCore::Player::Instance & owner, GameCore::IDType unitId,
    GameCore::DistrictTypes goal) {
    m_ownerId = owner.GetID();
    m_unitId = unitId;
    m_goalDistrict = goal;
}
}
namespace GameCore::AI::BehaviorTree {
inline NearestCityJob::NearestCityJob()
    : m_bestLocation(), m_needsGreatWorkBuilding(false),
      m_neededDistrict(GameCore::DistrictTypes(-1)) {}
}

#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.parts/ReligionInCity.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Resources.parts/Resources.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.parts/GreatPersonIndividual.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.parts/GreatWork.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_LaunchInquisition.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.h"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.h"
#include "Reconstruction/src/GameCore/Definition/TechGoalPrerequisites.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/ResourceDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/InstanceLocation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/InfluenceMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.parts/Resource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/District_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Resource_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictAndBuildingsCreateUnitWithAbilityByClass.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateUnit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictCreateYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockCivic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/DistrictUnlockTech.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Districts.parts/Districts.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Requirement_Results.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d5220
bool FindUnitsEvaluator::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *,
                    ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    typedef ::Types::Vector<GameCore::Unit::Instance *,
                            ::Types::LinearAlloc::Default<1, 0> > UnitVector;

    if (m_list.size() != 0) {
        UnitVector possibleUnits;
        possibleUnits.reserve(availableUnits.size());

        for (GameCore::Unit::Instance * unitIt : availableUnits) {
            for (BehaviorTreePriority<GameCore::UnitTypes> listIt : m_list) {
                if (listIt.Item == unitIt->GetType()) {
                    possibleUnits.push_back(unitIt);
                    break;
                }
            }
        }

        int bestDistance = 0;
        BEHAVIOR_TREE_PRIORITY bestPriority = BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY;
        GameCore::Unit::Instance * bestUnit = nullptr;

        for (GameCore::Unit::Instance * it : possibleUnits) {
            BEHAVIOR_TREE_PRIORITY curPriority =
                BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY;
            for (BehaviorTreePriority<GameCore::UnitTypes> listIt : m_list) {
                if (listIt.Item == it->GetType()) {
                    curPriority = listIt.Priority;
                    break;
                }
            }

            int curDistance = GameCore::Context::Globals::GetMap()->GetPlotDistance(
                m_location, it->GetLocation());
            if (curPriority > bestPriority || bestUnit == nullptr ||
                (curPriority == bestPriority && curDistance < bestDistance)) {
                bestUnit = it;
                bestPriority = curPriority;
                bestDistance = curDistance;
            }
        }

        availableUnits.clear();
        availableUnits.push_back(bestUnit);
        return bestUnit != nullptr;
    }

    if (m_getUpgradeable) {
        UnitVector upgradeableUnits;
        upgradeableUnits.reserve(availableUnits.size());
        for (GameCore::Unit::Instance * unit : availableUnits) {
            if (GameCore::Unit::Upgrade::Manager::Get().CanUpgrade(
                    unit, true, nullptr)) {
                upgradeableUnits.push_back(unit);
            }
        }
        availableUnits = upgradeableUnits;
        return availableUnits.size() != 0;
    }

    return false;
}

// Linux XP2 RVA 0x26d5500
ACTION_STATE FindAvailableUnitNode::Update(
    NodeData & data, ACTION_STATE, bool,
    const Player::Instance & owner, BehaviorTree & currentTree) {
    FindUnitsData & myData = data.FindUnits;
    UnitPriorityList * neededUnits = myData.NeededUnits.Get();
    bool getUpgradeableUnits = myData.UpgradeableUnits.Get()
        ? *myData.UpgradeableUnits.Get()
        : false;
    UnitTypes explicitUnitType = static_cast<UnitTypes>(-1);

    if (myData.UnitTypeName.Get() &&
        Definitions::GetUnitDefinitions().Find(
            Utilities::MakeHash(myData.UnitTypeName.Get()->c_str()))) {
        explicitUnitType = static_cast<UnitTypes>(
            Definitions::GetUnitDefinitions().Find(
                Utilities::MakeHash(myData.UnitTypeName.Get()->c_str()))->GetCollectionIndex());
    }

    if (neededUnits == nullptr && getUpgradeableUnits == false && explicitUnitType == UnitTypes(-1))
        return ACTION_STATE::BT_ERROR;

    if (neededUnits != nullptr && explicitUnitType != UnitTypes(-1) && neededUnits->size() == 0) {
        neededUnits->push_back(BehaviorTreePriority<UnitTypes>(
            explicitUnitType, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
    }

    GameCore::PlotCoord goal = myData.GoalLocation.Get()
        ? *myData.GoalLocation.Get()
        : GameCore::PlotCoord();
    Operation::Operation * op = currentTree.EditOperation();

    if ((neededUnits == nullptr || neededUnits->size() == 0) &&
        getUpgradeableUnits == false && explicitUnitType == UnitTypes(-1)) {
        if (myData.LocatedUnits.Get()) myData.LocatedUnits.Get()->clear();
        return ACTION_STATE::BT_SUCCESS;
    }

    IdList ownedUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), ownedUnits);
    bool foundUnit = false;

    for (IdList::iterator it = ownedUnits.begin(); it != ownedUnits.end(); ++it) {
        const Unit::Instance * unit = owner.GetUnits().Find(*it);
        if (!unit || unit->IsDelayedDeath()) continue;

        if (neededUnits != nullptr) {
            for (UnitPriorityList::const_iterator unitIt = neededUnits->begin();
                 unitIt != neededUnits->end(); ++unitIt) {
                if (unitIt->Item == unit->GetType()) {
                    if (myData.LocatedUnits.Get()) {
                        myData.LocatedUnits.Get()->push_back(BehaviorTreePriority<unsigned int>(
                            unit->GetID(), -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                    }
                    foundUnit = true;
                }
            }
        }

        if (unit->GetType() == explicitUnitType) {
            if (myData.LocatedUnits.Get()) {
                myData.LocatedUnits.Get()->push_back(BehaviorTreePriority<unsigned int>(
                    unit->GetID(), -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
            }
            foundUnit = true;
        }

        if (getUpgradeableUnits && Unit::Upgrade::Manager::Get().CanUpgrade(unit, true, nullptr)) {
            foundUnit = true;
        }
    }

    UnitPriorityList listCopy = neededUnits != nullptr ? *neededUnits : UnitPriorityList();
    FindUnitsEvaluator evaluator(listCopy, goal, getUpgradeableUnits);
    if (!foundUnit || getUpgradeableUnits) {
        Control::ControlPriority myPriority = currentTree.GetRecruitPriority();
        owner.GetAiControlManager().RecruitUnits(
            myPriority, currentTree.GetControlId(), &evaluator,
            currentTree.GetPresentValue().AsInt(), false);
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), ownedUnits);

        for (IdList::iterator it = ownedUnits.begin(); it != ownedUnits.end(); ++it) {
            Unit::Instance * unit = owner.GetUnits().Find(*it);
            if (!unit) continue;

            if (op) op->AssignToTeam(unit, 0);

            if (neededUnits != nullptr) {
                for (UnitPriorityList::const_iterator unitIt = neededUnits->begin();
                     unitIt != neededUnits->end(); ++unitIt) {
                    if (unitIt->Item == unit->GetType()) {
                        if (myData.LocatedUnits.Get()) {
                            myData.LocatedUnits.Get()->push_back(BehaviorTreePriority<unsigned int>(
                                unit->GetID(), -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                        }
                        foundUnit = true;
                    }
                }
            }

            if (unit->GetType() == explicitUnitType) {
                if (myData.LocatedUnits.Get()) {
                    myData.LocatedUnits.Get()->push_back(BehaviorTreePriority<unsigned int>(
                        unit->GetID(), -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                }
                foundUnit = true;
            }

            if (getUpgradeableUnits && ownedUnits.size() != 0) {
                foundUnit = true;
            }
        }
    }

    if (foundUnit) return ACTION_STATE::BT_SUCCESS;
    return ACTION_STATE::BT_FAILURE;
}

// These write the text that Manager puts after each node in the AI logs.

// Linux XP2 RVA 0x26d5ba0
const char* FindAvailableUnitNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.FindUnits;
    if (!myData.NeededUnits.Get()) return "";
    if (myData.NeededUnits.Get()->size() > 0) {
        const uint unit = uint(myData.NeededUnits.Get()->at(0).Item);
        if (result == ACTION_STATE::BT_SUCCESS)
            output = "Found: ";
        else
            output = "Seeking: ";
        if (Definitions::GetUnitDefinitions().Find(unit))
            output += Definitions::GetUnitDefinitions().At(unit)->GetUnitType();
        else
            output += "Unknown Type!";
    } else {
        output = "Not seeking units";
    }
    return output.c_str();
}

// Linux XP2 RVA 0x26d61e0
const char* FindTargetsNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic&) {
    return "";
}

// Linux XP2 RVA 0x26d6340
const char* HasValidTargetNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic&) {
    return "";
}

// Linux XP2 RVA 0x26d6550
const char* IsAtWarNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    output.Format("%d wars (min)", data.IsAtWar.CurrentWars);
    return output.c_str();
}

// Linux XP2 RVA 0x26d6760
const char* IsNearFalloutNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26d68d0
const char* LuaScriptNode::Log(const NodeData&, ACTION_STATE, const BehaviorTree&, ::String::Basic& output) {
    return output.c_str();
}

// Linux XP2 RVA 0x26d6900
const char* HasInquisitionNode::Log(const NodeData&, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    output = result == ACTION_STATE::BT_SUCCESS ? "Has Inquisition" : "No Inquisition";
    return output.c_str();
}

// Linux XP2 RVA 0x26d6c50
const char* LaunchInquisitionNode::Log(const NodeData&, ACTION_STATE result, const BehaviorTree&, ::String::Basic&) {
    return result == ACTION_STATE::BT_SUCCESS ? "Launching Inquisition" : "Cannot launch inquisition";
}

// Linux XP2 RVA 0x26d6de0
const char* HasGreatPersonNode::Log(const NodeData& data, ACTION_STATE result, const BehaviorTree&, ::String::Basic& output) {
    const auto& myData = data.HasGreatPerson;
    output.Format("%s: %s", result == ACTION_STATE::BT_SUCCESS ? "Has" : "Does not have",
                  myData.GreatPersonClass != GreatPersonClassTypes::NO_GREAT_PERSON_CLASS
                      ? Definitions::GetGreatPersonClassDefinitions().At(uint(myData.GreatPersonClass))->GetGreatPersonClassType()
                      : "any great people");
    return output.c_str();
}

// Linux XP2 RVA 0x26d7030
const char* UseGreatPersonNode::Log(const NodeData& data, ACTION_STATE, const BehaviorTree&, ::String::Basic&) {
    if (data.UseGreatPerson.GreatPersonClass != GreatPersonClassTypes::NO_GREAT_PERSON_CLASS) return "Used great person";
    return "No great person used";
}

// Linux XP2 RVA 0x26d6770
ACTION_STATE LuaScriptNode::Update(NodeData& data, ACTION_STATE, bool, const Player::Instance&, BehaviorTree&) {
    const LuaScriptData& script = data.LuaScript;
    const ::String::Basic* functionName = script.FunctionName.Get();
    if (!functionName) return ACTION_STATE::BT_ERROR;
    PlotCoord location;
    static Data::TypedVariantManager ms_kVariantManager;
    Data::TypedVariantMap results(&ms_kVariantManager);
    Lua::Args::Handle args;
    Interfaces::IScriptSystem1* scriptSystem = Context::Globals::GetScriptSystem();
    if (Lua::Utility::CallProcessor(scriptSystem, functionName->c_str(), args.get(), results)) {
        const Data::TypedVariant* result = results.FindVariant(0x7301dd9eu);
        if (result && static_cast<int>(*result) > 0) return ACTION_STATE::BT_SUCCESS;
        return ACTION_STATE::BT_FAILURE;
    }
    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d5c80
ACTION_STATE FindTargetsNode::Update(NodeData& data, ACTION_STATE, bool,
                                     const GameCore::Player::Instance& owner,
                                     BehaviorTree& currentTree) {
    FindTargetsData& myData = data.FindTargets;
    auto* neededDistricts = myData.District.Get();
    if (neededDistricts) neededDistricts->clear();
    auto* neededBuildings = myData.Buildings.Get();
    if (neededBuildings) neededBuildings->clear();
    if (myData.ContractValue.Get()) *myData.ContractValue.Get() = 100;

    bool needsGreatWorkBuilding = false;
    if (myData.NearestOwnedCity.Get() && *myData.NearestOwnedCity.Get()) {
        using JobList = ::Types::Vector<NearestCityJob, ::Types::LinearAlloc::Default<1, 0>>;
        GameCore::IdList ownedUnits;
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), ownedUnits);
        GameCore::AI::GlobalAi& globalAi = GameCore::Context::Globals::GetGame()->GetGlobalAi();
        JobList nearestCities;
        nearestCities.reserve(ownedUnits.size());
        for (unsigned int unitId : ownedUnits) {
            NearestCityJob& job = nearestCities.emplace_back();
            job.Initialize(owner, unitId, static_cast<GameCore::DistrictTypes>(-1));
            globalAi.SubmitJob(job, "Nearest City Search");
        }
        globalAi.RunJobs();
        globalAi.WaitForJobs();

        bool setGoal = false;
        GameCore::BuildingTypes neededBuilding = static_cast<GameCore::BuildingTypes>(-1);
        FixedPointT<8> bestBuildingValue(0);
        for (NearestCityJob job : nearestCities) {
            GameCore::Unit::Instance* unit = owner.GetUnits().Find(job.GetUnit());
            if (unit) {
                if (job.GetPlot().IsValid()) {
                    unit->SetAiGoal(job.GetPlot());
                    setGoal = true;
                    continue;
                }

                if (job.GetNeededDistrict() != static_cast<GameCore::DistrictTypes>(-1)) {
                    unit->SetProcessedTurn(true);
                    if (neededDistricts) {
                        neededDistricts->push_back(BehaviorTreePriority<GameCore::DistrictTypes>(
                            job.GetNeededDistrict(), -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
                    }
                    continue;
                }

                if (!job.GetNeedsGreatWorkBuilding()) continue;
                unit->SetProcessedTurn(true);
                needsGreatWorkBuilding = true;
                if (!neededBuildings) continue;

                const GameCore::Definition::GreatPersonIndividual* const& gpIndividual =
                    unit->GetGreatPerson().GetIndividualDefinition();
                for (const GameCore::Definition::GreatWork* const& greatWork :
                     gpIndividual->GetGreatWorkCollection()) {
                    if (!greatWork) continue;
                    for (const GameCore::Definition::Building* const& candidate :
                         greatWork->GetBuildingCollection()) {
                        if (!candidate) continue;
                        const GameCore::BuildingTypes buildingType =
                            static_cast<GameCore::BuildingTypes>(candidate->GetCollectionIndex());
                        for (const GameCore::City::Instance& cityInstance : owner.GetCities()) {
                            const GameCore::AI::CityBuild& cityAi = cityInstance.GetCityBuildAI();
                            FixedPointT<8> buildingValue = cityAi.PresentValueOf(
                                buildingType, cityAi.GetBestLocationFor(buildingType, nullptr, nullptr));
                            if (buildingValue > bestBuildingValue) {
                                bestBuildingValue = buildingValue;
                                neededBuilding = buildingType;
                            }
                        }
                    }
                }
            }
        }

        if (needsGreatWorkBuilding && neededBuildings &&
            neededBuilding != static_cast<GameCore::BuildingTypes>(-1)) {
            neededBuildings->push_back(BehaviorTreePriority<GameCore::BuildingTypes>(
                neededBuilding, -1, BEHAVIOR_TREE_PRIORITY::BTP_NO_PRIORITY));
        }

        return setGoal ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_FAILURE;
    }
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26d6930
ACTION_STATE LaunchInquisitionNode::Update(NodeData & data, const Player::Instance & owner, BehaviorTree & currentTree) {
    LaunchInquisitionData & myData = data.LaunchInquisition;
    IdList myUnits;
    if (myData.Units.Get()) {
        myUnits.reserve(myData.Units.Get()->size());
        for (const auto & unit : *myData.Units.Get()) myUnits.push_back(unit.Item);
    } else {
        owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    }

    for (const unsigned int & unitId : myUnits) {
        const Unit::Instance * unit = owner.GetUnits().Find(unitId);
        if (unit && !unit->IsDelayedDeath() && unit->GetDefinition()->IsLaunchInquisition())
            return unit->CanMove() ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_RUNNING;
    }
    return ACTION_STATE::BT_FAILURE;
}

// Linux XP2 RVA 0x26d6ab0
void LaunchInquisitionNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    if (player.IsHuman()) return;

    LaunchInquisitionData & myData = data.LaunchInquisition;
    IdList myUnits;
    if (myData.Units.Get()) {
        myUnits.reserve(myData.Units.Get()->size());
        for (const auto & unit : *myData.Units.Get()) myUnits.push_back(unit.Item);
    } else {
        player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    }

    for (const unsigned int & unitId : myUnits) {
        Unit::Instance * unit = player.GetUnits().Find(unitId);
        if (unit && !unit->IsDelayedDeath() && unit->CanMove()) {
            Unit::Operations::Request request;
            request.eOperation = Unit::Operations::LaunchInquisition::GetOperationType();
            Unit::Operations::Manager::Edit().Add(unit, request, Unit::Operations::USE_REQUEST);
            break;
        }
    }
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/Shared/Base/UnitCommands/Unit_Commands_ActivateGreatPerson.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_FoundReligion.h"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Command.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitCommands/Unit_Commands_Request.parts/Request.auto.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d6e50
ACTION_STATE UseGreatPersonNode::Update(NodeData & data, const Player::Instance &, BehaviorTree &) {
    data.UseGreatPerson.GreatPersonClass = GreatPersonClassTypes(-1);
    return ACTION_STATE::BT_SUCCESS;
}

// Linux XP2 RVA 0x26d6e60
void UseGreatPersonNode::Execute(NodeData & data, BehaviorTree & currentTree, Manager &, Player::Instance & player) {
    if (player.IsHuman()) return;

    IdList myUnits;
    player.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    for (unsigned int unitId : myUnits) {
        Unit::Instance * const & unit = player.GetUnits().Find(unitId);
        if (unit && !unit->IsDelayedDeath() && unit->IsGreatPerson()) {
            data.UseGreatPerson.GreatPersonClass = unit->GetGreatPerson().GetClass();

            Unit::Commands::Request request = Unit::Commands::ActivateGreatPerson::MakeRequest();
            Unit::Operations::Request religionRequest = Unit::Operations::FoundReligion::MakeRequest();
            if (Unit::Commands::Manager::Edit().CanStart(unit, request, false, nullptr)) {
                Unit::Commands::Manager::Edit().Start(unit, request);
            } else if (Unit::Operations::Manager::Get().CanStart(unit, religionRequest, nullptr, false, nullptr)) {
                Unit::Operations::Manager::Edit().Add(unit, religionRequest, Unit::Operations::USE_REQUEST);
            }
        }
    }
}

// Linux XP2 RVA 0x26d7700
void NearestCityJob::Execute(const uint32) {
    const GameCore::Map::Instance * const map = GameCore::Context::Globals::GetMap();
    const GameCore::Player::Instance & owner = GameCore::Context::Globals::GetPlayer(m_ownerId);
    GameCore::Unit::Instance * const & unit = owner.GetUnits().Find(m_unitId);
    if (!unit || unit->IsDelayedDeath() || !unit->GetLocation().IsValid()) return;

    GameCore::DistrictTypes goalDistrict = m_goalDistrict;
    GameCore::BuildingTypes extraBuilding = GameCore::BuildingTypes(-1);
    bool isGreatPerson = false;
    ::Types::Vector<unsigned int, ::Types::LinearAlloc::Default<1, 0> > possiblePlots;
    if (unit->GetGreatPerson().GetClass() != GameCore::GreatPersonClassTypes(-1)) {
        isGreatPerson = true;
        const GameCore::Definition::GreatPersonIndividual * const & gpIndividual =
            unit->GetGreatPerson().GetIndividualDefinition();
        GameCore::Unit::GreatPerson::GetActivationPlots(
            GameCore::GreatPersonIndividualTypes(gpIndividual->GetCollectionIndex()),
            m_ownerId, possiblePlots);
    }

    GameCore::PlotCoord unitLoc = unit->GetLocation();
    uint unitIndex = unit->GetPlot()->GetIndex();
    int bestDistance = 0;
    bool bestSpotHasThreat = false;
    bool foundCity = false;
    if (isGreatPerson) {
        for (const unsigned int & plotIndex : possiblePlots) {
            int dist = map->GetPlotDistance(unitIndex, plotIndex);
            if (!foundCity || dist < bestDistance || bestSpotHasThreat) {
                int influence = owner.GetInfluenceMap().GetInfluence(plotIndex);
                if (m_bestLocation.IsValid() && !bestSpotHasThreat && influence > 0) continue;

                GameCore::Requirements::Results res;
                GameCore::PlotCoord curLocation = map->GetPlot(plotIndex)->GetLocation();
                if (!unit->GetGreatPerson().CanActivate(curLocation, res)) {
                    m_neededDistrict = res.NeededDistrict == GameCore::DistrictTypes(-1)
                        ? m_neededDistrict : res.NeededDistrict;
                    m_needsGreatWorkBuilding |= res.NeedsGreatWorkBuilding;
                } else {
                    bestSpotHasThreat = influence > 0;
                    m_bestLocation = curLocation;
                    foundCity = true;
                    bestDistance = dist;
                }
            }
        }

        for (const GameCore::District::Instance & district : owner.GetDistricts()) {
            int dist = map->GetPlotDistance(unitLoc, district.GetLocation());
            if (!foundCity || dist < bestDistance || bestSpotHasThreat) {
                int influence = owner.GetInfluenceMap().GetInfluence(district.GetLocation());
                if (m_bestLocation.IsValid() && !bestSpotHasThreat && influence > 0) continue;

                GameCore::Requirements::Results res;
                if (!unit->GetGreatPerson().CanActivate(district.GetLocation(), res)) {
                    m_neededDistrict = res.NeededDistrict == GameCore::DistrictTypes(-1)
                        ? m_neededDistrict : res.NeededDistrict;
                    m_needsGreatWorkBuilding |= res.NeedsGreatWorkBuilding;
                } else {
                    bestSpotHasThreat = influence > 0;
                    m_bestLocation = district.GetLocation();
                    foundCity = true;
                    bestDistance = dist;
                }
            }
        }
    } else {
        for (const GameCore::City::Instance & city : owner.GetCities().GetList()) {
            bool isSeaUnit = unit->GetDomain() == GameCore::DomainTypes::DOMAIN_SEA;
            const GameCore::UnitTypes upgradeUnit = GameCore::Unit::Upgrade::Manager::Get().GetUpgradeUnitType(unit);
            GameCore::ResourceTypes requiredResource = GameCore::ResourceTypes(-1);
            if (upgradeUnit != GameCore::UnitTypes(-1)) {
                const GameCore::Definition::Resource * const & neededResourceDef =
                    GameCore::Definitions::GetUnitDefinitions().At(static_cast<unsigned int>(upgradeUnit))
                        ->GetStrategicResourceReference();
                if (neededResourceDef) {
                    requiredResource = static_cast<GameCore::ResourceTypes>(
                        neededResourceDef->GetCollectionIndex());
                }
            }
            if (requiredResource != GameCore::ResourceTypes(-1) &&
                !GameCore::Map::Resource::Manager::CanAccessResourceForUnitUpgrade(
                    owner.GetID(), unit->GetDomain(), requiredResource)) continue;

            GameCore::PlotCoord cityLocation = city.GetLocation();
            if (isSeaUnit && !city.GetPlot()->IsCoastalLand(-1)) {
                if (GameCore::Definitions::GetDistrictDefinitions().Find(0xcbecc739u)) {
                    goalDistrict = GameCore::DistrictTypes(
                        GameCore::Definitions::GetDistrictDefinitions().Find(0xcbecc739u)->GetCollectionIndex());
                }
            }
            const GameCore::District::Instance * const & district =
                city.GetDistricts().GetDistrict(goalDistrict, false);
            if (district) {
                cityLocation = district->GetLocation();
            }
            const int dist = map->GetPlotDistance(unitLoc, cityLocation);
            if ((!foundCity || dist < bestDistance) &&
                (!isSeaUnit || map->GetPlot(cityLocation)->IsWater() ||
                 map->GetPlot(cityLocation)->IsCoastalLand(-1))) {
                m_bestLocation = cityLocation;
                foundCity = true;
                bestDistance = dist;
            }
        }
    }
}

// Linux XP2 RVA 0x26d6c70
ACTION_STATE HasGreatPersonNode::Update(NodeData & data, ACTION_STATE, bool, const Player::Instance & owner,
                                        BehaviorTree & currentTree) {
    HasGreatPersonData & myData = data.HasGreatPerson;
    if (myData.GreatPersonClass == GreatPersonClassTypes(0)) {
        myData.GreatPersonClass = myData.GreatPerson.Get() && !myData.GreatPerson.Get()->IsEmpty()
            ? GreatPersonClassTypes(Definitions::GetGreatPersonClassDefinitions().Find(
                  Utilities::MakeHash(myData.GreatPerson.Get()->c_str()))->GetCollectionIndex())
            : GreatPersonClassTypes(-1);
    }

    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    for (unsigned int unitId : myUnits) {
        const Unit::Instance * const & unit = owner.GetUnits().Find(unitId);
        if (unit && !unit->IsDelayedDeath()) {
            if (unit->GetGreatPerson().GetClass() == myData.GreatPersonClass ||
                (myData.GreatPersonClass == GreatPersonClassTypes(-1) &&
                 unit->GetGreatPerson().GetClass() != GreatPersonClassTypes(-1)))
                return ACTION_STATE::BT_SUCCESS;
        }
    }
    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/BeliefYield.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Religion.parts/ReligionBuildingYieldModifier.auto.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d68e0
ACTION_STATE HasInquisitionNode::Update(NodeData &, ACTION_STATE, bool, const Player::Instance & owner, BehaviorTree &) {
    return owner.GetReligion().HasLaunchedInquisition() ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d61f0
ACTION_STATE HasValidTargetNode::Update(NodeData &, ACTION_STATE, bool, const Player::Instance & owner, BehaviorTree & currentTree) {
    IdList myUnits;
    owner.GetAiControlManager().GetMyUnits(currentTree.GetControlId(), myUnits);
    for (unsigned int unitId : myUnits) {
        Unit::Instance * unit = owner.GetUnits().Find(unitId);
        if (unit && unit->GetAiGoal().IsValid() && unit->GetGreatPerson().IsGreatPerson()) {
            Requirements::Results results;
            if (!unit->GetGreatPerson().CanActivate(unit->GetAiGoal(), results)) unit->SetAiController(UINT32_MAX);
        }
    }
    return ACTION_STATE::BT_SUCCESS;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d6350
ACTION_STATE IsAtWarNode::Update(NodeData & data, ACTION_STATE, bool,
                                 const GameCore::Player::Instance & owner,
                                 BehaviorTree & currentTree) {
    IsAtWarData & myData = data.IsAtWar;

    int minNumberNeeded = myData.MinimumNeeded.Get() != nullptr ? *myData.MinimumNeeded.Get() : 1;
    bool includeBarbarians = myData.IncludeBarbarians.Get() != nullptr && *myData.IncludeBarbarians.Get();
    bool withOpTarget = myData.WithOperationTarget.Get() != nullptr && *myData.WithOperationTarget.Get();

    // XP2 checks the SkipMinors binding, then reads WithOperationTarget.
    bool skipMinors = myData.SkipMinors.Get() != nullptr && *myData.WithOperationTarget.Get();

    const GameCore::AI::Operation::Operation * const operation = currentTree.GetOperation();
    if (withOpTarget && operation == nullptr) return ACTION_STATE::BT_ERROR;

    GameCore::PlayerTypes neededPlayer = withOpTarget
        ? operation->GetEnemyPlayer() : GameCore::PlayerTypes::NO_PLAYER;

    myData.CurrentWars = 0;
    if (skipMinors && operation &&
        !GameCore::Player::Manager::GetInstance().IsMajor(operation->GetEnemyPlayer()))
        return ACTION_STATE::BT_SUCCESS;

    for (GameCore::PlayerTypes i : GameCore::Player::Manager::GetInstance().GetAliveIDs()) {
        if (i != owner.GetID() &&
            (!GameCore::Player::Manager::GetInstance().IsBarbarian(i) || includeBarbarians) &&
            owner.IsAtWarWith(i)) {
            if (i == neededPlayer) withOpTarget = false;
            if (!withOpTarget && ++myData.CurrentWars >= minNumberNeeded)
                return ACTION_STATE::BT_SUCCESS;
        }
    }

    return ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree

#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.h"
#include "Reconstruction/inc/GameCore/Map/Functions.hpp"
#include "Civ6/Src/GameCore/Core/Common/Map_Utility.parts/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_FalloutManager.parts/NuclearReactors.auto.inl"
#include "Reconstruction/auto/GameCore/Map/Functions.inl"

#include <functional>

namespace GameCore::AI::BehaviorTree {

// Linux XP2 RVA 0x26d6580
ACTION_STATE IsNearFalloutNode::Update(NodeData & data, ACTION_STATE, bool, const Player::Instance & owner,
                                       BehaviorTree & currentTree) {
    const IsNearFalloutData & myData = data.IsNearFallout;
    const int range = myData.Range.Get() ? *myData.Range.Get() : 1;
    const Game::Fallout::Manager & fallout = Game::Fallout::Manager::Get();
    Operation::Operation * op = currentTree.EditOperation();
    if (!op) return ACTION_STATE::BT_FAILURE;

    bool isNearFallout = false;
    const Map::Instance & map = Map::GetInstance();
    for (Operation::OperationTeam & team : *op) {
        for (const unsigned int & unitId : team) {
            const Unit::Instance * unit = owner.GetUnits().Find(unitId);
            if (unit && !unit->IsDelayedDeath()) {
                map.IterateNeighbors(unit->GetPlot(), range,
                    // Linux XP2 RVA 0x26d7130
                    [&isNearFallout, &team, &fallout, unitId](const Map::Plot::Instance * plot) {
                        if (fallout.HasFallout(plot->GetIndex())) {
                            isNearFallout = true;
                            team.AddEndangeredUnit(unitId);
                        }
                    });
            }
        }
    }
    return isNearFallout ? ACTION_STATE::BT_SUCCESS : ACTION_STATE::BT_FAILURE;
}

} // namespace GameCore::AI::BehaviorTree
