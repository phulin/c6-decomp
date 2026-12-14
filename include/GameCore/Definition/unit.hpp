#pragma once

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

};
}
