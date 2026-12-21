#include "FixedPointT.inl"
#include "GameEffects/Effects/DiplomacyAgendaBlackQueen.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2360fd0
bool GameEffects::Effects::DiplomacyAgendaBlackQueen::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2360bb0
const char * DiplomacyAgendaBlackQueen::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_BLACK_QUEEN"; }

// Linux XP2 RVA 0x2360bc0
void DiplomacyAgendaBlackQueen::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2360fc0
bool DiplomacyAgendaBlackQueen::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433d00
const char * DiplomacyAgendaBlackQueen::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_BLACK_QUEEN";
}

// Linux XP2 RVA 0x2360bd0
bool DiplomacyAgendaBlackQueen::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopEspionagePercentage = args.GetNumericValue("TopEspionagePercentage", 25).AsInt() * 0.01f;
    m_TopEspionageBonus = args.GetNumericValue("TopEspionageBonus", 8).AsInt();
    m_SpyStrengthMultiplier = args.GetNumericValue("SpyStrengthMultiplier", 10).AsInt();
    return true;
}

} // namespace GameEffects::Effects
