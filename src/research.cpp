#include "c6/research.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace c6::research {
namespace {

using Int = std::int32_t;
using Wide = std::int64_t;

// XP2 keeps the low 32 bits of each result. C++20 narrowing preserves those bits.
constexpr Int Wrap(Wide value) {
    return static_cast<Int>(value);
}

constexpr Int Q8(Int whole) {
    return Wrap(Wide{whole} * 256);
}

constexpr Int ScaleByPercentage(Int value_q8, Int percent_q8) {
    return Wrap(Wide{value_q8} * percent_q8 / Q8(100));
}

constexpr Int Divide(Int numerator_q8, Int denominator_q8) {
    return Wrap(Wide{numerator_q8} * 256 / denominator_q8);
}

template <class T>
bool InRange(const std::vector<T>& values, Int index) {
    return index >= 0 && static_cast<std::size_t>(index) < values.size();
}

}  // namespace

GameTechs::GameTechs(Int speed_percent) : economic_(speed_percent) {
    // Reject unsupported speeds before any player state can change.
    (void)economic_.AdjustForGameSpeed(0);
}

const TechNode* GameTechs::GetTechNode(TechId id) const {
    if (id == no_tech) {
        return nullptr;
    }
    if (InRange(nodes, id) && nodes[id].type == id) {
        return &nodes[id];
    }
    const auto node = std::ranges::find(nodes, id, &TechNode::type);
    return node == nodes.end() ? nullptr : &*node;
}

bool GameTechs::HasTech(TechId id) const {
    const auto* node = GetTechNode(id);
    return node && node->active;
}

Int GameTechs::GetTechCost(TechId id, bool base_cost) const {
    const auto* node = GetTechNode(id);
    if (!node || !InRange(definitions, id)) {
        return -1;
    }

    const auto& definition = definitions[id];
    const auto whole = node->cost_q8 >> 8;
    auto cost = Q8(whole == -1 ? definition.cost : whole);
    if (!base_cost) {
        const auto era = definition.era;
        if (era != current_era && InRange(eras, era)
            && InRange(eras, current_era)) {
            const auto change = eras[era].chronology >= eras[current_era].chronology
                ? after_era_percent_change : before_era_percent_change;
            cost = ScaleByPercentage(cost, Q8(Wrap(100LL + change)));
        }
        cost = economic_.AdjustForGameSpeed(cost);
    }
    return cost <= 0 ? 1 : cost >> 8;
}

Int GameTechs::GetBoostValue(const Boost& boost) const {
    return ScaleByPercentage(Q8(GetTechCost(boost.technology)), Q8(boost.percent)) >> 8;
}

Int ComputeTurnsLeft(Int cost, Int progress_q8, Int yield_q8) {
    const auto remaining = Wrap(Wide{Q8(cost)} - progress_q8);
    if (yield_q8 <= 0) {
        return -1;
    }
    if (remaining <= 0) {
        return 1;
    }

    const auto turns = Divide(remaining, yield_q8) >> 8;
    // The final comparison uses single precision, even for a one-tick remainder.
    const float produced = static_cast<float>(turns) * (static_cast<float>(yield_q8) / 256);
    return turns + (static_cast<float>(remaining) / 256 > produced);
}

PlayerTechs::PlayerTechs(const GameTechs& game)
    : acquired(game.definitions.size()), boost_triggered(game.definitions.size()),
      progress_q8(game.definitions.size()) {}

void PlayerTechs::CheckStorage(const GameTechs& game) const {
    const auto count = game.definitions.size();
    if (acquired.size() != count || boost_triggered.size() != count || progress_q8.size() != count) {
        throw std::invalid_argument("player research arrays must match the technology definitions");
    }
}

bool PlayerTechs::HasTech(const GameTechs& game, TechId id) const {
    return InRange(acquired, id) && game.HasTech(id) && acquired[id];
}

bool PlayerTechs::HasBoostBeenTriggered(const GameTechs& game, TechId id) const {
    return InRange(boost_triggered, id) && game.HasTech(id) && boost_triggered[id];
}

Int PlayerTechs::GetResearchProgress(const GameTechs& game, TechId id) const {
    return InRange(progress_q8, id) && game.HasTech(id) ? progress_q8[id] : 0;
}

Int PlayerTechs::GetResearchCost(const GameTechs& game, TechId id) const {
    return game.GetTechCost(id);
}

Int PlayerTechs::GetTurnsLeft(const GameTechs& game, TechId id, Int yield_q8) const {
    if (id == no_tech) {
        return -1;
    }
    const auto progress = Wide{GetResearchProgress(game, id)} + std::max(0, overflow_q8);
    return ComputeTurnsLeft(GetResearchCost(game, id), Wrap(progress), yield_q8);
}

Int PlayerTechs::GetNumTechsResearched(bool include_repeats) const {
    const auto count = std::ranges::count(acquired, true);
    return Wrap(count + (include_repeats ? repeated : 0));
}

Int PlayerTechs::GetPercentCompleteAllTechs(const GameTechs& game) const {
    const auto total = static_cast<Int>(game.definitions.size());
    if (total == 0) {
        return 100;
    }
    const auto count = std::ranges::count_if(game.iteration,
        [&](TechId id) { return HasTech(game, id); });
    return count > total ? 100 : Wrap(count * 100) / total;
}

bool PlayerTechs::MoreToResearch(const GameTechs& game) const {
    return std::ranges::any_of(game.iteration, [&](TechId id) {
        return InRange(game.definitions, id)
            && (game.definitions[id].repeatable || !HasTech(game, id));
    });
}

bool PlayerTechs::IsTechRevealed(const GameTechs& game, TechId id) const {
    if (!InRange(game.definitions, id)) {
        return false;
    }
    if (!game.definitions[id].hidden_until_prereq_complete || HasTech(game, id)
        || HasBoostBeenTriggered(game, id)) {
        return true;
    }
    const auto* node = game.GetTechNode(id);
    return node && node->active && (node->prerequisites.empty()
        || std::ranges::any_of(node->prerequisites, [&](TechId prereq) { return HasTech(game, prereq); }));
}

bool PlayerTechs::CanResearch(const GameTechs& game, TechId id) const {
    const auto* node = game.GetTechNode(id);
    if (!node || !node->active || !IsTechRevealed(game, id)
        || (HasTech(game, id) && !game.definitions[id].repeatable)) {
        return false;
    }
    return std::ranges::all_of(node->prerequisites,
        [&](TechId prereq) { return HasTech(game, prereq); });
}

TechId PlayerTechs::GetResearchingTech() const {
    return queue.empty() ? no_tech : queue.front();
}

bool PlayerTechs::IsResearchingTech(TechId id) const {
    return !queue.empty() && queue.front() == id;
}

void PlayerTechs::SetResearchingTech(const GameTechs& game, TechId id, InsertMode mode) {
    if (!InRange(game.definitions, id) || !game.HasTech(id)) {
        return;
    }
    const bool available = !HasTech(game, id) || game.definitions[id].repeatable;
    switch (mode) {
    case InsertMode::Replace:
        if (available || IsResearchingTech(id)) {
            queue.assign(1, id);
        }
        break;
    case InsertMode::Front:
        if (available && !IsResearchingTech(id)) {
            const auto found = std::ranges::find(queue, id);
            if (found != queue.end()) {
                queue.erase(found);
            }
            queue.insert(queue.begin(), id);
        }
        break;
    case InsertMode::Back:
        if (available && std::ranges::find(queue, id) == queue.end()) {
            queue.push_back(id);
        }
        break;
    }
}

void PlayerTechs::SetResearchingTech(std::vector<TechId> incoming, InsertMode mode) {
    if (queue == incoming) {
        return;
    }
    switch (mode) {
    case InsertMode::Replace:
        queue = std::move(incoming);
        break;
    case InsertMode::Front:
        for (const auto id : incoming) {
            std::erase(queue, id);
        }
        queue.insert(queue.begin(), incoming.begin(), incoming.end());
        break;
    case InsertMode::Back:
        for (const auto id : queue) {
            std::erase(incoming, id);
        }
        queue.insert(queue.end(), incoming.begin(), incoming.end());
        break;
    }
}

void PlayerTechs::SetTech(const GameTechs& game, TechId id, bool value) {
    CheckStorage(game);
    if (!InRange(game.definitions, id) || !game.HasTech(id)) {
        return;
    }
    const bool was_acquired = acquired[id];
    acquired[id] = value;
    if (value && was_acquired && game.definitions[id].repeatable) {
        repeated = Wrap(Wide{repeated} + 1);
    }
}

bool PlayerTechs::SetResearchProgress(const GameTechs& game, TechId id, Int value_q8) {
    CheckStorage(game);
    if (!InRange(game.definitions, id) || !game.HasTech(id)) {
        return false;
    }
    progress_q8[id] = value_q8;
    if (value_q8 < Q8(GetResearchCost(game, id))) {
        return false;
    }

    SetTech(game, id, true);
    progress_q8[id] = 0;
    if (IsResearchingTech(id)) {
        const auto next = std::find_if_not(queue.begin() + 1, queue.end(),
            [&](TechId queued) { return HasTech(game, queued); });
        queue.erase(queue.begin(), next);
    }
    return true;
}

bool PlayerTechs::ChangeResearchProgress(const GameTechs& game, TechId id, Int delta_q8) {
    CheckStorage(game);
    if (!InRange(game.definitions, id) || !game.HasTech(id)
        || (HasTech(game, id) && !game.definitions[id].repeatable)) {
        overflow_q8 = Wrap(Wide{overflow_q8} + delta_q8);
        return false;
    }
    const auto next = Wrap(Wide{progress_q8[id]} + delta_q8);
    const auto cost = Q8(GetResearchCost(game, id));
    if (next > cost) {
        overflow_q8 = Wrap(Wide{next} - cost);
    }
    return SetResearchProgress(game, id, next);
}

bool PlayerTechs::ChangeCurrentResearchProgress(const GameTechs& game, Int delta_q8) {
    return ChangeResearchProgress(game, GetResearchingTech(), delta_q8);
}

void PlayerTechs::DoResearch(const GameTechs& game, Int yield_q8) {
    CheckStorage(game);
    const auto science = Wrap(Wide{yield_q8} + overflow_q8);
    overflow_q8 = 0;
    if (GetResearchingTech() == no_tech) {
        overflow_q8 = science;
    } else {
        ChangeCurrentResearchProgress(game, science);
    }
}

void PlayerTechs::TriggerBoost(const GameTechs& game, TechId id) {
    CheckStorage(game);
    if (!InRange(game.definitions, id) || !game.HasTech(id)
        || HasBoostBeenTriggered(game, id) || HasTech(game, id)) {
        return;
    }

    boost_triggered[id] = true;
    const auto boost = std::ranges::find(game.boosts, id, &Boost::technology);
    if (boost == game.boosts.end()) {
        return;
    }
    const auto cost = Q8(GetResearchCost(game, id));
    if (cost <= 0) {
        return;
    }

    // The engine converts the whole award back into a Q8 ratio before modifying it.
    const auto ratio = Divide(Q8(game.GetBoostValue(*boost)), cost);
    const auto percent = Wrap(Wide{ratio} * 100 + Q8(modified_boost));
    const auto award = Q8(ScaleByPercentage(cost, percent) >> 8);
    const auto remaining = Wrap(Wide{cost} - progress_q8[id]);
    ChangeResearchProgress(game, id, std::min(remaining, award));
}

void PlayerTechs::ReverseBoost(const GameTechs& game, TechId id) {
    CheckStorage(game);
    if (!InRange(game.definitions, id)) {
        throw std::invalid_argument("reversing a boost requires a valid technology index");
    }
    boost_triggered[id] = false;
    SetResearchProgress(game, id, 0);
}

std::vector<TechId> PlayerTechs::BoostCandidates(const GameTechs& game, Int first, Int last) const {
    CheckStorage(game);
    std::vector<TechId> candidates;
    if (!InRange(game.eras, first) || !InRange(game.eras, last)) {
        return candidates;
    }
    for (const auto& era : game.eras) {
        if (era.chronology < game.eras[first].chronology
            || era.chronology > game.eras[last].chronology) {
            continue;
        }
        for (const auto id : era.technologies) {
            if (InRange(game.definitions, id) && game.HasTech(id)
                && !HasTech(game, id) && !HasBoostBeenTriggered(game, id)
                && std::ranges::find(game.boosts, id, &Boost::technology) != game.boosts.end()) {
                candidates.push_back(id);
            }
        }
    }
    return candidates;
}

void PlayerTechs::GrantAllBoostsByEra(const GameTechs& game, Int first, Int last) {
    for (const auto id : BoostCandidates(game, first, last)) {
        TriggerBoost(game, id);
    }
}

void PlayerTechs::GrantRandomBoostsByEra(
    const GameTechs& game, Int count, Int first, Int last, Random& gameplay) {
    auto candidates = BoostCandidates(game, first, last);
    for (Int granted = 0; granted < count && !candidates.empty(); ++granted) {
        const auto index = gameplay.Get(static_cast<std::uint16_t>(candidates.size()));
        const auto selected = candidates[index];
        candidates.erase(candidates.begin() + index);
        TriggerBoost(game, selected);
    }
}

void PlayerTechs::GrantRandomBoostGoodyHut(const GameTechs& game, Int count, Random& gameplay) {
    // The first pass follows the game's iteration vector. The draw pool then
    // follows era definition order and the era's own technology references.
    Int earliest = -1;
    for (const auto id : game.iteration) {
        if (!InRange(game.definitions, id) || HasTech(game, id) || HasBoostBeenTriggered(game, id)) {
            continue;
        }
        const auto era = game.definitions[id].era;
        if (InRange(game.eras, era)
            && (earliest == -1 || game.eras[era].chronology < game.eras[earliest].chronology)
            && std::ranges::find(game.boosts, id, &Boost::technology) != game.boosts.end()) {
            earliest = era;
        }
    }
    GrantRandomBoostsByEra(game, count, earliest, earliest, gameplay);
}

void PlayerTechs::OnPlayerTechResearched(const GameTechs& game, TechId id, PlayerKind source,
    PlayerKind recipient, std::span<const PlayerTechs> alive_majors) {
    if (source != PlayerKind::Major || HasTech(game, id) || recipient != PlayerKind::Other) {
        return;
    }
    const auto needed = std::max<std::size_t>(1, (alive_majors.size() + 1) / 2);
    const auto known = std::ranges::count_if(alive_majors,
        [&](const PlayerTechs& player) { return player.HasTech(game, id); });
    if (static_cast<std::size_t>(known) >= needed) {
        SetResearchProgress(game, id, Q8(GetResearchCost(game, id) - 1));
    }
}

}  // namespace c6::research
