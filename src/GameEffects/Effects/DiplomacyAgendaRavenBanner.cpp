#include "GameEffects/Effects/DiplomacyAgendaRavenBanner.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23dbc70
const char* DiplomacyAgendaRavenBanner::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_RAVEN_BANNER"; }

// Linux XP2 RVA 0x23dbc80
void DiplomacyAgendaRavenBanner::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23dbc90
bool DiplomacyAgendaRavenBanner::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopPercentage", 70 * 256)) * 0.01f;
    m_BottomPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomPercentage", 30 * 256)) * 0.01f;
    m_TopRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopRankingDiploMod", 8 * 256));
    m_BottomRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomRankingDiploMod", -8 * 256));
    return true;
}

// Linux XP2 RVA 0x23dbe20
bool DiplomacyAgendaRavenBanner::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    const auto& manager = object->game->GetPlayerManager();
    if (manager.IsMajor(object->GetID())) {
        const int ours = GetOwner()->GetStats()->GetGoldSpentLevying();
        const int theirs = object->GetStats()->GetGoldSpentLevying();
        int rank = 1, count = 1;
        for (const int id : manager.GetAliveMajors()) {
            if (id == object->GetID() || !manager.IsMajor(id)) continue;
            ++count;
            if (manager.GetPlayer(id)->GetStats()->GetGoldSpentLevying() > theirs) ++rank;
        }
        if (count > 1) {
            const int cutoff = std::max(1, static_cast<int>((1.0f - m_TopPercentage) * count));
            if (theirs > 0 && rank <= cutoff) value = m_TopRankingDiploMod;
            else if (ours > 0 && rank >= (1.0f - m_BottomPercentage) * count) value = m_BottomRankingDiploMod;
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23dbfe0
bool DiplomacyAgendaRavenBanner::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2438a10
const char * DiplomacyAgendaRavenBanner::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_RAVEN_BANNER";
}

} // namespace GameEffects::Effects
