#include "GameEffects/Effects/DiplomacyAgendaHorseLord.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23da8c0
const char * DiplomacyAgendaHorseLord::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_HORSE_LORD"; }

// Linux XP2 RVA 0x23da8d0
void DiplomacyAgendaHorseLord::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23dac90
bool DiplomacyAgendaHorseLord::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2438950
const char * DiplomacyAgendaHorseLord::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_HORSE_LORD";
}

} // namespace GameEffects::Effects
