#include "GameEffects/Effects/DiplomacyAgendaZealot.hpp"
#include "FixedPointT.hpp"
#include "GameCore/City/Instance.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2365a30
const char* DiplomacyAgendaZealot::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_ZEALOT"; }

// Linux XP2 RVA 0x2365a40
void DiplomacyAgendaZealot::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2365a50
bool DiplomacyAgendaZealot::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopRankingDiploMod", 6 * 256));
    m_BottomRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomRankingDiploMod", -6 * 256));
    return true;
}

// Linux XP2 RVA 0x2365b20
bool DiplomacyAgendaZealot::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    if (object->game->GetPlayerManager().IsMajor(object->GetID()) && GetOwner()->GetCities()->Size()) {
        const auto& game = GetOwner()->active_upkeep()->faith.value().game;
        const int founded = GetOwner()->GetReligion()->GetReligionTypeCreated(game);
        if (founded > 0)
            value = object->GetReligion()->GetReligionInMajorityOfCities(game) == founded
                ? m_TopRankingDiploMod : m_BottomRankingDiploMod;
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2365bd0
bool DiplomacyAgendaZealot::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2434010
const char * DiplomacyAgendaZealot::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_ZEALOT";
}

} // namespace GameEffects::Effects
