#pragma once

#include "GameCore/AI/CivicAnalysis.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Game/Eras.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Quests/Upkeep.hpp"
#include "Simulation/YieldAnalysis.hpp"

#include <type_traits>

namespace Simulation::ResearchAnalysis {

template<class Rules>
const Rules& ResearchRules(const GameCore::Player::Instance& player) {
    if constexpr (std::is_same_v<Rules, GameCore::Game::Culture>) {
        return GameCore::AI::civicRules(player);
    } else {
        const auto* game = player.game;
        if (game && game->components)
            if (const auto* rules = Rules::Get(*game->components)) return *rules;
        if (const auto* upkeep = player.active_upkeep()) return upkeep->tech_rules;
        if (game && game->grants) return game->grants->techs;
        throw std::logic_error("missing technology rules for boost analysis");
    }
}

template<class Rules, class State>
bool Available(const Rules& rules, const State& state, int id) {
    if constexpr (std::is_same_v<Rules, GameCore::Game::Culture>)
        return !state.HasCivic(rules, id) && !state.HasBoostBeenTriggered(rules, id);
    else
        return !state.HasTech(rules, id) && !state.HasBoostBeenTriggered(rules, id);
}

template<class Rules, class State, class Rows>
int CountAvailable(const GameCore::Player::Instance& player, const State& state, const Rows& rows) {
    const auto& rules = ResearchRules<Rules>(player);
    const auto& eras = GameCore::Definitions::GetEraDefinitions();
    const auto* world = player.game && player.game->components
        ? GameCore::Game::Eras::Get(*player.game->components) : nullptr;
    const auto* current = eras.At(world ? int(world->GetCurrentEra()) : rules.current_era);
    if (!current) throw std::logic_error("missing game era for boost analysis");
    int count = 0;
    for (const auto& row : rows) {
        if (!Available(rules, state, row->GetCollectionIndex())) continue;
        const auto* era = eras.At(row->GetEraReference());
        if (era && era->GetChronologyIndex() <= current->GetChronologyIndex()) ++count;
    }
    return count;
}

struct BoostTotal {
    GameCore::FixedPoint value{};
    int count{};
};

template<class Rules, class State, class Collection>
BoostTotal SumBoosts(const GameCore::Player::Instance& player, const State& state,
                     GameCore::EraTypes first, GameCore::EraTypes last, Collection collection) {
    const auto& eras = GameCore::Definitions::GetEraDefinitions();
    const auto* start = eras.At(unsigned(first));
    const auto* end = eras.At(unsigned(last));
    BoostTotal total;
    if (!start || !end) return total;
    const auto& rules = ResearchRules<Rules>(player);
    const auto add = [&](const auto& boost) {
        total.value += GameCore::FixedPoint{rules.GetBoostValue(boost)};
        ++total.count;
    };
    for (const auto& era : eras) {
        if (era->GetChronologyIndex() < start->GetChronologyIndex() ||
            era->GetChronologyIndex() > end->GetChronologyIndex()) continue;
        for (const auto* row : ((*era).*collection)()) {
            if (!row) continue;
            const int id = row->GetCollectionIndex();
            if (!rules.HasBoost(id) || !Available(rules, state, id)) continue;
            // Indexed references preserve duplicates. Detached graphs can omit the index list.
            const auto& refs = [&]() -> const auto& {
                if constexpr (std::is_same_v<Rules, GameCore::Game::Culture>) return row->GetBoostCollectionRef();
                else return row->GetBoostCollectionReference();
            }();
            if (refs) {
                for (int index : *refs)
                    if (unsigned(index) < rules.boosts.size()) add(rules.boosts[index]);
            } else {
                for (const auto& boost : rules.boosts) {
                    if constexpr (std::is_same_v<Rules, GameCore::Game::Culture>) {
                        if (boost.civic == id) add(boost);
                    } else if (boost.GetTechnologyReference() == id) add(boost);
                }
            }
        }
    }
    return total;
}

} // namespace Simulation::ResearchAnalysis
