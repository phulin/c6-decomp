#include "GameEffects/Effects/DiplomacyAgendaBushido.hpp"
#include "FixedPointT.hpp"
#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23614c0
bool GameEffects::Effects::DiplomacyAgendaBushido::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23610c0
const char * DiplomacyAgendaBushido::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_BUSHIDO"; }

// Linux XP2 RVA 0x23610d0
void DiplomacyAgendaBushido::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23614b0
bool DiplomacyAgendaBushido::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433d30
const char * DiplomacyAgendaBushido::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_BUSHIDO";
}

// Linux XP2 RVA 0x23610e0
bool DiplomacyAgendaBushido::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopMilitaryPercentage = args.GetNumericValue("TopMilitaryPercentage", 50).AsInt() * 0.01f;
    m_TopFaithCulturePercentage = args.GetNumericValue("TopFaithCulturePercentage", 50).AsInt() * 0.01f;
    m_FollowsBushidoBonus = args.GetNumericValue("FollowsBushidoBonus", 8).AsInt();
    m_IgnoresBushidoPenalty = args.GetNumericValue("IgnoresBushidoPenalty", -6).AsInt();
    return true;
}

} // namespace GameEffects::Effects
