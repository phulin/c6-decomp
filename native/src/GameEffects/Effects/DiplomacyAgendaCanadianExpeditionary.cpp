#include "GameEffects/Effects/DiplomacyAgendaCanadianExpeditionary.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23da270
const char * DiplomacyAgendaCanadianExpeditionary::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_CANADIAN_EXPEDITIONARY"; }

// Linux XP2 RVA 0x23da280
void DiplomacyAgendaCanadianExpeditionary::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23da5b0
bool DiplomacyAgendaCanadianExpeditionary::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x24388f0
const char * DiplomacyAgendaCanadianExpeditionary::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_CANADIAN_EXPEDITIONARY";
}

} // namespace GameEffects::Effects
