#include "GameEffects/Effects/DiplomacyAgendaAyyubidDynasty.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameEffects/ArgumentProcessor.hpp"
#include "GameEffects/EffectParameters.hpp"
#include "GameEffects/TypeInfo.hpp"
#include "GameEffects/TypeInfoArgument.hpp"

// Linux XP2 RVA 0x2360ac0
bool GameEffects::Effects::DiplomacyAgendaAyyubidDynasty::SupportsRemove() const {
    return false;
}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2360750
const char * DiplomacyAgendaAyyubidDynasty::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_AYYUBID_DYNASTY"; }

// Linux XP2 RVA 0x2360760
void DiplomacyAgendaAyyubidDynasty::GetTypeInfo(GameEffects::TypeInfo &) {}

// Linux XP2 RVA 0x2360ab0
bool DiplomacyAgendaAyyubidDynasty::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433cd0
const char * DiplomacyAgendaAyyubidDynasty::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_AYYUBID_DYNASTY";
}

// Linux XP2 RVA 0x2360770
bool DiplomacyAgendaAyyubidDynasty::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_HasBuildingBonus = args.GetNumericValue("HasBuildingBonus", 8).AsInt();
    m_StartedOtherReligionPenalty = args.GetNumericValue("StartedOtherReligionPenalty", -4).AsInt();
    m_FightingOurReligionPenalty = args.GetNumericValue("FightingOurReligionPenalty", -8).AsInt();
    return true;
}

} // namespace GameEffects::Effects
