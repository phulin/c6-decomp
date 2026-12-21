#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaLastVikingKing.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23631c0
bool GameEffects::Effects::DiplomacyAgendaLastVikingKing::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2362dd0
const char * DiplomacyAgendaLastVikingKing::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_LAST_VIKING_KING"; }

// Linux XP2 RVA 0x2362de0
void DiplomacyAgendaLastVikingKing::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23631b0
bool DiplomacyAgendaLastVikingKing::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433e30
const char * DiplomacyAgendaLastVikingKing::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_LAST_VIKING_KING";
}

// Linux XP2 RVA 0x2362df0
bool DiplomacyAgendaLastVikingKing::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopMilitaryPercentage = args.GetNumericValue("TopMilitaryPercentage", 30).AsInt() * 0.01f;
    m_TopMilitaryBonus = args.GetNumericValue("TopMilitaryBonus", 8).AsInt();
    m_EquivalentMilitaryPercentage = args.GetNumericValue("EquivalentMilitaryPercentage", 20).AsInt() * 0.01f;
    m_BetterMilitaryBonus = args.GetNumericValue("BetterMilitaryBonus", 5).AsInt();
    return true;
}

} // namespace GameEffects::Effects
