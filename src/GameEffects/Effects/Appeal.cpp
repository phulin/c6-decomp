#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameEffects/Effects/Appeal.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/City/Transfer.hpp"

namespace Simulation {
namespace {
using Int = std::int32_t;
Int negative(Int n) { return Int(0u - std::uint32_t(n)); }
} // namespace
} // namespace Simulation

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23462e0
bool AdjustCityAppeal::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    return true;
}

// Linux XP2 RVA 0x2346360
bool AdjustCityAppeal::Apply(CityReference city) {
    city->EditGrowth().ChangeExtraAppeal(m_Amount);
    return true;
}

// Linux XP2 RVA 0x2346380
bool AdjustCityAppeal::Remove(CityReference city) {
    city->EditGrowth().ChangeExtraAppeal(Simulation::negative(m_Amount));
    return true;
}

// Linux XP2 RVA 0x234c070
bool AdjustFeatureAppealModifier::Initialize(const EffectParameters& parameters) {
    ArgumentProcessor args(parameters);
    m_Amount = GameCore::FixedPoint::AsInt(args.GetNumericValue("Amount", 0));
    m_Feature = GameCore::FeatureTypes(
        args.GetDefinitionIndex("FeatureType", GameCore::Definitions::GetFeatureDefinitions(), UINT32_MAX));
    return true;
}

// Linux XP2 RVA 0x234c130
bool AdjustFeatureAppealModifier::Apply(CityReference city) {
    city->EditGrowth().ChangeFeatureAppealModifier(int(m_Feature), m_Amount);
    return true;
}

// Linux XP2 RVA 0x234c150
bool AdjustFeatureAppealModifier::Remove(CityReference city) {
    city->EditGrowth().ChangeFeatureAppealModifier(int(m_Feature), -m_Amount);
    return true;
}

// Linux XP2 RVA 0x23462c0
const char* AdjustCityAppeal::GetTypeName() { return "EFFECT_ADJUST_CITY_APPEAL"; }

// Linux XP2 RVA 0x23462d0
void AdjustCityAppeal::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x234c050
const char* AdjustFeatureAppealModifier::GetTypeName() { return "EFFECT_ADJUST_FEATURE_APPEAL_MODIFIER"; }

// Linux XP2 RVA 0x234c060
void AdjustFeatureAppealModifier::GetTypeInfo(GameEffects::TypeInfo&) {}

} // namespace GameEffects::Effects
