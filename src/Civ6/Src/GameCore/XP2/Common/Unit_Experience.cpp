#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.h"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Sight.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ParentPtr.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Experience.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "Civ6/Src/GameCore/Interfaces/RecycledIDContainer.parts/RecycledIDContainer.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableDestructor.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableConstructor.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "CivTech/Libs/Types/Types_Pair.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.parts/UnitPromotion.auto.inl"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"

namespace Serialization {

static const int CurrentVersion = 7;

// Linux XP2 RVA 0x2c17db0
OStream& operator<<(OStream& stream, const GameCore::Unit::Experience& value) {
    stream << CurrentVersion;
    stream << value.m_bCanPromote;
    stream << value.m_bExperienceLocked;
    stream << value.m_iExperience;
    stream << value.m_iLevel;
    stream << value.m_iStoredPromotions;
    stream << value.m_iPromoteNoFinishMoves;
    stream << value.m_xGeneralExperienceModifier;
    WriteIndexHashArray(stream, &value.m_abPromotionsEarned.front(),
                        GameCore::Definitions::GetUnitPromotionDefinitions());
    stream << value.m_sVeteranName;
    stream << value.m_bCanPromoteNotifyNeeded;
    stream << value.m_xAttackingExperienceModifierPercent;
    return stream;
}

// Linux XP2 RVA 0x2c17e70
IStream& operator>>(IStream& stream, GameCore::Unit::Experience& value) {
    int version;
    stream >> version;
    stream >> value.m_bCanPromote;
    ReadVersioned(stream, value.m_bExperienceLocked, version, 3, false);
    stream >> value.m_iExperience;
    stream >> value.m_iLevel;
    ReadVersioned(stream, value.m_iStoredPromotions, version, 6, 0);
    ReadVersioned(stream, value.m_iPromoteNoFinishMoves, version, 7, 0);
    stream >> value.m_xGeneralExperienceModifier;
    ReadIndexHashArray(stream, &value.m_abPromotionsEarned.front(),
                       GameCore::Definitions::GetUnitPromotionDefinitions());
    ReadVersioned(stream, value.m_sVeteranName, version, 2,
                  String::Base<String::UTF8>::EmptyString);
    ReadVersioned(stream, value.m_bCanPromoteNotifyNeeded, version, 4, false);
    ReadVersioned(stream, value.m_xAttackingExperienceModifierPercent, version, 5, 0);
    return stream;
}

} // namespace Serialization

#include "CivTech/Libs/Types/Types_Vector.parts/Vector.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Reconstruction/inc/GameCore/Reporting/Event/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Reporting_Event.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.h"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Signals.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Bonuses.h"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
#include "Civ6/Src/GameCore/XP2/Common/AI/Value_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Improvement_Yields.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/Player_Processor.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Espionage.h"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.h"
#include "Civ6/Src/GameCore/Shared/Base/UnitOperations/Unit_Operations_TeleportTo.h"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionPrereq.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.h"
#include "Civ6/Src/GameCore/Interfaces/GameCore_Notifications.h"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.h"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Manager.h"
#include "Civ6/Src/GameCore/Shared/Base/Notifications/Notification_PromoteUnit.h"
#include "Reconstruction/inc/GameCore/Rules/Combat/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.h"
#include "Reconstruction/src/Localization/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstance.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceComponentID.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Parameters.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Signals.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Control_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/MapGen/Map_Region.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Trade_Graph.h"
#include "Civ6/Src/GameCore/Core/Common/Core_Component.inl"
#include "Civ6/Src/GameCore/Core/Common/Core_Component_Container.parts/CoreComponentContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/VariantValue.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantMap.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/SiteEvaluator.parts/RegionEvaluator.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.inl"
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
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Configuration.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/EngineUtilityAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Context_Globals.parts/Logging.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Resources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2Disasters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TradeParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/WaterDamageParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersDistrictValue.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GrievanceParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GarrisonParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BuyPlotRange.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EconomicParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/EraParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTrade.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BombardParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/BarbarianCampParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/DistrictPopulationParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/TreasuryParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersGoodyHut.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/RiverDefense.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersStrategy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersCapture.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersTourism.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CombatParameters.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParametersUnitProduction.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/CostEscalation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/OuterDefenseCooldown.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/InstancePlayers.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/Signal.inl"
#include "Civ6/Src/GameCore/Shared/Signals.parts/CollectorDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAssignment.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDAccess.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDEquality.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDFromPointer.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentIDNotEqual.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ReligionAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceResources.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/ScoringAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceCultureAI.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/InstanceScratch.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/HeroesAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/AliveIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerTeams.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerLocalPlayer.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/ManagerMinorIDs.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/OffMapSpy.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.inl"
#include "Reconstruction/src/GameCore/PlotCoordDefault.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordInvalid.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Shared/Random.inl"
#include "Civ6/Src/GameCore/Core/Common/Notifications/Notification_Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Instance.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Modifiers.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_GreatPerson.inl"
#include "Reconstruction/src/GameCore/Unit/HeroAccess.inl"
#include "Civ6/Src/GameCore/Core/Common/Unit_IInstance.parts/IInstanceCoordinates.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/FormationAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/GreatPersonAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BarbarianTribeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/BuildCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/IgnoreRivers.inl"
#include "Civ6/Src/GameCore/Core/Common/UnitOperations/Unit_Operations_BaseHandler.parts/BaseHandler.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionInitiation.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/PlunderFaith.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/ReligionHealCharges.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_Queue.inl"
#include "Civ6/Src/GameCore/Shared/Utilities_WeightedVector.inl"
#include "CivTech/Libs/Types/Types_BaseMath.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchivePriority.inl"
#include "Reconstruction/src/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchiveClassContainer.inl"
#include "CivTech/Libs/String/Common/String_PaletteAllocator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/ConstHashTableForwardIterator.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTable.inl"
#include "CivTech/Libs/Types/Types_HashTable.parts/HashTableForwardIterator.inl"
#include "CivTech/Libs/AutoVariable/FAutoVariableString.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/ArrayVariant.auto.inl"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariant.auto.inl"
#include "Reconstruction/auto/FAutoArchive.inl"
#include "CivTech/Libs/AutoVariable/FAutoArchive.parts/FAutoArchiveHeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/CampLocation.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/ClansManager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/BarbarianClans_Manager.parts/UniqueUnitClaimData.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_XP2.parts/Unit_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Game_GlobalParameters.parts/GlobalParameters.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_ICore.h"
#include "Civ6/Src/GameCore/Shared/Signals_Interface.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CapturedSpy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/CasusBelliData.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/CityID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/CityWithSources.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/ComponentID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/Diplomacy.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_DiplomacyBlackboard.parts/DiplomacyBlackboard.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/Espionage.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/Instance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Manager.parts/Manager.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.parts/MissionHistoryRecord.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/NotificationID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Instance.parts/StartingValues.auto.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.parts/UnitID.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Units.parts/Units.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Rules_Combat.inl"
#include "Civ6/Src/GameCore/Shared/SharedParameters.parts/Location0.auto.inl"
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
#include "Civ6/Src/GameCore/XP2/Common/Unit_Placement.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Religion.parts/Religion.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_RockBand.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/SightModifiers.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Unit_Trade.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameEffects/GameEffects_CombatProposals.parts/CombatProposals.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfo.auto.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_TypeInfo.parts/TypeInfoArgument.auto.inl"
#include "Reconstruction/auto/Platform/Job.inl"
#include "CivTech/Libs/Platform/Common/Platform_JobManager.inl"

namespace GameCore::Unit {

// Linux XP2 RVA 0x2c181d0
bool Experience::CanEarnPromotion(UnitPromotionTypes ePromotion, bool bIgnoreRandomPromotionCheck) const {
    const auto* const pPromotionInfo = GameCore::Definitions::GetUnitPromotionDefinitions().At(
        static_cast<unsigned int>(ePromotion));
    if (!pPromotionInfo) return false;
    if (m_abPromotionsEarned[static_cast<int>(ePromotion)]) return false;

    {
        const auto* const pUnitInfo = GameCore::Definitions::GetUnitDefinitions().At(
            static_cast<unsigned int>(m_pUnit->GetType()));
        if (!bIgnoreRandomPromotionCheck && pUnitInfo->GetNumRandomChoices() > 0) {
            if (!GetPlayer().GetUnits().IsProposedPromotion(m_pUnit->GetID(), ePromotion)) return false;
        }
    }
    if (GameCore::Rules::Combat::Get().IsPromotionOfValidClass(m_pUnit->GetType(), ePromotion)) {
        const auto& kPromotions = GameCore::Definitions::GetUnitPromotionDefinitions();
        const auto& pPromotionInfo = kPromotions.At(static_cast<unsigned int>(ePromotion));
        const auto& kPrereqs = pPromotionInfo->GetPrereqUnitPromotionCollection();
        bool hasPrereq = true;
        for (const auto* it : kPrereqs) {
            hasPrereq = HasPromotion(static_cast<UnitPromotionTypes>(
                it->GetPrereqUnitPromotionReference()->GetCollectionIndex()));
            if (hasPrereq) break;
        }
        if (!hasPrereq) return false;
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2c184c0
void Experience::Promote(UnitPromotionTypes ePromotion) {
    if (!CanPromote()) return;

    if (ePromotion != static_cast<UnitPromotionTypes>(-1) && CanEarnPromotion(ePromotion, false)) {
        SetPromotion(ePromotion);
        if (m_pUnit->IsCombat()) {
            const int damage = GameCore::Context::Globals::GetParameters()->EXPERIENCE_PROMOTE_HEALED();
            m_pUnit->ChangeDamage(-damage);
        }

        ++m_iLevel;
        m_bCanPromote = false;

        const auto* unit = GameCore::Definitions::GetUnitDefinitions().At(
            static_cast<unsigned int>(m_pUnit->GetType()));
        if (unit->GetNumRandomChoices() > 0) {
            EditPlayer().EditUnits().SetPromotionSelected(m_pUnit->GetID(), ePromotion, true);
        }

        m_bCanPromoteNotifyNeeded = false;
        if (GetPlayer().IsHuman()) {
            auto& notificationManager = GameCore::Reporting::Notification::Manager::Edit();
            const auto notificationType = static_cast<GameCore::Notifications::Types>(0x2ba6e111u);
            auto* notification = notificationManager.FindType(notificationType, m_pUnit->GetOwner());
            if (notification) {
                static_cast<GameCore::Reporting::Notification::PromoteUnit*>(notification)->RemovePromotableUnit(
                    m_pUnit->GetComponentID());
            }
        }

        GameCore::Context::Globals::GetGame()->GetSignals().OnUnitPromoted.Dispatch(m_pUnit.get(), m_iLevel);
        GameCore::Reporting::Event::Send(0xa038d885u,
                                         m_pUnit->GetComponentID(), m_iLevel);

        if (m_iStoredPromotions > 0) {
            const int experience = GetExperienceForNextLevel() - GetExperiencePoints();
            m_bExperienceLocked = false;
            ChangeExperience(experience);
            ChangeStoredPromotions(-1);
        }
    }

    m_bExperienceLocked = false;
    GameCore::Context::Globals::GetGame()->GetSignals().PostUnitPromotionEarned.Dispatch(m_pUnit.edit(), ePromotion);
}

// Linux XP2 RVA 0x2c18740
void Experience::ChangeExperience(int iExperience) {
    if (!m_bExperienceLocked && iExperience > 0 && !m_pUnit->IsDead() && !m_pUnit->IsBarbarian()) {
        m_iExperience += iExperience;
        const int experienceForNextLevel = GetExperienceForNextLevel();
        if (m_iExperience >= experienceForNextLevel) {
            m_iExperience = experienceForNextLevel;
            m_bExperienceLocked = true;
            m_bCanPromote = true;
            m_bCanPromoteNotifyNeeded = true;

            const auto* unit = GameCore::Definitions::GetUnitDefinitions().At(
                static_cast<unsigned int>(m_pUnit->GetType()));
            if (unit->GetNumRandomChoices() != 0) {
                if (!GetPlayer().GetUnits().HasProposedPromotions(m_pUnit->GetID())) {
                    EditPlayer().EditUnits().GenerateRandomPromotions(m_pUnit->GetType(), m_pUnit->GetID());
                }
            }

            if (GameCore::Context::Globals::ObserverCanSeePlayer(m_pUnit->GetOwner())) {
                auto text = Localization::Lookup("LOC_WORLD_UNIT_EXPERIENCE_INCREASE_LEVEL_FLOATER");
                text << iExperience;
                GameCore::Reporting::Event::Send(
                    GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<unsigned int>(iExperience)),
                    m_pUnit->GetComponentID(), m_pUnit->GetLocation(), text);
            }
        } else {
            if (GameCore::Context::Globals::ObserverCanSeePlayer(m_pUnit->GetOwner())) {
                auto text = Localization::Lookup("LOC_WORLD_UNIT_EXPERIENCE_INCREASE_FLOATER");
                text << iExperience;
                GameCore::Reporting::Event::Send(
                    GameCore::Reporting::Event::Type(0x45b517d6u, static_cast<unsigned int>(iExperience)),
                    m_pUnit->GetComponentID(), m_pUnit->GetLocation(), text);
            }
        }

        GameCore::Reporting::Event::Send(0xa479f83fu, m_pUnit->GetComponentID());
    }
}

// Linux XP2 RVA 0x2c189f0
void Experience::SetLevel(int iLevel) {
    m_iLevel = iLevel;
    GameCore::Reporting::Event::Send(0xa038d885u,
                                     m_pUnit->GetComponentID(), m_iLevel);
}

// Linux XP2 RVA 0x2c18a40
void Experience::CheckPromoteNotification() {
    if (!CanPromote() || !m_bCanPromoteNotifyNeeded) return;
    m_bCanPromoteNotifyNeeded = false;
    if (!GetPlayer().IsHuman()) return;

    bool created = false;
    auto& notificationManager = GameCore::Reporting::Notification::Manager::Edit();
    const auto notificationType = static_cast<GameCore::Notifications::Types>(0x2ba6e111u);
    auto* notification = notificationManager.FindType(notificationType, m_pUnit->GetOwner());
    if (!notification) {
        auto& createManager = GameCore::Reporting::Notification::Manager::Edit();
        notification = createManager.Create(notificationType, m_pUnit->GetOwner(), false, nullptr);
        created = true;
        if (!notification) return;
    }

    static_cast<GameCore::Reporting::Notification::PromoteUnit*>(notification)->AddPromotableUnit(
        m_pUnit->GetComponentID());
    if (created) GameCore::Reporting::Notification::Manager::Edit().Send(m_pUnit->GetOwner(), notification);
}

// Linux XP2 RVA 0x2c18b60
bool Experience::CanEarnExperience(const GameCore::Unit::Instance*) const {
    const auto* unitXP2 = GameCore::Definitions::GetUnit_XP2Definitions().Find(
        m_pUnit->GetDefinition()->GetTypeHash());
    if (unitXP2 && !unitXP2->IsCanEarnExperience()) return false;

    const auto* unit = m_pUnit->GetDefinition();
    if (!unit->IsCanEarnExperience()) return false;
    return !m_bExperienceLocked;
}

// Linux XP2 RVA 0x2c18100
void Experience::Initialize(Instance* pUnit) {
    m_pUnit = pUnit;
    Reset();
}

// Linux XP2 RVA 0x2c181c0
bool Experience::CanPromote() const {
    return m_bCanPromote;
}

// Linux XP2 RVA 0x2c189e0
int Experience::GetLevel() const {
    return m_iLevel;
}

// Linux XP2 RVA 0x2c17fe0
Experience::Experience() {
    Reset();
}

// Linux XP2 RVA 0x2c18330
bool Experience::HasPromotion(UnitPromotionTypes ePromotion) const {
    return m_abPromotionsEarned[static_cast<int>(ePromotion)];
}

// Linux XP2 RVA 0x2c18350
::Types::Vector<UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0> > Experience::GetPromotions() const {
    ::Types::Vector<UnitPromotionTypes, ::Types::LinearAlloc::Default<1, 0>> result;
    for (uint i = 0; i < m_abPromotionsEarned.size(); ++i) {
        const auto promotion = static_cast<UnitPromotionTypes>(i);
        if (m_abPromotionsEarned[static_cast<int>(promotion)] == true) result.push_back(promotion);
    }
    return result;
}

// Linux XP2 RVA 0x2c18460
void Experience::GrantPromotion(UnitPromotionTypes ePromotion, bool bIgnoreRandomPromotionCheck) {
    if (!CanEarnPromotion(ePromotion, bIgnoreRandomPromotionCheck)) return;
    EditPlayer().EditUnits().SetPromotionSelected(m_pUnit->GetID(), ePromotion, false);
    SetPromotion(ePromotion);
}

// Linux XP2 RVA 0x2c18d30
void Experience::SetVeteranName(Experience::NameString sName) {
    m_sVeteranName = sName;
    Reporting::Event::Send(0xa479f83fu, m_pUnit->GetComponentID());
}

// Linux XP2 RVA 0x2c18d00
void Experience::ChangeAttackingExperienceModifier(int iDelta) {
    m_xAttackingExperienceModifierPercent += FixedPoint(iDelta);
}

// Linux XP2 RVA 0x2c18db0
void Experience::SetLevelAndExperience(int iLevel, int iExperience) {
    m_bCanPromote = false;
    m_bCanPromoteNotifyNeeded = false;
    m_iLevel = iLevel;
    m_bExperienceLocked = false;
    m_iExperience = 0;
    ChangeExperience(iExperience);
}

// Linux XP2 RVA 0x2c186f0
int Experience::GetExperienceForNextLevel() const {
    return 3 * ((static_cast<int>(pow(static_cast<double>(m_iLevel), 2.0)) + m_iLevel) / 2 *
        Context::Globals::GetParameters()->EXPERIENCE_NEEDED_FOR_NEXT_LEVEL_MULTIPLIER());
}

// Linux XP2 RVA 0x2c18d80
int Experience::GetExperienceForLevel(int curLevel) {
    return 3 * ((static_cast<int>(pow(static_cast<double>(curLevel), 2.0)) + curLevel) / 2 *
        Context::Globals::GetParameters()->EXPERIENCE_NEEDED_FOR_NEXT_LEVEL_MULTIPLIER());
}

// Linux XP2 RVA 0x2c18060
void Experience::Reset() {
    m_bCanPromote = m_bCanPromoteNotifyNeeded = false;
    m_bExperienceLocked = false;
    m_iExperience = 0;
    m_iLevel = 1;
    m_iStoredPromotions = m_iPromoteNoFinishMoves = 0;
    m_xGeneralExperienceModifier = 1;
    m_xAttackingExperienceModifierPercent = 0;
    m_sVeteranName.Empty();
    m_abPromotionsEarned.clear();
    m_abPromotionsEarned.resize(Definitions::GetUnitPromotionDefinitions().GetCount(), false);
    m_uiPromotionArraySize = m_abPromotionsEarned.size();
}

// Linux XP2 RVA 0x2c18cc0
void Experience::ChangeGeneralExperienceModifier(int iDelta) {
    m_xGeneralExperienceModifier += FixedPoint(iDelta * 0.01f);
}

// Linux XP2 RVA 0x2c183d0
void Experience::SetPromotion(UnitPromotionTypes ePromotion) {
    m_abPromotionsEarned[static_cast<int>(ePromotion)] = true;
    Context::Globals::GetGame()->GetSignals().OnUnitPromotionEarned.Dispatch(m_pUnit.edit(), ePromotion);
    Reporting::Event::Send(0x661109d9u, m_pUnit->GetComponentID(), static_cast<int>(ePromotion));
}

// Linux XP2 RVA 0x2c18be0
FixedPoint Experience::GetExperienceModifier(bool bIsUnitAttacking) const {
    FixedPoint government(0);
    const int bonus = Player::Bonuses::Get(m_pUnit->GetOwner()).GetTotalBonus(static_cast<GovernmentBonusTypes>(0xc819e0a3u));
    government += FixedPoint(bonus * 0.01f);
    FixedPoint attack(0);
    if (bIsUnitAttacking) attack += FixedPoint(m_xAttackingExperienceModifierPercent.AsFloat() * 0.01f);
    return m_xGeneralExperienceModifier + government + attack;
}

// Linux XP2 RVA 0x2c18dd0
AutoVariableString Experience::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_bCanPromote: %i, m_bCanPromoteNotifyNeeded: %i, m_bExperienceLocked: %i, m_iExperience: %i, m_iLevel: %i, m_iStoredPromotions: %i, m_iPromoteNoFinishMoves: %i, m_xGeneralExperienceModifier: %f, m_xAttackingExperienceModifier: %i, m_sVeteranName: %s, m_abPromotionsEarned: {",
        m_bCanPromote, m_bCanPromoteNotifyNeeded, m_bExperienceLocked, m_iExperience, m_iLevel,
        m_iStoredPromotions, m_iPromoteNoFinishMoves, m_xGeneralExperienceModifier.AsFloat(),
        m_xAttackingExperienceModifierPercent.AsInt(), m_sVeteranName.c_str());
    for (auto it = m_abPromotionsEarned.begin(); it != m_abPromotionsEarned.end(); ++it) {
        if (it != m_abPromotionsEarned.begin()) text += ", ";
        text.append_sprintf("%i", *it);
    }
    text += "}";
    return text;
}

} // namespace GameCore::Unit

// Linux XP2 RVA 0x2c18f30
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Unit::Experience & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}

namespace GameCore::Unit {
Experience::~Experience() = default;
}

namespace GameCore::Unit {

int Experience::GetExperiencePoints() const {
    return m_iExperience;
}

// Linux XP2 RVA 0x2c18140
const GameCore::Player::Instance& Experience::GetPlayer() const {
    return GameCore::Player::Manager::Get().GetPlayer(m_pUnit->GetOwner());
}

// Linux XP2 RVA 0x2c18180
GameCore::Player::Instance& Experience::EditPlayer() {
    return GameCore::Player::Manager::Edit().EditPlayer(m_pUnit->GetOwner());
}

} // namespace GameCore::Unit
