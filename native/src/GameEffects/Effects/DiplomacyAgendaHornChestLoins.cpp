#include "GameEffects/Effects/DiplomacyAgendaHornChestLoins.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23ac330
bool GameEffects::Effects::DiplomacyAgendaHornChestLoins::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23abea0
const char * DiplomacyAgendaHornChestLoins::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_HORN_CHEST_LOINS"; }

// Linux XP2 RVA 0x23abeb0
void DiplomacyAgendaHornChestLoins::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23ac320
bool DiplomacyAgendaHornChestLoins::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2436ac0
const char * DiplomacyAgendaHornChestLoins::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_HORN_CHEST_LOINS";
}

} // namespace GameEffects::Effects
