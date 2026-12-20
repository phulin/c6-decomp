#include "GameEffects/Effects/DiplomacyAgendaCanadianExpeditionary.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23da270
const char* DiplomacyAgendaCanadianExpeditionary::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_CANADIAN_EXPEDITIONARY"; }

// Linux XP2 RVA 0x23da280
void DiplomacyAgendaCanadianExpeditionary::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23da290
bool DiplomacyAgendaCanadianExpeditionary::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopPercentage", 70 * 256)) * 0.01f;
    m_BottomPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomPercentage", 30 * 256)) * 0.01f;
    m_TopRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopRankingDiploMod", 8 * 256));
    m_BottomRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomRankingDiploMod", -8 * 256));
    return true;
}

// Linux XP2 RVA 0x23da420
bool DiplomacyAgendaCanadianExpeditionary::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    const auto& manager = object->game->GetPlayerManager();
    if (manager.IsMajor(object->GetID())) {
        const int ours = GetOwner()->GetStats()->GetEmergenciesJoined();
        const int theirs = object->GetStats()->GetEmergenciesJoined();
        int rank = 1, count = 1;
        for (const int id : manager.GetAliveMajors()) {
            if (id == object->GetID() || !manager.IsMajor(id)) continue;
            ++count;
            if (manager.GetPlayer(id)->GetStats()->GetEmergenciesJoined() > theirs) ++rank;
        }
        if (count > 1) {
            if (theirs > 0) value = m_TopRankingDiploMod;
            else if (ours > 0 && rank >= (1.0f - m_BottomPercentage) * count) value = m_BottomRankingDiploMod;
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23da5b0
bool DiplomacyAgendaCanadianExpeditionary::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x24388f0
const char * DiplomacyAgendaCanadianExpeditionary::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_CANADIAN_EXPEDITIONARY";
}

} // namespace GameEffects::Effects
