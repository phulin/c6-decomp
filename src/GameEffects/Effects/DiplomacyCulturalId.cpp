#include "GameEffects/Effects/DiplomacyCulturalId.hpp"

#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Stats.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23abc70
const char* DiplomacyCulturalId::GetTypeName() { return "EFFECT_DIPLOMACY_CULTURAL_ID"; }

// Linux XP2 RVA 0x23abc80
void DiplomacyCulturalId::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23abc90
bool DiplomacyCulturalId::Apply(int other, int id) {
    const auto* state = context->relations.player(other).state;
    const auto* stats = state ? state->stats.at(other) : nullptr;
    if (!stats) return false;
    const int net = int(unsigned(stats->GetNumCitiesAnnexed()) - stats->GetNumCitiesRevolted());
    const int cities = std::max(m_netCityGainLowerBound, std::min(net, m_netCityGainUpperBound));
    const int score = int(unsigned(cities) * m_netCityGainMultiplier);
    SetModifierValue(score);
    if (score) GameEffects::Effects::DiplomacySimpleEffect::Apply(other, id);
    else GameEffects::Effects::DiplomacySimpleEffect::Remove(other, id);
    return true;
}

// Linux XP2 RVA 0x23abd10
bool DiplomacyCulturalId::Remove(int other, int id) {
    GameEffects::Effects::DiplomacySimpleEffect::Remove(other, id);
    return true;
}

// Linux XP2 RVA 0x23abd20
bool DiplomacyCulturalId::SupportsRemove() const {
    return false;
}

// XP2 pending 0x23abd30
void DiplomacyCulturalId::PushTextArguments(GameEffects::LocalizedString & str, int modifierId, GameEffects::ModifierObjectReference subject) const {
    /* XP2 assembly
    0x23abd30: push   rbx
    0x23abd31: sub    rsp,0x10
    0x23abd35: mov    rax,QWORD PTR [rcx]
    0x23abd38: mov    QWORD PTR [rsp],rax
    0x23abd3c: mov    rax,QWORD PTR [rcx+0x8]
    0x23abd40: mov    QWORD PTR [rsp+0x8],rax
    0x23abd45: test   rax,rax
    0x23abd48: je     23abd53
    0x23abd4a: lock add QWORD PTR [rax+0x8],0x1
    0x23abd53: mov    rcx,rsp
    0x23abd56: call   1e86ef0 <GameEffects::Effects::DiplomacySimpleEffect::PushTextArguments(Localization::String&, int, std::__1::shared_ptr<GameEffects::IModifierObject>) const@plt>
    0x23abd5b: mov    rdi,rsp
    0x23abd5e: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23abd63: add    rsp,0x10
    0x23abd67: pop    rbx
    0x23abd68: ret
    0x23abd69: mov    rbx,rax
    0x23abd6c: mov    rdi,rsp
    0x23abd6f: call   1e88af0 <std::__1::shared_ptr<GameEffects::IModifierObject>::~shared_ptr()@plt>
    0x23abd74: mov    rdi,rbx
    0x23abd77: call   1f76d40 <_Unwind_Resume@plt>
    */
    xp2::unimplemented(0x23abd30);
}

// Linux XP2 RVA 0x23abd80
bool DiplomacyCulturalId::DiplomacySimpleEffect_Initialize(const Simulation::Diplomacy::DiplomacyArguments& args) {
    m_netCityGainUpperBound = args.city_gain_upper_bound >> 8;
    m_netCityGainLowerBound = args.city_gain_lower_bound >> 8;
    m_netCityGainMultiplier = args.score_per_city >> 8;
    return true;
}

// Linux XP2 RVA 0x2436a70
DiplomacyCulturalId::~DiplomacyCulturalId() = default;

// XP2 pending 0x2436a90
const char * DiplomacyCulturalId::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    /* XP2 assembly
    0x2436a90: lea    rax,[rip+0xa6f0f3]        # 2ea5b8a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x1045a>
    0x2436a97: ret
    */
    xp2::unimplemented(0x2436a90);
}

// Linux XP2 RVA 0x259baf0
DiplomacyCulturalId::DiplomacyCulturalId() = default;

} // namespace GameEffects::Effects
