#pragma once

#include "c6/definition/definition_i_properties.hpp"

#if 0 // XP2 scaffold
// GameCore::Definition::UnitAiInfoCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitAiInfoCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitAiInfoCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitAiInfo> > {
public:
    // XP2 declaration 0x2323860
    static const char * GetPropertySql();
    // XP2 declaration 0x23238f0
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitAiInfoReferenceCollection && aiInfoCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitBaseUnitCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitBaseUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitBaseUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> > {
public:
    // XP2 declaration 0x2323be0
    static const char * GetPropertySql();
    // XP2 declaration 0x2323c70
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitUpgradeReferenceCollection && baseUnitCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitBonusMinorStartingUnitCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitBonusMinorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitBonusMinorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::BonusMinorStartingUnit> > {
public:
    // XP2 declaration 0x2323f60
    static const char * GetPropertySql();
    // XP2 declaration 0x2323f70
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCaptureCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitCaptureCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitCaptureCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitCapture> > {
public:
    // XP2 declaration 0x2323f90
    static const char * GetPropertySql();
    // XP2 declaration 0x2324020
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitCaptureReferenceCollection && captureCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitCollectionBuilder
namespace GameCore::Definition {
class UnitCollectionBuilder {
public:
    // XP2 declaration 0x221b780
    static GameCore::Definition::Unit * BuildDefinition(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c180
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c190
    static const char * GetBuilderSql();
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitMajorStartingUnitCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitMajorStartingUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitMajorStartingUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::MajorStartingUnit> > {
public:
    // XP2 declaration 0x2324310
    static const char * GetPropertySql();
    // XP2 declaration 0x2324320
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitMandatoryObsoleteCivicReferencePropertyBuilder
namespace GameCore::Definition {
class UnitMandatoryObsoleteCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitMandatoryObsoleteCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324340
    static const char * GetPropertySql();
    // XP2 declaration 0x2324350
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * mandatoryObsoleteCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitMandatoryObsoleteTechReferencePropertyBuilder
namespace GameCore::Definition {
class UnitMandatoryObsoleteTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitMandatoryObsoleteTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324370
    static const char * GetPropertySql();
    // XP2 declaration 0x2324380
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * mandatoryObsoleteTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitObsoleteCivicReferencePropertyBuilder
namespace GameCore::Definition {
class UnitObsoleteCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitObsoleteCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23243a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23243b0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * obsoleteCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitObsoleteTechReferencePropertyBuilder
namespace GameCore::Definition {
class UnitObsoleteTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitObsoleteTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23243d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23243e0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * obsoleteTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPrereqBuildingCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitPrereqBuildingCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitPrereqBuildingCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building> > {
public:
    // XP2 declaration 0x2324400
    static const char * GetPropertySql();
    // XP2 declaration 0x2324410
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPrereqCivicReferencePropertyBuilder
namespace GameCore::Definition {
class UnitPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324430
    static const char * GetPropertySql();
    // XP2 declaration 0x2324440
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Civic * prereqCivicReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPrereqDistrictReferencePropertyBuilder
namespace GameCore::Definition {
class UnitPrereqDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324460
    static const char * GetPropertySql();
    // XP2 declaration 0x2324470
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::District * prereqDistrictReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPrereqTechReferencePropertyBuilder
namespace GameCore::Definition {
class UnitPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324490
    static const char * GetPropertySql();
    // XP2 declaration 0x23244a0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Technology * prereqTechReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPromotionClassReferencePropertyBuilder
namespace GameCore::Definition {
class UnitPromotionClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPromotionClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23244c0
    static const char * GetPropertySql();
    // XP2 declaration 0x23244d0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::UnitPromotionClass * promotionClassReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitPseudoYieldReferencePropertyBuilder
namespace GameCore::Definition {
class UnitPseudoYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitPseudoYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23244f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2324500
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::PseudoYield * pseudoYieldReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitReplacedByCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitReplacedByCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitReplacedByCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> > {
public:
    // XP2 declaration 0x2324520
    static const char * GetPropertySql();
    // XP2 declaration 0x23245b0
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitReplaceReferenceCollection && replacedByCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitReplacesCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitReplacesCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitReplacesCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitReplace> > {
public:
    // XP2 declaration 0x23248a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23248b0
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitReplaceReferenceCollection && replacesCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitStrategicResourceReferencePropertyBuilder
namespace GameCore::Definition {
class UnitStrategicResourceReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitStrategicResourceReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23248d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23248e0
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Resource * strategicResourceReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitTraitReferencePropertyBuilder
namespace GameCore::Definition {
class UnitTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324900
    static const char * GetPropertySql();
    // XP2 declaration 0x2324910
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Trait * traitReference);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitUpgradeUnitCollectionPropertyBuilder
namespace GameCore::Definition {
class UnitUpgradeUnitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::UnitUpgradeUnitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::UnitUpgrade> > {
public:
    // XP2 declaration 0x2324930
    static const char * GetPropertySql();
    // XP2 declaration 0x2324940
    static void AssignProperty(GameCore::Definition::Unit * unit, GameCore::Definition::UnitUpgradeReferenceCollection && upgradeUnitCollection);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::UnitYieldReferencePropertyBuilder
namespace GameCore::Definition {
class UnitYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2324960
    static const char * GetPropertySql();
    // XP2 declaration 0x2324970
    static void AssignProperty(GameCore::Definition::Unit * unit, const GameCore::Definition::Yield * yieldReference);
};
}
#endif // XP2 scaffold

namespace GameCore::Definition {
class Unit : public IProperties {
public:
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

#if 0 // XP2 scaffold
// GameCore::Definition::Unit
    // XP2 declaration 0x2273330
    Unit();
    // XP2 declaration 0x22811d0
    // XP2 declaration 0x2281360
    virtual ~Unit();  // virtual slot 0
    // No separate body
    Unit(const GameCore::Definition::Unit &);
    // No separate body
    Unit(GameCore::Definition::Unit &&);
    // No separate body
    GameCore::Definition::Unit & operator=(const GameCore::Definition::Unit &);
    // No separate body
    GameCore::Definition::Unit & operator=(GameCore::Definition::Unit &&);
    // XP2 declaration 0x2114a70
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22736f0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x230f6e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20e2c00  stock catalog-id
    const char * GetTypeName() const;
    // No separate body
    const char * GetAdvisorType() const;
    // XP2 declaration 0x221af40
    void SetAdvisorType(const char * advisorType);
    // XP2 declaration 0x2273700
    void SetAirSlots(int32 airSlots);
    // XP2 declaration 0x2bab600  stock definition
    bool IsAllowBarbarians() const;
    // XP2 declaration 0x2273710
    void SetIsAllowBarbarians(bool allowBarbarians);
    // XP2 declaration 0x2273730
    void SetAntiAirCombat(int32 antiAirCombat);
    // XP2 declaration 0x2273740
    void SetBaseMoves(int32 baseMoves);
    // XP2 declaration 0x2273750
    void SetBaseSightRange(int32 baseSightRange);
    // XP2 declaration 0x2273760
    void SetBombard(int32 bombard);
    // XP2 declaration 0x2273770
    void SetBuildCharges(int32 buildCharges);
    // XP2 declaration 0x293eb10  stock definition
    bool IsCanCapture() const;
    // XP2 declaration 0x2273780
    void SetIsCanCapture(bool canCapture);
    // XP2 declaration 0x2c19270  stock definition
    bool IsCanEarnExperience() const;
    // XP2 declaration 0x22737a0
    void SetIsCanEarnExperience(bool canEarnExperience);
    // XP2 declaration 0x28e1420  stock definition
    bool IsCanRetreatWhenCaptured() const;
    // XP2 declaration 0x22737c0
    void SetIsCanRetreatWhenCaptured(bool canRetreatWhenCaptured);
    // XP2 declaration 0x2be2470  stock definition
    bool IsCanTargetAir() const;
    // XP2 declaration 0x22737e0
    void SetIsCanTargetAir(bool canTargetAir);
    // XP2 declaration 0x2bab5e0  stock definition
    bool IsCanTrain() const;
    // XP2 declaration 0x2273800
    void SetIsCanTrain(bool canTrain);
    // XP2 declaration 0x2273820
    void SetCombat(int32 combat);
    // XP2 declaration 0x2273830
    void SetCost(int32 cost);
    // No separate body
    const char * GetCostProgressionModel() const;
    // XP2 declaration 0x221afb0
    void SetCostProgressionModel(const char * costProgressionModel);
    // XP2 declaration 0x2273840
    void SetCostProgressionParam1(int32 costProgressionParam1);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x221aff0
    void SetDescription(const char * description);
    // XP2 declaration 0x2273850
    void SetDisasterCharges(int32 disasterCharges);
    // XP2 declaration 0x1fcd140  stock definition
    const char * GetDomain() const;
    // XP2 declaration 0x221b060
    void SetDomain(const char * domain);
    // XP2 declaration 0x285fa40  stock definition
    bool IsEnabledByReligion() const;
    // XP2 declaration 0x2273860
    void SetIsEnabledByReligion(bool enabledByReligion);
    // XP2 declaration 0x206dff0  stock definition
    bool IsExtractsArtifacts() const;
    // XP2 declaration 0x22738a0
    void SetIsExtractsArtifacts(bool extractsArtifacts);
    // No separate body
    const char * GetFlavor() const;
    // XP2 declaration 0x221b0a0
    void SetFlavor(const char * flavor);
    // XP2 declaration 0x241ff50  stock definition
    const char * GetFormationClass() const;
    // XP2 declaration 0x221b110
    void SetFormationClass(const char * formationClass);
    // XP2 declaration 0x1fe5270  stock definition
    bool IsFoundCity() const;
    // XP2 declaration 0x22738c0
    void SetIsFoundCity(bool foundCity);
    // XP2 declaration 0x22738e0
    void SetIsFoundReligion(bool foundReligion);
    // No separate body
    bool IsIgnoreMoves() const;
    // XP2 declaration 0x2273900
    void SetIsIgnoreMoves(bool ignoreMoves);
    // XP2 declaration 0x2d8ce50
    bool IsImmediatelyName() const;
    // XP2 declaration 0x2273920
    void SetIsImmediatelyName(bool immediatelyName);
    // XP2 declaration 0x2273940
    void SetInitialLevel(int32 initialLevel);
    // No separate body
    const char * GetLeaderType() const;
    // XP2 declaration 0x221b150
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x2273970
    void SetMaintenance(int32 maintenance);
    // XP2 declaration 0x2273980
    void SetIsMakeTradeRoute(bool makeTradeRoute);
    // No separate body
    const char * GetMandatoryObsoleteCivic() const;
    // XP2 declaration 0x221b1c0
    void SetMandatoryObsoleteCivic(const char * mandatoryObsoleteCivic);
    // No separate body
    const char * GetMandatoryObsoleteTech() const;
    // XP2 declaration 0x221b230
    void SetMandatoryObsoleteTech(const char * mandatoryObsoleteTech);
    // XP2 declaration 0x1fe2730  stock definition
    bool IsMustPurchase() const;
    // XP2 declaration 0x22739a0
    void SetIsMustPurchase(bool mustPurchase);
    // XP2 declaration 0x21e3aa0
    const char * GetName() const;
    // XP2 declaration 0x221b2a0
    void SetName(const char * name);
    // XP2 declaration 0x22739c0
    void SetNumRandomChoices(int32 numRandomChoices);
    // No separate body
    const char * GetObsoleteCivic() const;
    // XP2 declaration 0x221b2c0
    void SetObsoleteCivic(const char * obsoleteCivic);
    // No separate body
    const char * GetObsoleteTech() const;
    // XP2 declaration 0x221b330
    void SetObsoleteTech(const char * obsoleteTech);
    // XP2 declaration 0x22739d0
    void SetParkCharges(int32 parkCharges);
    // XP2 declaration 0x281db00  stock definition
    GameCore::Optional<int> GetPopulationCost() const;
    // XP2 declaration 0x22739e0
    void SetPopulationCost(const GameCore::Optional<int> & populationCost);
    // XP2 declaration 0x2a811f0
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x221b3a0
    void SetPrereqCivic(const char * prereqCivic);
    // No separate body
    const char * GetPrereqDistrict() const;
    // XP2 declaration 0x221b410
    void SetPrereqDistrict(const char * prereqDistrict);
    // XP2 declaration 0x285fa90  stock definition
    GameCore::Optional<int> GetPrereqPopulation() const;
    // XP2 declaration 0x22739f0
    void SetPrereqPopulation(const GameCore::Optional<int> & prereqPopulation);
    // XP2 declaration 0x2b8e7d0
    const char * GetPrereqTech() const;
    // XP2 declaration 0x221b480
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x221b4f0
    void SetPromotionClass(const char * promotionClass);
    // No separate body
    const char * GetPseudoYieldType() const;
    // XP2 declaration 0x221b570
    void SetPseudoYieldType(const char * pseudoYieldType);
    // No separate body
    const char * GetPurchaseYield() const;
    // XP2 declaration 0x200dd30
    uint32 GetPurchaseYieldHash() const;
    // XP2 declaration 0x221b5e0
    void SetPurchaseYield(const char * purchaseYield);
    // XP2 declaration 0x2273a00
    void SetRange(int32 range);
    // XP2 declaration 0x2273a10
    void SetRangedCombat(int32 rangedCombat);
    // XP2 declaration 0x2273a20
    void SetReligionEvictPercent(int32 religionEvictPercent);
    // XP2 declaration 0x2273a30
    void SetReligiousHealCharges(int32 religiousHealCharges);
    // XP2 declaration 0x2273a40
    void SetReligiousStrength(int32 religiousStrength);
    // XP2 declaration 0x21d6400  stock definition
    bool IsRequiresInquisition() const;
    // XP2 declaration 0x2273a50
    void SetIsRequiresInquisition(bool requiresInquisition);
    // XP2 declaration 0x2273a70
    void SetSpreadCharges(int32 spreadCharges);
    // XP2 declaration 0x2273a80
    void SetIsSpy(bool spy);
    // XP2 declaration 0x2889800  stock definition
    bool IsStackable() const;
    // XP2 declaration 0x2273aa0
    void SetIsStackable(bool stackable);
    // XP2 declaration 0x285f7f0  stock definition
    const char * GetStrategicResource() const;
    // XP2 declaration 0x221b660
    void SetStrategicResource(const char * strategicResource);
    // XP2 declaration 0x27f5320  stock definition
    bool IsTeamVisibility() const;
    // XP2 declaration 0x2273ac0
    void SetIsTeamVisibility(bool teamVisibility);
    // XP2 declaration 0x2889820  stock definition
    bool IsTrackReligion() const;
    // XP2 declaration 0x2273ae0
    void SetIsTrackReligion(bool trackReligion);
    // XP2 declaration 0x29c75d0
    const char * GetTraitType() const;
    // XP2 declaration 0x221b6d0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x1fe4b00  stock definition
    const char * GetUnitType() const;
    // XP2 declaration 0x221b740
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x21a3b60  stock definition
    bool IsUseMaxMeleeTrainedStrength() const;
    // XP2 declaration 0x2273b00
    void SetIsUseMaxMeleeTrainedStrength(bool useMaxMeleeTrainedStrength);
    // XP2 declaration 0x21d64f0
    bool IsWMDCapable() const;
    // XP2 declaration 0x2273b20
    void SetIsWMDCapable(bool wMDCapable);
    // XP2 declaration 0x21c1180  stock definition
    bool IsZoneOfControl() const;
    // XP2 declaration 0x2273b40
    void SetIsZoneOfControl(bool zoneOfControl);
    // XP2 declaration 0x2166960
    const GameCore::Definition::UnitAiInfoReferenceCollection & GetAiInfoCollection() const;
    // XP2 declaration 0x2323b40
    void SetAiInfoCollection(GameCore::Definition::UnitAiInfoReferenceCollection && aiInfoCollection);
    // XP2 declaration 0x21d55e0
    const GameCore::Definition::UnitUpgradeReferenceCollection & GetBaseUnitCollection() const;
    // XP2 declaration 0x2323ec0
    void SetBaseUnitCollection(GameCore::Definition::UnitUpgradeReferenceCollection && baseUnitCollection);
    // No separate body
    const GameCore::Definition::BonusMinorStartingUnitReferenceCollection & GetBonusMinorStartingUnitCollection() const;
    // XP2 declaration 0x2323f80
    void SetBonusMinorStartingUnitCollection(GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection);
    // XP2 declaration 0x21d65b0  stock definition
    const GameCore::Definition::UnitCaptureReferenceCollection & GetCaptureCollection() const;
    // XP2 declaration 0x2324270
    void SetCaptureCollection(GameCore::Definition::UnitCaptureReferenceCollection && captureCollection);
    // No separate body
    const GameCore::Definition::MajorStartingUnitReferenceCollection & GetMajorStartingUnitCollection() const;
    // XP2 declaration 0x2324330
    void SetMajorStartingUnitCollection(GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection);
    // XP2 declaration 0x2bf54b0  stock definition
    const GameCore::Definition::Civic * GetMandatoryObsoleteCivicReference() const;
    // XP2 declaration 0x2324360
    void SetMandatoryObsoleteCivicReference(const GameCore::Definition::Civic * mandatoryObsoleteCivicReference);
    // XP2 declaration 0x2bf54a0  stock definition
    const GameCore::Definition::Technology * GetMandatoryObsoleteTechReference() const;
    // XP2 declaration 0x2324390
    void SetMandatoryObsoleteTechReference(const GameCore::Definition::Technology * mandatoryObsoleteTechReference);
    // XP2 declaration 0x2bf54d0  stock definition
    const GameCore::Definition::Civic * GetObsoleteCivicReference() const;
    // XP2 declaration 0x23243c0
    void SetObsoleteCivicReference(const GameCore::Definition::Civic * obsoleteCivicReference);
    // XP2 declaration 0x2bf54c0  stock definition
    const GameCore::Definition::Technology * GetObsoleteTechReference() const;
    // XP2 declaration 0x23243f0
    void SetObsoleteTechReference(const GameCore::Definition::Technology * obsoleteTechReference);
    // XP2 declaration 0x1fe26a0  stock definition
    const GameCore::Definition::BuildingReferenceCollection & GetPrereqBuildingCollection() const;
    // XP2 declaration 0x2324420
    void SetPrereqBuildingCollection(GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection);
    // XP2 declaration 0x1fe2690  stock definition
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2324450
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x21d63c0  stock definition
    const GameCore::Definition::District * GetPrereqDistrictReference() const;
    // XP2 declaration 0x2324480
    void SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference);
    // XP2 declaration 0x1fe2680  stock definition
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x23244b0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x20a1110  stock definition
    const GameCore::Definition::UnitPromotionClass * GetPromotionClassReference() const;
    // XP2 declaration 0x23244e0
    void SetPromotionClassReference(const GameCore::Definition::UnitPromotionClass * promotionClassReference);
    // XP2 declaration 0x1fe4c90
    const GameCore::Definition::PseudoYield * GetPseudoYieldReference() const;
    // XP2 declaration 0x2324510
    void SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference);
    // XP2 declaration 0x26aeb50  stock definition
    const GameCore::Definition::UnitReplaceReferenceCollection & GetReplacedByCollection() const;
    // XP2 declaration 0x2324800
    void SetReplacedByCollection(GameCore::Definition::UnitReplaceReferenceCollection && replacedByCollection);
    // XP2 declaration 0x294d1e0  stock definition
    const GameCore::Definition::UnitReplaceReferenceCollection & GetReplacesCollection() const;
    // XP2 declaration 0x23248c0
    void SetReplacesCollection(GameCore::Definition::UnitReplaceReferenceCollection && replacesCollection);
    // XP2 declaration 0x21c11a0  stock definition
    const GameCore::Definition::Resource * GetStrategicResourceReference() const;
    // XP2 declaration 0x23248f0
    void SetStrategicResourceReference(const GameCore::Definition::Resource * strategicResourceReference);
    // XP2 declaration 0x21c1190  stock definition
    const GameCore::Definition::Trait * GetTraitReference() const;
    // XP2 declaration 0x2324920
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x285fa20  stock definition
    const GameCore::Definition::UnitUpgradeReferenceCollection & GetUpgradeUnitCollection() const;
    // XP2 declaration 0x2324950
    void SetUpgradeUnitCollection(GameCore::Definition::UnitUpgradeReferenceCollection && upgradeUnitCollection);
    // No separate body
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2324980
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231eca0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
private:
    int32 m_DatabaseRowId;  // offset 0x10
    uint32 m_PurchaseYieldHash;  // offset 0x2c
    int32 m_BaseMoves;  // offset 0x38
    int32 m_BuildCharges;  // offset 0x44
    int32 m_InitialLevel;  // offset 0x58
    GameCore::Optional<int> m_PopulationCost;  // offset 0x80
    GameCore::Optional<int> m_PrereqPopulation;  // offset 0x88
    String::Basic m_CostProgressionModel;  // offset 0x90
    String::Basic m_Domain;  // offset 0x98
    String::Basic m_FormationClass;  // offset 0xa0
    String::Basic m_Name;  // offset 0xa8
    String::Basic m_UnitType;  // offset 0xb0
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_AdvisorType;  // offset 0xb8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Description;  // offset 0xc8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_Flavor;  // offset 0xd8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_LeaderType;  // offset 0xe8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MandatoryObsoleteCivic;  // offset 0xf8
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_MandatoryObsoleteTech;  // offset 0x108
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ObsoleteCivic;  // offset 0x118
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_ObsoleteTech;  // offset 0x128
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqCivic;  // offset 0x138
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqDistrict;  // offset 0x148
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PrereqTech;  // offset 0x158
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PromotionClass;  // offset 0x168
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PseudoYieldType;  // offset 0x178
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_PurchaseYield;  // offset 0x188
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_StrategicResource;  // offset 0x198
    GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> > m_TraitType;  // offset 0x1a8
    bool m_AllowBarbarians : 1;  // offset 0x1b8
    bool m_CanCapture : 1;  // offset 0x1b8
    bool m_CanEarnExperience : 1;  // offset 0x1b8
    bool m_CanRetreatWhenCaptured : 1;  // offset 0x1b8
    bool m_CanTargetAir : 1;  // offset 0x1b8
    bool m_CanTrain : 1;  // offset 0x1b8
    bool m_EnabledByReligion : 1;  // offset 0x1b8
    bool m_EvangelizeBelief : 1;  // offset 0x1b8
    bool m_ExtractsArtifacts : 1;  // offset 0x1b9
    bool m_FoundCity : 1;  // offset 0x1b9
    bool m_FoundReligion : 1;  // offset 0x1b9
    bool m_IgnoreMoves : 1;  // offset 0x1b9
    bool m_ImmediatelyName : 1;  // offset 0x1b9
    bool m_LaunchInquisition : 1;  // offset 0x1b9
    bool m_MakeTradeRoute : 1;  // offset 0x1b9
    bool m_MustPurchase : 1;  // offset 0x1b9
    bool m_RequiresInquisition : 1;  // offset 0x1ba
    bool m_Spy : 1;  // offset 0x1ba
    bool m_Stackable : 1;  // offset 0x1ba
    bool m_TeamVisibility : 1;  // offset 0x1ba
    bool m_TrackReligion : 1;  // offset 0x1ba
    bool m_UseMaxMeleeTrainedStrength : 1;  // offset 0x1ba
    bool m_WMDCapable : 1;  // offset 0x1ba
    bool m_ZoneOfControl : 1;  // offset 0x1ba
    GameCore::Definition::UnitAiInfoReferenceCollection m_AiInfoCollection;  // offset 0x1c0
    GameCore::Definition::UnitUpgradeReferenceCollection m_BaseUnitCollection;  // offset 0x1d8
    GameCore::Definition::BonusMinorStartingUnitReferenceCollection m_BonusMinorStartingUnitCollection;  // offset 0x1f0
    GameCore::Definition::UnitCaptureReferenceCollection m_CaptureCollection;  // offset 0x208
    GameCore::Definition::MajorStartingUnitReferenceCollection m_MajorStartingUnitCollection;  // offset 0x220
    const GameCore::Definition::Civic * m_MandatoryObsoleteCivicReference;  // offset 0x238
    const GameCore::Definition::Technology * m_MandatoryObsoleteTechReference;  // offset 0x240
    const GameCore::Definition::Civic * m_ObsoleteCivicReference;  // offset 0x248
    const GameCore::Definition::Technology * m_ObsoleteTechReference;  // offset 0x250
    GameCore::Definition::BuildingReferenceCollection m_PrereqBuildingCollection;  // offset 0x258
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // offset 0x270
    const GameCore::Definition::District * m_PrereqDistrictReference;  // offset 0x278
    const GameCore::Definition::Technology * m_PrereqTechReference;  // offset 0x280
    const GameCore::Definition::UnitPromotionClass * m_PromotionClassReference;  // offset 0x288
    const GameCore::Definition::PseudoYield * m_PseudoYieldReference;  // offset 0x290
    GameCore::Definition::UnitReplaceReferenceCollection m_ReplacedByCollection;  // offset 0x298
    GameCore::Definition::UnitReplaceReferenceCollection m_ReplacesCollection;  // offset 0x2b0
    const GameCore::Definition::Resource * m_StrategicResourceReference;  // offset 0x2c8
    const GameCore::Definition::Trait * m_TraitReference;  // offset 0x2d0
    GameCore::Definition::UnitUpgradeReferenceCollection m_UpgradeUnitCollection;  // offset 0x2d8
    const GameCore::Definition::Yield * m_YieldReference;  // offset 0x2f0
#endif // XP2 scaffold
};
}
