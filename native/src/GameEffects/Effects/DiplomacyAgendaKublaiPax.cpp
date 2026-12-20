#include "GameEffects/Effects/DiplomacyAgendaKublaiPax.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2362d70
bool GameEffects::Effects::DiplomacyAgendaKublaiPax::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2362870
const char * DiplomacyAgendaKublaiPax::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_KUBLAI_PAX"; }

// Linux XP2 RVA 0x2362880
void DiplomacyAgendaKublaiPax::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2362a50
const char * DiplomacyAgendaKublaiPax::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    return int(other) != -1 && GetCurrentValue(other) < 0
        ? "LOC_TOOLTIP_SAMPLE_DIPLOMACY_KUBLAI_PAX_NEGATIVE"
        : "LOC_TOOLTIP_SAMPLE_DIPLOMACY_KUBLAI_PAX_POSITIVE";
}

// Linux XP2 RVA 0x2362d60
bool DiplomacyAgendaKublaiPax::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

} // namespace GameEffects::Effects
