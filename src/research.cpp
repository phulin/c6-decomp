#include "c6/research.hpp"
#include "c6/research_init.hpp"
#include "c6/resource_reveal.hpp"
#include "c6/city_yield.hpp"
#include "c6/great_people.hpp"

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

// Linux XP2 RVA 0x2a2d180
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

// Linux XP2 RVA 0x2a2d3e0
std::span<const TechId> GameTechs::GetTechPrerequisites(TechId id) const {
    const auto* node = GetTechNode(id);
    if (!node) return {};
    return node->prerequisites;
}

// Linux XP2 RVA 0x2a2d160
bool GameTechs::HasTech(TechId id) const {
    const auto* node = GetTechNode(id);
    return node && node->active;
}

// Linux XP2 RVA 0x2a2d210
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
            const auto change = great_people::GetMaxEra(eras, era, current_era) == era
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

PlayerTechs::PlayerTechs(const GameTechs& game) {
    Reset(game);
}

void PlayerTechs::CheckStorage(const GameTechs& game) const {
    const auto count = game.definitions.size();
    if (acquired.size() != count || boost_triggered.size() != count || progress_q8.size() != count) {
        throw std::invalid_argument("player research arrays must match the technology definitions");
    }
}

// Linux XP2 RVA 0x2b8ac60
bool PlayerTechs::HasTech(const GameTechs& game, TechId id) const {
    return InRange(acquired, id) && game.HasTech(id) && acquired[id];
}

// Linux XP2 RVA 0x2b8c170
bool PlayerTechs::HasBoostBeenTriggered(const GameTechs& game, TechId id) const {
    return InRange(boost_triggered, id) && game.HasTech(id) && boost_triggered[id];
}

// Linux XP2 RVA 0x2b8b080
Int PlayerTechs::GetResearchProgress(const GameTechs& game, TechId id) const {
    return InRange(progress_q8, id) && game.HasTech(id) ? progress_q8[id] : 0;
}

// Linux XP2 RVA 0x2b8acb0
Int PlayerTechs::GetResearchCost(const GameTechs& game, TechId id) const {
    return game.GetTechCost(id);
}

// Linux XP2 RVA 0x2b8b8f0
Int PlayerTechs::GetTurnsLeft(const GameTechs& game, TechId id, Int yield_q8) const {
    if (id == no_tech) {
        return -1;
    }
    const auto progress = Wide{GetResearchProgress(game, id)} + std::max(0, overflow_q8);
    return ComputeTurnsLeft(GetResearchCost(game, id), Wrap(progress), yield_q8);
}

// Linux XP2 RVA 0x21895d0
Int PlayerTechs::GetTurnsLeft(const GameTechs& game, TechId id, const ScienceInputs& input) const {
    return GetTurnsLeft(game, id, GetScienceYield(input));
}

// Linux XP2 RVA 0x2b8b8d0
Int PlayerTechs::GetTurnsLeft(const GameTechs& game, const ScienceInputs& input) const {
    const auto id = GetResearchingTech();
    return id == no_tech ? -1 : GetTurnsLeft(game, id, input);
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

// Linux XP2 RVA 0x2b8dc20
bool PlayerTechs::IsRemainingTech(const GameTechs& game, TechId id) const {
    return InRange(game.definitions, id) && game.definitions[id].present
        && (game.definitions[id].repeatable || !HasTech(game, id));
}

// Linux XP2 RVA 0x2b8b010
bool PlayerTechs::MoreToResearch(const GameTechs& game) const {
    return std::ranges::any_of(game.iteration, [&](TechId id) { return IsRemainingTech(game, id); });
}

// Linux XP2 RVA 0x2b8c080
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

// Linux XP2 RVA 0x2b8bfb0
bool PlayerTechs::CanResearch(const GameTechs& game, TechId id) const {
    const auto* node = game.GetTechNode(id);
    if (!node || !node->active || !IsTechRevealed(game, id)
        || (HasTech(game, id) && !game.definitions[id].repeatable)) {
        return false;
    }
    return std::ranges::all_of(game.GetTechPrerequisites(id),
        [&](TechId prereq) { return HasTech(game, prereq); });
}

// Linux XP2 RVA 0x2b8aa50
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

// Linux XP2 RVA 0x2b8b0f0
void PlayerTechs::SetTech(const GameTechs& game, TechId id, bool value,
                          const ResearchEffects& effects) {
    CheckStorage(game);
    if (!InRange(game.definitions, id) || !game.HasTech(id)) {
        return;
    }
    const bool was_acquired = acquired[id];
    acquired[id] = value;
    if (!value) return;
    if (was_acquired && game.definitions[id].repeatable) {
        repeated = Wrap(Wide{repeated} + 1);
    }
    using enum ResearchStep;
    if (effects.dispatch) {
        for (auto step : {player_acquired, ai_gain_tech, unit_costs, unit_tech_updates,
                          district_costs, early_research_agreement}) {
            effects.dispatch(step, id);
        }
    }
    for (const auto& major : effects.alive_majors) {
        if (major.effects.player != effects.player && major.effects.team == effects.team &&
            !major.techs.HasBoostBeenTriggered(game, id)) {
            major.techs.TriggerBoost(game, id, 6, major.effects);
        }
    }
    if (effects.dispatch) effects.dispatch(game_acquired, id);
    if (effects.boost_manager) effects.boost_manager->TechAcquired(effects.player, id);
    if (effects.resources) effects.resources->OnPlayerTechResearched(effects.player, id);
}

// Linux XP2 RVA 0x2b8acd0
bool PlayerTechs::SetResearchProgress(const GameTechs& game, TechId id, Int value_q8,
                                      const ResearchEffects& effects) {
    const auto& observe = effects.report;
    CheckStorage(game);
    if (!InRange(game.definitions, id) || !game.HasTech(id)) {
        return false;
    }
    progress_q8[id] = value_q8;
    if (value_q8 < Q8(GetResearchCost(game, id))) {
        if (observe) observe(Report::progress_changed, id);
        return false;
    }

    SetTech(game, id, true, effects);
    progress_q8[id] = 0;
    if (observe) {
        observe(Report::completed, id);
        observe(Report::completed_notification, id);
    }
    if (IsResearchingTech(id)) {
        const auto next = std::find_if_not(queue.begin() + 1, queue.end(),
            [&](TechId queued) { return HasTech(game, queued); });
        queue.erase(queue.begin(), next);
    }
    return true;
}

// Linux XP2 RVA 0x2b8aa80
bool PlayerTechs::ChangeResearchProgress(const GameTechs& game, TechId id, Int delta_q8,
                                         const ResearchEffects& effects) {
    CheckStorage(game);
    if (!InRange(game.definitions, id) || !game.HasTech(id)
        || (HasTech(game, id) && !game.definitions[id].repeatable)) {
        overflow_q8 = Wrap(Wide{overflow_q8} + delta_q8);
        if (effects.report) effects.report(Report::science_changed, no_tech);
        return false;
    }
    const auto next = Wrap(Wide{progress_q8[id]} + delta_q8);
    const auto cost = Q8(GetResearchCost(game, id));
    if (next > cost) {
        overflow_q8 = Wrap(Wide{next} - cost);
    }
    return SetResearchProgress(game, id, next, effects);
}

// Linux XP2 RVA 0x2b8ac20
bool PlayerTechs::ChangeCurrentResearchProgress(const GameTechs& game, Int delta_q8,
                                                const ResearchEffects& effects) {
    return ChangeResearchProgress(game, GetResearchingTech(), delta_q8, effects);
}

// Linux XP2 RVA 0x2b3d430
Int PlayerTechs::GetScienceRateChange() const noexcept {
    return science_rate_change_q8;
}

// Linux XP2 RVA 0x2b8b830
void PlayerTechs::SetScienceRateChange(Int value_q8, const Observer& observe) {
    if (science_rate_change_q8 == value_q8) return;
    science_rate_change_q8 = value_q8;
    if (observe) observe(Report::science_changed, no_tech);
}

// Linux XP2 RVA 0x2b355e0
void PlayerTechs::ChangeScienceRateChange(Int delta_q8, const Observer& observe) {
    SetScienceRateChange(Wrap(Wide{GetScienceRateChange()} + delta_q8), observe);
}

// Linux XP2 RVA 0x2b8b390
GameAttribute PlayerTechs::CalculateScienceYield(const ScienceInputs& input) const {
    GameAttribute result;
    if (input.in_anarchy) return result;
    Wide base = 0;
    if (input.cities.empty()) {
        for (auto value : input.cities_q8) base = Wrap(base + value);
    } else {
        for (const auto* city : input.cities) {
            base = Wrap(base + city->GetYield(city->rules.defs.types.science));
        }
    }
    base += Wide{input.beliefs_q8} + input.tokens_q8 + input.tributaries_q8;
    base += Wide{Q8(input.delegations)} + Q8(input.embassies) + GetScienceRateChange();
    result.base.total_q8 = Wrap(base);
    result.modifier.total_q8 = Wrap(Wide{input.tributaries_percent_q8} +
        input.great_people_percent_q8 + input.alliances_percent_q8);
    return result;
}

// Linux XP2 RVA 0x2b8aa00
Int PlayerTechs::GetScienceYield(const ScienceInputs& input) const {
    return CalculateScienceYield(input).Value();
}

// Linux XP2 RVA 0x2b8abe0
void PlayerTechs::NotifyIfTechChange(const Observer& observe) const {
    if (observe) observe(Report::choose_tech, no_tech);
}

// Linux XP2 RVA 0x2b8a950
void PlayerTechs::DoResearch(const GameTechs& game, const ScienceInputs& input,
                             const ResearchEffects& effects) {
    DoResearch(game, GetScienceYield(input), effects);
}

// Linux XP2 RVA 0x2b8a950 (after the science yield call)
void PlayerTechs::DoResearch(const GameTechs& game, Int yield_q8, const ResearchEffects& effects) {
    CheckStorage(game);
    const auto science = Wrap(Wide{yield_q8} + overflow_q8);
    overflow_q8 = 0;
    const auto current = GetResearchingTech();
    if (current == no_tech) {
        overflow_q8 = science;
    } else {
        ChangeResearchProgress(game, current, science, effects);
    }
    NotifyIfTechChange(effects.report);
}

// Linux XP2 RVA 0x2b8c1c0
void PlayerTechs::TriggerBoost(const GameTechs& game, TechId id, Int source,
                               const ResearchEffects& effects) {
    CheckStorage(game);
    if (!InRange(game.definitions, id) || !game.HasTech(id)
        || HasBoostBeenTriggered(game, id) || HasTech(game, id)) {
        return;
    }

    boost_triggered[id] = true;
    const auto before = GetResearchProgress(game, id);
    const auto boost = std::ranges::find(game.boosts, id, &Boost::technology);
    if (boost != game.boosts.end()) {
        if (effects.boost) {
            effects.boost(BoostReport::triggered, id, before >> 8, source);
            effects.boost(BoostReport::notification, id, before >> 8, source);
        }
        if (effects.game_present && effects.dispatch) {
            effects.dispatch(ResearchStep::game_boosted, id);
        }
        const auto cost = Q8(GetResearchCost(game, id));
        if (cost > 0) {
            // XP2 snapshots progress before signaling but resolves the cost afterward.
            const auto ratio = Divide(Q8(game.GetBoostValue(*boost)), cost);
            const auto percent = Wrap(Wide{ratio} * 100 + Q8(modified_boost));
            const auto award = Q8(ScaleByPercentage(cost, percent) >> 8);
            ChangeResearchProgress(game, id, std::min(Wrap(Wide{cost} - before), award), effects);
        }
    }
    if (effects.dispatch) {
        effects.dispatch(ResearchStep::early_research_agreement, id);
    }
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
