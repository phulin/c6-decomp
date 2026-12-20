#include "GameEffects/Effects/DiplomacyAgendaEndToSuffering.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2361aa0
bool GameEffects::Effects::DiplomacyAgendaEndToSuffering::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23615e0
const char * DiplomacyAgendaEndToSuffering::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_END_TO_SUFFERING"; }

// Linux XP2 RVA 0x23615f0
void DiplomacyAgendaEndToSuffering::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2361a90
bool DiplomacyAgendaEndToSuffering::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2433d60
const char * DiplomacyAgendaEndToSuffering::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_END_TO_SUFFERING";
}

} // namespace GameEffects::Effects
