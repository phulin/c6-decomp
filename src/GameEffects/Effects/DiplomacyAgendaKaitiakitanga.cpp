#include "GameEffects/Effects/DiplomacyAgendaKaitiakitanga.hpp"
#include "FixedPointT.hpp"
#include "GameCore/Game/Climate/Manager.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Stats.hpp"
#include "GameEffects/ArgumentProcessor.hpp"

#include <algorithm>

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23daca0
const char* DiplomacyAgendaKaitiakitanga::GetTypeName() { return "EFFECT_DIPLOMACY_AGENDA_KAITIAKITANGA"; }

// Linux XP2 RVA 0x23dacb0
void DiplomacyAgendaKaitiakitanga::GetTypeInfo(GameEffects::TypeInfo&) {}

// Linux XP2 RVA 0x23dacc0
bool DiplomacyAgendaKaitiakitanga::DiplomacySimpleEffect_Initialize(const GameEffects::EffectParameters & parameters) {
    const ArgumentProcessor args(parameters);
    m_TopPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopPercentage", 60 * 256)) * 0.01f;
    m_BottomPercentage = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomPercentage", 40 * 256)) * 0.01f;
    m_TopRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("TopRankingDiploMod", 8 * 256));
    m_BottomRankingDiploMod = GameCore::FixedPoint::AsInt(args.GetNumericValue("BottomRankingDiploMod", -8 * 256));
    return true;
}

// Linux XP2 RVA 0x23dae50
bool DiplomacyAgendaKaitiakitanga::Apply(const GameEffects::PlayerReference & object, int modifierId) {
    int value = 0;
    const auto& manager = object->game->GetPlayerManager();
    if (manager.IsMajor(object->GetID())) {
        const auto& stats = *GetOwner()->GetStats();
        const int subject = object->GetID();
        const int removed = stats.GetMetOtherPlayerPlotFeatureRemovedCount(subject);
        int count = 1, total = 1, categories = 1;
        for (const int id : manager.GetAliveMajors()) {
            if (id == subject || !manager.IsMajor(id)) continue;
            ++count;
            total += stats.GetMetOtherPlayerPlotFeatureRemovedCount(id) <= removed;
        }
        // Removing features always contributes. Other ranks only count with a positive world total.
        const auto include = [&](auto measure, bool lower) {
            const int current = measure(subject);
            unsigned sum = current;
            int rank = 1;
            for (const int id : manager.GetAliveMajors()) {
                if (id == subject || !manager.IsMajor(id)) continue;
                rank += lower ? measure(id) <= current : measure(id) > current;
                sum += measure(id);
            }
            if (int(sum) > 0) {
                total += rank;
                ++categories;
            }
        };
        include([&](int id) { return stats.GetMetOtherPlayerPlacedForestCount(id); }, false);
        include([&](int id) { return stats.GetMetOtherPlayerParkConstructedCount(id); }, false);
        const auto* components = object->game->components;
        const auto* climate = components ? GameCore::Game::Climate::Manager::Get(*components) : nullptr;
        include([&](int id) { return climate ? climate->GetPlayerCO2Footprint(id, false) : 0; }, true);
        const int rank = total / categories;
        if (count > 1 && (removed > 0 || categories > 1)) {
            const int cutoff = std::max(1, int((1.f - m_TopPercentage) * count));
            if (rank <= cutoff) value = m_TopRankingDiploMod;
            else if (rank >= (1.f - m_BottomPercentage) * count) value = m_BottomRankingDiploMod;
        }
    }
    SetModifierValue(value);
    DiplomacySimpleEffect::Apply(object, modifierId);
    return true;
}

// Linux XP2 RVA 0x23db3c0
bool DiplomacyAgendaKaitiakitanga::Remove(const GameEffects::PlayerReference &, int) { return true; }

// Linux XP2 RVA 0x2438980
const char * DiplomacyAgendaKaitiakitanga::GetEffectNameTextKey(GameCore::PlayerTypes) const {
    return "LOC_TOOLTIP_SAMPLE_DIPLOMACY_KAITIAKITANGA";
}

} // namespace GameEffects::Effects
