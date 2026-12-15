#include "GameEffects/Effects/CulturalIdentity.hpp"
#include "GameCore/City/CulturalIdentity.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/TypeInfo.hpp"

namespace Simulation::Identity {
namespace {

Int negate(Int value) {
    return static_cast<Int>(0u - static_cast<std::uint32_t>(value));
}

Int q8(Int whole) {
    return static_cast<Int>(static_cast<std::uint32_t>(whole) << 8);
}

}  // namespace

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23a5bc0
bool AdjustPlayerCulturalIdentityPressureRadiusFromCapital::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a5c40
bool AdjustPlayerCulturalIdentityPressureRadiusFromCapital::Apply(PlayerReference player) {
    player->EditCulturalIdentity()->ChangeExtraCapitalPressureRadius(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a5c60
bool AdjustPlayerCulturalIdentityPressureRadiusFromCapital::Remove(PlayerReference player) {
    player->EditCulturalIdentity()->ChangeExtraCapitalPressureRadius(static_cast<int>(0u - m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a77c0
bool AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::FromRaw(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a7850
bool AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::Apply(PlayerReference player) {
    player->EditCulturalIdentity()->ChangeIdentityPerTurnForTradeRouteOrigin(m_Amount.GetRaw());
    return true;
}

// Linux XP2 RVA 0x23a7890
bool AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::Remove(PlayerReference player) {
    player->EditCulturalIdentity()->ChangeIdentityPerTurnForTradeRouteOrigin((-m_Amount).GetRaw());
    return true;
}

// Linux XP2 RVA 0x23a79d0
bool AdjustPlayerLoyaltyMartialLawModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iDelta = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a7a50
bool AdjustPlayerLoyaltyMartialLawModifier::Apply(PlayerReference player) {
    player->EditCulturalIdentity()->ChangeMartialLawModifier(m_iDelta);
    return true;
}

// Linux XP2 RVA 0x23a7a70
bool AdjustPlayerLoyaltyMartialLawModifier::Remove(PlayerReference player) {
    player->EditCulturalIdentity()->ChangeMartialLawModifier(static_cast<int>(0u - m_iDelta));
    return true;
}

// Linux XP2 RVA 0x23a7b80
bool AdjustPlayerPostCombatLoyalty::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iDelta = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_bAffectLocal = args.GetBooleanValue("AffectLocal", true);
    m_iAdditionalGoldenAge = GameCore::FixedPoint::AsInt(args.GetNumericValue("AdditionalGoldenAge", 0));
    return true;
}

// Linux XP2 RVA 0x23a7c80
bool AdjustPlayerPostCombatLoyalty::Apply(PlayerReference player) {
    if (m_bAffectLocal) player->EditCulturalIdentity()->ChangePostCombatLocalLoyalty(m_iDelta);
    else player->EditCulturalIdentity()->ChangePostCombatForeignLoyalty(m_iDelta);
    player->EditCulturalIdentity()->ChangeAdditionalGoldenAgePostCombatLoyalty(m_iAdditionalGoldenAge);
    return true;
}

// Linux XP2 RVA 0x23a7cd0
bool AdjustPlayerPostCombatLoyalty::Remove(PlayerReference player) {
    if (m_bAffectLocal) player->EditCulturalIdentity()->ChangePostCombatLocalLoyalty(Simulation::Identity::negate(m_iDelta));
    else player->EditCulturalIdentity()->ChangePostCombatForeignLoyalty(Simulation::Identity::negate(m_iDelta));
    player->EditCulturalIdentity()->ChangeAdditionalGoldenAgePostCombatLoyalty(Simulation::Identity::negate(m_iAdditionalGoldenAge));
    return true;
}

// Linux XP2 RVA 0x23a7dd0
bool AdjustPlayerPostPillageLoyalty::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_iDelta = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_bAffectLocal = args.GetBooleanValue("AffectLocal", true);
    return true;
}

// Linux XP2 RVA 0x23a7e80
bool AdjustPlayerPostPillageLoyalty::Apply(PlayerReference player) {
    if (m_bAffectLocal) player->EditCulturalIdentity()->ChangePostPillageLocalLoyalty(m_iDelta);
    else player->EditCulturalIdentity()->ChangePostPillageForeignLoyalty(m_iDelta);
    return true;
}

// Linux XP2 RVA 0x23a7ec0
bool AdjustPlayerPostPillageLoyalty::Remove(PlayerReference player) {
    if (m_bAffectLocal) player->EditCulturalIdentity()->ChangePostPillageLocalLoyalty(Simulation::Identity::negate(m_iDelta));
    else player->EditCulturalIdentity()->ChangePostPillageForeignLoyalty(Simulation::Identity::negate(m_iDelta));
    return true;
}

// Linux XP2 RVA 0x23d5050
bool AdjustPlayerSkipFreeCityStepModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Skip = args.GetBooleanValue("Skip", false);
    return true;
}

// Linux XP2 RVA 0x23d50b0
bool AdjustPlayerSkipFreeCityStepModifier::Apply(PlayerReference player) {
    player->EditCulturalIdentity()->ChangeGetSkipFreeCityStep(m_Skip ? 1 : -1);
    return true;
}

// Linux XP2 RVA 0x23d50e0
bool AdjustPlayerSkipFreeCityStepModifier::Remove(PlayerReference player) {
    player->EditCulturalIdentity()->ChangeGetSkipFreeCityStep(m_Skip ? -1 : 1);
    return true;
}

// Linux XP2 RVA 0x23d26d0
bool AdjustPlayerAlwaysLoyalCoastalHomeContinent::Initialize(const EffectParameters&) {
    return true;
}

// Linux XP2 RVA 0x23d26e0
bool AdjustPlayerAlwaysLoyalCoastalHomeContinent::Apply(PlayerReference player) {
    player->EditCulturalIdentity()->ChangeAlwaysLoyalCoastalHomeContinentCount(1);
    return true;
}

// Linux XP2 RVA 0x23d2700
bool AdjustPlayerAlwaysLoyalCoastalHomeContinent::Remove(PlayerReference player) {
    player->EditCulturalIdentity()->ChangeAlwaysLoyalCoastalHomeContinentCount(-1);
    return true;
}

// Linux XP2 RVA 0x23d1710
bool AdjustIdentityPerTurnFromNearbyGreatWorks::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::FromRaw(args.GetNumericValue("Amount", 0));
    m_DomesticCities = args.GetBooleanValue("DomesticCities", false);
    m_ForeignCities = args.GetBooleanValue("ForeignCities", false);
    return true;
}

// Linux XP2 RVA 0x23d17f0
bool AdjustIdentityPerTurnFromNearbyGreatWorks::Apply(PlayerReference player) {
    if (m_DomesticCities) player->EditCulturalIdentity()->ChangeDomesticIdentityPerTurnFromNearbyGreatWorks(m_Amount.GetRaw());
    if (m_ForeignCities) player->EditCulturalIdentity()->ChangeForeignIdentityPerTurnFromNearbyGreatWorks(m_Amount.GetRaw());
    return false;
}

// Linux XP2 RVA 0x23d1870
bool AdjustIdentityPerTurnFromNearbyGreatWorks::Remove(PlayerReference player) {
    if (m_DomesticCities) player->EditCulturalIdentity()->ChangeDomesticIdentityPerTurnFromNearbyGreatWorks((-m_Amount).GetRaw());
    if (m_ForeignCities) player->EditCulturalIdentity()->ChangeForeignIdentityPerTurnFromNearbyGreatWorks((-m_Amount).GetRaw());
    return false;
}

// Linux XP2 RVA 0x23d1910
bool AdjustIdentityPerTurnFromNearbyWonders::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::FromRaw(args.GetNumericValue("Amount", 0));
    m_DomesticCities = args.GetBooleanValue("DomesticCities", false);
    m_ForeignCities = args.GetBooleanValue("ForeignCities", false);
    return true;
}

// Linux XP2 RVA 0x23d19f0
bool AdjustIdentityPerTurnFromNearbyWonders::Apply(PlayerReference player) {
    if (m_DomesticCities) player->EditCulturalIdentity()->ChangeDomesticIdentityPerTurnFromNearbyWonders(m_Amount.GetRaw());
    if (m_ForeignCities) player->EditCulturalIdentity()->ChangeForeignIdentityPerTurnFromNearbyWonders(m_Amount.GetRaw());
    return false;
}

// Linux XP2 RVA 0x23d1a70
bool AdjustIdentityPerTurnFromNearbyWonders::Remove(PlayerReference player) {
    if (m_DomesticCities) player->EditCulturalIdentity()->ChangeDomesticIdentityPerTurnFromNearbyWonders((-m_Amount).GetRaw());
    if (m_ForeignCities) player->EditCulturalIdentity()->ChangeForeignIdentityPerTurnFromNearbyWonders((-m_Amount).GetRaw());
    return false;
}

// Linux XP2 RVA 0x23a2900
bool AdjustCityAlwaysLoyal::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    b_AlwaysLoyal = args.GetBooleanValue("AlwaysLoyal", false);
    return true;
}

// Linux XP2 RVA 0x23a2960
bool AdjustCityAlwaysLoyal::Apply(CityReference city) {
    city->EditCulturalIdentity().ChangeCountAlwaysLoyalFlags(*city->districts.world->identities, b_AlwaysLoyal);
    return true;
}

// Linux XP2 RVA 0x23a2980
bool AdjustCityAlwaysLoyal::Remove(CityReference city) {
    city->EditCulturalIdentity().ChangeCountAlwaysLoyalFlags(*city->districts.world->identities, -b_AlwaysLoyal);
    return true;
}

// Linux XP2 RVA 0x23a3010
bool AdjustCityIdentityPerCitizen::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::FromRaw(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a30a0
bool AdjustCityIdentityPerCitizen::Apply(CityReference city) {
    city->EditCulturalIdentity().ChangeExtraIdentityPerTurnPerCitizen(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a30e0
bool AdjustCityIdentityPerCitizen::Remove(CityReference city) {
    city->EditCulturalIdentity().ChangeExtraIdentityPerTurnPerCitizen(-m_Amount);
    return true;
}

// Linux XP2 RVA 0x23a3140
bool AdjustCityIdentityPerTurn::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a31c0
bool AdjustCityIdentityPerTurn::Apply(CityReference city) {
    city->EditCulturalIdentity().ChangeIdentityPerTurnFromModifiers(GameCore::FixedPoint(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a3200
bool AdjustCityIdentityPerTurn::Remove(CityReference city) {
    city->EditCulturalIdentity().ChangeIdentityPerTurnFromModifiers(GameCore::FixedPoint(-m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a3240
bool AdjustCityIdentityPerTurn::SupportsRemove() const {
    return true;
}

// Linux XP2 RVA 0x23a3270
bool AdjustCityIdentityPressure::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a32f0
bool AdjustCityIdentityPressure::Apply(CityReference city) {
    city->EditCulturalIdentity().ChangeIdentityPressureFromModifiers(Simulation::Identity::q8(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a3330
bool AdjustCityIdentityPressure::Remove(CityReference city) {
    city->EditCulturalIdentity().ChangeIdentityPressureFromModifiers(Simulation::Identity::q8(Simulation::Identity::negate(m_Amount)));
    return true;
}

// Linux XP2 RVA 0x23a3390
bool AdjustCityIdentityPressureFromAges::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23a3410
bool AdjustCityIdentityPressureFromAges::Apply(CityReference city) {
    city->EditCulturalIdentity().ChangeIdentityPressureFromAges(Simulation::Identity::q8(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23a3450
bool AdjustCityIdentityPressureFromAges::Remove(CityReference city) {
    city->EditCulturalIdentity().ChangeIdentityPressureFromAges(Simulation::Identity::q8(Simulation::Identity::negate(m_Amount)));
    return true;
}

// Linux XP2 RVA 0x23d1d00
bool AdjustLoyaltyFromGreatWorksCitizenModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23d1d80
bool AdjustLoyaltyFromGreatWorksCitizenModifier::Apply(CityReference city) {
    city->EditCulture().ChangeLoyaltyFromGreatWorksCitizen(m_Amount);
    return true;
}

// Linux XP2 RVA 0x23d1da0
bool AdjustLoyaltyFromGreatWorksCitizenModifier::Remove(CityReference city) {
    city->EditCulture().ChangeLoyaltyFromGreatWorksCitizen(Simulation::Identity::negate(m_Amount));
    return true;
}

// Linux XP2 RVA 0x23ae100
bool GrantCityLoyalty::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = ArgumentNumeric::FromRaw(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x23ae190
bool GrantCityLoyalty::Apply(CityReference city) {
    city->EditCulturalIdentity().ChangeLoyalty(*city->districts.world->identities, m_Amount.GetRaw());
    return false;
}

// Linux XP2 RVA 0x23ae1d0
bool GrantCityLoyalty::Remove(CityReference) { return false; }

// Linux XP2 RVA 0x23ae1e0
bool GrantCityLoyalty::SupportsRemove() const {
    return false;
}

// Linux XP2 RVA 0x23a28e0
const char* AdjustCityAlwaysLoyal::GetTypeName() { return "EFFECT_ADJUST_CITY_ALWAYS_LOYAL"; }

// Linux XP2 RVA 0x23a28f0
void AdjustCityAlwaysLoyal::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a2ff0
const char* AdjustCityIdentityPerCitizen::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PER_CITIZEN"; }

// Linux XP2 RVA 0x23a3000
void AdjustCityIdentityPerCitizen::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a3120
const char* AdjustCityIdentityPerTurn::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PER_TURN"; }

// Linux XP2 RVA 0x23a3130
void AdjustCityIdentityPerTurn::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a3250
const char* AdjustCityIdentityPressure::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PRESSURE"; }

// Linux XP2 RVA 0x23a3260
void AdjustCityIdentityPressure::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a3370
const char* AdjustCityIdentityPressureFromAges::GetTypeName() { return "EFFECT_ADJUST_CITY_IDENTITY_PRESSURE_FROM_AGES"; }

// Linux XP2 RVA 0x23a3380
void AdjustCityIdentityPressureFromAges::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d16f0
const char* AdjustIdentityPerTurnFromNearbyGreatWorks::GetTypeName() { return "EFFECT_ADJUST_IDENTITY_PER_TURN_FROM_NEARBY_GREAT_WORKS"; }

// Linux XP2 RVA 0x23d1700
void AdjustIdentityPerTurnFromNearbyGreatWorks::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d18f0
const char* AdjustIdentityPerTurnFromNearbyWonders::GetTypeName() { return "EFFECT_ADJUST_IDENTITY_PER_TURN_FROM_NEARBY_WONDERS"; }

// Linux XP2 RVA 0x23d1900
void AdjustIdentityPerTurnFromNearbyWonders::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d1ce0
const char* AdjustLoyaltyFromGreatWorksCitizenModifier::GetTypeName() { return "EFFECT_ADJUST_LOYALTY_FROM_GREAT_WORKS_CITIZENS"; }

// Linux XP2 RVA 0x23d1cf0
void AdjustLoyaltyFromGreatWorksCitizenModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23d26b0
const char* AdjustPlayerAlwaysLoyalCoastalHomeContinent::GetTypeName() { return "EFFECT_ADJUST_PLAYER_ALWAYS_LOYAL_COASTAL_HOME_CONTINENT"; }

// Linux XP2 RVA 0x23d26c0
void AdjustPlayerAlwaysLoyalCoastalHomeContinent::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a5ba0
const char* AdjustPlayerCulturalIdentityPressureRadiusFromCapital::GetTypeName() { return "EFFECT_ADJUST_PLAYER_CULTURAL_IDENTITY_PRESSURE_RADIUS_FROM_CAPITAL"; }

// Linux XP2 RVA 0x23a5bb0
void AdjustPlayerCulturalIdentityPressureRadiusFromCapital::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a77a0
const char* AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::GetTypeName() { return "EFFECT_ADJUST_PLAYER_IDENTITY_PER_TURN_FOR_DOMESTIC_TRADE_ROUTE_ORIGIN"; }

// Linux XP2 RVA 0x23a77b0
void AdjustPlayerIdentityPerTurnForDomesticTradeRouteOrigin::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a79b0
const char* AdjustPlayerLoyaltyMartialLawModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_LOYALTY_MARTIAL_LAW_MODIFIER"; }

// Linux XP2 RVA 0x23a79c0
void AdjustPlayerLoyaltyMartialLawModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23a7a90
const char* AdjustPlayerPostCombatLoyalty::GetTypeName() { return "EFFECT_ADJUST_PLAYER_POST_COMBAT_LOYALTY"; }

// Linux XP2 RVA 0x23a7aa0
void AdjustPlayerPostCombatLoyalty::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustPlayerPostCombatLoyalty");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Description("Effect for setting the post combat city loyalty change");
    info.Argument("Amount")
        .Description("The delta amount to change the city's current Loyalty")
        .ArgumentType("int")
        .DefaultValue(nullptr);
    info.Argument("AffectLocal")
        .Description("If true, the effect will apply to the victor's city, if false it will apply to the enemy's city")
        .ArgumentType("bool")
        .DefaultValue("true");
    info.Argument("AdditionalGoldenAge")
        .Description("Adds an additional amount against targets in a golden age")
        .ArgumentType("int")
        .DefaultValue(nullptr);
}

// Linux XP2 RVA 0x23a7d20
const char* AdjustPlayerPostPillageLoyalty::GetTypeName() { return "EFFECT_ADJUST_PLAYER_POST_PILLAGE_LOYALTY"; }

// Linux XP2 RVA 0x23a7d30
void AdjustPlayerPostPillageLoyalty::GetTypeInfo(GameEffects::TypeInfo& info) {
    info.CommonName("AdjustPlayerPostPillageLoyalty");
    info.SubjectInterface<GameEffects::IPlayerInterface>();
    info.Description("Effect for setting the post pillage city loyalty change");
    info.Argument("Amount")
        .Description("The delta amount to change the city's current Loyalty")
        .ArgumentType("int")
        .DefaultValue(nullptr);
    info.Argument("AffectLocal")
        .Description("If true, the effect will apply to the victor's city, if false it will apply to the enemy's city")
        .ArgumentType("bool")
        .DefaultValue("true");
}

// Linux XP2 RVA 0x23d5030
const char* AdjustPlayerSkipFreeCityStepModifier::GetTypeName() { return "EFFECT_ADJUST_PLAYER_SKIP_FREE_CITY_STEP"; }

// Linux XP2 RVA 0x23d5040
void AdjustPlayerSkipFreeCityStepModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23ae0e0
const char* GrantCityLoyalty::GetTypeName() { return "EFFECT_GRANT_CITY_LOYALTY"; }

// Linux XP2 RVA 0x23ae0f0
void GrantCityLoyalty::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
