#include "GameEffects/Effects/DiplomacyAgendaWithShieldOrOnIt.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23659d0
bool GameEffects::Effects::DiplomacyAgendaWithShieldOrOnIt::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2365140
const char * DiplomacyAgendaWithShieldOrOnIt::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_WITH_SHIELD_OR_ON_IT"; }

// Linux XP2 RVA 0x2365150
void DiplomacyAgendaWithShieldOrOnIt::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2365480
const char * DiplomacyAgendaWithShieldOrOnIt::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int score = int(other) == -1 ? 0 : GetCurrentValue(other);
    if (score > m_iHighScoreThreshold) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_WITH_SHIELD_OR_ON_IT_POSITIVE";
    if (score < m_iLowScoreThreshold) return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_WITH_SHIELD_OR_ON_IT_NEGATIVE";
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_WITH_SHIELD_OR_ON_IT";
}

// Linux XP2 RVA 0x23659c0
bool DiplomacyAgendaWithShieldOrOnIt::Remove(const GameEffects::PlayerReference & object, int modifierId) {
    DiplomacySimpleEffect::Remove(object, modifierId);
    return true;
}

} // namespace GameEffects::Effects
