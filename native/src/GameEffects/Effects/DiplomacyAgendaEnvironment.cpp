#include "GameEffects/Effects/DiplomacyAgendaEnvironment.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2361f00
bool GameEffects::Effects::DiplomacyAgendaEnvironment::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2361b00
const char * DiplomacyAgendaEnvironment::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_ENVIRONMENT"; }

// Linux XP2 RVA 0x2361b10
void DiplomacyAgendaEnvironment::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2361ef0
bool DiplomacyAgendaEnvironment::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2433d90
const char * DiplomacyAgendaEnvironment::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ENVIRONMENT";
}

} // namespace GameEffects::Effects
