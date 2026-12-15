#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/IProperties.hpp"

#include <optional>
#include <string>

namespace GameCore::Definition {
class Unit : public IProperties {
public:
    std::int32_t m_DatabaseRowId{};
    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CostProgressionModelHash{};
    std::uint32_t m_DomainHash{};
    std::uint32_t m_FormationClassHash{};
    std::uint32_t m_UnitTypeHash{};
    std::uint32_t m_PromotionClassHash{};
    std::uint32_t m_PurchaseYieldHash{};
    std::int32_t m_AirSlots{};
    std::int32_t m_AntiAirCombat{};
    std::int32_t m_BaseMoves{};
    std::int32_t m_BaseSightRange{};
    std::int32_t m_Bombard{};
    std::int32_t m_BuildCharges{};
    std::int32_t m_Combat{};
    std::int32_t m_Cost{};
    std::int32_t m_CostProgressionParam1{};
    std::int32_t m_DisasterCharges{};
    std::int32_t m_InitialLevel{};
    std::int32_t m_Maintenance{};
    std::int32_t m_NumRandomChoices{};
    std::int32_t m_ParkCharges{};
    std::int32_t m_Range{};
    std::int32_t m_RangedCombat{};
    std::int32_t m_ReligionEvictPercent{};
    std::int32_t m_ReligiousHealCharges{};
    std::int32_t m_ReligiousStrength{};
    std::int32_t m_SpreadCharges{};
    std::optional<std::int32_t> m_PopulationCost{};
    std::optional<std::int32_t> m_PrereqPopulation{};
    std::string m_CostProgressionModel{};
    std::string m_Domain{};
    std::string m_FormationClass{};
    std::string m_Name{};
    std::string m_UnitType{};
    std::optional<std::string> m_AdvisorType{};
    std::optional<std::string> m_Description{};
    std::optional<std::string> m_Flavor{};
    std::optional<std::string> m_LeaderType{};
    std::optional<std::string> m_MandatoryObsoleteCivic{};
    std::optional<std::string> m_MandatoryObsoleteTech{};
    std::optional<std::string> m_ObsoleteCivic{};
    std::optional<std::string> m_ObsoleteTech{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqDistrict{};
    std::optional<std::string> m_PrereqTech{};
    std::optional<std::string> m_PromotionClass{};
    std::optional<std::string> m_PseudoYieldType{};
    std::optional<std::string> m_PurchaseYield{};
    std::optional<std::string> m_StrategicResource{};
    std::optional<std::string> m_TraitType{};
    bool m_AllowBarbarians{};
    bool m_CanCapture{};
    bool m_CanEarnExperience{};
    bool m_CanRetreatWhenCaptured{};
    bool m_CanTargetAir{};
    bool m_CanTrain{};
    bool m_EnabledByReligion{};
    bool m_EvangelizeBelief{};
    bool m_ExtractsArtifacts{};
    bool m_FoundCity{};
    bool m_FoundReligion{};
    bool m_IgnoreMoves{};
    bool m_ImmediatelyName{};
    bool m_LaunchInquisition{};
    bool m_MakeTradeRoute{};
    bool m_MustPurchase{};
    bool m_RequiresInquisition{};
    bool m_Spy{};
    bool m_Stackable{};
    bool m_TeamVisibility{};
    bool m_TrackReligion{};
    bool m_UseMaxMeleeTrainedStrength{};
    bool m_WMDCapable{};
    bool m_ZoneOfControl{};
    UnitAiInfoReferenceCollection m_AiInfoCollection{};
    UnitUpgradeReferenceCollection m_BaseUnitCollection{};
    BonusMinorStartingUnitReferenceCollection m_BonusMinorStartingUnitCollection{};
    DefinitionReferenceCollection<UnitCapture> m_CaptureCollection{};
    MajorStartingUnitReferenceCollection m_MajorStartingUnitCollection{};
    const Civic* m_MandatoryObsoleteCivicReference{};
    const Technology* m_MandatoryObsoleteTechReference{};
    const Civic* m_ObsoleteCivicReference{};
    const Technology* m_ObsoleteTechReference{};
    DefinitionReferenceCollection<Building> m_PrereqBuildingCollection{};
    const Civic* m_PrereqCivicReference{};
    const District* m_PrereqDistrictReference{};
    const Technology* m_PrereqTechReference{};
    const UnitPromotionClass* m_PromotionClassReference{};
    const PseudoYield* m_PseudoYieldReference{};
    DefinitionReferenceCollection<UnitReplace> m_ReplacedByCollection{};
    DefinitionReferenceCollection<UnitReplace> m_ReplacesCollection{};
    const Resource* m_StrategicResourceReference{};
    const Trait* m_TraitReference{};
    DefinitionReferenceCollection<UnitUpgrade> m_UpgradeUnitCollection{};
    const Yield* m_YieldReference{};

    // Linux XP2 RVA 0x2114a70
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22736f0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x230f6e0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x2273700
    void SetAirSlots(std::int32_t airSlots) { m_AirSlots = airSlots; }
    // Linux XP2 RVA 0x2273710
    void SetIsAllowBarbarians(bool allowBarbarians) { m_AllowBarbarians = allowBarbarians; }
    // Linux XP2 RVA 0x2273730
    void SetAntiAirCombat(std::int32_t antiAirCombat) { m_AntiAirCombat = antiAirCombat; }
    // Linux XP2 RVA 0x2273740
    void SetBaseMoves(std::int32_t baseMoves) { m_BaseMoves = baseMoves; }
    // Linux XP2 RVA 0x2273750
    void SetBaseSightRange(std::int32_t baseSightRange) { m_BaseSightRange = baseSightRange; }
    // Linux XP2 RVA 0x2273760
    void SetBombard(std::int32_t bombard) { m_Bombard = bombard; }
    // Linux XP2 RVA 0x2273770
    void SetBuildCharges(std::int32_t buildCharges) { m_BuildCharges = buildCharges; }
    // Linux XP2 RVA 0x2273780
    void SetIsCanCapture(bool canCapture) { m_CanCapture = canCapture; }
    // Linux XP2 RVA 0x22737a0
    void SetIsCanEarnExperience(bool canEarnExperience) { m_CanEarnExperience = canEarnExperience; }
    // Linux XP2 RVA 0x22737c0
    void SetIsCanRetreatWhenCaptured(bool canRetreatWhenCaptured) { m_CanRetreatWhenCaptured = canRetreatWhenCaptured; }
    // Linux XP2 RVA 0x22737e0
    void SetIsCanTargetAir(bool canTargetAir) { m_CanTargetAir = canTargetAir; }
    // Linux XP2 RVA 0x2273800
    void SetIsCanTrain(bool canTrain) { m_CanTrain = canTrain; }
    // Linux XP2 RVA 0x2273820
    void SetCombat(std::int32_t combat) { m_Combat = combat; }
    // Linux XP2 RVA 0x2273830
    void SetCost(std::int32_t cost) { m_Cost = cost; }
    // Linux XP2 RVA 0x2273840
    void SetCostProgressionParam1(std::int32_t costProgressionParam1) { m_CostProgressionParam1 = costProgressionParam1; }
    // Linux XP2 RVA 0x2273850
    void SetDisasterCharges(std::int32_t disasterCharges) { m_DisasterCharges = disasterCharges; }
    // Linux XP2 RVA 0x2273860
    void SetIsEnabledByReligion(bool enabledByReligion) { m_EnabledByReligion = enabledByReligion; }
    // Linux XP2 RVA 0x22738a0
    void SetIsExtractsArtifacts(bool extractsArtifacts) { m_ExtractsArtifacts = extractsArtifacts; }
    // Linux XP2 RVA 0x22738c0
    void SetIsFoundCity(bool foundCity) { m_FoundCity = foundCity; }
    // Linux XP2 RVA 0x22738e0
    void SetIsFoundReligion(bool foundReligion) { m_FoundReligion = foundReligion; }
    // Linux XP2 RVA 0x2273900
    void SetIsIgnoreMoves(bool ignoreMoves) { m_IgnoreMoves = ignoreMoves; }
    // Linux XP2 RVA 0x2d8ce50
    [[nodiscard]] bool IsImmediatelyName() const { return m_ImmediatelyName; }
    // Linux XP2 RVA 0x2273920
    void SetIsImmediatelyName(bool immediatelyName) { m_ImmediatelyName = immediatelyName; }
    // Linux XP2 RVA 0x2273940
    void SetInitialLevel(std::int32_t initialLevel) { m_InitialLevel = initialLevel; }
    // Linux XP2 RVA 0x2273970
    void SetMaintenance(std::int32_t maintenance) { m_Maintenance = maintenance; }
    // Linux XP2 RVA 0x2273980
    void SetIsMakeTradeRoute(bool makeTradeRoute) { m_MakeTradeRoute = makeTradeRoute; }
    // Linux XP2 RVA 0x22739a0
    void SetIsMustPurchase(bool mustPurchase) { m_MustPurchase = mustPurchase; }
    // Linux XP2 RVA 0x22739c0
    void SetNumRandomChoices(std::int32_t numRandomChoices) { m_NumRandomChoices = numRandomChoices; }
    // Linux XP2 RVA 0x22739d0
    void SetParkCharges(std::int32_t parkCharges) { m_ParkCharges = parkCharges; }
    // Linux XP2 RVA 0x22739e0
    void SetPopulationCost(const std::optional<std::int32_t>& populationCost) { m_PopulationCost = populationCost; }
    // Linux XP2 RVA 0x22739f0
    void SetPrereqPopulation(const std::optional<std::int32_t>& prereqPopulation) { m_PrereqPopulation = prereqPopulation; }
    // Linux XP2 RVA 0x200dd30
    [[nodiscard]] std::uint32_t GetPurchaseYieldHash() const { return m_PurchaseYieldHash; }
    // Linux XP2 RVA 0x2273a00
    void SetRange(std::int32_t range) { m_Range = range; }
    // Linux XP2 RVA 0x2273a10
    void SetRangedCombat(std::int32_t rangedCombat) { m_RangedCombat = rangedCombat; }
    // Linux XP2 RVA 0x2273a20
    void SetReligionEvictPercent(std::int32_t religionEvictPercent) { m_ReligionEvictPercent = religionEvictPercent; }
    // Linux XP2 RVA 0x2273a30
    void SetReligiousHealCharges(std::int32_t religiousHealCharges) { m_ReligiousHealCharges = religiousHealCharges; }
    // Linux XP2 RVA 0x2273a40
    void SetReligiousStrength(std::int32_t religiousStrength) { m_ReligiousStrength = religiousStrength; }
    // Linux XP2 RVA 0x2273a50
    void SetIsRequiresInquisition(bool requiresInquisition) { m_RequiresInquisition = requiresInquisition; }
    // Linux XP2 RVA 0x2273a70
    void SetSpreadCharges(std::int32_t spreadCharges) { m_SpreadCharges = spreadCharges; }
    // Linux XP2 RVA 0x2273a80
    void SetIsSpy(bool spy) { m_Spy = spy; }
    // Linux XP2 RVA 0x2273aa0
    void SetIsStackable(bool stackable) { m_Stackable = stackable; }
    // Linux XP2 RVA 0x2273ac0
    void SetIsTeamVisibility(bool teamVisibility) { m_TeamVisibility = teamVisibility; }
    // Linux XP2 RVA 0x2273ae0
    void SetIsTrackReligion(bool trackReligion) { m_TrackReligion = trackReligion; }
    // Linux XP2 RVA 0x2273b00
    void SetIsUseMaxMeleeTrainedStrength(bool useMaxMeleeTrainedStrength) { m_UseMaxMeleeTrainedStrength = useMaxMeleeTrainedStrength; }
    // Linux XP2 RVA 0x21d64f0
    [[nodiscard]] bool IsWMDCapable() const { return m_WMDCapable; }
    // Linux XP2 RVA 0x2273b20
    void SetIsWMDCapable(bool wMDCapable) { m_WMDCapable = wMDCapable; }
    // Linux XP2 RVA 0x2273b40
    void SetIsZoneOfControl(bool zoneOfControl) { m_ZoneOfControl = zoneOfControl; }
    // Linux XP2 RVA 0x2166960
    [[nodiscard]] const UnitAiInfoReferenceCollection& GetAiInfoCollection() const { return m_AiInfoCollection; }
    // Linux XP2 RVA 0x2323b40
    void SetAiInfoCollection(UnitAiInfoReferenceCollection&& aiInfoCollection) { m_AiInfoCollection = std::move(aiInfoCollection); }
    // Linux XP2 RVA 0x21d55e0
    [[nodiscard]] const UnitUpgradeReferenceCollection& GetBaseUnitCollection() const { return m_BaseUnitCollection; }
    // Linux XP2 RVA 0x2323ec0
    void SetBaseUnitCollection(UnitUpgradeReferenceCollection&& baseUnitCollection) { m_BaseUnitCollection = std::move(baseUnitCollection); }
    // Linux XP2 RVA 0x2323f80
    void SetBonusMinorStartingUnitCollection(BonusMinorStartingUnitReferenceCollection&& bonusMinorStartingUnitCollection) { m_BonusMinorStartingUnitCollection = std::move(bonusMinorStartingUnitCollection); }
    // Linux XP2 RVA 0x2324270
    void SetCaptureCollection(UnitCaptureReferenceCollection&& captureCollection) { m_CaptureCollection = std::move(captureCollection); }
    // Linux XP2 RVA 0x2324330
    void SetMajorStartingUnitCollection(MajorStartingUnitReferenceCollection&& majorStartingUnitCollection) { m_MajorStartingUnitCollection = std::move(majorStartingUnitCollection); }
    // Linux XP2 RVA 0x2324360
    void SetMandatoryObsoleteCivicReference(const Civic* mandatoryObsoleteCivicReference) { m_MandatoryObsoleteCivicReference = mandatoryObsoleteCivicReference; }
    // Linux XP2 RVA 0x2324390
    void SetMandatoryObsoleteTechReference(const Technology* mandatoryObsoleteTechReference) { m_MandatoryObsoleteTechReference = mandatoryObsoleteTechReference; }
    // Linux XP2 RVA 0x23243c0
    void SetObsoleteCivicReference(const Civic* obsoleteCivicReference) { m_ObsoleteCivicReference = obsoleteCivicReference; }
    // Linux XP2 RVA 0x23243f0
    void SetObsoleteTechReference(const Technology* obsoleteTechReference) { m_ObsoleteTechReference = obsoleteTechReference; }
    // Linux XP2 RVA 0x2324420
    void SetPrereqBuildingCollection(BuildingReferenceCollection&& prereqBuildingCollection) { m_PrereqBuildingCollection = std::move(prereqBuildingCollection); }
    // Linux XP2 RVA 0x2324450
    void SetPrereqCivicReference(const Civic* prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }
    // Linux XP2 RVA 0x2324480
    void SetPrereqDistrictReference(const District* prereqDistrictReference) { m_PrereqDistrictReference = prereqDistrictReference; }
    // Linux XP2 RVA 0x23244b0
    void SetPrereqTechReference(const Technology* prereqTechReference) { m_PrereqTechReference = prereqTechReference; }
    // Linux XP2 RVA 0x23244e0
    void SetPromotionClassReference(const UnitPromotionClass* promotionClassReference) { m_PromotionClassReference = promotionClassReference; }
    // Linux XP2 RVA 0x1fe4c90
    [[nodiscard]] const PseudoYield* GetPseudoYieldReference() const { return m_PseudoYieldReference; }
    // Linux XP2 RVA 0x2324510
    void SetPseudoYieldReference(const PseudoYield* pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }
    // Linux XP2 RVA 0x2324800
    void SetReplacedByCollection(UnitReplaceReferenceCollection&& replacedByCollection) { m_ReplacedByCollection = std::move(replacedByCollection); }
    // Linux XP2 RVA 0x23248c0
    void SetReplacesCollection(UnitReplaceReferenceCollection&& replacesCollection) { m_ReplacesCollection = std::move(replacesCollection); }
    // Linux XP2 RVA 0x23248f0
    void SetStrategicResourceReference(const Resource* strategicResourceReference) { m_StrategicResourceReference = strategicResourceReference; }
    // Linux XP2 RVA 0x2324920
    void SetTraitReference(const Trait* traitReference) { m_TraitReference = traitReference; }
    // Linux XP2 RVA 0x2324950
    void SetUpgradeUnitCollection(UnitUpgradeReferenceCollection&& upgradeUnitCollection) { m_UpgradeUnitCollection = std::move(upgradeUnitCollection); }
    // Linux XP2 RVA 0x2324980
    void SetYieldReference(const Yield* yieldReference) { m_YieldReference = yieldReference; }

    // Linux XP2 RVA 0x213cce0
    [[nodiscard]] bool IsEvangelizeBelief() const { return m_EvangelizeBelief; }
    // Linux XP2 RVA 0x2273880
    void SetIsEvangelizeBelief(bool value) { m_EvangelizeBelief = value; }
    // Linux XP2 RVA 0x26d76c0
    [[nodiscard]] bool IsLaunchInquisition() const { return m_LaunchInquisition; }
    // Linux XP2 RVA 0x2273950
    void SetIsLaunchInquisition(bool value) { m_LaunchInquisition = value; }

    // Linux XP2 RVA 0x281db00
    [[nodiscard]] std::optional<std::int32_t> GetPopulationCost() const { return m_PopulationCost; }
    // Linux XP2 RVA 0x2bab600
    [[nodiscard]] bool IsAllowBarbarians() const { return m_AllowBarbarians; }

    // Linux XP2 RVA 0x21d65b0
    [[nodiscard]] const DefinitionReferenceCollection<UnitCapture>& GetCaptureCollection() const { return m_CaptureCollection; }
    // Linux XP2 RVA 0x1fcd140
    [[nodiscard]] const char* GetDomain() const { return m_Domain.c_str(); }
    // Linux XP2 RVA 0x1fe5290
    [[nodiscard]] const char* GetPromotionClass() const { return m_PromotionClass ? m_PromotionClass->c_str() : nullptr; }
    // Linux XP2 RVA 0x241ff50
    [[nodiscard]] const char* GetFormationClass() const { return m_FormationClass.c_str(); }
    // Linux XP2 RVA 0x2bf54b0
    [[nodiscard]] const Civic* GetMandatoryObsoleteCivicReference() const { return m_MandatoryObsoleteCivicReference; }
    // Linux XP2 RVA 0x2bf54a0
    [[nodiscard]] const Technology* GetMandatoryObsoleteTechReference() const { return m_MandatoryObsoleteTechReference; }
    // Linux XP2 RVA 0x21e3aa0
    [[nodiscard]] const char* GetName() const { return m_Name.c_str(); }
    // Linux XP2 RVA 0x2bf54d0
    [[nodiscard]] const Civic* GetObsoleteCivicReference() const { return m_ObsoleteCivicReference; }
    // Linux XP2 RVA 0x2bf54c0
    [[nodiscard]] const Technology* GetObsoleteTechReference() const { return m_ObsoleteTechReference; }
    // Linux XP2 RVA 0x1fe26a0
    [[nodiscard]] const DefinitionReferenceCollection<Building>& GetPrereqBuildingCollection() const { return m_PrereqBuildingCollection; }
    // Linux XP2 RVA 0x2a811f0
    [[nodiscard]] const char* GetPrereqCivic() const { return m_PrereqCivic ? m_PrereqCivic->c_str() : nullptr; }
    // Linux XP2 RVA 0x1fe2690
    [[nodiscard]] const Civic* GetPrereqCivicReference() const { return m_PrereqCivicReference; }
    // Linux XP2 RVA 0x21d63c0
    [[nodiscard]] const District* GetPrereqDistrictReference() const { return m_PrereqDistrictReference; }
    // Linux XP2 RVA 0x285fa90
    [[nodiscard]] std::optional<std::int32_t> GetPrereqPopulation() const { return m_PrereqPopulation; }
    // Linux XP2 RVA 0x2b8e7d0
    [[nodiscard]] const char* GetPrereqTech() const { return m_PrereqTech ? m_PrereqTech->c_str() : nullptr; }
    // Linux XP2 RVA 0x1fe2680
    [[nodiscard]] const Technology* GetPrereqTechReference() const { return m_PrereqTechReference; }
    // Linux XP2 RVA 0x20a1110
    [[nodiscard]] const UnitPromotionClass* GetPromotionClassReference() const { return m_PromotionClassReference; }
    // Linux XP2 RVA 0x26aeb50
    [[nodiscard]] const DefinitionReferenceCollection<UnitReplace>& GetReplacedByCollection() const { return m_ReplacedByCollection; }
    // Linux XP2 RVA 0x294d1e0
    [[nodiscard]] const DefinitionReferenceCollection<UnitReplace>& GetReplacesCollection() const { return m_ReplacesCollection; }
    // Linux XP2 RVA 0x285f7f0
    [[nodiscard]] const char* GetStrategicResource() const { return m_StrategicResource ? m_StrategicResource->c_str() : nullptr; }
    // Linux XP2 RVA 0x21c11a0
    [[nodiscard]] const Resource* GetStrategicResourceReference() const { return m_StrategicResourceReference; }
    // Linux XP2 RVA 0x21c1190
    [[nodiscard]] const Trait* GetTraitReference() const { return m_TraitReference; }
    // Linux XP2 RVA 0x20e2c00
    [[nodiscard]] const char* GetTypeName() const { return m_UnitType.c_str(); }
    // Linux XP2 RVA 0x1fe4b00
    [[nodiscard]] const char* GetUnitType() const { return m_UnitType.c_str(); }
    // Linux XP2 RVA 0x285fa20
    [[nodiscard]] const DefinitionReferenceCollection<UnitUpgrade>& GetUpgradeUnitCollection() const { return m_UpgradeUnitCollection; }
    // Linux XP2 RVA 0x293eb10
    [[nodiscard]] bool IsCanCapture() const { return m_CanCapture; }
    // Linux XP2 RVA 0x2c19270
    [[nodiscard]] bool IsCanEarnExperience() const { return m_CanEarnExperience; }
    // Linux XP2 RVA 0x28e1420
    [[nodiscard]] bool IsCanRetreatWhenCaptured() const { return m_CanRetreatWhenCaptured; }
    // Linux XP2 RVA 0x2be2470
    [[nodiscard]] bool IsCanTargetAir() const { return m_CanTargetAir; }
    // Linux XP2 RVA 0x2bab5e0
    [[nodiscard]] bool IsCanTrain() const { return m_CanTrain; }
    // Linux XP2 RVA 0x285fa40
    [[nodiscard]] bool IsEnabledByReligion() const { return m_EnabledByReligion; }
    // Linux XP2 RVA 0x206dff0
    [[nodiscard]] bool IsExtractsArtifacts() const { return m_ExtractsArtifacts; }
    // Linux XP2 RVA 0x1fe5270
    [[nodiscard]] bool IsFoundCity() const { return m_FoundCity; }
    // Linux XP2 RVA 0x1fe2730
    [[nodiscard]] bool IsMustPurchase() const { return m_MustPurchase; }
    // Linux XP2 RVA 0x21d6400
    [[nodiscard]] bool IsRequiresInquisition() const { return m_RequiresInquisition; }
    // Linux XP2 RVA 0x2889800
    [[nodiscard]] bool IsStackable() const { return m_Stackable; }
    // Linux XP2 RVA 0x27f5320
    [[nodiscard]] bool IsTeamVisibility() const { return m_TeamVisibility; }
    // Linux XP2 RVA 0x2889820
    [[nodiscard]] bool IsTrackReligion() const { return m_TrackReligion; }
    // Linux XP2 RVA 0x21a3b60
    [[nodiscard]] bool IsUseMaxMeleeTrainedStrength() const { return m_UseMaxMeleeTrainedStrength; }
    // Linux XP2 RVA 0x21c1180
    [[nodiscard]] bool IsZoneOfControl() const { return m_ZoneOfControl; }

    // Linux XP2 RVA 0x2c2c580
    [[nodiscard]] std::int32_t GetAirSlots() const { return m_AirSlots; }
    // Linux XP2 RVA 0x21c1010
    [[nodiscard]] std::int32_t GetAntiAirCombat() const { return m_AntiAirCombat; }
    // Linux XP2 RVA 0x2c2c110
    [[nodiscard]] std::int32_t GetBaseSightRange() const { return m_BaseSightRange; }
    // Linux XP2 RVA 0x1fe4c30
    [[nodiscard]] std::int32_t GetBombard() const { return m_Bombard; }
    // Linux XP2 RVA 0x1fcccb0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x1fe4c20
    [[nodiscard]] std::int32_t GetCombat() const { return m_Combat; }
    // Linux XP2 RVA 0x20037d0
    [[nodiscard]] std::int32_t GetCost() const { return m_Cost; }
    // Linux XP2 RVA 0x2baaa30
    [[nodiscard]] std::uint32_t GetCostProgressionModelHash() const { return m_CostProgressionModelHash; }
    // Linux XP2 RVA 0x2baaa40
    [[nodiscard]] std::int32_t GetCostProgressionParam1() const { return m_CostProgressionParam1; }
    // Linux XP2 RVA 0x2c2c120
    [[nodiscard]] std::int32_t GetDisasterCharges() const { return m_DisasterCharges; }
    // Linux XP2 RVA 0x1fe5870
    [[nodiscard]] std::uint32_t GetDomainHash() const { return m_DomainHash; }
    // Linux XP2 RVA 0x2429d80
    [[nodiscard]] std::uint32_t GetFormationClassHash() const { return m_FormationClassHash; }
    // Linux XP2 RVA 0x20a8e30
    [[nodiscard]] std::int32_t GetMaintenance() const { return m_Maintenance; }
    // Linux XP2 RVA 0x2baa480
    [[nodiscard]] std::int32_t GetNumRandomChoices() const { return m_NumRandomChoices; }
    // Linux XP2 RVA 0x203b6f0
    [[nodiscard]] std::int32_t GetParkCharges() const { return m_ParkCharges; }
    // Linux XP2 RVA 0x242d1e0
    [[nodiscard]] std::uint32_t GetPromotionClassHash() const { return m_PromotionClassHash; }
    // Linux XP2 RVA 0x21c1000
    [[nodiscard]] std::int32_t GetRange() const { return m_Range; }
    // Linux XP2 RVA 0x1fe56b0
    [[nodiscard]] std::int32_t GetRangedCombat() const { return m_RangedCombat; }
    // Linux XP2 RVA 0x21d6420
    [[nodiscard]] std::int32_t GetReligionEvictPercent() const { return m_ReligionEvictPercent; }
    // Linux XP2 RVA 0x21d63f0
    [[nodiscard]] std::int32_t GetReligiousHealCharges() const { return m_ReligiousHealCharges; }
    // Linux XP2 RVA 0x2179f40
    [[nodiscard]] std::int32_t GetReligiousStrength() const { return m_ReligiousStrength; }
    // Linux XP2 RVA 0x21d63e0
    [[nodiscard]] std::int32_t GetSpreadCharges() const { return m_SpreadCharges; }
    // Linux XP2 RVA 0x1fe52c0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_UnitTypeHash; }
    // Linux XP2 RVA 0x1fe5a70
    [[nodiscard]] std::uint32_t GetUnitTypeHash() const { return m_UnitTypeHash; }

    void SetAdvisorType(const char * advisorType);
    void SetCostProgressionModel(const char * costProgressionModel);
    void SetDescription(const char * description);
    void SetDomain(const char * domain);
    void SetFlavor(const char * flavor);
    void SetFormationClass(const char * formationClass);
    void SetLeaderType(const char * leaderType);
    void SetMandatoryObsoleteCivic(const char * mandatoryObsoleteCivic);
    void SetMandatoryObsoleteTech(const char * mandatoryObsoleteTech);
    void SetName(const char * name);
    void SetObsoleteCivic(const char * obsoleteCivic);
    void SetObsoleteTech(const char * obsoleteTech);
    void SetPrereqCivic(const char * prereqCivic);
    void SetPrereqDistrict(const char * prereqDistrict);
    void SetPrereqTech(const char * prereqTech);
    void SetPromotionClass(const char * promotionClass);
    void SetPseudoYieldType(const char * pseudoYieldType);
    void SetPurchaseYield(const char * purchaseYield);
    void SetStrategicResource(const char * strategicResource);
    void SetTraitType(const char * traitType);
    void SetUnitType(const char * unitType);
    Unit();
    ~Unit() override;
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTraitType() const;
};
}
