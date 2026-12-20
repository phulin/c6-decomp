#include "GameEffects/Effects/DiplomacyAgendaAmbiorixArmy.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2360060
bool GameEffects::Effects::DiplomacyAgendaAmbiorixArmy::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x235fe10
const char * DiplomacyAgendaAmbiorixArmy::GetTypeName() { return "EFFECT_PLAYER_DIPLOMACY_AGENDA_COMPARE_ARMY_SIZE"; }

// Linux XP2 RVA 0x235fe20
void DiplomacyAgendaAmbiorixArmy::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2360050
bool DiplomacyAgendaAmbiorixArmy::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x23600c0
const char * DiplomacyAgendaAmbiorixArmy::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int value = int(other) == -1 ? 0 : GetCurrentValue(other);
    if (value < 0) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_AMBIORIX_ARMY_NEGATIVE";
    if (value > 0) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_AMBIORIX_ARMY_POSITIVE";
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_AMBIORIX_ARMY";
}

} // namespace GameEffects::Effects
