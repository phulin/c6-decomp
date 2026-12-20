#include "GameEffects/Effects/DiplomacyAgendaParanoid.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Context/Globals.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x23645c0
bool GameEffects::Effects::DiplomacyAgendaParanoid::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23641a0
const char * DiplomacyAgendaParanoid::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_PARANOID"; }

// Linux XP2 RVA 0x23641b0
void DiplomacyAgendaParanoid::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x23645b0
bool DiplomacyAgendaParanoid::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433f40
const char * DiplomacyAgendaParanoid::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_PARANOID";
}

} // namespace GameEffects::Effects
