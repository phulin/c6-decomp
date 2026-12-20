#include "GameEffects/Effects/DiplomacyAgendaBlackQueen.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2360fd0
bool GameEffects::Effects::DiplomacyAgendaBlackQueen::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2360bb0
const char * DiplomacyAgendaBlackQueen::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_BLACK_QUEEN"; }

// Linux XP2 RVA 0x2360bc0
void DiplomacyAgendaBlackQueen::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2360fc0
bool DiplomacyAgendaBlackQueen::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433d00
const char * DiplomacyAgendaBlackQueen::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_BLACK_QUEEN";
}

} // namespace GameEffects::Effects
