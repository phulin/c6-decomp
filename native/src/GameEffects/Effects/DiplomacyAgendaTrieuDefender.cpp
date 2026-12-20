#include "GameEffects/Effects/DiplomacyAgendaTrieuDefender.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23650e0
bool GameEffects::Effects::DiplomacyAgendaTrieuDefender::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2364e40
const char * DiplomacyAgendaTrieuDefender::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_TRIEU_DEFENDER"; }

// Linux XP2 RVA 0x2364e50
void DiplomacyAgendaTrieuDefender::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2364fd0
const char * DiplomacyAgendaTrieuDefender::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int value = int(other) == -1 ? 0 : GetCurrentValue(other);
    return value >= 0 ? "LOC_TOOLTIP_SAMPLE_DIPLOMACY_TRIEU_DEFENDER_POSITIVE"
                      : "LOC_TOOLTIP_SAMPLE_DIPLOMACY_TRIEU_DEFENDER_NEGATIVE";
}

// Linux XP2 RVA 0x23650d0
bool DiplomacyAgendaTrieuDefender::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

} // namespace GameEffects::Effects
