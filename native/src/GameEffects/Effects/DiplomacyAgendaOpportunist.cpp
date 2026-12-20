#include "GameEffects/Effects/DiplomacyAgendaOpportunist.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2363cd0
bool GameEffects::Effects::DiplomacyAgendaOpportunist::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23639a0
const char * DiplomacyAgendaOpportunist::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_OPPORTUNIST"; }

// Linux XP2 RVA 0x23639b0
void DiplomacyAgendaOpportunist::GetTypeInfo(GameEffects::TypeInfo & info) {
    info.Argument("RecentSurpriseWarBonus")
        .ArgumentType("int")
        .DefaultValue("15");
    info.Argument("SurpriseWarDegradeTurns")
        .ArgumentType("int")
        .DefaultValue("3");
    info.Argument("EachSurpriseWarBonus")
        .ArgumentType("int")
        .DefaultValue("1");
    info.Argument("NeverSurpriseWarPenalty")
        .ArgumentType("int")
        .DefaultValue("-6");
}

// Linux XP2 RVA 0x2363a70
const char * DiplomacyAgendaOpportunist::GetEffectNameTextKey(GameCore::PlayerTypes other) const {
    const int value = int(other) == -1 ? 0 : GetCurrentValue(other);
    return value > 0 ? "LOC_DIPLO_MODIFIER_BACKSTABBER_USED_SURPRISE_WAR"
                      : "LOC_DIPLO_MODIFIER_BACKSTABBER_NOT_AT_WAR";
}

// Linux XP2 RVA 0x2363cc0
bool DiplomacyAgendaOpportunist::Remove(const GameEffects::PlayerReference &, int) {
    return true;
}

} // namespace GameEffects::Effects
