#include "GameEffects/Effects/DiplomacyAgendaFlatEarther.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Districts.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Player/Districts.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23da5c0
const char * DiplomacyAgendaFlatEarther::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_FLAT_EARTHER"; }

// Linux XP2 RVA 0x23da5d0
void DiplomacyAgendaFlatEarther::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23da8b0
bool DiplomacyAgendaFlatEarther::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2438920
const char * DiplomacyAgendaFlatEarther::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_FLAT_EARTHER";
}

} // namespace GameEffects::Effects
