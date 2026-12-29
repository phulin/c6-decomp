#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Civic; }
namespace GameCore::Definition { class District; }
namespace GameCore::Definition { class PseudoYield; }
namespace GameCore::Definition { class Resource; }
namespace GameCore::Definition { class Technology; }
namespace GameCore::Definition { class Trait; }
namespace GameCore::Definition { class UnitPromotionClass; }
namespace GameCore::Definition { class Yield; }

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"

#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::Definition {

class Unit final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_CostProgressionModelHash;
    uint32 m_DomainHash;
    uint32 m_FormationClassHash;
    uint32 m_UnitTypeHash;
    uint32 m_PromotionClassHash;
    uint32 m_PurchaseYieldHash;
    int32 m_AirSlots;
    int32 m_AntiAirCombat;
    int32 m_BaseMoves;
    int32 m_BaseSightRange;
    int32 m_Bombard;
    int32 m_BuildCharges;
    int32 m_Combat;
    int32 m_Cost;
    int32 m_CostProgressionParam1;
    int32 m_DisasterCharges;
    int32 m_InitialLevel;
    int32 m_Maintenance;
    int32 m_NumRandomChoices;
    int32 m_ParkCharges;
    int32 m_Range;
    int32 m_RangedCombat;
    int32 m_ReligionEvictPercent;
    int32 m_ReligiousHealCharges;
    int32 m_ReligiousStrength;
    int32 m_SpreadCharges;
    GameCore::Optional<int> m_PopulationCost;
    GameCore::Optional<int> m_PrereqPopulation;
    ::String::Basic m_CostProgressionModel;
    ::String::Basic m_Domain;
    ::String::Basic m_FormationClass;
    ::String::Basic m_Name;
    ::String::Basic m_UnitType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_AdvisorType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Description;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_Flavor;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_LeaderType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MandatoryObsoleteCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_MandatoryObsoleteTech;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ObsoleteCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_ObsoleteTech;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqCivic;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqDistrict;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PrereqTech;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PromotionClass;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PseudoYieldType;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_PurchaseYield;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_StrategicResource;
    GameCore::Optional<::String::BasicT<::Platform::StaticHeapAllocator<5, 0>, ::String::ASCII> > m_TraitType;
    bool m_AllowBarbarians : 1;
    bool m_CanCapture : 1;
    bool m_CanEarnExperience : 1;
    bool m_CanRetreatWhenCaptured : 1;
    bool m_CanTargetAir : 1;
    bool m_CanTrain : 1;
    bool m_EnabledByReligion : 1;
    bool m_EvangelizeBelief : 1;
    bool m_ExtractsArtifacts : 1;
    bool m_FoundCity : 1;
    bool m_FoundReligion : 1;
    bool m_IgnoreMoves : 1;
    bool m_ImmediatelyName : 1;
    bool m_LaunchInquisition : 1;
    bool m_MakeTradeRoute : 1;
    bool m_MustPurchase : 1;
    bool m_RequiresInquisition : 1;
    bool m_Spy : 1;
    bool m_Stackable : 1;
    bool m_TeamVisibility : 1;
    bool m_TrackReligion : 1;
    bool m_UseMaxMeleeTrainedStrength : 1;
    bool m_WMDCapable : 1;
    bool m_ZoneOfControl : 1;
    GameCore::Definition::UnitAiInfoReferenceCollection m_AiInfoCollection;
    GameCore::Definition::UnitUpgradeReferenceCollection m_BaseUnitCollection;
    GameCore::Definition::BonusMinorStartingUnitReferenceCollection m_BonusMinorStartingUnitCollection;
    GameCore::Definition::UnitCaptureReferenceCollection m_CaptureCollection;
    GameCore::Definition::MajorStartingUnitReferenceCollection m_MajorStartingUnitCollection;
    const GameCore::Definition::Civic * m_MandatoryObsoleteCivicReference;
    const GameCore::Definition::Technology * m_MandatoryObsoleteTechReference;
    const GameCore::Definition::Civic * m_ObsoleteCivicReference;
    const GameCore::Definition::Technology * m_ObsoleteTechReference;
    GameCore::Definition::BuildingReferenceCollection m_PrereqBuildingCollection;
    const GameCore::Definition::Civic * m_PrereqCivicReference;
    const GameCore::Definition::District * m_PrereqDistrictReference;
    const GameCore::Definition::Technology * m_PrereqTechReference;
    const GameCore::Definition::UnitPromotionClass * m_PromotionClassReference;
    const GameCore::Definition::PseudoYield * m_PseudoYieldReference;
    GameCore::Definition::UnitReplaceReferenceCollection m_ReplacedByCollection;
    GameCore::Definition::UnitReplaceReferenceCollection m_ReplacesCollection;
    const GameCore::Definition::Resource * m_StrategicResourceReference;
    const GameCore::Definition::Trait * m_TraitReference;
    GameCore::Definition::UnitUpgradeReferenceCollection m_UpgradeUnitCollection;
    const GameCore::Definition::Yield * m_YieldReference;
public:
    // XP2 declaration 0x2273330
    Unit() = default;
    // XP2 declaration 0x22811d0
    // XP2 declaration 0x2281360
    Unit(const GameCore::Definition::Unit &);
    Unit(GameCore::Definition::Unit &&);
    GameCore::Definition::Unit & operator=(const GameCore::Definition::Unit &);
    GameCore::Definition::Unit & operator=(GameCore::Definition::Unit &&);
    // XP2 declaration 0x2114a70
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22736f0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x1fcccb0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230f6e0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x1fe52c0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x20e2c00
    const char * GetTypeName() const;
    const char * GetAdvisorType() const;
    // XP2 declaration 0x221af40
    void SetAdvisorType(const char * advisorType);
    // XP2 declaration 0x2c2c580
    int32 GetAirSlots() const;
    // XP2 declaration 0x2273700
    void SetAirSlots(int32 airSlots);
    // XP2 declaration 0x2bab600
    bool IsAllowBarbarians() const;
    // XP2 declaration 0x2273710
    void SetIsAllowBarbarians(bool allowBarbarians);
    // XP2 declaration 0x21c1010
    int32 GetAntiAirCombat() const;
    // XP2 declaration 0x2273730
    void SetAntiAirCombat(int32 antiAirCombat);
    // XP2 declaration 0x20df1d0
    int32 GetBaseMoves() const;
    // XP2 declaration 0x2273740
    void SetBaseMoves(int32 baseMoves);
    // XP2 declaration 0x2c2c110
    int32 GetBaseSightRange() const;
    // XP2 declaration 0x2273750
    void SetBaseSightRange(int32 baseSightRange);
    // XP2 declaration 0x1fe4c30
    int32 GetBombard() const;
    // XP2 declaration 0x2273760
    void SetBombard(int32 bombard);
    // XP2 declaration 0x1fe5280
    int32 GetBuildCharges() const;
    // XP2 declaration 0x2273770
    void SetBuildCharges(int32 buildCharges);
    // XP2 declaration 0x293eb10
    bool IsCanCapture() const;
    // XP2 declaration 0x2273780
    void SetIsCanCapture(bool canCapture);
    // XP2 declaration 0x2c19270
    bool IsCanEarnExperience() const { return m_CanEarnExperience; }
    // XP2 declaration 0x22737a0
    void SetIsCanEarnExperience(bool canEarnExperience);
    // XP2 declaration 0x28e1420
    bool IsCanRetreatWhenCaptured() const;
    // XP2 declaration 0x22737c0
    void SetIsCanRetreatWhenCaptured(bool canRetreatWhenCaptured);
    // XP2 declaration 0x2be2470
    bool IsCanTargetAir() const;
    // XP2 declaration 0x22737e0
    void SetIsCanTargetAir(bool canTargetAir);
    // XP2 declaration 0x2bab5e0
    bool IsCanTrain() const;
    // XP2 declaration 0x2273800
    void SetIsCanTrain(bool canTrain);
    // XP2 declaration 0x1fe4c20
    int32 GetCombat() const;
    // XP2 declaration 0x2273820
    void SetCombat(int32 combat);
    // XP2 declaration 0x20037d0
    int32 GetCost() const;
    // XP2 declaration 0x2273830
    void SetCost(int32 cost);
    const char * GetCostProgressionModel() const;
    // XP2 declaration 0x2baaa30
    uint32 GetCostProgressionModelHash() const;
    // XP2 declaration 0x221afb0
    void SetCostProgressionModel(const char * costProgressionModel);
    // XP2 declaration 0x2baaa40
    int32 GetCostProgressionParam1() const;
    // XP2 declaration 0x2273840
    void SetCostProgressionParam1(int32 costProgressionParam1);
    const char * GetDescription() const;
    // XP2 declaration 0x221aff0
    void SetDescription(const char * description);
    // XP2 declaration 0x2c2c120
    int32 GetDisasterCharges() const;
    // XP2 declaration 0x2273850
    void SetDisasterCharges(int32 disasterCharges);
    // XP2 declaration 0x1fcd140
    const char * GetDomain() const;
    // XP2 declaration 0x1fe5870
    uint32 GetDomainHash() const;
    // XP2 declaration 0x221b060
    void SetDomain(const char * domain);
    // XP2 declaration 0x285fa40
    bool IsEnabledByReligion() const;
    // XP2 declaration 0x2273860
    void SetIsEnabledByReligion(bool enabledByReligion);
    // XP2 declaration 0x213cce0
    bool IsEvangelizeBelief() const;
    // XP2 declaration 0x2273880
    void SetIsEvangelizeBelief(bool evangelizeBelief);
    // XP2 declaration 0x206dff0
    bool IsExtractsArtifacts() const;
    // XP2 declaration 0x22738a0
    void SetIsExtractsArtifacts(bool extractsArtifacts);
    const char * GetFlavor() const;
    // XP2 declaration 0x221b0a0
    void SetFlavor(const char * flavor);
    // XP2 declaration 0x241ff50
    const char * GetFormationClass() const;
    // XP2 declaration 0x2429d80
    uint32 GetFormationClassHash() const;
    // XP2 declaration 0x221b110
    void SetFormationClass(const char * formationClass);
    // XP2 declaration 0x1fe5270
    bool IsFoundCity() const;
    // XP2 declaration 0x22738c0
    void SetIsFoundCity(bool foundCity);
    // XP2 declaration 0x29d3d70
    bool IsFoundReligion() const;
    // XP2 declaration 0x22738e0
    void SetIsFoundReligion(bool foundReligion);
    bool IsIgnoreMoves() const;
    // XP2 declaration 0x2273900
    void SetIsIgnoreMoves(bool ignoreMoves);
    // XP2 declaration 0x2d8ce50
    bool IsImmediatelyName() const;
    // XP2 declaration 0x2273920
    void SetIsImmediatelyName(bool immediatelyName);
    // XP2 declaration 0x2c2c130
    int32 GetInitialLevel() const;
    // XP2 declaration 0x2273940
    void SetInitialLevel(int32 initialLevel);
    // XP2 declaration 0x26d76c0
    bool IsLaunchInquisition() const;
    // XP2 declaration 0x2273950
    void SetIsLaunchInquisition(bool launchInquisition);
    const char * GetLeaderType() const;
    // XP2 declaration 0x221b150
    void SetLeaderType(const char * leaderType);
    // XP2 declaration 0x20a8e30
    int32 GetMaintenance() const;
    // XP2 declaration 0x2273970
    void SetMaintenance(int32 maintenance);
    // XP2 declaration 0x200ddf0
    bool IsMakeTradeRoute() const;
    // XP2 declaration 0x2273980
    void SetIsMakeTradeRoute(bool makeTradeRoute);
    const char * GetMandatoryObsoleteCivic() const;
    // XP2 declaration 0x221b1c0
    void SetMandatoryObsoleteCivic(const char * mandatoryObsoleteCivic);
    const char * GetMandatoryObsoleteTech() const;
    // XP2 declaration 0x221b230
    void SetMandatoryObsoleteTech(const char * mandatoryObsoleteTech);
    // XP2 declaration 0x1fe2730
    bool IsMustPurchase() const;
    // XP2 declaration 0x22739a0
    void SetIsMustPurchase(bool mustPurchase);
    // XP2 declaration 0x21e3aa0
    const char * GetName() const;
    // XP2 declaration 0x221b2a0
    void SetName(const char * name);
    // XP2 declaration 0x2baa480
    int32 GetNumRandomChoices() const { return m_NumRandomChoices; }
    // XP2 declaration 0x22739c0
    void SetNumRandomChoices(int32 numRandomChoices);
    const char * GetObsoleteCivic() const;
    // XP2 declaration 0x221b2c0
    void SetObsoleteCivic(const char * obsoleteCivic);
    const char * GetObsoleteTech() const;
    // XP2 declaration 0x221b330
    void SetObsoleteTech(const char * obsoleteTech);
    // XP2 declaration 0x203b6f0
    int32 GetParkCharges() const;
    // XP2 declaration 0x22739d0
    void SetParkCharges(int32 parkCharges);
    // XP2 declaration 0x281db00
    GameCore::Optional<int> GetPopulationCost() const;
    // XP2 declaration 0x22739e0
    void SetPopulationCost(const GameCore::Optional<int> & populationCost);
    // XP2 declaration 0x2a811f0
    const char * GetPrereqCivic() const;
    // XP2 declaration 0x221b3a0
    void SetPrereqCivic(const char * prereqCivic);
    const char * GetPrereqDistrict() const;
    // XP2 declaration 0x221b410
    void SetPrereqDistrict(const char * prereqDistrict);
    // XP2 declaration 0x285fa90
    GameCore::Optional<int> GetPrereqPopulation() const;
    // XP2 declaration 0x22739f0
    void SetPrereqPopulation(const GameCore::Optional<int> & prereqPopulation);
    // XP2 declaration 0x2b8e7d0
    const char * GetPrereqTech() const;
    // XP2 declaration 0x221b480
    void SetPrereqTech(const char * prereqTech);
    // XP2 declaration 0x1fe5290
    const char * GetPromotionClass() const;
    // XP2 declaration 0x242d1e0
    uint32 GetPromotionClassHash() const;
    // XP2 declaration 0x221b4f0
    void SetPromotionClass(const char * promotionClass);
    const char * GetPseudoYieldType() const;
    // XP2 declaration 0x221b570
    void SetPseudoYieldType(const char * pseudoYieldType);
    const char * GetPurchaseYield() const;
    // XP2 declaration 0x200dd30
    uint32 GetPurchaseYieldHash() const;
    // XP2 declaration 0x221b5e0
    void SetPurchaseYield(const char * purchaseYield);
    // XP2 declaration 0x21c1000
    int32 GetRange() const;
    // XP2 declaration 0x2273a00
    void SetRange(int32 range);
    // XP2 declaration 0x1fe56b0
    int32 GetRangedCombat() const;
    // XP2 declaration 0x2273a10
    void SetRangedCombat(int32 rangedCombat);
    // XP2 declaration 0x21d6420
    int32 GetReligionEvictPercent() const;
    // XP2 declaration 0x2273a20
    void SetReligionEvictPercent(int32 religionEvictPercent);
    // XP2 declaration 0x21d63f0
    int32 GetReligiousHealCharges() const;
    // XP2 declaration 0x2273a30
    void SetReligiousHealCharges(int32 religiousHealCharges);
    // XP2 declaration 0x2179f40
    int32 GetReligiousStrength() const;
    // XP2 declaration 0x2273a40
    void SetReligiousStrength(int32 religiousStrength);
    // XP2 declaration 0x21d6400
    bool IsRequiresInquisition() const;
    // XP2 declaration 0x2273a50
    void SetIsRequiresInquisition(bool requiresInquisition);
    // XP2 declaration 0x21d63e0
    int32 GetSpreadCharges() const;
    // XP2 declaration 0x2273a70
    void SetSpreadCharges(int32 spreadCharges);
    // XP2 declaration 0x20b4490
    bool IsSpy() const;
    // XP2 declaration 0x2273a80
    void SetIsSpy(bool spy);
    // XP2 declaration 0x2889800
    bool IsStackable() const;
    // XP2 declaration 0x2273aa0
    void SetIsStackable(bool stackable);
    // XP2 declaration 0x285f7f0
    const char * GetStrategicResource() const;
    // XP2 declaration 0x221b660
    void SetStrategicResource(const char * strategicResource);
    // XP2 declaration 0x27f5320
    bool IsTeamVisibility() const;
    // XP2 declaration 0x2273ac0
    void SetIsTeamVisibility(bool teamVisibility);
    // XP2 declaration 0x2889820
    bool IsTrackReligion() const;
    // XP2 declaration 0x2273ae0
    void SetIsTrackReligion(bool trackReligion);
    // XP2 declaration 0x29c75d0
    const char * GetTraitType() const;
    // XP2 declaration 0x221b6d0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x1fe4b00
    const char * GetUnitType() const;
    // XP2 declaration 0x1fe5a70
    uint32 GetUnitTypeHash() const;
    // XP2 declaration 0x221b740
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x21a3b60
    bool IsUseMaxMeleeTrainedStrength() const;
    // XP2 declaration 0x2273b00
    void SetIsUseMaxMeleeTrainedStrength(bool useMaxMeleeTrainedStrength);
    // XP2 declaration 0x21d64f0
    bool IsWMDCapable() const;
    // XP2 declaration 0x2273b20
    void SetIsWMDCapable(bool wMDCapable);
    // XP2 declaration 0x21c1180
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
    const GameCore::Definition::BonusMinorStartingUnitReferenceCollection & GetBonusMinorStartingUnitCollection() const;
    // XP2 declaration 0x2323f80
    void SetBonusMinorStartingUnitCollection(GameCore::Definition::BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection);
    // XP2 declaration 0x21d65b0
    const GameCore::Definition::UnitCaptureReferenceCollection & GetCaptureCollection() const;
    // XP2 declaration 0x2324270
    void SetCaptureCollection(GameCore::Definition::UnitCaptureReferenceCollection && captureCollection);
    const GameCore::Definition::MajorStartingUnitReferenceCollection & GetMajorStartingUnitCollection() const;
    // XP2 declaration 0x2324330
    void SetMajorStartingUnitCollection(GameCore::Definition::MajorStartingUnitReferenceCollection && majorStartingUnitCollection);
    // XP2 declaration 0x2bf54b0
    const GameCore::Definition::Civic * GetMandatoryObsoleteCivicReference() const;
    // XP2 declaration 0x2324360
    void SetMandatoryObsoleteCivicReference(const GameCore::Definition::Civic * mandatoryObsoleteCivicReference);
    // XP2 declaration 0x2bf54a0
    const GameCore::Definition::Technology * GetMandatoryObsoleteTechReference() const;
    // XP2 declaration 0x2324390
    void SetMandatoryObsoleteTechReference(const GameCore::Definition::Technology * mandatoryObsoleteTechReference);
    // XP2 declaration 0x2bf54d0
    const GameCore::Definition::Civic * GetObsoleteCivicReference() const;
    // XP2 declaration 0x23243c0
    void SetObsoleteCivicReference(const GameCore::Definition::Civic * obsoleteCivicReference);
    // XP2 declaration 0x2bf54c0
    const GameCore::Definition::Technology * GetObsoleteTechReference() const;
    // XP2 declaration 0x23243f0
    void SetObsoleteTechReference(const GameCore::Definition::Technology * obsoleteTechReference);
    // XP2 declaration 0x1fe26a0
    const GameCore::Definition::BuildingReferenceCollection & GetPrereqBuildingCollection() const;
    // XP2 declaration 0x2324420
    void SetPrereqBuildingCollection(GameCore::Definition::BuildingReferenceCollection && prereqBuildingCollection);
    // XP2 declaration 0x1fe2690
    const GameCore::Definition::Civic * GetPrereqCivicReference() const;
    // XP2 declaration 0x2324450
    void SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference);
    // XP2 declaration 0x21d63c0
    const GameCore::Definition::District * GetPrereqDistrictReference() const;
    // XP2 declaration 0x2324480
    void SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference);
    // XP2 declaration 0x1fe2680
    const GameCore::Definition::Technology * GetPrereqTechReference() const;
    // XP2 declaration 0x23244b0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // XP2 declaration 0x20a1110
    const GameCore::Definition::UnitPromotionClass * GetPromotionClassReference() const;
    // XP2 declaration 0x23244e0
    void SetPromotionClassReference(const GameCore::Definition::UnitPromotionClass * promotionClassReference);
    // XP2 declaration 0x1fe4c90
    const GameCore::Definition::PseudoYield * GetPseudoYieldReference() const;
    // XP2 declaration 0x2324510
    void SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference);
    // XP2 declaration 0x26aeb50
    const GameCore::Definition::UnitReplaceReferenceCollection & GetReplacedByCollection() const;
    // XP2 declaration 0x2324800
    void SetReplacedByCollection(GameCore::Definition::UnitReplaceReferenceCollection && replacedByCollection);
    // XP2 declaration 0x294d1e0
    const GameCore::Definition::UnitReplaceReferenceCollection & GetReplacesCollection() const;
    // XP2 declaration 0x23248c0
    void SetReplacesCollection(GameCore::Definition::UnitReplaceReferenceCollection && replacesCollection);
    // XP2 declaration 0x21c11a0
    const GameCore::Definition::Resource * GetStrategicResourceReference() const;
    // XP2 declaration 0x23248f0
    void SetStrategicResourceReference(const GameCore::Definition::Resource * strategicResourceReference);
    // XP2 declaration 0x21c1190
    const GameCore::Definition::Trait * GetTraitReference() const;
    // XP2 declaration 0x2324920
    void SetTraitReference(const GameCore::Definition::Trait * traitReference);
    // XP2 declaration 0x285fa20
    const GameCore::Definition::UnitUpgradeReferenceCollection & GetUpgradeUnitCollection() const;
    // XP2 declaration 0x2324950
    void SetUpgradeUnitCollection(GameCore::Definition::UnitUpgradeReferenceCollection && upgradeUnitCollection);
    const GameCore::Definition::Yield * GetYieldReference() const;
    // XP2 declaration 0x2324980
    void SetYieldReference(const GameCore::Definition::Yield * yieldReference);
    // XP2 declaration 0x231eca0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Unit; }

namespace GameCore::Definition {

class UnitCollectionBuilder {
public:
    // XP2 declaration 0x221b780
    static GameCore::Definition::Unit * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c180
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c190
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x1fe5870
inline uint32 Unit::GetDomainHash() const {
    return m_DomainHash;
}

// Linux XP2 RVA 0x1fe2730
inline bool Unit::IsMustPurchase() const { return m_MustPurchase; }

// Linux XP2 RVA 0x21c11a0
inline const GameCore::Definition::Resource * Unit::GetStrategicResourceReference() const { return m_StrategicResourceReference; }

// Linux XP2 RVA 0x1fcccb0
inline uint32 Unit::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x1fe4c20
inline int32 Unit::GetCombat() const {
    return m_Combat;
}

// Linux XP2 RVA 0x1fe4c30
inline int32 Unit::GetBombard() const {
    return m_Bombard;
}

// Linux XP2 RVA 0x1fe52c0
inline uint32 Unit::GetTypeHash() const {
    return m_UnitTypeHash;
}

// Linux XP2 RVA 0x1fe56b0
inline int32 Unit::GetRangedCombat() const {
    return m_RangedCombat;
}

// Linux XP2 RVA 0x20df1d0
inline int32 Unit::GetBaseMoves() const {
    return m_BaseMoves;
}

// Linux XP2 RVA 0x1fe2680
inline const GameCore::Definition::Technology * Unit::GetPrereqTechReference() const {
    return m_PrereqTechReference;
}

// Linux XP2 RVA 0x242d1e0
inline uint32 Unit::GetPromotionClassHash() const {
    return m_PromotionClassHash;
}

// Linux XP2 RVA 0x29d3d70
inline bool Unit::IsFoundReligion() const {
    return m_FoundReligion;
}

// Linux XP2 RVA 0x20b4490
inline bool Unit::IsSpy() const {
    return m_Spy;
}

// Linux XP2 RVA 0x200ddf0
inline bool Unit::IsMakeTradeRoute() const {
    return m_MakeTradeRoute;
}

// Linux XP2 RVA 0x203b6f0
inline int32 Unit::GetParkCharges() const {
    return m_ParkCharges;
}

} // namespace GameCore::Definition

// Linux XP2 RVA 0x21a3b60
inline bool GameCore::Definition::Unit::IsUseMaxMeleeTrainedStrength() const {
    return m_UseMaxMeleeTrainedStrength;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x20a1110
inline const GameCore::Definition::UnitPromotionClass * Unit::GetPromotionClassReference() const { return m_PromotionClassReference; }

// Linux XP2 RVA 0x1fe4c90
inline const GameCore::Definition::PseudoYield * Unit::GetPseudoYieldReference() const { return m_PseudoYieldReference; }

// Linux XP2 RVA 0x1fe5a70
inline uint32 Unit::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}

// Linux XP2 RVA 0x20a8e30
inline int32 Unit::GetMaintenance() const {
    return m_Maintenance;
}

} // namespace GameCore::Definition

#include "CivTech/Libs/Database/include/Database_Interfaces.h"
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

namespace GameCore::Definition {

// Linux XP2 RVA 0x21c1000
inline int32 Unit::GetRange() const {
    return m_Range;
}

// Linux XP2 RVA 0x21c1010
inline int32 Unit::GetAntiAirCombat() const {
    return m_AntiAirCombat;
}

} // namespace GameCore::Definition

// Linux XP2 RVA 0x213cce0
inline bool GameCore::Definition::Unit::IsEvangelizeBelief() const {
    return m_EvangelizeBelief;
}

// Linux XP2 RVA 0x1fe5270
inline bool GameCore::Definition::Unit::IsFoundCity() const {
    return m_FoundCity;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21c1180
inline bool Unit::IsZoneOfControl() const { return m_ZoneOfControl; }

// Linux XP2 RVA 0x21c1190
inline const GameCore::Definition::Trait * Unit::GetTraitReference() const { return m_TraitReference; }

// Linux XP2 RVA 0x2166960
inline const UnitAiInfoReferenceCollection & Unit::GetAiInfoCollection() const {
    return m_AiInfoCollection;
}

// Linux XP2 RVA 0x1fe2690
inline const Civic * Unit::GetPrereqCivicReference() const {
    return m_PrereqCivicReference;
}

// Linux XP2 RVA 0x29c75d0
inline const char * Unit::GetTraitType() const {
    return m_TraitType.IsValid() ? m_TraitType.Get().c_str() : nullptr;
}

} // namespace GameCore::Definition

namespace Database { class IDatabaseConnection1; }

namespace GameCore::Definition {

// XP2 declaration 0x2211e30
void ResolveReferences_UnitAiInfoCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::UnitAiInfoCollection & unitAiInfoDefinitions);
// XP2 declaration 0x2211e40
void ResolveReferences_UnitBaseUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::UnitUpgradeCollection & unitUpgradeDefinitions);
// XP2 declaration 0x2211e50
void ResolveReferences_UnitBonusMinorStartingUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::BonusMinorStartingUnitCollection & bonusMinorStartingUnitDefinitions);
// XP2 declaration 0x2211e60
void ResolveReferences_UnitCaptureCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::UnitCaptureCollection & unitCaptureDefinitions);
// XP2 declaration 0x2211e70
void ResolveReferences_UnitMajorStartingUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::MajorStartingUnitCollection & majorStartingUnitDefinitions);
// XP2 declaration 0x2211e80
void ResolveReferences_UnitMandatoryObsoleteCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x2211e90
void ResolveReferences_UnitMandatoryObsoleteTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x2211ea0
void ResolveReferences_UnitObsoleteCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x2211eb0
void ResolveReferences_UnitObsoleteTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x2211ec0
void ResolveReferences_UnitPrereqBuildingCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::BuildingCollection & buildingDefinitions);
// XP2 declaration 0x2211ed0
void ResolveReferences_UnitPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::CivicCollection & civicDefinitions);
// XP2 declaration 0x2211ee0
void ResolveReferences_UnitPrereqDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::DistrictCollection & districtDefinitions);
// XP2 declaration 0x2211ef0
void ResolveReferences_UnitPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::TechnologyCollection & technologyDefinitions);
// XP2 declaration 0x2211f00
void ResolveReferences_UnitPromotionClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::UnitPromotionClassCollection & unitPromotionClassDefinitions);
// XP2 declaration 0x2211f10
void ResolveReferences_UnitPseudoYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::PseudoYieldCollection & pseudoYieldDefinitions);
// XP2 declaration 0x2211f20
void ResolveReferences_UnitReplacedByCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::UnitReplaceCollection & unitReplaceDefinitions);
// XP2 declaration 0x2211f30
void ResolveReferences_UnitReplacesCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::UnitReplaceCollection & unitReplaceDefinitions);
// XP2 declaration 0x2211f40
void ResolveReferences_UnitStrategicResourceReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::ResourceCollection & resourceDefinitions);
// XP2 declaration 0x2211f50
void ResolveReferences_UnitTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::TraitCollection & traitDefinitions);
// XP2 declaration 0x2211f60
void ResolveReferences_UnitUpgradeUnitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::UnitUpgradeCollection & unitUpgradeDefinitions);
// XP2 declaration 0x2211f70
void ResolveReferences_UnitYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitCollection & unit, const GameCore::Definition::YieldCollection & yieldDefinitions);

} // namespace GameCore::Definition
