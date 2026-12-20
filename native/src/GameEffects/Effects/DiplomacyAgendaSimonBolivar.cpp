#include "GameEffects/Effects/DiplomacyAgendaSimonBolivar.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Unit/Experience.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23d9db0
bool GameEffects::Effects::DiplomacyAgendaSimonBolivar::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23d9a00
const char * DiplomacyAgendaSimonBolivar::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_SIMON_BOLIVAR"; }

// Linux XP2 RVA 0x23d9a10
void DiplomacyAgendaSimonBolivar::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23d9da0
bool DiplomacyAgendaSimonBolivar::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

// Linux XP2 RVA 0x2438890
const char * DiplomacyAgendaSimonBolivar::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_SIMON_BOLIVAR";
}

} // namespace GameEffects::Effects
