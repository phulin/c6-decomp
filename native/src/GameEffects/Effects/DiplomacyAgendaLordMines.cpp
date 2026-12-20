#include "GameEffects/Effects/DiplomacyAgendaLordMines.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23632e0
const char * DiplomacyAgendaLordMines::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_LORD_OF_MINES"; }

// Linux XP2 RVA 0x23632f0
void DiplomacyAgendaLordMines::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2363650
bool DiplomacyAgendaLordMines::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433e60
const char * DiplomacyAgendaLordMines::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_LORD_OF_MINES";
}

} // namespace GameEffects::Effects
