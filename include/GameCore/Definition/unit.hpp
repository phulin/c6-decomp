#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/references.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {
class Unit : public IProperties {
public:
    std::optional<std::int32_t> m_PopulationCost{};
    bool m_AllowBarbarians{};

    // Linux XP2 RVA 0x281db00
    [[nodiscard]] std::optional<std::int32_t> GetPopulationCost() const { return m_PopulationCost; }
    // Linux XP2 RVA 0x2bab600
    [[nodiscard]] bool IsAllowBarbarians() const { return m_AllowBarbarians; }

    std::optional<std::int32_t> m_PrereqPopulation{};
    std::string m_Domain{};
    std::string m_FormationClass{};
    std::string m_Name{};
    std::string m_UnitType{};
    std::optional<std::string> m_PrereqCivic{};
    std::optional<std::string> m_PrereqTech{};
    std::optional<std::string> m_StrategicResource{};
    bool m_EnabledByReligion{};
    bool m_CanRetreatWhenCaptured{};
    bool m_CanCapture{};
    bool m_CanTrain{};
    bool m_CanTargetAir{};
    bool m_CanEarnExperience{};
    bool m_MustPurchase{};
    bool m_FoundCity{};
    bool m_ExtractsArtifacts{};
    bool m_UseMaxMeleeTrainedStrength{};
    bool m_ZoneOfControl{};
    bool m_RequiresInquisition{};
    bool m_TeamVisibility{};
    bool m_Stackable{};
    bool m_TrackReligion{};
    DefinitionReferenceCollection<UnitCapture> m_CaptureCollection{};
    const Civic* m_MandatoryObsoleteCivicReference{};
    const Technology* m_MandatoryObsoleteTechReference{};
    const Civic* m_ObsoleteCivicReference{};
    const Technology* m_ObsoleteTechReference{};
    DefinitionReferenceCollection<Building> m_PrereqBuildingCollection{};
    const Civic* m_PrereqCivicReference{};
    const District* m_PrereqDistrictReference{};
    const Technology* m_PrereqTechReference{};
    const UnitPromotionClass* m_PromotionClassReference{};
    DefinitionReferenceCollection<UnitReplace> m_ReplacedByCollection{};
    DefinitionReferenceCollection<UnitReplace> m_ReplacesCollection{};
    const Resource* m_StrategicResourceReference{};
    const Trait* m_TraitReference{};
    DefinitionReferenceCollection<UnitUpgrade> m_UpgradeUnitCollection{};

    // Linux XP2 RVA 0x21d65b0
    [[nodiscard]] const DefinitionReferenceCollection<UnitCapture>& GetCaptureCollection() const { return m_CaptureCollection; }
    // Linux XP2 RVA 0x1fcd140
    [[nodiscard]] const char* GetDomain() const { return m_Domain.c_str(); }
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

    std::uint32_t m_CollectionIndex{};
    std::uint32_t m_CostProgressionModelHash{};
    std::uint32_t m_DomainHash{};
    std::uint32_t m_FormationClassHash{};
    std::uint32_t m_UnitTypeHash{};
    std::uint32_t m_PromotionClassHash{};
    std::int32_t m_AirSlots{};
    std::int32_t m_AntiAirCombat{};
    std::int32_t m_BaseSightRange{};
    std::int32_t m_Bombard{};
    std::int32_t m_Combat{};
    std::int32_t m_Cost{};
    std::int32_t m_CostProgressionParam1{};
    std::int32_t m_DisasterCharges{};
    std::int32_t m_Maintenance{};
    std::int32_t m_NumRandomChoices{};
    std::int32_t m_ParkCharges{};
    std::int32_t m_Range{};
    std::int32_t m_RangedCombat{};
    std::int32_t m_ReligionEvictPercent{};
    std::int32_t m_ReligiousHealCharges{};
    std::int32_t m_ReligiousStrength{};
    std::int32_t m_SpreadCharges{};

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

public:
    // XP2 declaration 0x1fe4c90
    const GameCore::Definition::PseudoYield * GetPseudoYieldReference() const;
    // XP2 declaration 0x200dd30
    uint32_t GetPurchaseYieldHash() const;
    // XP2 declaration 0x2114a70
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x2166960
    const GameCore::Definition::UnitAiInfoReferenceCollection & GetAiInfoCollection() const;
    // XP2 declaration 0x21d55e0
    const GameCore::Definition::UnitUpgradeReferenceCollection & GetBaseUnitCollection() const;
    // XP2 declaration 0x21d64f0
    bool IsWMDCapable() const;
    // XP2 declaration 0x221af40
    void SetAdvisorType(const char * advisorType);
    // XP2 declaration 0x221afb0
    void SetCostProgressionModel(const char * costProgressionModel);
    // XP2 declaration 0x221aff0
    void SetDescription(const char * description);
    // XP2 declaration 0x221b060
    void SetDomain(const char * domain);
    // XP2 declaration 0x221b0a0
    void SetFlavor(const char * flavor);
    // XP2 declaration 0x221b110
    void SetFormationClass(const char * formationClass);
    // XP2 declaration 0x221b150
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x221b1c0
    void SetMandatoryObsoleteCivic(const char * mandatoryObsoleteCivic);
    // XP2 declaration 0x221b230
    void SetMandatoryObsoleteTech(const char * mandatoryObsoleteTech);
    // XP2 declaration 0x221b2a0
    void SetName(const char * name);
    // XP2 declaration 0x221b2c0
    void SetObsoleteCivic(const char * obsoleteCivic);
    // XP2 declaration 0x221b330
    void SetObsoleteTech(const char * obsoleteTech);
    // XP2 declaration 0x221b3a0
    void SetPrereqCivic(const char * prereqCivic);
    // XP2 declaration 0x221b410
    void SetPrereqDistrict(const char * prereqDistrict);
    // XP2 declaration 0x221b480
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x221b4f0
    void SetPromotionClass(const char * promotionClass);
    // XP2 declaration 0x221b570
    void SetPseudoYieldType(const char * pseudoYieldType);
    // XP2 declaration 0x221b5e0
    void SetPurchaseYield(const char * purchaseYield);
    // XP2 declaration 0x221b660
    void SetStrategicResource(const char * strategicResource);
    // XP2 declaration 0x221b6d0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x221b740
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2273330
    static void Construct();
    // XP2 declaration 0x22736f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2273700
    void SetAirSlots(int32_t airSlots);
    // XP2 declaration 0x2273710
    void SetIsAllowBarbarians(bool allowBarbarians);
    // XP2 declaration 0x2273730
    void SetAntiAirCombat(int32_t antiAirCombat);
    // XP2 declaration 0x2273740
    void SetBaseMoves(int32_t baseMoves);
    // XP2 declaration 0x2273750
    void SetBaseSightRange(int32_t baseSightRange);
    // XP2 declaration 0x2273760
    void SetBombard(int32_t bombard);
    // XP2 declaration 0x2273770
    void SetBuildCharges(int32_t buildCharges);
    // XP2 declaration 0x2273780
    void SetIsCanCapture(bool canCapture);
    // XP2 declaration 0x22737a0
    void SetIsCanEarnExperience(bool canEarnExperience);
    // XP2 declaration 0x22737c0
    void SetIsCanRetreatWhenCaptured(bool canRetreatWhenCaptured);
    // XP2 declaration 0x22737e0
    void SetIsCanTargetAir(bool canTargetAir);
    // XP2 declaration 0x2273800
    void SetIsCanTrain(bool canTrain);
    // XP2 declaration 0x2273820
    void SetCombat(int32_t combat);
    // XP2 declaration 0x2273830
    void SetCost(int32_t cost);
    // XP2 declaration 0x2273840
    void SetCostProgressionParam1(int32_t costProgressionParam1);
    // XP2 declaration 0x2273850
    void SetDisasterCharges(int32_t disasterCharges);
    // XP2 declaration 0x2273860
    void SetIsEnabledByReligion(bool enabledByReligion);
    // XP2 declaration 0x22738a0
    void SetIsExtractsArtifacts(bool extractsArtifacts);
    // XP2 declaration 0x22738c0
    void SetIsFoundCity(bool foundCity);
    // XP2 declaration 0x22738e0
    void SetIsFoundReligion(bool foundReligion);
    // XP2 declaration 0x2273900
    void SetIsIgnoreMoves(bool ignoreMoves);
    // XP2 declaration 0x2273920
    void SetIsImmediatelyName(bool immediatelyName);
    // XP2 declaration 0x2273940
    void SetInitialLevel(int32_t initialLevel);
    // XP2 declaration 0x2273970
    void SetMaintenance(int32_t maintenance);
    // XP2 declaration 0x2273980
    void SetIsMakeTradeRoute(bool makeTradeRoute);
    // XP2 declaration 0x22739a0
    void SetIsMustPurchase(bool mustPurchase);
    // XP2 declaration 0x22739c0
    void SetNumRandomChoices(int32_t numRandomChoices);
    // XP2 declaration 0x22739d0
    void SetParkCharges(int32_t parkCharges);
    // XP2 declaration 0x22739e0
    // DWARF: void SetPopulationCost(const GameCore::Optional<int> & populationCost);
    void SetPopulationCost(const ::xp2::Type<"GameCore::Optional<int>"> & populationCost);
    // XP2 declaration 0x22739f0
    // DWARF: void SetPrereqPopulation(const GameCore::Optional<int> & prereqPopulation);
    void SetPrereqPopulation(const ::xp2::Type<"GameCore::Optional<int>"> & prereqPopulation);
    // XP2 declaration 0x2273a00
    void SetRange(int32_t range);
    // XP2 declaration 0x2273a10
    void SetRangedCombat(int32_t rangedCombat);
    // XP2 declaration 0x2273a20
    void SetReligionEvictPercent(int32_t religionEvictPercent);
    // XP2 declaration 0x2273a30
    void SetReligiousHealCharges(int32_t religiousHealCharges);
    // XP2 declaration 0x2273a40
    void SetReligiousStrength(int32_t religiousStrength);
    // XP2 declaration 0x2273a50
    void SetIsRequiresInquisition(bool requiresInquisition);
    // XP2 declaration 0x2273a70
    void SetSpreadCharges(int32_t spreadCharges);
    // XP2 declaration 0x2273a80
    void SetIsSpy(bool spy);
    // XP2 declaration 0x2273aa0
    void SetIsStackable(bool stackable);
    // XP2 declaration 0x2273ac0
    void SetIsTeamVisibility(bool teamVisibility);
    // XP2 declaration 0x2273ae0
    void SetIsTrackReligion(bool trackReligion);
    // XP2 declaration 0x2273b00
    void SetIsUseMaxMeleeTrainedStrength(bool useMaxMeleeTrainedStrength);
    // XP2 declaration 0x2273b20
    void SetIsWMDCapable(bool wMDCapable);
    // XP2 declaration 0x2273b40
    void SetIsZoneOfControl(bool zoneOfControl);
    // XP2 declaration 0x22811d0
    // XP2 declaration 0x2281360
    void Destruct();
    // XP2 declaration 0x230f6e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231eca0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2323b40
    void SetAiInfoCollection(GameCore::Definition::UnitAiInfoReferenceCollection && aiInfoCollection);
    // XP2 declaration 0x2323ec0
    void SetBaseUnitCollection(GameCore::Definition::UnitUpgradeReferenceCollection && baseUnitCollection);
    // XP2 declaration 0x2323f80
    void SetBonusMinorStartingUnitCollection(GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection);
    // XP2 declaration 0x2324270
    void SetCaptureCollection(GameCore::Definition::UnitCaptureReferenceCollection && captureCollection);
    // XP2 declaration 0x2324330
    void SetMajorStartingUnitCollection(GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection);
    // XP2 declaration 0x2324360
    void SetMandatoryObsoleteCivicReference(const GameCore::Definition::Civic * mandatoryObsoleteCivicReference);
    // XP2 declaration 0x2324390
    void SetMandatoryObsoleteTechReference(const GameCore::Definition::Technology * mandatoryObsoleteTechReference);
    // XP2 declaration 0x23243c0
    void SetObsoleteCivicReference(const GameCore::Definition::Civic * obsoleteCivicReference);
    // XP2 declaration 0x23243f0
    void SetObsoleteTechReference(const GameCore::Definition::Technology * obsoleteTechReference);
    // XP2 declaration 0x2324420
    void SetPrereqBuildingCollection(GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection);
    // XP2 declaration 0x2324450
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x2324480
    void SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference);
    // XP2 declaration 0x23244b0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x23244e0
    void SetPromotionClassReference(const GameCore::Definition::UnitPromotionClass * promotionClassReference);
    // XP2 declaration 0x2324510
    void SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference);
    // XP2 declaration 0x2324800
    void SetReplacedByCollection(GameCore::Definition::UnitReplaceReferenceCollection && replacedByCollection);
    // XP2 declaration 0x23248c0
    void SetReplacesCollection(GameCore::Definition::UnitReplaceReferenceCollection && replacesCollection);
    // XP2 declaration 0x23248f0
    void SetStrategicResourceReference(const GameCore::Definition::Resource * strategicResourceReference);
    // XP2 declaration 0x2324920
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x2324950
    void SetUpgradeUnitCollection(GameCore::Definition::UnitUpgradeReferenceCollection && upgradeUnitCollection);
    // XP2 declaration 0x2324980
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x29c75d0
    const char * GetTraitType() const;
    // XP2 declaration 0x2d8ce50
    bool IsImmediatelyName() const;
};
}
