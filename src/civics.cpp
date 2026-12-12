#include "c6/civics.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace c6::civics {
namespace {

using Int = std::int32_t;
using Wide = std::int64_t;

constexpr Int Wrap(Wide value) {
    return static_cast<Int>(value);
}

constexpr Int Q8(Int whole) {
    return Wrap(Wide{whole} * 256);
}

constexpr Int Scale(Int amount_q8, Int percent_q8) {
    return Wrap(Wide{amount_q8} * percent_q8 / Q8(100));
}

template<class T>
bool Valid(const std::vector<T>& values, Int index) {
    return index >= 0 && static_cast<std::size_t>(index) < values.size();
}

template<class Grant>
void Draw(std::vector<CivicId>& pool, Int count, Random& gameplay, Grant grant) {
    for (Int draw = 0; draw < count && !pool.empty(); ++draw) {
        const auto index = gameplay.Get(static_cast<std::uint16_t>(pool.size()));
        const CivicId id = pool[index];
        pool.erase(pool.begin() + index);
        grant(id);
    }
}

}  // namespace

GameCulture::GameCulture(Int speed_percent) : economic_(speed_percent) {
    (void)economic_.AdjustForGameSpeed(0);
}

const CivicNode* GameCulture::GetCivicNode(CivicId id) const {
    if (id == no_civic) {
        return nullptr;
    }
    if (Valid(nodes, id) && nodes[id].type == id) {
        return &nodes[id];
    }
    const auto match = std::ranges::find(nodes, id, &CivicNode::type);
    return match == nodes.end() ? nullptr : &*match;
}

bool GameCulture::HasCivic(CivicId id) const {
    const auto* node = GetCivicNode(id);
    return node && node->active;
}

Int GameCulture::GetCivicCost(CivicId id, bool base_cost) const {
    const auto* node = GetCivicNode(id);
    if (!node || !Valid(definitions, id)) {
        return -1;
    }
    const auto& civic = definitions[id];
    const Int whole = node->cost_q8 >> 8;
    Int cost = Q8(whole == -1 ? civic.cost : whole);
    if (!base_cost) {
        if (current_era != civic.era && Valid(eras, current_era) && Valid(eras, civic.era)) {
            const bool later = eras[civic.era].chronology >= eras[current_era].chronology;
            const Int change = later ? after_era_percent_change : before_era_percent_change;
            cost = Scale(cost, Q8(Wrap(100LL + change)));
        }
        cost = economic_.AdjustForGameSpeed(cost);
    }
    return cost <= 0 ? 1 : cost >> 8;
}

Int GameCulture::GetBoostValue(const Boost& boost) const {
    return Scale(Q8(GetCivicCost(boost.civic)), Q8(boost.percent)) >> 8;
}

PlayerCulture::PlayerCulture(const GameCulture& game)
    : acquired(game.definitions.size()), boost_triggered(game.definitions.size()),
      progress_q8(game.definitions.size()) {}

void PlayerCulture::CheckStorage(const GameCulture& game) const {
    const auto n = game.definitions.size();
    if (acquired.size() != n || boost_triggered.size() != n || progress_q8.size() != n) {
        throw std::invalid_argument("player culture arrays must match the civic definitions");
    }
}

// Linux XP2 RVA 0x203f060
Int PlayerCulture::GetStaycationers() const {
    return staycationers;
}

// Linux XP2 RVA 0x27cb400
Int PlayerCulture::GetLifetimeCulture() const {
    return lifetime_culture_q8;
}

// Linux XP2 RVA 0x27cb5b0
bool PlayerCulture::CivicCompletedThisTurn() const {
    return completed_this_turn;
}

// Linux XP2 RVA 0x27cb5c0
CivicId PlayerCulture::GetCivicCompletedThisTurn() const {
    return completed_civic;
}

// Linux XP2 RVA 0x27cb5d0
bool PlayerCulture::GovernmentChangeConsidered() const {
    return government_change_considered;
}

bool PlayerCulture::HasCivic(const GameCulture& game, CivicId id) const {
    return Valid(acquired, id) && game.HasCivic(id) && acquired[id];
}

bool PlayerCulture::HasBoostBeenTriggered(const GameCulture& game, CivicId id) const {
    return Valid(boost_triggered, id) && game.HasCivic(id) && boost_triggered[id];
}

Int PlayerCulture::GetCulturalProgress(const GameCulture& game, CivicId id) const {
    return Valid(progress_q8, id) && game.HasCivic(id) ? progress_q8[id] : 0;
}

Int PlayerCulture::GetCultureCost(const GameCulture& game, CivicId id) const {
    return game.GetCivicCost(id);
}

Int PlayerCulture::GetTurnsLeft(const GameCulture& game, CivicId id, Int yield_q8) const {
    if (id == no_civic) {
        return -1;
    }
    const auto progress = Wrap(Wide{GetCulturalProgress(game, id)} + overflow_q8);
    return research::ComputeTurnsLeft(GetCultureCost(game, id), progress, yield_q8);
}

Int PlayerCulture::EstimateTurnsTo(const GameCulture& game, CivicId id, Int yield_q8) const {
    // XP2 sums every path in the prerequisite DAG, including common ancestors.
    std::vector<bool> visiting(game.definitions.size());
    const auto estimate = [&](auto&& self, CivicId target) -> Int {
        if (!Valid(game.definitions, target) || !game.HasCivic(target) || HasCivic(game, target)) {
            return 0;
        }
        if (visiting[target]) {
            throw std::invalid_argument("cyclic civic prerequisites");
        }
        visiting[target] = true;
        Int total = 0;
        for (const auto prereq : game.GetCivicNode(target)->prerequisites) {
            total = Wrap(Wide{total} + self(self, prereq));
        }
        visiting[target] = false;
        const auto turns = GetTurnsLeft(game, target, yield_q8);
        return Wrap(Wide{total} + (turns < 0 ? 10LL * GetCultureCost(game, target) : turns));
    };
    return estimate(estimate, id);
}

Int PlayerCulture::GetNumCivicsCompleted(const GameCulture& game, bool repeats) const {
    Int count = repeats ? repeated : 0;
    for (std::size_t i = 0; i < game.definitions.size(); ++i) {
        if (HasCivic(game, static_cast<CivicId>(i))) {
            count = Wrap(Wide{count} + 1);
        }
    }
    return count;
}

Int PlayerCulture::GetPercentCompleteAllCivics(const GameCulture& game) const {
    const auto n = static_cast<Int>(game.definitions.size());
    const auto owned = std::ranges::count_if(game.iteration,
        [&](CivicId id) { return HasCivic(game, id); });
    return n == 0 || owned > n ? 100 : Wrap(owned * 100) / n;
}

bool PlayerCulture::MoreCivics(const GameCulture& game) const {
    return std::ranges::any_of(game.iteration, [&](CivicId id) {
        return Valid(game.definitions, id)
            && (game.definitions[id].repeatable || !HasCivic(game, id));
    });
}

bool PlayerCulture::IsCivicRevealed(const GameCulture& game, CivicId id) const {
    if (!Valid(game.definitions, id)) {
        return false;
    }
    if (!game.definitions[id].hidden_until_prereq_complete || HasCivic(game, id)
        || HasBoostBeenTriggered(game, id)) {
        return true;
    }
    const auto* node = game.GetCivicNode(id);
    return node && node->active && (node->prerequisites.empty()
        || std::ranges::any_of(node->prerequisites, [&](CivicId p) { return HasCivic(game, p); }));
}

bool PlayerCulture::CanProgress(const GameCulture& game, CivicId id) const {
    const auto* node = game.GetCivicNode(id);
    return node && node->active && IsCivicRevealed(game, id)
        && (!HasCivic(game, id) || game.definitions[id].repeatable)
        && std::ranges::all_of(node->prerequisites, [&](CivicId p) { return HasCivic(game, p); });
}

CivicId PlayerCulture::GetProgressingCivic() const {
    return queue.empty() ? no_civic : queue.front();
}

bool PlayerCulture::IsProgressingCivic(CivicId id) const {
    return !queue.empty() && queue.front() == id;
}

void PlayerCulture::SetProgressingCivic(const GameCulture& game, CivicId id, InsertMode mode) {
    if (!Valid(game.definitions, id) || !game.HasCivic(id)) {
        return;
    }
    const bool available = !HasCivic(game, id) || game.definitions[id].repeatable;
    switch (mode) {
    case InsertMode::Replace:
        if (available || IsProgressingCivic(id)) {
            queue.assign(1, id);
        }
        break;
    case InsertMode::Front:
        if (available && !IsProgressingCivic(id)) {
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

void PlayerCulture::SetProgressingCivic(std::vector<CivicId> incoming, InsertMode mode) {
    if (incoming == queue) {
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

void PlayerCulture::SetCivic(const GameCulture& game, CivicId id, bool value) {
    CheckStorage(game);
    if (!Valid(acquired, id)) {
        return;
    }
    // The raw civic bit changes before checking graph activity.
    const bool owned = acquired[id];
    acquired[id] = value;
    if (game.HasCivic(id) && value && owned && game.definitions[id].repeatable) {
        repeated = Wrap(Wide{repeated} + 1);
    }
}

bool PlayerCulture::SetCulturalProgress(const GameCulture& game, CivicId id, Int value_q8) {
    CheckStorage(game);
    if (!Valid(progress_q8, id) || !game.HasCivic(id)) {
        return false;
    }
    const Int cost = Q8(GetCultureCost(game, id));
    const Int capped = std::min(value_q8, cost);
    const Int gain = Wrap(Wide{capped} - progress_q8[id]);
    progress_q8[id] = capped;
    if (gain > 0) {
        lifetime_culture_q8 = Wrap(Wide{lifetime_culture_q8} + gain);
        staycationers = game.culture_per_citizen > 0
            ? Wrap(Wide{lifetime_culture_q8 >> 8} / game.culture_per_citizen
                - total_tourists_from_my_civ)
            : 0;
    }
    if (capped < cost) {
        return false;
    }

    SetCivic(game, id, true);
    progress_q8[id] = 0;
    completed_this_turn = true;
    completed_civic = id;
    if (IsProgressingCivic(id)) {
        const auto next = std::find_if_not(queue.begin() + 1, queue.end(),
            [&](CivicId queued) { return HasCivic(game, queued); });
        queue.erase(queue.begin(), next);
    }
    return true;
}

bool PlayerCulture::ChangeCulturalProgress(const GameCulture& game, CivicId id, Int delta_q8) {
    CheckStorage(game);
    if (!Valid(progress_q8, id) || !game.HasCivic(id)
        || (HasCivic(game, id) && !game.definitions[id].repeatable)) {
        overflow_q8 = Wrap(Wide{overflow_q8} + delta_q8);
        return false;
    }
    const Int next = Wrap(Wide{progress_q8[id]} + delta_q8);
    const Int cost = Q8(GetCultureCost(game, id));
    if (next > cost) {
        overflow_q8 = Wrap(Wide{next} - cost);
    }
    return SetCulturalProgress(game, id, next);
}

bool PlayerCulture::ChangeCurrentCulturalProgress(const GameCulture& game, Int delta_q8) {
    return ChangeCulturalProgress(game, GetProgressingCivic(), delta_q8);
}

void PlayerCulture::DoCulture(const GameCulture& game, Int yield_q8,
    bool anarchy_ended, bool dark_or_golden_age_started) {
    CheckStorage(game);
    completed_civic = no_civic;
    government_change_considered = false;
    if (anarchy_ended) {
        completed_this_turn = true;
    }
    const Int available = Wrap(Wide{yield_q8} + overflow_q8);
    overflow_q8 = 0;
    if (GetProgressingCivic() == no_civic) {
        completed_this_turn = true;
        overflow_q8 = available;
    } else {
        ChangeCurrentCulturalProgress(game, available);
    }
    if (dark_or_golden_age_started) {
        completed_this_turn = true;
    }
}

void PlayerCulture::DoEndTurn() {
    completed_this_turn = false;
}

void PlayerCulture::OnPlayerCivicCulturevated(const GameCulture& game, CivicId id,
    PlayerKind source, PlayerKind recipient, std::span<const PlayerCulture> alive_majors) {
    if (source != PlayerKind::Major || HasCivic(game, id) || recipient != PlayerKind::Other) {
        return;
    }
    const auto needed = std::max<std::size_t>(1, (alive_majors.size() + 1) / 2);
    const auto known = std::ranges::count_if(alive_majors,
        [&](const PlayerCulture& major) { return major.HasCivic(game, id); });
    if (static_cast<std::size_t>(known) >= needed) {
        SetCulturalProgress(game, id, Q8(GetCultureCost(game, id) - 1));
    }
}

bool PlayerCulture::CanTriggerBoost(const GameCulture& game, CivicId id,
    const research::GameTechs& techs, const research::PlayerTechs& player_techs,
    Int unique_districts_available) const {
    if (!Valid(game.definitions, id) || !game.HasCivic(id)) {
        return false;
    }
    const auto boost = std::ranges::find(game.boosts, id, &Boost::civic);
    if (boost == game.boosts.end()) {
        return false;
    }
    const auto known = [&](research::TechId tech) { return player_techs.HasTech(techs, tech); };
    for (const auto& requirement : boost->requirements) {
        if ((requirement.tech != research::no_tech && !known(requirement.tech))
            || (requirement.civic != no_civic && !HasCivic(game, requirement.civic))) {
            return false;
        }
    }
    if (boost->boosting_tech != research::no_tech) {
        const auto* node = techs.GetTechNode(boost->boosting_tech);
        return !known(boost->boosting_tech)
            && (!node || std::ranges::all_of(node->prerequisites, known));
    }
    return boost->boost_kind != 33 || unique_districts_available >= boost->num_items;
}

void PlayerCulture::TriggerBoost(const GameCulture& game, CivicId id) {
    CheckStorage(game);
    if (!Valid(boost_triggered, id) || !game.HasCivic(id) || HasBoostBeenTriggered(game, id)
        || HasCivic(game, id)) {
        return;
    }

    boost_triggered[id] = true;
    const auto boost = std::ranges::find(game.boosts, id, &Boost::civic);
    if (boost == game.boosts.end()) {
        return;
    }
    const Int cost = Q8(GetCultureCost(game, id));
    if (cost <= 0) {
        return;
    }
    // Convert the whole nominal award back to a truncated Q8 ratio first.
    const Int ratio = Wrap(Wide{Q8(game.GetBoostValue(*boost))} * 256 / cost);
    const Int percent = Wrap(Wide{ratio} * 100 + Q8(modified_boost));
    const Int award = Q8(Scale(cost, percent) >> 8);
    const Int remaining = Wrap(Wide{cost} - progress_q8[id]);
    ChangeCulturalProgress(game, id, std::min(remaining, award));
}

void PlayerCulture::ReverseBoost(const GameCulture& game, CivicId id) {
    CheckStorage(game);
    if (!Valid(boost_triggered, id)) {
        throw std::invalid_argument("reversing an inspiration requires a valid civic index");
    }
    boost_triggered[id] = false;
    SetCulturalProgress(game, id, 0);
}

void PlayerCulture::GrantRandomBoostsByEra(const GameCulture& game, Int count,
    Int first, Int last, Random& gameplay) {
    CheckStorage(game);
    if (!Valid(game.eras, first) || !Valid(game.eras, last)) {
        return;
    }
    std::vector<CivicId> pool;
    for (const auto& era : game.eras) {
        if (era.chronology < game.eras[first].chronology
            || era.chronology > game.eras[last].chronology) {
            continue;
        }
        for (const CivicId id : era.civics) {
            if (Valid(game.definitions, id) && game.HasCivic(id) && !HasCivic(game, id)
                && !HasBoostBeenTriggered(game, id)
                && std::ranges::find(game.boosts, id, &Boost::civic) != game.boosts.end()) {
                pool.push_back(id);
            }
        }
    }
    Draw(pool, count, gameplay, [&](CivicId id) { TriggerBoost(game, id); });
}

void PlayerCulture::GrantRandomBoostGoodyHut(const GameCulture& game, Int count, Random& gameplay) {
    Int earliest = -1;
    for (const auto id : game.iteration) {
        if (!Valid(game.definitions, id) || HasCivic(game, id) || HasBoostBeenTriggered(game, id)) {
            continue;
        }
        const auto era = game.definitions[id].era;
        if (Valid(game.eras, era)
            && (earliest == -1 || game.eras[era].chronology < game.eras[earliest].chronology)
            && std::ranges::find(game.boosts, id, &Boost::civic) != game.boosts.end()) {
            earliest = era;
        }
    }
    GrantRandomBoostsByEra(game, count, earliest, earliest, gameplay);
}

void PlayerCulture::GrantRandomCivics(const GameCulture& game, Int count, Random& gameplay) {
    CheckStorage(game);
    std::vector<CivicId> pool;
    for (const auto id : game.iteration) {
        if (!HasCivic(game, id) && CanProgress(game, id)) {
            pool.push_back(id);
        }
    }
    Draw(pool, count, gameplay, [&](CivicId id) {
        if (!HasCivic(game, id)) {
            SetCulturalProgress(game, id, Q8(GetCultureCost(game, id)));
        }
    });
}

void PlayerCulture::SetNumFreeCivicBoostOnNewEra(const GameCulture& game, Int change,
    bool immediate, Int player_era, Random& gameplay) {
    CheckStorage(game);
    free_boosts_on_new_era = Wrap(Wide{free_boosts_on_new_era} + change);
    if (immediate && change > 0 && player_era != -1) {
        GrantRandomBoostsByEra(game, change, player_era, player_era, gameplay);
    }
}

}  // namespace c6::civics
