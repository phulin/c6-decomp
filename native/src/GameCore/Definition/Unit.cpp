#include "String/BasicT.inl"
#include "GameCore/Definition/DefinitionReferenceCollection.inl"
#include "GameCore/Optional.inl"
#include <utility>
#include "GameCore/Definition/Unit.hpp"
#include "Database/IDatabaseQuery1.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Trait.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definition/Yield.hpp"
#include "GameCore/Utilities/Functions.hpp"

// Linux XP2 RVA 0x1fcccb0
uint32 GameCore::Definition::Unit::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x1fe4c20
int32 GameCore::Definition::Unit::GetCombat() const {
    return m_Combat;
}

// Linux XP2 RVA 0x1fe4c30
int32 GameCore::Definition::Unit::GetBombard() const {
    return m_Bombard;
}

// Linux XP2 RVA 0x1fe5270
bool GameCore::Definition::Unit::IsFoundCity() const {
    return m_FoundCity;
}

// Linux XP2 RVA 0x1fe52c0
uint32 GameCore::Definition::Unit::GetTypeHash() const {
    return m_UnitTypeHash;
}

// Linux XP2 RVA 0x1fe56b0
int32 GameCore::Definition::Unit::GetRangedCombat() const {
    return m_RangedCombat;
}

// Linux XP2 RVA 0x1fe5870
uint32 GameCore::Definition::Unit::GetDomainHash() const {
    return m_DomainHash;
}

// Linux XP2 RVA 0x1fe5a70
uint32 GameCore::Definition::Unit::GetUnitTypeHash() const {
    return m_UnitTypeHash;
}

// Linux XP2 RVA 0x20037d0
int32 GameCore::Definition::Unit::GetCost() const {
    return m_Cost;
}

// Linux XP2 RVA 0x200dd30
uint32 GameCore::Definition::Unit::GetPurchaseYieldHash() const {
    return m_PurchaseYieldHash;
}

// Linux XP2 RVA 0x203b6f0
int32 GameCore::Definition::Unit::GetParkCharges() const {
    return m_ParkCharges;
}

// Linux XP2 RVA 0x206dff0
bool GameCore::Definition::Unit::IsExtractsArtifacts() const {
    return m_ExtractsArtifacts;
}

// Linux XP2 RVA 0x20a8e30
int32 GameCore::Definition::Unit::GetMaintenance() const {
    return m_Maintenance;
}

// Linux XP2 RVA 0x2114a70
int32 GameCore::Definition::Unit::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

// Linux XP2 RVA 0x2179f40
int32 GameCore::Definition::Unit::GetReligiousStrength() const {
    return m_ReligiousStrength;
}

// Linux XP2 RVA 0x21a3b60
bool GameCore::Definition::Unit::IsUseMaxMeleeTrainedStrength() const {
    return m_UseMaxMeleeTrainedStrength;
}

// Linux XP2 RVA 0x21c1000
int32 GameCore::Definition::Unit::GetRange() const {
    return m_Range;
}

// Linux XP2 RVA 0x21c1010
int32 GameCore::Definition::Unit::GetAntiAirCombat() const {
    return m_AntiAirCombat;
}

// Linux XP2 RVA 0x21d63e0
int32 GameCore::Definition::Unit::GetSpreadCharges() const {
    return m_SpreadCharges;
}

// Linux XP2 RVA 0x21d63f0
int32 GameCore::Definition::Unit::GetReligiousHealCharges() const {
    return m_ReligiousHealCharges;
}

// Linux XP2 RVA 0x21d6400
bool GameCore::Definition::Unit::IsRequiresInquisition() const {
    return m_RequiresInquisition;
}

// Linux XP2 RVA 0x21d6420
int32 GameCore::Definition::Unit::GetReligionEvictPercent() const {
    return m_ReligionEvictPercent;
}

// Linux XP2 RVA 0x21d64f0
bool GameCore::Definition::Unit::IsWMDCapable() const {
    return m_WMDCapable;
}

// Linux XP2 RVA 0x22736f0
void GameCore::Definition::Unit::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2273700
void GameCore::Definition::Unit::SetAirSlots(int32 airSlots) {
    this->m_AirSlots = airSlots;
}

// Linux XP2 RVA 0x2273710
void GameCore::Definition::Unit::SetIsAllowBarbarians(bool allowBarbarians) {
    this->m_AllowBarbarians = allowBarbarians;
}

// Linux XP2 RVA 0x2273730
void GameCore::Definition::Unit::SetAntiAirCombat(int32 antiAirCombat) {
    this->m_AntiAirCombat = antiAirCombat;
}

// Linux XP2 RVA 0x2273740
void GameCore::Definition::Unit::SetBaseMoves(int32 baseMoves) {
    this->m_BaseMoves = baseMoves;
}

// Linux XP2 RVA 0x2273750
void GameCore::Definition::Unit::SetBaseSightRange(int32 baseSightRange) {
    this->m_BaseSightRange = baseSightRange;
}

// Linux XP2 RVA 0x2273760
void GameCore::Definition::Unit::SetBombard(int32 bombard) {
    this->m_Bombard = bombard;
}

// Linux XP2 RVA 0x2273770
void GameCore::Definition::Unit::SetBuildCharges(int32 buildCharges) {
    this->m_BuildCharges = buildCharges;
}

// Linux XP2 RVA 0x2273780
void GameCore::Definition::Unit::SetIsCanCapture(bool canCapture) {
    this->m_CanCapture = canCapture;
}

// Linux XP2 RVA 0x22737a0
void GameCore::Definition::Unit::SetIsCanEarnExperience(bool canEarnExperience) {
    this->m_CanEarnExperience = canEarnExperience;
}

// Linux XP2 RVA 0x22737c0
void GameCore::Definition::Unit::SetIsCanRetreatWhenCaptured(bool canRetreatWhenCaptured) {
    this->m_CanRetreatWhenCaptured = canRetreatWhenCaptured;
}

// Linux XP2 RVA 0x22737e0
void GameCore::Definition::Unit::SetIsCanTargetAir(bool canTargetAir) {
    this->m_CanTargetAir = canTargetAir;
}

// Linux XP2 RVA 0x2273800
void GameCore::Definition::Unit::SetIsCanTrain(bool canTrain) {
    this->m_CanTrain = canTrain;
}

// Linux XP2 RVA 0x2273820
void GameCore::Definition::Unit::SetCombat(int32 combat) {
    this->m_Combat = combat;
}

// Linux XP2 RVA 0x2273830
void GameCore::Definition::Unit::SetCost(int32 cost) {
    this->m_Cost = cost;
}

// Linux XP2 RVA 0x2273840
void GameCore::Definition::Unit::SetCostProgressionParam1(int32 costProgressionParam1) {
    this->m_CostProgressionParam1 = costProgressionParam1;
}

// Linux XP2 RVA 0x2273850
void GameCore::Definition::Unit::SetDisasterCharges(int32 disasterCharges) {
    this->m_DisasterCharges = disasterCharges;
}

// Linux XP2 RVA 0x2273860
void GameCore::Definition::Unit::SetIsEnabledByReligion(bool enabledByReligion) {
    this->m_EnabledByReligion = enabledByReligion;
}

// Linux XP2 RVA 0x2273880
void GameCore::Definition::Unit::SetIsEvangelizeBelief(bool evangelizeBelief) {
    this->m_EvangelizeBelief = evangelizeBelief;
}

// Linux XP2 RVA 0x22738a0
void GameCore::Definition::Unit::SetIsExtractsArtifacts(bool extractsArtifacts) {
    this->m_ExtractsArtifacts = extractsArtifacts;
}

// Linux XP2 RVA 0x22738c0
void GameCore::Definition::Unit::SetIsFoundCity(bool foundCity) {
    this->m_FoundCity = foundCity;
}

// Linux XP2 RVA 0x22738e0
void GameCore::Definition::Unit::SetIsFoundReligion(bool foundReligion) {
    this->m_FoundReligion = foundReligion;
}

// Linux XP2 RVA 0x2273900
void GameCore::Definition::Unit::SetIsIgnoreMoves(bool ignoreMoves) {
    this->m_IgnoreMoves = ignoreMoves;
}

// Linux XP2 RVA 0x2273920
void GameCore::Definition::Unit::SetIsImmediatelyName(bool immediatelyName) {
    this->m_ImmediatelyName = immediatelyName;
}

// Linux XP2 RVA 0x2273940
void GameCore::Definition::Unit::SetInitialLevel(int32 initialLevel) {
    this->m_InitialLevel = initialLevel;
}

// Linux XP2 RVA 0x2273950
void GameCore::Definition::Unit::SetIsLaunchInquisition(bool launchInquisition) {
    this->m_LaunchInquisition = launchInquisition;
}

// Linux XP2 RVA 0x2273970
void GameCore::Definition::Unit::SetMaintenance(int32 maintenance) {
    this->m_Maintenance = maintenance;
}

// Linux XP2 RVA 0x2273980
void GameCore::Definition::Unit::SetIsMakeTradeRoute(bool makeTradeRoute) {
    this->m_MakeTradeRoute = makeTradeRoute;
}

// Linux XP2 RVA 0x22739a0
void GameCore::Definition::Unit::SetIsMustPurchase(bool mustPurchase) {
    this->m_MustPurchase = mustPurchase;
}

// Linux XP2 RVA 0x22739c0
void GameCore::Definition::Unit::SetNumRandomChoices(int32 numRandomChoices) {
    this->m_NumRandomChoices = numRandomChoices;
}

// Linux XP2 RVA 0x22739d0
void GameCore::Definition::Unit::SetParkCharges(int32 parkCharges) {
    this->m_ParkCharges = parkCharges;
}

// Linux XP2 RVA 0x2273a00
void GameCore::Definition::Unit::SetRange(int32 range) {
    this->m_Range = range;
}

// Linux XP2 RVA 0x2273a10
void GameCore::Definition::Unit::SetRangedCombat(int32 rangedCombat) {
    this->m_RangedCombat = rangedCombat;
}

// Linux XP2 RVA 0x2273a20
void GameCore::Definition::Unit::SetReligionEvictPercent(int32 religionEvictPercent) {
    this->m_ReligionEvictPercent = religionEvictPercent;
}

// Linux XP2 RVA 0x2273a30
void GameCore::Definition::Unit::SetReligiousHealCharges(int32 religiousHealCharges) {
    this->m_ReligiousHealCharges = religiousHealCharges;
}

// Linux XP2 RVA 0x2273a40
void GameCore::Definition::Unit::SetReligiousStrength(int32 religiousStrength) {
    this->m_ReligiousStrength = religiousStrength;
}

// Linux XP2 RVA 0x2273a50
void GameCore::Definition::Unit::SetIsRequiresInquisition(bool requiresInquisition) {
    this->m_RequiresInquisition = requiresInquisition;
}

// Linux XP2 RVA 0x2273a70
void GameCore::Definition::Unit::SetSpreadCharges(int32 spreadCharges) {
    this->m_SpreadCharges = spreadCharges;
}

// Linux XP2 RVA 0x2273a80
void GameCore::Definition::Unit::SetIsSpy(bool spy) {
    this->m_Spy = spy;
}

// Linux XP2 RVA 0x2273aa0
void GameCore::Definition::Unit::SetIsStackable(bool stackable) {
    this->m_Stackable = stackable;
}

// Linux XP2 RVA 0x2273ac0
void GameCore::Definition::Unit::SetIsTeamVisibility(bool teamVisibility) {
    this->m_TeamVisibility = teamVisibility;
}

// Linux XP2 RVA 0x2273ae0
void GameCore::Definition::Unit::SetIsTrackReligion(bool trackReligion) {
    this->m_TrackReligion = trackReligion;
}

// Linux XP2 RVA 0x2273b00
void GameCore::Definition::Unit::SetIsUseMaxMeleeTrainedStrength(bool useMaxMeleeTrainedStrength) {
    this->m_UseMaxMeleeTrainedStrength = useMaxMeleeTrainedStrength;
}

// Linux XP2 RVA 0x2273b20
void GameCore::Definition::Unit::SetIsWMDCapable(bool wMDCapable) {
    this->m_WMDCapable = wMDCapable;
}

// Linux XP2 RVA 0x2273b40
void GameCore::Definition::Unit::SetIsZoneOfControl(bool zoneOfControl) {
    this->m_ZoneOfControl = zoneOfControl;
}

// Linux XP2 RVA 0x230f6e0
void GameCore::Definition::Unit::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2429d80
uint32 GameCore::Definition::Unit::GetFormationClassHash() const {
    return m_FormationClassHash;
}

// Linux XP2 RVA 0x242d1e0
uint32 GameCore::Definition::Unit::GetPromotionClassHash() const {
    return m_PromotionClassHash;
}

// Linux XP2 RVA 0x26d76c0
bool GameCore::Definition::Unit::IsLaunchInquisition() const {
    return m_LaunchInquisition;
}

// Linux XP2 RVA 0x27f5320
bool GameCore::Definition::Unit::IsTeamVisibility() const {
    return m_TeamVisibility;
}

// Linux XP2 RVA 0x285fa40
bool GameCore::Definition::Unit::IsEnabledByReligion() const {
    return m_EnabledByReligion;
}

// Linux XP2 RVA 0x2889800
bool GameCore::Definition::Unit::IsStackable() const {
    return m_Stackable;
}

// Linux XP2 RVA 0x2889820
bool GameCore::Definition::Unit::IsTrackReligion() const {
    return m_TrackReligion;
}

// Linux XP2 RVA 0x28e1420
bool GameCore::Definition::Unit::IsCanRetreatWhenCaptured() const {
    return m_CanRetreatWhenCaptured;
}

// Linux XP2 RVA 0x293eb10
bool GameCore::Definition::Unit::IsCanCapture() const {
    return m_CanCapture;
}

// Linux XP2 RVA 0x2baa480
int32 GameCore::Definition::Unit::GetNumRandomChoices() const {
    return m_NumRandomChoices;
}

// Linux XP2 RVA 0x2baaa30
uint32 GameCore::Definition::Unit::GetCostProgressionModelHash() const {
    return m_CostProgressionModelHash;
}

// Linux XP2 RVA 0x2baaa40
int32 GameCore::Definition::Unit::GetCostProgressionParam1() const {
    return m_CostProgressionParam1;
}

// Linux XP2 RVA 0x2bab5e0
bool GameCore::Definition::Unit::IsCanTrain() const {
    return m_CanTrain;
}

// Linux XP2 RVA 0x2be2470
bool GameCore::Definition::Unit::IsCanTargetAir() const {
    return m_CanTargetAir;
}

// Linux XP2 RVA 0x2c19270
bool GameCore::Definition::Unit::IsCanEarnExperience() const {
    return m_CanEarnExperience;
}

// Linux XP2 RVA 0x2c2c110
int32 GameCore::Definition::Unit::GetBaseSightRange() const {
    return m_BaseSightRange;
}

// Linux XP2 RVA 0x2c2c120
int32 GameCore::Definition::Unit::GetDisasterCharges() const {
    return m_DisasterCharges;
}

// Linux XP2 RVA 0x2c2c580
int32 GameCore::Definition::Unit::GetAirSlots() const {
    return m_AirSlots;
}

// Linux XP2 RVA 0x2d8ce50
bool GameCore::Definition::Unit::IsImmediatelyName() const {
    return m_ImmediatelyName;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x1fcd140
const char * Unit::GetDomain() const { return m_Domain.c_str(); }

// Linux XP2 RVA 0x1fe2680
const GameCore::Definition::Technology * Unit::GetPrereqTechReference() const { return m_PrereqTechReference; }

// Linux XP2 RVA 0x1fe2690
const GameCore::Definition::Civic * Unit::GetPrereqCivicReference() const { return m_PrereqCivicReference; }

// Linux XP2 RVA 0x1fe2730
bool Unit::IsMustPurchase() const { return m_MustPurchase; }

// Linux XP2 RVA 0x1fe4b00
const char * Unit::GetUnitType() const { return m_UnitType.c_str(); }

// Linux XP2 RVA 0x1fe4c90
const GameCore::Definition::PseudoYield * Unit::GetPseudoYieldReference() const { return m_PseudoYieldReference; }

// Linux XP2 RVA 0x1fe5290
const char * Unit::GetPromotionClass() const { return m_PromotionClass.IsValid() ? m_PromotionClass.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x20a1110
const GameCore::Definition::UnitPromotionClass * Unit::GetPromotionClassReference() const { return m_PromotionClassReference; }

// Linux XP2 RVA 0x20e2c00
const char * Unit::GetTypeName() const { return m_UnitType.c_str(); }

// Linux XP2 RVA 0x213cce0
bool Unit::IsEvangelizeBelief() const { return m_EvangelizeBelief; }

// Linux XP2 RVA 0x21c1180
bool Unit::IsZoneOfControl() const { return m_ZoneOfControl; }

// Linux XP2 RVA 0x21c1190
const GameCore::Definition::Trait * Unit::GetTraitReference() const { return m_TraitReference; }

// Linux XP2 RVA 0x21c11a0
const GameCore::Definition::Resource * Unit::GetStrategicResourceReference() const { return m_StrategicResourceReference; }

// Linux XP2 RVA 0x21d63c0
const GameCore::Definition::District * Unit::GetPrereqDistrictReference() const { return m_PrereqDistrictReference; }

// Linux XP2 RVA 0x21e3aa0
const char * Unit::GetName() const { return m_Name.c_str(); }

// Linux XP2 RVA 0x221af40
void Unit::SetAdvisorType(const char * advisorType) {
    if (advisorType) m_AdvisorType = advisorType;
    else m_AdvisorType.Clear();
}

// Linux XP2 RVA 0x221afb0
void Unit::SetCostProgressionModel(const char * costProgressionModel) {
    if (costProgressionModel) {
        m_CostProgressionModel = costProgressionModel;
        m_CostProgressionModelHash = GameCore::Utilities::MakeHash(costProgressionModel);
    } else {
        m_CostProgressionModel.Empty();
        m_CostProgressionModelHash = 0;
    }
}

// Linux XP2 RVA 0x221aff0
void Unit::SetDescription(const char * description) {
    if (description) m_Description = description;
    else m_Description.Clear();
}

// Linux XP2 RVA 0x221b060
void Unit::SetDomain(const char * domain) {
    if (domain) {
        m_Domain = domain;
        m_DomainHash = GameCore::Utilities::MakeHash(domain);
    } else {
        m_Domain.Empty();
        m_DomainHash = 0;
    }
}

// Linux XP2 RVA 0x221b0a0
void Unit::SetFlavor(const char * flavor) {
    if (flavor) m_Flavor = flavor;
    else m_Flavor.Clear();
}

// Linux XP2 RVA 0x221b110
void Unit::SetFormationClass(const char * formationClass) {
    if (formationClass) {
        m_FormationClass = formationClass;
        m_FormationClassHash = GameCore::Utilities::MakeHash(formationClass);
    } else {
        m_FormationClass.Empty();
        m_FormationClassHash = 0;
    }
}

// Linux XP2 RVA 0x221b150
void Unit::SetLeaderType(const char * leaderType) {
    if (leaderType) m_LeaderType = leaderType;
    else m_LeaderType.Clear();
}

// Linux XP2 RVA 0x221b1c0
void Unit::SetMandatoryObsoleteCivic(const char * mandatoryObsoleteCivic) {
    if (mandatoryObsoleteCivic) m_MandatoryObsoleteCivic = mandatoryObsoleteCivic;
    else m_MandatoryObsoleteCivic.Clear();
}

// Linux XP2 RVA 0x221b230
void Unit::SetMandatoryObsoleteTech(const char * mandatoryObsoleteTech) {
    if (mandatoryObsoleteTech) m_MandatoryObsoleteTech = mandatoryObsoleteTech;
    else m_MandatoryObsoleteTech.Clear();
}

// Linux XP2 RVA 0x221b2a0
void Unit::SetName(const char * name) {
    if (name) m_Name = name;
    else m_Name.Empty();
}

// Linux XP2 RVA 0x221b2c0
void Unit::SetObsoleteCivic(const char * obsoleteCivic) {
    if (obsoleteCivic) m_ObsoleteCivic = obsoleteCivic;
    else m_ObsoleteCivic.Clear();
}

// Linux XP2 RVA 0x221b330
void Unit::SetObsoleteTech(const char * obsoleteTech) {
    if (obsoleteTech) m_ObsoleteTech = obsoleteTech;
    else m_ObsoleteTech.Clear();
}

// Linux XP2 RVA 0x221b3a0
void Unit::SetPrereqCivic(const char * prereqCivic) {
    if (prereqCivic) m_PrereqCivic = prereqCivic;
    else m_PrereqCivic.Clear();
}

// Linux XP2 RVA 0x221b410
void Unit::SetPrereqDistrict(const char * prereqDistrict) {
    if (prereqDistrict) m_PrereqDistrict = prereqDistrict;
    else m_PrereqDistrict.Clear();
}

// Linux XP2 RVA 0x221b480
void Unit::SetPrereqTech(const char * prereqTech) {
    if (prereqTech) m_PrereqTech = prereqTech;
    else m_PrereqTech.Clear();
}

// Linux XP2 RVA 0x221b4f0
void Unit::SetPromotionClass(const char * promotionClass) {
    if (promotionClass) m_PromotionClass = promotionClass;
    else m_PromotionClass.Clear();
    m_PromotionClassHash = promotionClass ? GameCore::Utilities::MakeHash(promotionClass) : 0;
}

// Linux XP2 RVA 0x221b570
void Unit::SetPseudoYieldType(const char * pseudoYieldType) {
    if (pseudoYieldType) m_PseudoYieldType = pseudoYieldType;
    else m_PseudoYieldType.Clear();
}

// Linux XP2 RVA 0x221b5e0
void Unit::SetPurchaseYield(const char * purchaseYield) {
    if (purchaseYield) m_PurchaseYield = purchaseYield;
    else m_PurchaseYield.Clear();
    m_PurchaseYieldHash = purchaseYield ? GameCore::Utilities::MakeHash(purchaseYield) : 0;
}

// Linux XP2 RVA 0x221b660
void Unit::SetStrategicResource(const char * strategicResource) {
    if (strategicResource) m_StrategicResource = strategicResource;
    else m_StrategicResource.Clear();
}

// Linux XP2 RVA 0x221b6d0
void Unit::SetTraitType(const char * traitType) {
    if (traitType) m_TraitType = traitType;
    else m_TraitType.Clear();
}

// Linux XP2 RVA 0x221b740
void Unit::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
        m_UnitTypeHash = GameCore::Utilities::MakeHash(unitType);
    } else {
        m_UnitType.Empty();
        m_UnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x231eca0
void Unit::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}

// Linux XP2 RVA 0x2324360
void Unit::SetMandatoryObsoleteCivicReference(const GameCore::Definition::Civic * mandatoryObsoleteCivicReference) { m_MandatoryObsoleteCivicReference = mandatoryObsoleteCivicReference; }

// Linux XP2 RVA 0x2324390
void Unit::SetMandatoryObsoleteTechReference(const GameCore::Definition::Technology * mandatoryObsoleteTechReference) { m_MandatoryObsoleteTechReference = mandatoryObsoleteTechReference; }

// Linux XP2 RVA 0x23243c0
void Unit::SetObsoleteCivicReference(const GameCore::Definition::Civic * obsoleteCivicReference) { m_ObsoleteCivicReference = obsoleteCivicReference; }

// Linux XP2 RVA 0x23243f0
void Unit::SetObsoleteTechReference(const GameCore::Definition::Technology * obsoleteTechReference) { m_ObsoleteTechReference = obsoleteTechReference; }

// Linux XP2 RVA 0x2324450
void Unit::SetPrereqCivicReference(const GameCore::Definition::Civic * prereqCivicReference) { m_PrereqCivicReference = prereqCivicReference; }

// Linux XP2 RVA 0x2324480
void Unit::SetPrereqDistrictReference(const GameCore::Definition::District * prereqDistrictReference) { m_PrereqDistrictReference = prereqDistrictReference; }

// Linux XP2 RVA 0x23244b0
void Unit::SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference) { m_PrereqTechReference = prereqTechReference; }

// Linux XP2 RVA 0x23244e0
void Unit::SetPromotionClassReference(const GameCore::Definition::UnitPromotionClass * promotionClassReference) { m_PromotionClassReference = promotionClassReference; }

// Linux XP2 RVA 0x2324510
void Unit::SetPseudoYieldReference(const GameCore::Definition::PseudoYield * pseudoYieldReference) { m_PseudoYieldReference = pseudoYieldReference; }

// Linux XP2 RVA 0x23248f0
void Unit::SetStrategicResourceReference(const GameCore::Definition::Resource * strategicResourceReference) { m_StrategicResourceReference = strategicResourceReference; }

// Linux XP2 RVA 0x2324920
void Unit::SetTraitReference(const GameCore::Definition::Trait * traitReference) { m_TraitReference = traitReference; }

// Linux XP2 RVA 0x2324980
void Unit::SetYieldReference(const GameCore::Definition::Yield * yieldReference) { m_YieldReference = yieldReference; }

// Linux XP2 RVA 0x241ff50
const char * Unit::GetFormationClass() const { return m_FormationClass.c_str(); }

// Linux XP2 RVA 0x285f7f0
const char * Unit::GetStrategicResource() const { return m_StrategicResource.IsValid() ? m_StrategicResource.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x29c75d0
const char * Unit::GetTraitType() const {
    return m_TraitType.IsValid() ? m_TraitType.Get().c_str() : nullptr;
}

// Linux XP2 RVA 0x2a811f0
const char * Unit::GetPrereqCivic() const { return m_PrereqCivic.IsValid() ? m_PrereqCivic.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2b8e7d0
const char * Unit::GetPrereqTech() const { return m_PrereqTech.IsValid() ? m_PrereqTech.Get().c_str() : nullptr; }

// Linux XP2 RVA 0x2bab600
bool Unit::IsAllowBarbarians() const { return m_AllowBarbarians; }

// Linux XP2 RVA 0x2bf54a0
const GameCore::Definition::Technology * Unit::GetMandatoryObsoleteTechReference() const { return m_MandatoryObsoleteTechReference; }

// Linux XP2 RVA 0x2bf54b0
const GameCore::Definition::Civic * Unit::GetMandatoryObsoleteCivicReference() const { return m_MandatoryObsoleteCivicReference; }

// Linux XP2 RVA 0x2bf54c0
const GameCore::Definition::Technology * Unit::GetObsoleteTechReference() const { return m_ObsoleteTechReference; }

// Linux XP2 RVA 0x2bf54d0
const GameCore::Definition::Civic * Unit::GetObsoleteCivicReference() const { return m_ObsoleteCivicReference; }

// Linux XP2 RVA 0x2273330
Unit::Unit() = default;

// Linux XP2 RVA 0x22811d0
// Linux XP2 RVA 0x2281360
Unit::~Unit() = default;

// Linux XP2 RVA 0x20df1d0
int32 Unit::GetBaseMoves() const {
    return m_BaseMoves;
}

// Linux XP2 RVA 0x1fe5280
int32 Unit::GetBuildCharges() const {
    return m_BuildCharges;
}

// Linux XP2 RVA 0x29d3d70
bool Unit::IsFoundReligion() const {
    return m_FoundReligion;
}

// Linux XP2 RVA 0x2c2c130
int32 Unit::GetInitialLevel() const {
    return m_InitialLevel;
}

// Linux XP2 RVA 0x200ddf0
bool Unit::IsMakeTradeRoute() const {
    return m_MakeTradeRoute;
}

// Linux XP2 RVA 0x281db00
GameCore::Optional<int> Unit::GetPopulationCost() const {
    return m_PopulationCost;
}

// Linux XP2 RVA 0x22739e0
void Unit::SetPopulationCost(const GameCore::Optional<int> & populationCost) {
    m_PopulationCost = populationCost;
}

// Linux XP2 RVA 0x285fa90
GameCore::Optional<int> Unit::GetPrereqPopulation() const {
    return m_PrereqPopulation;
}

// Linux XP2 RVA 0x22739f0
void Unit::SetPrereqPopulation(const GameCore::Optional<int> & prereqPopulation) {
    m_PrereqPopulation = prereqPopulation;
}

// Linux XP2 RVA 0x20b4490
bool Unit::IsSpy() const {
    return m_Spy;
}

// Linux XP2 RVA 0x2166960
const UnitAiInfoReferenceCollection & Unit::GetAiInfoCollection() const {
    return m_AiInfoCollection;
}

// Linux XP2 RVA 0x2323b40
void Unit::SetAiInfoCollection(UnitAiInfoReferenceCollection && aiInfoCollection) {
    m_AiInfoCollection = std::move(aiInfoCollection);
}

// Linux XP2 RVA 0x21d55e0
const UnitUpgradeReferenceCollection & Unit::GetBaseUnitCollection() const {
    return m_BaseUnitCollection;
}

// Linux XP2 RVA 0x2323ec0
void Unit::SetBaseUnitCollection(UnitUpgradeReferenceCollection && baseUnitCollection) {
    m_BaseUnitCollection = std::move(baseUnitCollection);
}

// Linux XP2 RVA 0x2323f80
void Unit::SetBonusMinorStartingUnitCollection(BonusMinorStartingUnitReferenceCollection && bonusMinorStartingUnitCollection) {
    m_BonusMinorStartingUnitCollection = std::move(bonusMinorStartingUnitCollection);
}

// Linux XP2 RVA 0x21d65b0
const UnitCaptureReferenceCollection & Unit::GetCaptureCollection() const {
    return m_CaptureCollection;
}

// Linux XP2 RVA 0x2324270
void Unit::SetCaptureCollection(UnitCaptureReferenceCollection && captureCollection) {
    m_CaptureCollection = std::move(captureCollection);
}

// Linux XP2 RVA 0x2324330
void Unit::SetMajorStartingUnitCollection(MajorStartingUnitReferenceCollection && majorStartingUnitCollection) {
    m_MajorStartingUnitCollection = std::move(majorStartingUnitCollection);
}

// Linux XP2 RVA 0x1fe26a0
const BuildingReferenceCollection & Unit::GetPrereqBuildingCollection() const {
    return m_PrereqBuildingCollection;
}

// Linux XP2 RVA 0x2324420
void Unit::SetPrereqBuildingCollection(BuildingReferenceCollection && prereqBuildingCollection) {
    m_PrereqBuildingCollection = std::move(prereqBuildingCollection);
}

// Linux XP2 RVA 0x26aeb50
const UnitReplaceReferenceCollection & Unit::GetReplacedByCollection() const {
    return m_ReplacedByCollection;
}

// Linux XP2 RVA 0x2324800
void Unit::SetReplacedByCollection(UnitReplaceReferenceCollection && replacedByCollection) {
    m_ReplacedByCollection = std::move(replacedByCollection);
}

// Linux XP2 RVA 0x294d1e0
const UnitReplaceReferenceCollection & Unit::GetReplacesCollection() const {
    return m_ReplacesCollection;
}

// Linux XP2 RVA 0x23248c0
void Unit::SetReplacesCollection(UnitReplaceReferenceCollection && replacesCollection) {
    m_ReplacesCollection = std::move(replacesCollection);
}

// Linux XP2 RVA 0x285fa20
const UnitUpgradeReferenceCollection & Unit::GetUpgradeUnitCollection() const {
    return m_UpgradeUnitCollection;
}

// Linux XP2 RVA 0x2324950
void Unit::SetUpgradeUnitCollection(UnitUpgradeReferenceCollection && upgradeUnitCollection) {
    m_UpgradeUnitCollection = std::move(upgradeUnitCollection);
}

} // namespace GameCore::Definition
