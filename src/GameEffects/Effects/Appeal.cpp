#include "GameEffects/Effects/Appeal.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameCore/City/Transfer.hpp"
#include "GameCore/Player/Governors.hpp"

namespace Simulation {
namespace {
using Int = std::int32_t;
Int negative(Int n) { return Int(0u - std::uint32_t(n)); }
} // namespace
} // namespace Simulation

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d03e0
bool AdjustFeatureNoImprovementAppealGovernor::Initialize(std::optional<Simulation::Governors::Int> amount_q8) {
    amount = amount_q8.value_or(0) >> 8;
    return true;
}

// Linux XP2 RVA 0x23d0460
bool AdjustFeatureNoImprovementAppealGovernor::Apply(GameCore::Player::Governors&, GameCore::Governor::Instance& governor) const {
    governor.ChangeFeatureNoImprovementAppealModifier(amount);
    return true;
}

// Linux XP2 RVA 0x23d0480
bool AdjustFeatureNoImprovementAppealGovernor::Remove(GameCore::Player::Governors&, GameCore::Governor::Instance& governor) const {
    governor.ChangeFeatureNoImprovementAppealModifier(Simulation::negative(amount));
    return true;
}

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
bool AdjustFeatureAppealModifier::Initialize(std::optional<Simulation::Appeal::Index> amount_q8,
                                            std::optional<Simulation::Appeal::Index> resolved_feature) {
    amount = amount_q8.value_or(0) >> 8;
    feature = resolved_feature.value_or(-1);
    return true;
}

// Linux XP2 RVA 0x234c130
bool AdjustFeatureAppealModifier::Apply(Simulation::City& city) const {
    city.growth.ChangeFeatureAppealModifier(feature, amount);
    return true;
}

// Linux XP2 RVA 0x234c150
bool AdjustFeatureAppealModifier::Remove(Simulation::City& city) const {
    city.growth.ChangeFeatureAppealModifier(feature, Simulation::negative(amount));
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

// XP2 pending 0x24894e0
void AdjustFeatureAppealModifier::Construct() {
    /* XP2 assembly
    0x24894e0: push   rbx
    0x24894e1: mov    rbx,rdi
    0x24894e4: call   1e39b90 <GameEffects::Effects::CityEffect::CityEffect()@plt>
    0x24894e9: mov    rax,QWORD PTR [rip+0x167ca80]        # 3b05f70 <vtable for GameEffects::Effects::AdjustFeatureAppealModifier+0xc8a48>
    0x24894f0: add    rax,0x10
    0x24894f4: mov    QWORD PTR [rbx],rax
    0x24894f7: pop    rbx
    0x24894f8: ret
    */
    ::xp2::unimplemented(0x24894e0);
}

} // namespace GameEffects::Effects
