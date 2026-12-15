#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221af40
void Unit::SetAdvisorType(const char* advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.reset();
}

// Linux XP2 RVA 0x221afb0
void Unit::SetCostProgressionModel(const char* costProgressionModel) {
    m_CostProgressionModel = costProgressionModel ? costProgressionModel : "";
    m_CostProgressionModelHash = costProgressionModel ? GameCore::Utilities::MakeHash(costProgressionModel) : 0;
}

// Linux XP2 RVA 0x221aff0
void Unit::SetDescription(const char* description) {
    if (description) m_Description = description;
    else m_Description.reset();
}

// Linux XP2 RVA 0x221b060
void Unit::SetDomain(const char* domain) {
    m_Domain = domain ? domain : "";
    m_DomainHash = domain ? GameCore::Utilities::MakeHash(domain) : 0;
}

// Linux XP2 RVA 0x221b0a0
void Unit::SetFlavor(const char* flavor) {
    if (flavor) m_Flavor = flavor;
    else m_Flavor.reset();
}

// Linux XP2 RVA 0x221b110
void Unit::SetFormationClass(const char* formationClass) {
    m_FormationClass = formationClass ? formationClass : "";
    m_FormationClassHash = formationClass ? GameCore::Utilities::MakeHash(formationClass) : 0;
}

// Linux XP2 RVA 0x221b150
void Unit::SetLeaderType(const char* leaderType) {
    if (leaderType) m_LeaderType = leaderType;
    else m_LeaderType.reset();
}

// Linux XP2 RVA 0x221b1c0
void Unit::SetMandatoryObsoleteCivic(const char* mandatoryObsoleteCivic) {
    if (mandatoryObsoleteCivic) m_MandatoryObsoleteCivic = mandatoryObsoleteCivic;
    else m_MandatoryObsoleteCivic.reset();
}

// Linux XP2 RVA 0x221b230
void Unit::SetMandatoryObsoleteTech(const char* mandatoryObsoleteTech) {
    if (mandatoryObsoleteTech) m_MandatoryObsoleteTech = mandatoryObsoleteTech;
    else m_MandatoryObsoleteTech.reset();
}

// Linux XP2 RVA 0x221b2a0
void Unit::SetName(const char* name) {
    m_Name = name ? name : "";
}

// Linux XP2 RVA 0x221b2c0
void Unit::SetObsoleteCivic(const char* obsoleteCivic) {
    if (obsoleteCivic) m_ObsoleteCivic = obsoleteCivic;
    else m_ObsoleteCivic.reset();
}

// Linux XP2 RVA 0x221b330
void Unit::SetObsoleteTech(const char* obsoleteTech) {
    if (obsoleteTech) m_ObsoleteTech = obsoleteTech;
    else m_ObsoleteTech.reset();
}

// Linux XP2 RVA 0x221b3a0
void Unit::SetPrereqCivic(const char* prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.reset();
}

// Linux XP2 RVA 0x221b410
void Unit::SetPrereqDistrict(const char* prereqDistrict) {
    if (prereqDistrict) m_PrereqDistrict = prereqDistrict;
    else m_PrereqDistrict.reset();
}

// Linux XP2 RVA 0x221b480
void Unit::SetPrereqTech(const char* prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.reset();
}

// Linux XP2 RVA 0x221b4f0
void Unit::SetPromotionClass(const char* promotionClass) {
    if (promotionClass) m_PromotionClass = promotionClass;
    else m_PromotionClass.reset();
    m_PromotionClassHash = promotionClass ? GameCore::Utilities::MakeHash(promotionClass) : 0;
}

// Linux XP2 RVA 0x221b570
void Unit::SetPseudoYieldType(const char* pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.reset();
}

// Linux XP2 RVA 0x221b5e0
void Unit::SetPurchaseYield(const char* purchaseYield) {
    if (purchaseYield) m_PurchaseYield = purchaseYield;
    else m_PurchaseYield.reset();
    m_PurchaseYieldHash = purchaseYield ? GameCore::Utilities::MakeHash(purchaseYield) : 0;
}

// Linux XP2 RVA 0x221b660
void Unit::SetStrategicResource(const char* strategicResource) {
    if (strategicResource) m_StrategicResource = strategicResource;
    else m_StrategicResource.reset();
}

// Linux XP2 RVA 0x221b6d0
void Unit::SetTraitType(const char* traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.reset();
}

// Linux XP2 RVA 0x221b740
void Unit::SetUnitType(const char* unitType) {
    m_UnitType = unitType ? unitType : "";
    m_UnitTypeHash = unitType ? GameCore::Utilities::MakeHash(unitType) : 0;
}

// Linux XP2 RVA 0x2273330
Unit::Unit() = default;

// Linux XP2 RVA 0x22811d0
// Linux XP2 RVA 0x2281360
Unit::~Unit() = default;

// Linux XP2 RVA 0x231eca0
void Unit::ResolveProperties(Database::IDatabaseQuery1* query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x29c75d0
const char* Unit::GetTraitType() const {
    return m_TraitType ? m_TraitType->c_str() : nullptr;
}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2114a70
    [[nodiscard]] std::int32_t Unit::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22736f0
    void Unit::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x230f6e0
    void Unit::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // Linux XP2 RVA 0x2273700
    void Unit::SetAirSlots(std::int32_t airSlots) { m_AirSlots = airSlots; }

    // Linux XP2 RVA 0x2273710
    void Unit::SetIsAllowBarbarians(bool allowBarbarians) { m_AllowBarbarians = allowBarbarians; }

    // Linux XP2 RVA 0x2273730
    void Unit::SetAntiAirCombat(std::int32_t antiAirCombat) { m_AntiAirCombat = antiAirCombat; }

    // Linux XP2 RVA 0x2273740
    void Unit::SetBaseMoves(std::int32_t baseMoves) { m_BaseMoves = baseMoves; }

    // Linux XP2 RVA 0x2273750
    void Unit::SetBaseSightRange(std::int32_t baseSightRange) { m_BaseSightRange = baseSightRange; }

    // Linux XP2 RVA 0x2273760
    void Unit::SetBombard(std::int32_t bombard) { m_Bombard = bombard; }

    // Linux XP2 RVA 0x2273770
    void Unit::SetBuildCharges(std::int32_t buildCharges) { m_BuildCharges = buildCharges; }

    // Linux XP2 RVA 0x2273780
    void Unit::SetIsCanCapture(bool canCapture) { m_CanCapture = canCapture; }

    // Linux XP2 RVA 0x22737a0
    void Unit::SetIsCanEarnExperience(bool canEarnExperience) { m_CanEarnExperience = canEarnExperience; }

    // Linux XP2 RVA 0x22737c0
    void Unit::SetIsCanRetreatWhenCaptured(bool canRetreatWhenCaptured) { m_CanRetreatWhenCaptured = canRetreatWhenCaptured; }

    // Linux XP2 RVA 0x22737e0
    void Unit::SetIsCanTargetAir(bool canTargetAir) { m_CanTargetAir = canTargetAir; }

    // Linux XP2 RVA 0x2273800
    void Unit::SetIsCanTrain(bool canTrain) { m_CanTrain = canTrain; }

    // Linux XP2 RVA 0x2273820
    void Unit::SetCombat(std::int32_t combat) { m_Combat = combat; }

    // Linux XP2 RVA 0x2273830
    void Unit::SetCost(std::int32_t cost) { m_Cost = cost; }

    // Linux XP2 RVA 0x2273840
    void Unit::SetCostProgressionParam1(std::int32_t costProgressionParam1) { m_CostProgressionParam1 = costProgressionParam1; }

    // Linux XP2 RVA 0x2273850
    void Unit::SetDisasterCharges(std::int32_t disasterCharges) { m_DisasterCharges = disasterCharges; }

    // Linux XP2 RVA 0x2273860
    void Unit::SetIsEnabledByReligion(bool enabledByReligion) { m_EnabledByReligion = enabledByReligion; }

    // Linux XP2 RVA 0x22738a0
    void Unit::SetIsExtractsArtifacts(bool extractsArtifacts) { m_ExtractsArtifacts = extractsArtifacts; }

    // Linux XP2 RVA 0x22738c0
    void Unit::SetIsFoundCity(bool foundCity) { m_FoundCity = foundCity; }

    // Linux XP2 RVA 0x22738e0
    void Unit::SetIsFoundReligion(bool foundReligion) { m_FoundReligion = foundReligion; }

    // Linux XP2 RVA 0x2273900
    void Unit::SetIsIgnoreMoves(bool ignoreMoves) { m_IgnoreMoves = ignoreMoves; }

    // Linux XP2 RVA 0x2d8ce50
    [[nodiscard]] bool Unit::IsImmediatelyName() const { return m_ImmediatelyName; }

    // Linux XP2 RVA 0x2273920
    void Unit::SetIsImmediatelyName(bool immediatelyName) { m_ImmediatelyName = immediatelyName; }

    // Linux XP2 RVA 0x2273940
    void Unit::SetInitialLevel(std::int32_t initialLevel) { m_InitialLevel = initialLevel; }

    // Linux XP2 RVA 0x2273970
    void Unit::SetMaintenance(std::int32_t maintenance) { m_Maintenance = maintenance; }

    // Linux XP2 RVA 0x2273980
    void Unit::SetIsMakeTradeRoute(bool makeTradeRoute) { m_MakeTradeRoute = makeTradeRoute; }

    // Linux XP2 RVA 0x22739a0
    void Unit::SetIsMustPurchase(bool mustPurchase) { m_MustPurchase = mustPurchase; }

    // Linux XP2 RVA 0x22739c0
    void Unit::SetNumRandomChoices(std::int32_t numRandomChoices) { m_NumRandomChoices = numRandomChoices; }

    // Linux XP2 RVA 0x22739d0
    void Unit::SetParkCharges(std::int32_t parkCharges) { m_ParkCharges = parkCharges; }

    // Linux XP2 RVA 0x22739e0
    void Unit::SetPopulationCost(const std::optional<std::int32_t>& populationCost) { m_PopulationCost = populationCost; }

    // Linux XP2 RVA 0x22739f0
    void Unit::SetPrereqPopulation(const std::optional<std::int32_t>& prereqPopulation) { m_PrereqPopulation = prereqPopulation; }

    // Linux XP2 RVA 0x200dd30
    [[nodiscard]] std::uint32_t Unit::GetPurchaseYieldHash() const { return m_PurchaseYieldHash; }

    // Linux XP2 RVA 0x2273a00
    void Unit::SetRange(std::int32_t range) { m_Range = range; }

    // Linux XP2 RVA 0x2273a10
    void Unit::SetRangedCombat(std::int32_t rangedCombat) { m_RangedCombat = rangedCombat; }

    // Linux XP2 RVA 0x2273a20
    void Unit::SetReligionEvictPercent(std::int32_t religionEvictPercent) { m_ReligionEvictPercent = religionEvictPercent; }

    // Linux XP2 RVA 0x2273a30
    void Unit::SetReligiousHealCharges(std::int32_t religiousHealCharges) { m_ReligiousHealCharges = religiousHealCharges; }

    // Linux XP2 RVA 0x2273a40
    void Unit::SetReligiousStrength(std::int32_t religiousStrength) { m_ReligiousStrength = religiousStrength; }

    // Linux XP2 RVA 0x2273a50
    void Unit::SetIsRequiresInquisition(bool requiresInquisition) { m_RequiresInquisition = requiresInquisition; }

    // Linux XP2 RVA 0x2273a70
    void Unit::SetSpreadCharges(std::int32_t spreadCharges) { m_SpreadCharges = spreadCharges; }

    // Linux XP2 RVA 0x2273a80
    void Unit::SetIsSpy(bool spy) { m_Spy = spy; }

    // Linux XP2 RVA 0x2273aa0
    void Unit::SetIsStackable(bool stackable) { m_Stackable = stackable; }

    // Linux XP2 RVA 0x2273ac0
    void Unit::SetIsTeamVisibility(bool teamVisibility) { m_TeamVisibility = teamVisibility; }

    // Linux XP2 RVA 0x2273ae0
    void Unit::SetIsTrackReligion(bool trackReligion) { m_TrackReligion = trackReligion; }

    // Linux XP2 RVA 0x2273b00
    void Unit::SetIsUseMaxMeleeTrainedStrength(bool useMaxMeleeTrainedStrength) { m_UseMaxMeleeTrainedStrength = useMaxMeleeTrainedStrength; }

    // Linux XP2 RVA 0x21d64f0
    [[nodiscard]] bool Unit::IsWMDCapable() const { return m_WMDCapable; }

    // Linux XP2 RVA 0x2273b20
    void Unit::SetIsWMDCapable(bool wMDCapable) { m_WMDCapable = wMDCapable; }

    // Linux XP2 RVA 0x2273b40
    void Unit::SetIsZoneOfControl(bool zoneOfControl) { m_ZoneOfControl = zoneOfControl; }

    // Linux XP2 RVA 0x2166960
    [[nodiscard]] const UnitAiInfoReferenceCollection& Unit::GetAiInfoCollection() const { return m_AiInfoCollection; }

    // Linux XP2 RVA 0x2323b40
    void Unit::SetAiInfoCollection(UnitAiInfoReferenceCollection&& aiInfoCollection) { m_AiInfoCollection = std::move(aiInfoCollection); }

    // Linux XP2 RVA 0x21d55e0
    [[nodiscard]] const UnitUpgradeReferenceCollection& Unit::GetBaseUnitCollection() const { return m_BaseUnitCollection; }

    // Linux XP2 RVA 0x2323ec0
    void Unit::SetBaseUnitCollection(UnitUpgradeReferenceCollection&& baseUnitCollection) { m_BaseUnitCollection = std::move(baseUnitCollection); }

    // Linux XP2 RVA 0x2323f80
    void Unit::SetBonusMinorStartingUnitCollection(BonusMinorStartingUnitReferenceCollection&& bonusMinorStartingUnitCollection) { m_BonusMinorStartingUnitCollection = std::move(bonusMinorStartingUnitCollection); }

    // Linux XP2 RVA 0x2324270
    void Unit::SetCaptureCollection(UnitCaptureReferenceCollection&& captureCollection) { m_CaptureCollection = std::move(captureCollection); }

    // Linux XP2 RVA 0x2324330
    void Unit::SetMajorStartingUnitCollection(MajorStartingUnitReferenceCollection&& majorStartingUnitCollection) { m_MajorStartingUnitCollection = std::move(majorStartingUnitCollection); }

    // Linux XP2 RVA 0x2324360
    void Unit::SetMandatoryObsoleteCivicReference(const Civic* mandatoryObsoleteCivicReference) { m_MandatoryObsoleteCivicReference = mandatoryObsoleteCivicReference; }

    // Linux XP2 RVA 0x2324390
    void Unit::SetMandatoryObsoleteTechReference(const Technology* mandatoryObsoleteTechReference) { m_MandatoryObsoleteTechReference = mandatoryObsoleteTechReference; }

    // Linux XP2 RVA 0x23243c0
    void Unit::SetObsoleteCivicReference(const Civic* obsoleteCivicReference) { m_ObsoleteCivicReference = obsoleteCivicReference; }

    // Linux XP2 RVA 0x23243f0
    void Unit::SetObsoleteTechReference(const Technology* obsoleteTechReference) { m_ObsoleteTechReference = obsoleteTechReference; }

    // Linux XP2 RVA 0x2324420
    void Unit::SetPrereqBuildingCollection(BuildingReferenceCollection&& prereqBuildingCollection) { m_PrereqBuildingCollection = std::move(prereqBuildingCollection); }

    // Linux XP2 RVA 0x2324450
    void Unit::SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

    // Linux XP2 RVA 0x2324480
    void Unit::SetPrereqDistrictReference(const District* prereqDistrictReference) { m_PrereqDistrictReference = prereqDistrictReference; }

    // Linux XP2 RVA 0x23244b0
    void Unit::SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

    // Linux XP2 RVA 0x23244e0
    void Unit::SetPromotionClassReference(const UnitPromotionClass* promotionClassReference) { m_PromotionClassReference = promotionClassReference; }

    // Linux XP2 RVA 0x1fe4c90
    [[nodiscard]] const PseudoYield* Unit::GetPseudoYieldReference() const { return m_PseudoYieldReference; }

    // Linux XP2 RVA 0x2324510
    void Unit::SetPseudoYieldReference(const PseudoYield* pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }

    // Linux XP2 RVA 0x2324800
    void Unit::SetReplacedByCollection(UnitReplaceReferenceCollection&& replacedByCollection) { m_ReplacedByCollection = std::move(replacedByCollection); }

    // Linux XP2 RVA 0x23248c0
    void Unit::SetReplacesCollection(UnitReplaceReferenceCollection&& replacesCollection) { m_ReplacesCollection = std::move(replacesCollection); }

    // Linux XP2 RVA 0x23248f0
    void Unit::SetStrategicResourceReference(const Resource* strategicResourceReference) { m_StrategicResourceReference = strategicResourceReference; }

    // Linux XP2 RVA 0x2324920
    void Unit::SetTraitReference(const Trait* traitReference) { m_TraitReference = traitReference; }

    // Linux XP2 RVA 0x2324950
    void Unit::SetUpgradeUnitCollection(UnitUpgradeReferenceCollection&& upgradeUnitCollection) { m_UpgradeUnitCollection = std::move(upgradeUnitCollection); }

    // Linux XP2 RVA 0x2324980
    void Unit::SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x213cce0
    [[nodiscard]] bool Unit::IsEvangelizeBelief() const { return m_EvangelizeBelief; }

    // Linux XP2 RVA 0x2273880
    void Unit::SetIsEvangelizeBelief(bool value) { m_EvangelizeBelief = value; }

    // Linux XP2 RVA 0x26d76c0
    [[nodiscard]] bool Unit::IsLaunchInquisition() const { return m_LaunchInquisition; }

    // Linux XP2 RVA 0x2273950
    void Unit::SetIsLaunchInquisition(bool value) { m_LaunchInquisition = value; }

    // Linux XP2 RVA 0x281db00
    [[nodiscard]] std::optional<std::int32_t> Unit::GetPopulationCost() const { return m_PopulationCost; }

    // Linux XP2 RVA 0x2bab600
    [[nodiscard]] bool Unit::IsAllowBarbarians() const { return m_AllowBarbarians; }

    // Linux XP2 RVA 0x21d65b0
    [[nodiscard]] const DefinitionReferenceCollection<UnitCapture>& Unit::GetCaptureCollection() const { return m_CaptureCollection; }

    // Linux XP2 RVA 0x1fcd140
    [[nodiscard]] const char* Unit::GetDomain() const { return m_Domain.c_str(); }

    // Linux XP2 RVA 0x1fe5290
    [[nodiscard]] const char* Unit::GetPromotionClass() const { return m_PromotionClass ? m_PromotionClass->c_str() : nullptr; }

    // Linux XP2 RVA 0x241ff50
    [[nodiscard]] const char* Unit::GetFormationClass() const { return m_FormationClass.c_str(); }

    // Linux XP2 RVA 0x2bf54b0
    [[nodiscard]] const Civic* Unit::GetMandatoryObsoleteCivicReference() const { return m_MandatoryObsoleteCivicReference; }

    // Linux XP2 RVA 0x2bf54a0
    [[nodiscard]] const Technology* Unit::GetMandatoryObsoleteTechReference() const { return m_MandatoryObsoleteTechReference; }

    // Linux XP2 RVA 0x21e3aa0
    [[nodiscard]] const char* Unit::GetName() const { return m_Name.c_str(); }

    // Linux XP2 RVA 0x2bf54d0
    [[nodiscard]] const Civic* Unit::GetObsoleteCivicReference() const { return m_ObsoleteCivicReference; }

    // Linux XP2 RVA 0x2bf54c0
    [[nodiscard]] const Technology* Unit::GetObsoleteTechReference() const { return m_ObsoleteTechReference; }

    // Linux XP2 RVA 0x1fe26a0
    [[nodiscard]] const DefinitionReferenceCollection<Building>& Unit::GetPrereqBuildingCollection() const { return m_PrereqBuildingCollection; }

    // Linux XP2 RVA 0x2a811f0
    [[nodiscard]] const char* Unit::GetPrereqCivic() const { return m_PrereqCivic ? m_PrereqCivic->c_str() : nullptr; }

    // Linux XP2 RVA 0x1fe2690
    [[nodiscard]] const Civic* Unit::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

    // Linux XP2 RVA 0x21d63c0
    [[nodiscard]] const District* Unit::GetPrereqDistrictReference() const { return m_PrereqDistrictReference; }

    // Linux XP2 RVA 0x285fa90
    [[nodiscard]] std::optional<std::int32_t> Unit::GetPrereqPopulation() const { return m_PrereqPopulation; }

    // Linux XP2 RVA 0x2b8e7d0
    [[nodiscard]] const char* Unit::GetPrereqTech() const { return m_PrereqTech ? m_PrereqTech->c_str() : nullptr; }

    // Linux XP2 RVA 0x1fe2680
    [[nodiscard]] const Technology* Unit::GetPrereqTechReference() const { return m_PrereqTechReference; }

    // Linux XP2 RVA 0x20a1110
    [[nodiscard]] const UnitPromotionClass* Unit::GetPromotionClassReference() const { return m_PromotionClassReference; }

    // Linux XP2 RVA 0x26aeb50
    [[nodiscard]] const DefinitionReferenceCollection<UnitReplace>& Unit::GetReplacedByCollection() const { return m_ReplacedByCollection; }

    // Linux XP2 RVA 0x294d1e0
    [[nodiscard]] const DefinitionReferenceCollection<UnitReplace>& Unit::GetReplacesCollection() const { return m_ReplacesCollection; }

    // Linux XP2 RVA 0x285f7f0
    [[nodiscard]] const char* Unit::GetStrategicResource() const { return m_StrategicResource ? m_StrategicResource->c_str() : nullptr; }

    // Linux XP2 RVA 0x21c11a0
    [[nodiscard]] const Resource* Unit::GetStrategicResourceReference() const { return m_StrategicResourceReference; }

    // Linux XP2 RVA 0x21c1190
    [[nodiscard]] const Trait* Unit::GetTraitReference() const { return m_TraitReference; }

    // Linux XP2 RVA 0x20e2c00
    [[nodiscard]] const char* Unit::GetTypeName() const { return m_UnitType.c_str(); }

    // Linux XP2 RVA 0x1fe4b00
    [[nodiscard]] const char* Unit::GetUnitType() const { return m_UnitType.c_str(); }

    // Linux XP2 RVA 0x285fa20
    [[nodiscard]] const DefinitionReferenceCollection<UnitUpgrade>& Unit::GetUpgradeUnitCollection() const { return m_UpgradeUnitCollection; }

    // Linux XP2 RVA 0x293eb10
    [[nodiscard]] bool Unit::IsCanCapture() const { return m_CanCapture; }

    // Linux XP2 RVA 0x2c19270
    [[nodiscard]] bool Unit::IsCanEarnExperience() const { return m_CanEarnExperience; }

    // Linux XP2 RVA 0x28e1420
    [[nodiscard]] bool Unit::IsCanRetreatWhenCaptured() const { return m_CanRetreatWhenCaptured; }

    // Linux XP2 RVA 0x2be2470
    [[nodiscard]] bool Unit::IsCanTargetAir() const { return m_CanTargetAir; }

    // Linux XP2 RVA 0x2bab5e0
    [[nodiscard]] bool Unit::IsCanTrain() const { return m_CanTrain; }

    // Linux XP2 RVA 0x285fa40
    [[nodiscard]] bool Unit::IsEnabledByReligion() const { return m_EnabledByReligion; }

    // Linux XP2 RVA 0x206dff0
    [[nodiscard]] bool Unit::IsExtractsArtifacts() const { return m_ExtractsArtifacts; }

    // Linux XP2 RVA 0x1fe5270
    [[nodiscard]] bool Unit::IsFoundCity() const { return m_FoundCity; }

    // Linux XP2 RVA 0x1fe2730
    [[nodiscard]] bool Unit::IsMustPurchase() const { return m_MustPurchase; }

    // Linux XP2 RVA 0x21d6400
    [[nodiscard]] bool Unit::IsRequiresInquisition() const { return m_RequiresInquisition; }

    // Linux XP2 RVA 0x2889800
    [[nodiscard]] bool Unit::IsStackable() const { return m_Stackable; }

    // Linux XP2 RVA 0x27f5320
    [[nodiscard]] bool Unit::IsTeamVisibility() const { return m_TeamVisibility; }

    // Linux XP2 RVA 0x2889820
    [[nodiscard]] bool Unit::IsTrackReligion() const { return m_TrackReligion; }

    // Linux XP2 RVA 0x21a3b60
    [[nodiscard]] bool Unit::IsUseMaxMeleeTrainedStrength() const { return m_UseMaxMeleeTrainedStrength; }

    // Linux XP2 RVA 0x21c1180
    [[nodiscard]] bool Unit::IsZoneOfControl() const { return m_ZoneOfControl; }

    // Linux XP2 RVA 0x2c2c580
    [[nodiscard]] std::int32_t Unit::GetAirSlots() const { return m_AirSlots; }

    // Linux XP2 RVA 0x21c1010
    [[nodiscard]] std::int32_t Unit::GetAntiAirCombat() const { return m_AntiAirCombat; }

    // Linux XP2 RVA 0x2c2c110
    [[nodiscard]] std::int32_t Unit::GetBaseSightRange() const { return m_BaseSightRange; }

    // Linux XP2 RVA 0x1fe4c30
    [[nodiscard]] std::int32_t Unit::GetBombard() const { return m_Bombard; }

    // Linux XP2 RVA 0x1fcccb0
    [[nodiscard]] std::uint32_t Unit::GetCollectionIndex() const { return m_CollectionIndex; }

    // Linux XP2 RVA 0x1fe4c20
    [[nodiscard]] std::int32_t Unit::GetCombat() const { return m_Combat; }

    // Linux XP2 RVA 0x20037d0
    [[nodiscard]] std::int32_t Unit::GetCost() const { return m_Cost; }

    // Linux XP2 RVA 0x2baaa30
    [[nodiscard]] std::uint32_t Unit::GetCostProgressionModelHash() const { return m_CostProgressionModelHash; }

    // Linux XP2 RVA 0x2baaa40
    [[nodiscard]] std::int32_t Unit::GetCostProgressionParam1() const { return m_CostProgressionParam1; }

    // Linux XP2 RVA 0x2c2c120
    [[nodiscard]] std::int32_t Unit::GetDisasterCharges() const { return m_DisasterCharges; }

    // Linux XP2 RVA 0x1fe5870
    [[nodiscard]] std::uint32_t Unit::GetDomainHash() const { return m_DomainHash; }

    // Linux XP2 RVA 0x2429d80
    [[nodiscard]] std::uint32_t Unit::GetFormationClassHash() const { return m_FormationClassHash; }

    // Linux XP2 RVA 0x20a8e30
    [[nodiscard]] std::int32_t Unit::GetMaintenance() const { return m_Maintenance; }

    // Linux XP2 RVA 0x2baa480
    [[nodiscard]] std::int32_t Unit::GetNumRandomChoices() const { return m_NumRandomChoices; }

    // Linux XP2 RVA 0x203b6f0
    [[nodiscard]] std::int32_t Unit::GetParkCharges() const { return m_ParkCharges; }

    // Linux XP2 RVA 0x242d1e0
    [[nodiscard]] std::uint32_t Unit::GetPromotionClassHash() const { return m_PromotionClassHash; }

    // Linux XP2 RVA 0x21c1000
    [[nodiscard]] std::int32_t Unit::GetRange() const { return m_Range; }

    // Linux XP2 RVA 0x1fe56b0
    [[nodiscard]] std::int32_t Unit::GetRangedCombat() const { return m_RangedCombat; }

    // Linux XP2 RVA 0x21d6420
    [[nodiscard]] std::int32_t Unit::GetReligionEvictPercent() const { return m_ReligionEvictPercent; }

    // Linux XP2 RVA 0x21d63f0
    [[nodiscard]] std::int32_t Unit::GetReligiousHealCharges() const { return m_ReligiousHealCharges; }

    // Linux XP2 RVA 0x2179f40
    [[nodiscard]] std::int32_t Unit::GetReligiousStrength() const { return m_ReligiousStrength; }

    // Linux XP2 RVA 0x21d63e0
    [[nodiscard]] std::int32_t Unit::GetSpreadCharges() const { return m_SpreadCharges; }

    // Linux XP2 RVA 0x1fe52c0
    [[nodiscard]] std::uint32_t Unit::GetTypeHash() const { return m_UnitTypeHash; }

    // Linux XP2 RVA 0x1fe5a70
    [[nodiscard]] std::uint32_t Unit::GetUnitTypeHash() const { return m_UnitTypeHash; }

}
