#include "GameEffects/Effects/DiplomacyAgendaLordMines.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Treasury.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23632e0
const char* DiplomacyAgendaLordMines::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_LORD_OF_MINES"; }

// Linux XP2 RVA 0x23632f0
void DiplomacyAgendaLordMines::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x2363300
bool DiplomacyAgendaLordMines::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopPercentage", 65 * 256)) * 0.01f;
    m_BottomPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomPercentage", 30 * 256)) * 0.01f;
    m_TopRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopRankingDiploMod", 6 * 256));
    m_BottomRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomRankingDiploMod", -6 * 256));
    return true;
}

// Linux XP2 RVA 0x2363490
bool DiplomacyAgendaLordMines::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    const auto& manager = object->game->GetPlayerManager();
    if (manager.IsMajor(object->GetID())) {
        (void)GetOwner()->GetTreasury()->GetLastIncome();
        const int subject = object->GetTreasury()->GetLastIncome();
        int rank = 1, count = 1;
        for (const int id : manager.GetAliveMajors()) {
            if (id == object->GetID() || !manager.IsMajor(id)) continue;
            ++count;
            rank += manager.GetPlayer(id)->GetTreasury()->GetLastIncome() > subject;
        }
        if (count > 1) {
            const int cutoff = std::max(1, int((1.f - m_TopPercentage) * count));
            if (rank <= cutoff) value = m_TopRankingDiploMod;
            else if (rank >= (1.f - m_BottomPercentage) * count) value = m_BottomRankingDiploMod;
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x2363650
bool DiplomacyAgendaLordMines::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2433e60
const char * DiplomacyAgendaLordMines::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_LORD_OF_MINES";
}

} // namespace GameEffects::Effects
