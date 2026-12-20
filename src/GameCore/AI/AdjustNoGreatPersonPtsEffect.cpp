#include "GameCore/AI/ValueManager.hpp"
#include "GameCore/Player/Diplomacy/Contact.hpp"
#include "Simulation/Diplomacy/DiplomacyState.hpp"
#include "GameCore/AI/AdjustNoGreatPersonPtsEffect.hpp"

#include "GameCore/Game/DiplomaticRelations.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Player/Diplomacy.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "Simulation/YieldAnalysis.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20c9cf0
GameEffectAnalysis::AnalysisData* AdjustNoGreatPersonPtsEffect::InitializeData(
    const GameEffects::ArgumentList&) const {
    return nullptr;
}

// Linux XP2 RVA 0x20c9d00
bool AdjustNoGreatPersonPtsEffect::Analyze(
    GameModifierAnalysis& analysis, const AnalysisData*, AiMapChanges&) const {
    if (!analysis.Player) return false;
    if (analysis.Player->GetID() != int(analysis.Opponent)) return true;
    const auto* game = analysis.Player->game;
    if (!game) return false;
    FixedPoint amount{0};
    for (int id : game->GetAliveMajors()) {
        const auto& other = game->players[id];
        if (&other != analysis.Player) {
            const auto* diplomacy = analysis.Player->GetDiplomacy();
            const auto* relations = game->components ? Game::DiplomaticRelations::Get(*game->components) : nullptr;
            if (!relations && game->player_lifecycle.diplomacy)
                relations = &game->player_lifecycle.diplomacy->contacts.relations;
            if (!diplomacy || !relations) return false;
            if (diplomacy->HasAllied(other.GetID(), *relations)) continue;
        }
        const auto* points = other.GetGreatPeoplePoints();
        if (!points) return false;
        const auto earned = FixedPoint::FromRaw(points->GetPointsEarnedThisTurn(int(analysis.GreatPersonClass)));
        if (&other == analysis.Player) amount -= earned * FixedPoint{2};
        else amount += earned;
    }
    const auto gold = YieldTypes(Definitions::GetYieldDefinitions().FindIndex("YIELD_GOLD"));
    const auto income = ValueManager::NormalizeYields(amount, gold, analysis.Player);
    const auto value = ValueManager::DiscountTimedIncomeStream(
        income, FixedPoint{analysis.DiscountRate}, analysis.StartTurn, analysis.TimeHorizon);
    Simulation::YieldAnalysis::Accumulate(analysis, value.AsInt());
    return true;
}

} // namespace GameCore::AI
