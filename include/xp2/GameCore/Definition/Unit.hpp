#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Unit : public GameCore::Definition::IProperties {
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
    Unit();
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
    void SetPopulationCost(const xp2::Type<"GameCore::Optional<int>"> & populationCost);
    // XP2 declaration 0x22739f0
    // DWARF: void SetPrereqPopulation(const GameCore::Optional<int> & prereqPopulation);
    void SetPrereqPopulation(const xp2::Type<"GameCore::Optional<int>"> & prereqPopulation);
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
    virtual ~Unit();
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
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CostProgressionModelHash;  // 0x18
    uint32_t m_DomainHash;  // 0x1c
    uint32_t m_FormationClassHash;  // 0x20
    uint32_t m_UnitTypeHash;  // 0x24
    uint32_t m_PromotionClassHash;  // 0x28
    uint32_t m_PurchaseYieldHash;  // 0x2c
    int32_t m_AirSlots;  // 0x30
    int32_t m_AntiAirCombat;  // 0x34
    int32_t m_BaseMoves;  // 0x38
    int32_t m_BaseSightRange;  // 0x3c
    int32_t m_Bombard;  // 0x40
    int32_t m_BuildCharges;  // 0x44
    int32_t m_Combat;  // 0x48
    int32_t m_Cost;  // 0x4c
    int32_t m_CostProgressionParam1;  // 0x50
    int32_t m_DisasterCharges;  // 0x54
    int32_t m_InitialLevel;  // 0x58
    int32_t m_Maintenance;  // 0x5c
    int32_t m_NumRandomChoices;  // 0x60
    int32_t m_ParkCharges;  // 0x64
    int32_t m_Range;  // 0x68
    int32_t m_RangedCombat;  // 0x6c
    int32_t m_ReligionEvictPercent;  // 0x70
    int32_t m_ReligiousHealCharges;  // 0x74
    int32_t m_ReligiousStrength;  // 0x78
    int32_t m_SpreadCharges;  // 0x7c
    xp2::Type<"GameCore::Optional<int>"> m_PopulationCost;  // 0x80
    xp2::Type<"GameCore::Optional<int>"> m_PrereqPopulation;  // 0x88
    String::Basic m_CostProgressionModel;  // 0x90
    String::Basic m_Domain;  // 0x98
    String::Basic m_FormationClass;  // 0xa0
    String::Basic m_Name;  // 0xa8
    String::Basic m_UnitType;  // 0xb0
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_AdvisorType;  // 0xb8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0xc8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Flavor;  // 0xd8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_LeaderType;  // 0xe8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MandatoryObsoleteCivic;  // 0xf8
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_MandatoryObsoleteTech;  // 0x108
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ObsoleteCivic;  // 0x118
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ObsoleteTech;  // 0x128
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqCivic;  // 0x138
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqDistrict;  // 0x148
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PrereqTech;  // 0x158
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PromotionClass;  // 0x168
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PseudoYieldType;  // 0x178
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_PurchaseYield;  // 0x188
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_StrategicResource;  // 0x198
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_TraitType;  // 0x1a8
    bool m_AllowBarbarians;  // 0x1b8
    bool m_CanCapture;  // 0x1b8
    bool m_CanEarnExperience;  // 0x1b8
    bool m_CanRetreatWhenCaptured;  // 0x1b8
    bool m_CanTargetAir;  // 0x1b8
    bool m_CanTrain;  // 0x1b8
    bool m_EnabledByReligion;  // 0x1b8
    bool m_EvangelizeBelief;  // 0x1b8
    bool m_ExtractsArtifacts;  // 0x1b9
    bool m_FoundCity;  // 0x1b9
    bool m_FoundReligion;  // 0x1b9
    bool m_IgnoreMoves;  // 0x1b9
    bool m_ImmediatelyName;  // 0x1b9
    bool m_LaunchInquisition;  // 0x1b9
    bool m_MakeTradeRoute;  // 0x1b9
    bool m_MustPurchase;  // 0x1b9
    bool m_RequiresInquisition;  // 0x1ba
    bool m_Spy;  // 0x1ba
    bool m_Stackable;  // 0x1ba
    bool m_TeamVisibility;  // 0x1ba
    bool m_TrackReligion;  // 0x1ba
    bool m_UseMaxMeleeTrainedStrength;  // 0x1ba
    bool m_WMDCapable;  // 0x1ba
    bool m_ZoneOfControl;  // 0x1ba
    GameCore::Definition::UnitAiInfoReferenceCollection m_AiInfoCollection;  // 0x1c0
    GameCore::Definition::UnitUpgradeReferenceCollection m_BaseUnitCollection;  // 0x1d8
    GameCore::Definition::BonusMinorStartingUnitReferenceCollection m_BonusMinorStartingUnitCollection;  // 0x1f0
    GameCore::Definition::UnitCaptureReferenceCollection m_CaptureCollection;  // 0x208
    GameCore::Definition::MajorStartingUnitReferenceCollection m_MajorStartingUnitCollection;  // 0x220
    const GameCore::Definition::Civic * m_MandatoryObsoleteCivicReference;  // 0x238
    const GameCore::Definition::Technology * m_MandatoryObsoleteTechReference;  // 0x240
    const GameCore::Definition::Civic * m_ObsoleteCivicReference;  // 0x248
    const GameCore::Definition::Technology * m_ObsoleteTechReference;  // 0x250
    GameCore::Definition::BuildingReferenceCollection m_PrereqBuildingCollection;  // 0x258
    const GameCore::Definition::Civic * m_PrereqCivicReference;  // 0x270
    const GameCore::Definition::District * m_PrereqDistrictReference;  // 0x278
    const GameCore::Definition::Technology * m_PrereqTechReference;  // 0x280
    const GameCore::Definition::UnitPromotionClass * m_PromotionClassReference;  // 0x288
    const GameCore::Definition::PseudoYield * m_PseudoYieldReference;  // 0x290
    GameCore::Definition::UnitReplaceReferenceCollection m_ReplacedByCollection;  // 0x298
    GameCore::Definition::UnitReplaceReferenceCollection m_ReplacesCollection;  // 0x2b0
    const GameCore::Definition::Resource * m_StrategicResourceReference;  // 0x2c8
    const GameCore::Definition::Trait * m_TraitReference;  // 0x2d0
    GameCore::Definition::UnitUpgradeReferenceCollection m_UpgradeUnitCollection;  // 0x2d8
    const GameCore::Definition::Yield * m_YieldReference;  // 0x2f0
};

} // namespace xp2::GameCore::Definition
