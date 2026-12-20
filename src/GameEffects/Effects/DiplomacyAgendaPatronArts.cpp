#include "GameEffects/Effects/DiplomacyAgendaPatronArts.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23db8f0
const char* DiplomacyAgendaPatronArts::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_PATRON_OF_ARTS"; }

// Linux XP2 RVA 0x23db900
void DiplomacyAgendaPatronArts::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23db910
bool DiplomacyAgendaPatronArts::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopPercentage", 70 * 256)) * 0.01f;
    m_BottomPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomPercentage", 30 * 256)) * 0.01f;
    m_TopRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopRankingDiploMod", -8 * 256));
    m_BottomRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomRankingDiploMod", 8 * 256));
    return true;
}

// Linux XP2 RVA 0x23dbaa0
bool DiplomacyAgendaPatronArts::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    const auto& manager = object->game->GetPlayerManager();
    if (manager.IsMajor(object->GetID())) {
        const int owner = GetOwner()->GetStats()->GetNumGreatWorks();
        const int subject = object->GetStats()->GetNumGreatWorks();
        int rank = 1, count = 1;
        for (const int id : manager.GetAliveMajors()) {
            if (id == object->GetID() || !manager.IsMajor(id)) continue;
            ++count;
            rank += manager.GetPlayer(id)->GetStats()->GetNumGreatWorks() > subject;
        }
        if (count > 1) {
            const int cutoff = std::max(1, int((1.f - m_TopPercentage) * count));
            if (subject > 0 && rank <= cutoff) value = m_TopRankingDiploMod;
            else if (owner > 0 && rank >= (1.f - m_BottomPercentage) * count) value = m_BottomRankingDiploMod;
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23dbc60
bool DiplomacyAgendaPatronArts::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x24389e0
const char * DiplomacyAgendaPatronArts::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_PATRON_OF_ARTS";
}

} // namespace GameEffects::Effects
