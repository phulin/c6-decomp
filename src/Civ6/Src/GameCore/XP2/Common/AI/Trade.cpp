#include "Civ6/Src/GameCore/Core/Common/City_CManager.h"
#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/MapChanges.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Climate.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_History_Moment.h"
#include "Civ6/Src/GameCore/XP2/Common/MapGen/Terrain_Builder.h"
#include "Civ6/Src/GameCore/Core/Common/Pathfinder_Node.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Resources.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Culture.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/City.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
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
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Trade.parts/CityTradeConnection.auto.inl"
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
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.parts/DiplomaticVisibilitySource_XP1.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.parts/DiplomaticVisibilitySource.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/BufferVector.inl"
#include "Reconstruction/src/ASL/StdLib/Sort.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.h"
#include "Reconstruction/inc/GameCore/AI/Functions.hpp"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Unit { class Instance; }

#include "CivTech/Libs/Types/Types_Vector.h"

namespace GameCore::AI::Trade {

class TradeAiRecruiter : public GameCore::AI::Control::UnitEvaluator {
public:
    // XP2 declaration 0x21b6ff0
    virtual bool ChooseUnitsFrom(::Types::Vector<GameCore::Unit::Instance *, ::Types::LinearAlloc::Default<1, 0> > & availableUnits);
};

} // namespace GameCore::AI::Trade

#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Utilities_FixedPointBufferVector.h"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_IDList.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Reconstruction/inc/GameCore/Rules/Economic/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Economic.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_MakeTradeRoute.h"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BoostSupport.parts/BoostSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledgeOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivArmyKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GameEffects.parts/CollectionIndexData.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/DiplomaticEvaluators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiCongressSupport.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiUnitEfficiency.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAiProjectModifiers.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Utilities_ListManagement.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetsIterators.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetListAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/TradeKnowledge.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/AiTypes.parts/TriggeredTreeInfo.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.h"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EditGame.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/ScriptSystem.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitCombatRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitSettlement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitEvangelize.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitProductionTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorOr.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/UrbanDefenses.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/CitiesOwner.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/DiplomacyPlayerAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/GrievanceDecay.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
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
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Reconstruction/src/MSVC2012.inl"
#include "CivTech/Libs/Platform/MultiPlatform/Platform_TBBJobManager.inl"
#include "CivTech/Libs/Types/Types_BlockAllocator.parts/BlockAllocator.inl"
#include "CivTech/Libs/Types/Types_BitField.parts/DynamicBitField.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashMap.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/FixedBuffer.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/ActionEvalVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/ArmyKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityBuild.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CityBuild.parts/CityEvaluationJob.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/CitySiteEvaluation.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CityTradeInfo.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.parts/CivKnowledge.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Contract.parts/Handle.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Diplomatic.parts/Diplomatic.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticActions.parts/DiplomaticActionHandler.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticState.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/DiplomaticTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Economic.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/EspionageManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/GlobalAi.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/GlobalAi.parts/MayhemTracker.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/ReligiousManager.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/StateVector.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/TargetList.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.parts/Targets.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/DiplomaticState.parts/TriggeredTransition.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/UnitProduction.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/City_Placement.parts/Placement.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Globals.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource.parts/DiplomaticVisibilitySource.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticVisibilitySource_XP1.parts/DiplomaticVisibilitySource_XP1.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.parts/Yield.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Formation_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Cities.parts/Cities.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location1.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.parts/Vertex.auto.inl"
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
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Node.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Operation.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/PreOperationState.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_Queue.parts/Request.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"
#include <algorithm>
#include "Reconstruction/src/GameCore/IndexListDestructor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Movement.inl"

namespace GameCore::AI::Trade {
inline bool TradeAiRecruiter::ChooseUnitsFrom(
    ::Types::Vector<GameCore::Unit::Instance *,
                    ::Types::LinearAlloc::Default<1, 0> > & availableUnits) {
    // XP2 backs up before erase so the loop increment revisits the shifted unit.
    // Removing the first entry temporarily forms an iterator before begin().
    for (auto it = availableUnits.begin(); it != availableUnits.end(); ++it) {
        const GameCore::Definition::Unit * const & unitDef =
            GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<uint32_t>((*it)->GetType()));

        if (!unitDef->IsMakeTradeRoute() || (*it)->GetTrade().IsOnActiveRoute()) {
            auto cur = it;
            --it;
            availableUnits.erase(cur);
        }
    }

    return availableUnits.size() != 0;
}
}

namespace Serialization {

// Linux XP2 RVA 0x21b4620
OStream& operator<<(OStream& stream, const GameCore::AI::Trade::City& value) {
    const int version = 3;
    stream << version;
    stream << value.m_city->GetComponentID();
    stream << value.m_curTradeRoutes;
    stream << value.m_curTradeUnits;
    stream << value.m_tradeConnectedCities;
    stream << value.m_knownFailedConnections;
    return stream;
}

// Linux XP2 RVA 0x21b46a0
IStream& operator>>(IStream& stream, GameCore::AI::Trade::City& value) {
    int version;
    stream >> version;
    GameCore::Player::CityID city;
    stream >> city;
    value.m_city = GameCore::City::CManager::EditCity(city);
    stream >> value.m_curTradeRoutes;
    stream >> value.m_curTradeUnits;
    if (version <= 2) {
        decltype(value.m_knownFailedConnections) connectedCities;
        stream >> connectedCities;
    } else {
        stream >> value.m_tradeConnectedCities;
    }
    ReadVersioned(stream, value.m_knownFailedConnections, version, 2, value.m_knownFailedConnections);
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"

namespace Serialization {

// Linux XP2 RVA 0x21b4770
OStream& operator<<(OStream& stream, const GameCore::AI::Trade::Player& value) {
    const int version = 3;
    stream << version;
    stream << value.m_player->GetID();
    stream << value.m_controlId;
    stream << value.m_bestTechDrivenRoad;
    stream << value.m_turnsSinceRailroadTree;
    return stream;
}

// Linux XP2 RVA 0x21b47e0
IStream& operator>>(IStream& stream, GameCore::AI::Trade::Player& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player;
    EnumFromStream(stream, player);
    value.m_player = &GameCore::Context::Globals::GetPlayer(player);
    stream >> value.m_controlId;
    ReadVersioned(stream, value.m_bestTechDrivenRoad, version, 2, GameCore::RouteTypes(-1));
    ReadVersioned(stream, value.m_turnsSinceRailroadTree, version, 3, -1);
    value.m_Initialized = true;
    return stream;
}

} // namespace Serialization

namespace GameCore::AI {
extern AiEvent AI_EVENT_NEEDS_RAILROAD;
extern GameCore::RouteTypes ROUTE_RAILROAD;
}

namespace GameCore::AI::Trade {

// Linux XP2 RVA 0x21b50b0
Player::Player() {
    m_Initialized = false;
    m_player = nullptr;
    m_controlId = UINT32_MAX;
    m_turnsSinceRailroadTree = -1;
    m_bestTechDrivenRoad = static_cast<RouteTypes>(-1);
}

// Linux XP2 RVA 0x21b50e0
bool Player::Initialize(GameCore::Player::Instance * player, GameCore::IDType econControlId) {
    if (!m_Initialized) {
        m_player = player;
        m_controlId = econControlId;
        m_turnsSinceRailroadTree = -1;
        m_Initialized = true;
    }
    return true;
}

// Linux XP2 RVA 0x21b5100
void Player::Uninitialize() {
    if (!m_Initialized) return;
    m_Initialized = false;
    m_player = nullptr;
    m_controlId = UINT32_MAX;
}

// Linux XP2 RVA 0x21b5120
void Player::AddNewTradeUnit(GameCore::Unit::Instance * unit) {
    const auto* unitDef = GameCore::Definitions::GetUnitDefinitions().At(
        static_cast<uint32_t>(unit->GetType()));
    if (!unitDef) return;
    if (!unitDef->IsMakeTradeRoute()) return;
    unit->SetAiController(m_controlId);
    unit->GetMovesRemaining() > GameCore::FixedPoint(0);
}

// Linux XP2 RVA 0x21b51b0
void Player::ManageTradeRoutes(GameCore::AI::Economic*) {
    if (m_player->IsHuman()) return;

    GameCore::IdList tradeUnits;
    {
        GameCore::AI::Trade::TradeAiRecruiter evaluator;
        m_player->GetAiControlManager().RecruitUnits(
            GameCore::AI::Control::ControlPriority::CP_LOW_PRIORITY, m_controlId, &evaluator, 0, false);
        m_player->GetAiControlManager().GetMyUnits(m_controlId, tradeUnits);
    }

    int bonusVisLevels = 0;
    const auto& visSourcesXP1 = GameCore::Definitions::GetDiplomaticVisibilitySource_XP1Definitions();
    const auto& visSources = GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions();
    for (const auto& source : visSources) {
        const auto* visSourceXP1 = visSourcesXP1.Find(source->GetTypeHash());
        if (!visSourceXP1) continue;
        if (!visSourceXP1->GetTradePostTraitReference()) continue;
        GameCore::DiplomaticVisibilitySources sourceType =
            static_cast<GameCore::DiplomaticVisibilitySources>(source->GetCollectionIndex());
        auto visibilityList = m_player->GetDiplomacy().GetDynamicVisibility(sourceType);
        for (const GameCore::Player::DiploVisibilityAddition& visibilitySource : visibilityList)
            bonusVisLevels += visibilitySource.m_iAmount;
    }

    GameCore::Trade::Manager& tradeManager = GameCore::Trade::Manager::Edit();
    struct TradeRanking {
        GameCore::Player::CityID CityId;
        GameCore::FixedPoint Value;

        // Linux XP2 RVA 0x21b5dd0
        TradeRanking(GameCore::Player::CityID city, GameCore::FixedPoint value) : CityId(city), Value(value) {}
        // Linux XP2 RVA 0x21b60e0
        TradeRanking(TradeRanking&&) = default;
        // Linux XP2 RVA 0x21b6740
        TradeRanking& operator=(TradeRanking&&) = default;
        // Linux XP2 RVA 0x21b6900
        TradeRanking(const TradeRanking&) = default;
        // Linux XP2 RVA 0x21b6930
        TradeRanking& operator=(const TradeRanking&) = default;
    };

    for (unsigned int unitId : tradeUnits) {
        GameCore::Unit::Instance* unit = m_player->GetUnits().Find(unitId);
        if (!unit || unit->IsDelayedDeath()) continue;
        const GameCore::City::Instance* unitCity = GameCore::City::CManager::GetCityAt(unit->GetLocation());
        if (!unitCity || unit->GetTrade().IsOnActiveRoute()) continue;

        const GameCore::AI::Trade::City& cityTrade = unitCity->GetCityBuildAI().GetTrade();
        ::Types::Vector<TradeRanking, ::Types::LinearAlloc::Default<1, 0> > tradeRankings;
        const auto& knowledge = m_player->GetTargets().GetKnowledgeBase();
        tradeRankings.reserve(knowledge.GetKnownCities().size());
        for (const GameCore::AI::CityKnowledge& knownCity : knowledge.GetKnownCities()) {
            if (!cityTrade.HasTradePathTo(knownCity.GetId())) continue;
            if (knownCity.GetOwner() == m_player->GetID()) {
                if (knownCity.GetId() != unitCity->GetComponentID()) {
                    GameCore::FixedPoint tradeRouteYield(0);
                    {
                        uint uiYieldCount = GameCore::Definitions::GetYieldDefinitions().GetCount();
                        auto* originStorage = static_cast<GameCore::FixedPoint *>(
                            __builtin_alloca(sizeof(GameCore::FixedPoint) * uiYieldCount));
                        GameCore::FixedPointBufferVector aTradeRouteOriginYields(originStorage, uiYieldCount);
                        GameCore::Rules::Economic::Get().CalculateTradeRouteOriginYields(
                            unitCity->GetComponentID(), knownCity.GetId(), &aTradeRouteOriginYields,
                            static_cast<GameCore::ResourceTypes>(-1), false);
                        auto* destinationStorage = static_cast<GameCore::FixedPoint *>(
                            __builtin_alloca(sizeof(GameCore::FixedPoint) * uiYieldCount));
                        GameCore::FixedPointBufferVector aTradeRouteDestinationYields(destinationStorage, uiYieldCount);
                        GameCore::Rules::Economic::Get().CalculateTradeRouteDestinationYields(
                            unitCity->GetComponentID(), knownCity.GetId(), &aTradeRouteDestinationYields,
                            static_cast<GameCore::ResourceTypes>(-1), false);
                        for (uint uiYield = 0; uiYield < uiYieldCount; ++uiYield) {
                            const GameCore::YieldTypes yieldType = static_cast<GameCore::YieldTypes>(uiYield);
                            tradeRouteYield += GameCore::AI::ValueManager::NormalizeYields(
                                aTradeRouteOriginYields[static_cast<int>(yieldType)], yieldType, m_player);
                            tradeRouteYield += GameCore::AI::ValueManager::NormalizeYields(
                                aTradeRouteDestinationYields[static_cast<int>(yieldType)], yieldType, m_player);
                        }
                    }
                    if (tradeManager.BestPathConnectingValue(unitCity->GetComponentID(), knownCity.GetId()) == 0) {
                        tradeRouteYield *= GameCore::FixedPoint(3);
                    }
                    tradeRankings.push_back(TradeRanking(knownCity.GetId(), tradeRouteYield));
                }
            } else {
                if (m_player->IsAtWarWith(knownCity.GetOwner())) continue;
                GameCore::FixedPoint tradeRouteYield(0);
                {
                    uint uiYieldCount = GameCore::Definitions::GetYieldDefinitions().GetCount();
                    auto* originStorage = static_cast<GameCore::FixedPoint *>(
                        __builtin_alloca(sizeof(GameCore::FixedPoint) * uiYieldCount));
                    GameCore::FixedPointBufferVector aTradeRouteOriginYields(originStorage, uiYieldCount);
                    GameCore::Rules::Economic::Get().CalculateTradeRouteOriginYields(
                        unitCity->GetComponentID(), knownCity.GetId(), &aTradeRouteOriginYields,
                        static_cast<GameCore::ResourceTypes>(-1), false);
                    for (uint uiYield = 0; uiYield < uiYieldCount; ++uiYield) {
                        const GameCore::YieldTypes yieldType = static_cast<GameCore::YieldTypes>(uiYield);
                        tradeRouteYield += GameCore::AI::ValueManager::NormalizeYields(
                            aTradeRouteOriginYields[static_cast<int>(yieldType)], yieldType, m_player);
                    }
                }
                int bonusMultiplier = 1;
                if (m_player->GetDiplomaticAI().WantsToBefriend(knownCity.GetOwner()))
                    bonusMultiplier += 2;
                if (!m_player->GetTrade().HasTradingPostInOpponentCity(knownCity.GetOwner(), false))
                    bonusMultiplier += 1 + bonusVisLevels;
                tradeRouteYield *= GameCore::FixedPoint(bonusMultiplier);
                tradeRankings.push_back(TradeRanking(knownCity.GetId(), tradeRouteYield));
            }
        }

        ASL::StdLib::Sort::sort(tradeRankings.begin(), tradeRankings.end(),
            // Linux XP2 RVA 0x21b6670
            [](const TradeRanking& lhs, const TradeRanking& rhs) { return lhs.Value > rhs.Value; });
        for (const TradeRanking& ranking : tradeRankings) {
            if (!tradeManager.CanStartRoute(unitCity->GetComponentID(), ranking.CityId, false)) continue;
            GameCore::Unit::Operations::Request request;
            GameCore::ResourceTypes bestResource = static_cast<GameCore::ResourceTypes>(-1);
            GameCore::Unit::Operations::MakeTradeRoute::MakeRequest(
                unitCity->GetLocation(), GameCore::City::CManager::GetCity(ranking.CityId)->GetLocation(),
                bestResource, &request);
            GameCore::Unit::Operations::Manager::Edit().Add(
                unit, request, GameCore::Unit::Operations::USE_REQUEST);
            break;
        }
        unit->SetProcessedTurn(true);
    }

    --m_turnsSinceRailroadTree;
    const int TURNS_BETWEEN_RR_STARTS = 10;
    if (m_bestTechDrivenRoad >= GameCore::AI::ROUTE_RAILROAD && m_turnsSinceRailroadTree < 0) {
        const auto bestCityRoute = [](const GameCore::AI::Trade::City& cityTrade) {
            return std::max_element(cityTrade.begin(), cityTrade.end(),
                // Linux XP2 RVA 0x21b5eb0
                [](const GameCore::AI::Trade::CityTradeConnection& lhs,
                   const GameCore::AI::Trade::CityTradeConnection& rhs) { return lhs.RailValue < rhs.RailValue; });
        };
        GameCore::AI::GameModifierAnalysis treeTrigger;
        for (const GameCore::City::Instance& city : m_player->GetCities()) {
            const GameCore::AI::Trade::City& cityTradeAi = city.GetCityBuildAI().GetTrade();
            const auto bestTrade = bestCityRoute(cityTradeAi);
            if (bestTrade != cityTradeAi.end() && bestTrade->RailValue > GameCore::FixedPoint(treeTrigger.Count)) {
                treeTrigger.Count = bestTrade->RailValue.AsInt();
                treeTrigger.City = &city;
                treeTrigger.CityId = bestTrade->TradeCity;
            }
        }
        if (treeTrigger.Count > 0) {
            m_player->GetSignals().OnAiUnitEvent.Dispatch(GameCore::AI::AI_EVENT_NEEDS_RAILROAD, &treeTrigger);
            m_turnsSinceRailroadTree = GameCore::Rules::Economic::Get().AdjustForGameSpeed(TURNS_BETWEEN_RR_STARTS);
        }
    }
}

// Linux XP2 RVA 0x21b51a0
void Player::UnlockNewRoute(GameCore::RouteTypes route) {
    m_bestTechDrivenRoad = std::max(m_bestTechDrivenRoad, route);
}

} // namespace GameCore::AI::Trade

// Linux XP2 RVA 0x21b4960
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Trade::Player & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI::Trade {

Player::~Player() = default;

// Linux XP2 RVA 0x21b49d0
City::City()
    : m_city(nullptr), m_curTradeRoutes(0), m_curTradeUnits(0) {}

// Linux XP2 RVA 0x21b4a30
void City::Initialize(GameCore::City::Instance * city) { this->m_city = city; }

// Linux XP2 RVA 0x21b4a40
void City::Update() {
    const GameCore::Player::Instance & owningPlayer =
        GameCore::Context::Globals::GetPlayer(m_city->GetOwner());
    const auto & cityKnowedge = owningPlayer.GetTargets().GetKnowledgeBase().GetKnownCities();
    const auto & cityLocation = m_city->GetLocation();
    const auto & visibility = owningPlayer.GetVisibility();
    const bool checkAllCities = m_tradeConnectedCities.size() == 0;
    const int RAILROAD_PLACEMENT_VALUE = 5;
    int checkedPaths = 0;
    const GameCore::Trade::Manager & tradeManager = GameCore::Trade::Manager::Get();

    for (const auto & knownCity : cityKnowedge) {
        auto it = std::find_if(m_tradeConnectedCities.begin(), m_tradeConnectedCities.end(),
            [knownCity](const CityTradeConnection & connection) {
                return connection.TradeCity == knownCity.GetId();
            });
        auto knownFailure = std::find(m_knownFailedConnections.begin(), m_knownFailedConnections.end(),
                                      knownCity.GetId());
        if (m_knownFailedConnections.end() != knownFailure) continue;

        if (it == m_tradeConnectedCities.end()) {
            const GameCore::City::Instance * const otherCity =
                GameCore::City::CManager::GetCity(knownCity.GetId());
            if (otherCity == m_city) continue;
            if (!otherCity) {
                m_tradeConnectedCities.erase(
                    std::remove_if(m_tradeConnectedCities.begin(), m_tradeConnectedCities.end(),
                        [knownCity](const CityTradeConnection & connection) {
                            return connection.TradeCity == knownCity.GetId();
                        }),
                    m_tradeConnectedCities.end());
                continue;
            }
            if (!visibility.IsRevealed(otherCity->GetLocation())) continue;
            if (!checkAllCities && checkedPaths++ > PATH_CHECKS_PER_TURN - 1) continue;

            if (GameCore::Trade::Movement::TestPath(
                    owningPlayer.GetID(), cityLocation, otherCity->GetLocation(), 1, nullptr)) {
                m_tradeConnectedCities.push_back(CityTradeConnection(knownCity.GetId()));
            } else {
                m_knownFailedConnections.push_back(knownCity.GetId());
            }
        } else {
            if (knownCity.GetOwner() == m_city->GetOwner()
                && knownCity.GetId() != m_city->GetComponentID() && !it->RailConnection) {
                if (tradeManager.BestPathConnectingValue(m_city->GetComponentID(), knownCity.GetId()) >=
                    RAILROAD_PLACEMENT_VALUE) {
                    it->RailConnection = true;
                    it->RailValue = 0;
                } else {
                    const int population = std::max(m_city->GetPopulation(), knownCity.GetPopulation());
                    it->RailValue = int(unsigned(population) * 100);
                }
            }
        }
    }

    if (checkedPaths == 0) m_knownFailedConnections.clear();
}

// Linux XP2 RVA 0x21b4fa0
bool City::HasTradePathTo(const GameCore::Player::CityID & city) const {
    return std::find_if(m_tradeConnectedCities.begin(), m_tradeConnectedCities.end(),
        // Linux XP2 RVA 0x21b5f20
        [city](const CityTradeConnection& connection) { return connection.TradeCity == city; })
        != m_tradeConnectedCities.end();
}

// Linux XP2 RVA 0x21b5020
void City::StartTradeRouteFrom(const GameCore::Player::CityID & origin, const GameCore::Player::CityID &) {
    if (origin == m_city->GetComponentID()) m_curTradeRoutes = int(unsigned(m_curTradeRoutes) + 1);
}

// Linux XP2 RVA 0x21b5060
void City::EndTradeRouteFrom(const GameCore::Player::Instance *, const GameCore::Player::Instance *, GameCore::Player::CityID cityID) {
    if (m_city && m_city->GetComponentID() == cityID) m_curTradeRoutes = int(unsigned(m_curTradeRoutes) - 1);
}

// Linux XP2 RVA 0x21b48e0
AutoVariableString City::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("Trade Routes: %i, Cities: ", m_curTradeRoutes);
    return AutoVariableString("");
}

} // namespace GameCore::AI::Trade

// Linux XP2 RVA 0x21b4890
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::AI::Trade::City & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::AI::Trade {
City::~City() = default;
}

#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/IStream.inl"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/OStream.inl"

namespace Serialization {

// Linux XP2 RVA 0x21b4580
OStream& operator<<(OStream& stream, const GameCore::AI::Trade::CityTradeConnection& value) {
    const int version = 1;
    stream << version;
    stream << value.TradeCity;
    stream << value.RailConnection;
    stream << value.RailValue;
    return stream;
}

// Linux XP2 RVA 0x21b45d0
IStream& operator>>(IStream& stream, GameCore::AI::Trade::CityTradeConnection& value) {
    int version;
    stream >> version;
    stream >> value.TradeCity;
    stream >> value.RailConnection;
    stream >> value.RailValue;
    return stream;
}

} // namespace Serialization

namespace GameCore::AI::Trade {

// Linux XP2 RVA 0x21b49b0
AutoVariableString Player::toString() const {
    AutoVariableString text("");
    return text;
}

} // namespace GameCore::AI::Trade
