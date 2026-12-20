#include "GameCore/AI/ValueManager.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "GameCore/AI/AdjustDiplomaticPointsEffect.hpp"

#include "GameCore/Context/Globals.hpp"
#include "GameCore/Emergency/Manager.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Player/Elimination.hpp"
#include "GameCore/Player/Stats.hpp"
#include "Serialization/GameStream.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c7870
GameEffectAnalysis::AnalysisData* AdjustDiplomaticPointsEffect::InitializeData(
    const GameEffects::ArgumentList& arguments) const {
    auto data = std::make_unique<DiploPointsData>();
    const GameEffects::ArgumentProcessor processor(arguments, {});
    data->m_amount = FixedPoint::FromRaw(processor.GetNumericValue("Amount", 0)).AsInt();
    return data.release();
}

// Linux XP2 RVA 0x20c7960
bool AdjustDiplomaticPointsEffect::Analyze(GameModifierAnalysis& analysis, const AnalysisData* baseData, AiMapChanges&) const {
    const auto* data = static_cast<const DiploPointsData*>(baseData);
    if (!data) return false;
    if (!analysis.Player || analysis.Opponent == PlayerTypes{-1}) return true;
    const auto* world = Context::Globals::GetContext()->GetStream().elimination;
    const Simulation::Victory::DiplomaticPoints defaults{};
    const int required = (world ? world->diplomatic_points : defaults).DiplomaticVictoryPointsRequired();
    const auto yield = PseudoYieldTypes{ValueManager::PseudoYieldIndex("PSEUDOYIELD_DIPLOMATIC_VICTORY_POINT")};
    const auto point = ValueManager::NormalizePseudoYields(FixedPoint{1}, yield, analysis.Player, PlayerTypes{-1});
    const int target = int(analysis.Opponent);
    const int amount = data->m_amount;
    int remaining;
    if (analysis.Player->GetID() == target) {
        if (amount <= 0) return true;
        Simulation::YieldAnalysis::Accumulate(analysis, (point * FixedPoint{2} * FixedPoint{amount}).AsInt());
        const auto* stats = analysis.Player->GetStats();
        if (!stats) return false;
        const int current = stats->GetDiplomaticVictoryPoints().Value().AsInt();
        remaining = std::max(1, int(unsigned(required) - unsigned(current) - unsigned(amount)));
    } else {
        if (amount >= 0) return true;
        const auto* game = analysis.Player->game;
        const auto* other = game ? game->GetPlayer(target) : nullptr;
        const auto* stats = other ? other->GetStats() : nullptr;
        if (!stats) return false;
        const int current = stats->GetDiplomaticVictoryPoints().Value().AsInt();
        Simulation::YieldAnalysis::Accumulate(analysis, int(0u - unsigned((point * FixedPoint{amount}).AsInt())));
        remaining = std::max(1, int(unsigned(required) - unsigned(current) + unsigned(amount)));
        std::vector<const Emergency::Instance*> active;
        const auto* manager = game->components ? Emergency::Manager::Get(*game->components) : nullptr;
        if (manager) {
            const auto& session = manager->Session();
            session.emergencies.GetCurrentEmergencies(active, session.current_turn);
        } else if (const auto* state = game->player_lifecycle.diplomacy; state && state->emergencies) {
            state->emergencies->GetCurrentEmergencies(active, game->GetCurrentGameTurn());
        }
        for (const auto* emergency : active)
            if (emergency->IsPlayerInTopScoreBracket(target)) remaining = std::max(1, remaining - 1);
    }
    const FixedPoint square{int(unsigned(remaining) * unsigned(remaining))};
    Simulation::YieldAnalysis::Accumulate(analysis, (point * FixedPoint{required} / square).AsInt());
    return true;
}

// Linux XP2 RVA 0x20de930
AdjustDiplomaticPointsEffect::DiploPointsData::DiploPointsData() = default;

// Linux XP2 RVA 0x20e15d0
AdjustDiplomaticPointsEffect::DiploPointsData::~DiploPointsData() = default;

} // namespace GameCore::AI
