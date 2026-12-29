#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/Unit.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMeleeStrength.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPromotionClassReference.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitPseudoYield.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitTypeHash.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitMaintenance.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_PseudoYield.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resource.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline int32 GameCore::Definition::Unit::GetCost() const {
    return m_Cost;
}
inline uint32 GameCore::Definition::Unit::GetPurchaseYieldHash() const {
    return m_PurchaseYieldHash;
}
inline bool GameCore::Definition::Unit::IsExtractsArtifacts() const {
    return m_ExtractsArtifacts;
}
inline int32 GameCore::Definition::Unit::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline int32 GameCore::Definition::Unit::GetReligiousStrength() const {
    return m_ReligiousStrength;
}
inline int32 GameCore::Definition::Unit::GetSpreadCharges() const {
    return m_SpreadCharges;
}
inline int32 GameCore::Definition::Unit::GetReligiousHealCharges() const {
    return m_ReligiousHealCharges;
}
inline bool GameCore::Definition::Unit::IsRequiresInquisition() const {
    return m_RequiresInquisition;
}
inline int32 GameCore::Definition::Unit::GetReligionEvictPercent() const {
    return m_ReligionEvictPercent;
}
inline bool GameCore::Definition::Unit::IsWMDCapable() const {
    return m_WMDCapable;
}
inline void GameCore::Definition::Unit::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Unit::SetAirSlots(int32 airSlots) {
    this->m_AirSlots = airSlots;
}
inline void GameCore::Definition::Unit::SetIsAllowBarbarians(bool allowBarbarians) {
    this->m_AllowBarbarians = allowBarbarians;
}
inline void GameCore::Definition::Unit::SetAntiAirCombat(int32 antiAirCombat) {
    this->m_AntiAirCombat = antiAirCombat;
}
inline void GameCore::Definition::Unit::SetBaseMoves(int32 baseMoves) {
    this->m_BaseMoves = baseMoves;
}
inline void GameCore::Definition::Unit::SetBaseSightRange(int32 baseSightRange) {
    this->m_BaseSightRange = baseSightRange;
}
inline void GameCore::Definition::Unit::SetBombard(int32 bombard) {
    this->m_Bombard = bombard;
}
inline void GameCore::Definition::Unit::SetBuildCharges(int32 buildCharges) {
    this->m_BuildCharges = buildCharges;
}
inline void GameCore::Definition::Unit::SetIsCanCapture(bool canCapture) {
    this->m_CanCapture = canCapture;
}
inline void GameCore::Definition::Unit::SetIsCanEarnExperience(bool canEarnExperience) {
    this->m_CanEarnExperience = canEarnExperience;
}
inline void GameCore::Definition::Unit::SetIsCanRetreatWhenCaptured(bool canRetreatWhenCaptured) {
    this->m_CanRetreatWhenCaptured = canRetreatWhenCaptured;
}
inline void GameCore::Definition::Unit::SetIsCanTargetAir(bool canTargetAir) {
    this->m_CanTargetAir = canTargetAir;
}
inline void GameCore::Definition::Unit::SetIsCanTrain(bool canTrain) {
    this->m_CanTrain = canTrain;
}
inline void GameCore::Definition::Unit::SetCombat(int32 combat) {
    this->m_Combat = combat;
}
inline void GameCore::Definition::Unit::SetCost(int32 cost) {
    this->m_Cost = cost;
}
inline void GameCore::Definition::Unit::SetCostProgressionParam1(int32 costProgressionParam1) {
    this->m_CostProgressionParam1 = costProgressionParam1;
}
inline void GameCore::Definition::Unit::SetDisasterCharges(int32 disasterCharges) {
    this->m_DisasterCharges = disasterCharges;
}
inline void GameCore::Definition::Unit::SetIsEnabledByReligion(bool enabledByReligion) {
    this->m_EnabledByReligion = enabledByReligion;
}
inline void GameCore::Definition::Unit::SetIsEvangelizeBelief(bool evangelizeBelief) {
    this->m_EvangelizeBelief = evangelizeBelief;
}
inline void GameCore::Definition::Unit::SetIsExtractsArtifacts(bool extractsArtifacts) {
    this->m_ExtractsArtifacts = extractsArtifacts;
}
inline void GameCore::Definition::Unit::SetIsFoundCity(bool foundCity) {
    this->m_FoundCity = foundCity;
}
inline void GameCore::Definition::Unit::SetIsFoundReligion(bool foundReligion) {
    this->m_FoundReligion = foundReligion;
}
inline void GameCore::Definition::Unit::SetIsIgnoreMoves(bool ignoreMoves) {
    this->m_IgnoreMoves = ignoreMoves;
}
inline void GameCore::Definition::Unit::SetIsImmediatelyName(bool immediatelyName) {
    this->m_ImmediatelyName = immediatelyName;
}
inline void GameCore::Definition::Unit::SetInitialLevel(int32 initialLevel) {
    this->m_InitialLevel = initialLevel;
}
inline void GameCore::Definition::Unit::SetIsLaunchInquisition(bool launchInquisition) {
    this->m_LaunchInquisition = launchInquisition;
}
inline void GameCore::Definition::Unit::SetMaintenance(int32 maintenance) {
    this->m_Maintenance = maintenance;
}
inline void GameCore::Definition::Unit::SetIsMakeTradeRoute(bool makeTradeRoute) {
    this->m_MakeTradeRoute = makeTradeRoute;
}
inline void GameCore::Definition::Unit::SetIsMustPurchase(bool mustPurchase) {
    this->m_MustPurchase = mustPurchase;
}
inline void GameCore::Definition::Unit::SetNumRandomChoices(int32 numRandomChoices) {
    this->m_NumRandomChoices = numRandomChoices;
}
inline void GameCore::Definition::Unit::SetParkCharges(int32 parkCharges) {
    this->m_ParkCharges = parkCharges;
}
inline void GameCore::Definition::Unit::SetRange(int32 range) {
    this->m_Range = range;
}
inline void GameCore::Definition::Unit::SetRangedCombat(int32 rangedCombat) {
    this->m_RangedCombat = rangedCombat;
}
inline void GameCore::Definition::Unit::SetReligionEvictPercent(int32 religionEvictPercent) {
    this->m_ReligionEvictPercent = religionEvictPercent;
}
inline void GameCore::Definition::Unit::SetReligiousHealCharges(int32 religiousHealCharges) {
    this->m_ReligiousHealCharges = religiousHealCharges;
}
inline void GameCore::Definition::Unit::SetReligiousStrength(int32 religiousStrength) {
    this->m_ReligiousStrength = religiousStrength;
}
inline void GameCore::Definition::Unit::SetIsRequiresInquisition(bool requiresInquisition) {
    this->m_RequiresInquisition = requiresInquisition;
}
inline void GameCore::Definition::Unit::SetSpreadCharges(int32 spreadCharges) {
    this->m_SpreadCharges = spreadCharges;
}
inline void GameCore::Definition::Unit::SetIsSpy(bool spy) {
    this->m_Spy = spy;
}
inline void GameCore::Definition::Unit::SetIsStackable(bool stackable) {
    this->m_Stackable = stackable;
}
inline void GameCore::Definition::Unit::SetIsTeamVisibility(bool teamVisibility) {
    this->m_TeamVisibility = teamVisibility;
}
inline void GameCore::Definition::Unit::SetIsTrackReligion(bool trackReligion) {
    this->m_TrackReligion = trackReligion;
}
inline void GameCore::Definition::Unit::SetIsUseMaxMeleeTrainedStrength(bool useMaxMeleeTrainedStrength) {
    this->m_UseMaxMeleeTrainedStrength = useMaxMeleeTrainedStrength;
}
inline void GameCore::Definition::Unit::SetIsWMDCapable(bool wMDCapable) {
    this->m_WMDCapable = wMDCapable;
}
inline void GameCore::Definition::Unit::SetIsZoneOfControl(bool zoneOfControl) {
    this->m_ZoneOfControl = zoneOfControl;
}
inline void GameCore::Definition::Unit::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Unit::GetFormationClassHash() const {
    return m_FormationClassHash;
}
inline bool GameCore::Definition::Unit::IsLaunchInquisition() const {
    return m_LaunchInquisition;
}
inline bool GameCore::Definition::Unit::IsTeamVisibility() const {
    return m_TeamVisibility;
}
inline bool GameCore::Definition::Unit::IsEnabledByReligion() const {
    return m_EnabledByReligion;
}
inline bool GameCore::Definition::Unit::IsStackable() const {
    return m_Stackable;
}
inline bool GameCore::Definition::Unit::IsTrackReligion() const {
    return m_TrackReligion;
}
inline bool GameCore::Definition::Unit::IsCanRetreatWhenCaptured() const {
    return m_CanRetreatWhenCaptured;
}
inline bool GameCore::Definition::Unit::IsCanCapture() const {
    return m_CanCapture;
}
inline uint32 GameCore::Definition::Unit::GetCostProgressionModelHash() const {
    return m_CostProgressionModelHash;
}
inline int32 GameCore::Definition::Unit::GetCostProgressionParam1() const {
    return m_CostProgressionParam1;
}
inline bool GameCore::Definition::Unit::IsCanTrain() const {
    return m_CanTrain;
}
inline bool GameCore::Definition::Unit::IsCanTargetAir() const {
    return m_CanTargetAir;
}
inline int32 GameCore::Definition::Unit::GetBaseSightRange() const {
    return m_BaseSightRange;
}
inline int32 GameCore::Definition::Unit::GetDisasterCharges() const {
    return m_DisasterCharges;
}
inline int32 GameCore::Definition::Unit::GetAirSlots() const {
    return m_AirSlots;
}
inline bool GameCore::Definition::Unit::IsImmediatelyName() const {
    return m_ImmediatelyName;
}
namespace GameCore::Definition {
inline const char * Unit::GetDomain() const { return m_Domain.c_str(); }
}
namespace GameCore::Definition {
inline const char * Unit::GetUnitType() const { return m_UnitType.c_str(); }
}
namespace GameCore::Definition {
inline const char * Unit::GetPromotionClass() const { return m_PromotionClass.IsValid() ? m_PromotionClass.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Unit::GetTypeName() const { return m_UnitType.c_str(); }
}
namespace GameCore::Definition {
inline const GameCore::Definition::District * Unit::GetPrereqDistrictReference() const { return m_PrereqDistrictReference; }
}
namespace GameCore::Definition {
inline const char * Unit::GetName() const { return m_Name.c_str(); }
}
namespace GameCore::Definition {
inline void Unit::SetCostProgressionModel(const char * costProgressionModel) {
    if (costProgressionModel) {
        m_CostProgressionModel = costProgressionModel;
        m_CostProgressionModelHash = GameCore::Utilities::MakeHash(costProgressionModel);
    } else {
        m_CostProgressionModel.Empty();
        m_CostProgressionModelHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Unit::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}
}
namespace GameCore::Definition {
inline void Unit::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline void Unit::SetMandatoryObsoleteCivicReference(const GameCore::Definition::Civic * mandatoryObsoleteCivicReference) { m_MandatoryObsoleteCivicReference = mandatoryObsoleteCivicReference; }
}
namespace GameCore::Definition {
inline void Unit::SetMandatoryObsoleteTechReference(const GameCore::Definition::Technology * mandatoryObsoleteTechReference) { m_MandatoryObsoleteTechReference = mandatoryObsoleteTechReference; }
}
namespace GameCore::Definition {
inline void Unit::SetObsoleteCivicReference(const GameCore::Definition::Civic * obsoleteCivicReference) { m_ObsoleteCivicReference = obsoleteCivicReference; }
}
namespace GameCore::Definition {
inline void Unit::SetObsoleteTechReference(const GameCore::Definition::Technology * obsoleteTechReference) { m_ObsoleteTechReference = obsoleteTechReference; }
}
namespace GameCore::Definition {
inline void Unit::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
}
namespace GameCore::Definition {
inline void Unit::SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference) { m_PrereqDistrictReference = prereqDistrictReference; }
}
namespace GameCore::Definition {
inline void Unit::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
}
namespace GameCore::Definition {
inline void Unit::SetPromotionClassReference(const GameCore::Definition::UnitPromotionClass * promotionClassReference) { m_PromotionClassReference = promotionClassReference; }
}
namespace GameCore::Definition {
inline void Unit::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }
}
namespace GameCore::Definition {
inline void Unit::SetStrategicResourceReference(const GameCore::Definition::Resource * strategicResourceReference) { m_StrategicResourceReference = strategicResourceReference; }
}
namespace GameCore::Definition {
inline void Unit::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }
}
namespace GameCore::Definition {
inline void Unit::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }
}
namespace GameCore::Definition {
inline const char * Unit::GetFormationClass() const { return m_FormationClass.c_str(); }
}
namespace GameCore::Definition {
inline const char * Unit::GetStrategicResource() const { return m_StrategicResource.IsValid() ? m_StrategicResource.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Unit::GetPrereqCivic() const { return m_PrereqCivic.IsValid() ? m_PrereqCivic.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Unit::GetPrereqTech() const { return m_PrereqTech.IsValid() ? m_PrereqTech.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline bool Unit::IsAllowBarbarians() const { return m_AllowBarbarians; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Technology * Unit::GetMandatoryObsoleteTechReference() const { return m_MandatoryObsoleteTechReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Civic * Unit::GetMandatoryObsoleteCivicReference() const { return m_MandatoryObsoleteCivicReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Technology * Unit::GetObsoleteTechReference() const { return m_ObsoleteTechReference; }
}
namespace GameCore::Definition {
inline const GameCore::Definition::Civic * Unit::GetObsoleteCivicReference() const { return m_ObsoleteCivicReference; }
}
namespace GameCore::Definition {
inline int32 Unit::GetBuildCharges() const {
    return m_BuildCharges;
}
}
namespace GameCore::Definition {
inline int32 Unit::GetInitialLevel() const {
    return m_InitialLevel;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Unit::GetPopulationCost() const {
    return m_PopulationCost;
}
}
namespace GameCore::Definition {
inline void Unit::SetPopulationCost(const GameCore::Optional<int> & populationCost) {
    m_PopulationCost = populationCost;
}
}
namespace GameCore::Definition {
inline GameCore::Optional<int> Unit::GetPrereqPopulation() const {
    return m_PrereqPopulation;
}
}
namespace GameCore::Definition {
inline void Unit::SetPrereqPopulation(const GameCore::Optional<int> & prereqPopulation) {
    m_PrereqPopulation = prereqPopulation;
}
}
namespace GameCore::Definition {
inline void Unit::SetAiInfoCollection(UnitAiInfoReferenceCollection && aiInfoCollection) {
    m_AiInfoCollection = std::move(aiInfoCollection);
}
}
namespace GameCore::Definition {
inline const UnitUpgradeReferenceCollection & Unit::GetBaseUnitCollection() const {
    return m_BaseUnitCollection;
}
}
namespace GameCore::Definition {
inline void Unit::SetBaseUnitCollection(UnitUpgradeReferenceCollection && baseUnitCollection) {
    m_BaseUnitCollection = std::move(baseUnitCollection);
}
}
namespace GameCore::Definition {
inline void Unit::SetBonusMinorStartingUnitCollection(BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection) {
    m_BonusMinorStartingUnitCollection = std::move(bonusMinorStartingUnitCollection);
}
}
namespace GameCore::Definition {
inline const UnitCaptureReferenceCollection & Unit::GetCaptureCollection() const {
    return m_CaptureCollection;
}
}
namespace GameCore::Definition {
inline void Unit::SetCaptureCollection(UnitCaptureReferenceCollection && captureCollection) {
    m_CaptureCollection = std::move(captureCollection);
}
}
namespace GameCore::Definition {
inline void Unit::SetMajorStartingUnitCollection(MajorStartingUnitReferenceCollection && majorStartingUnitCollection) {
    m_MajorStartingUnitCollection = std::move(majorStartingUnitCollection);
}
}
namespace GameCore::Definition {
inline const BuildingReferenceCollection & Unit::GetPrereqBuildingCollection() const {
    return m_PrereqBuildingCollection;
}
}
namespace GameCore::Definition {
inline void Unit::SetPrereqBuildingCollection(BuildingReferenceCollection && prereqBuildingCollection) {
    m_PrereqBuildingCollection = std::move(prereqBuildingCollection);
}
}
namespace GameCore::Definition {
inline const UnitReplaceReferenceCollection & Unit::GetReplacedByCollection() const {
    return m_ReplacedByCollection;
}
}
namespace GameCore::Definition {
inline void Unit::SetReplacedByCollection(UnitReplaceReferenceCollection && replacedByCollection) {
    m_ReplacedByCollection = std::move(replacedByCollection);
}
}
namespace GameCore::Definition {
inline const UnitReplaceReferenceCollection & Unit::GetReplacesCollection() const {
    return m_ReplacesCollection;
}
}
namespace GameCore::Definition {
inline void Unit::SetReplacesCollection(UnitReplaceReferenceCollection && replacesCollection) {
    m_ReplacesCollection = std::move(replacesCollection);
}
}
namespace GameCore::Definition {
inline const UnitUpgradeReferenceCollection & Unit::GetUpgradeUnitCollection() const {
    return m_UpgradeUnitCollection;
}
}
namespace GameCore::Definition {
inline void Unit::SetUpgradeUnitCollection(UnitUpgradeReferenceCollection && upgradeUnitCollection) {
    m_UpgradeUnitCollection = std::move(upgradeUnitCollection);
}
}
