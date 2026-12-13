#include "c6/research.hpp"
#include "c6/player_events.hpp"
#include "c6/research_init.hpp"
#include "c6/starting_grants.hpp"
#include "c6/resource_reveal.hpp"
#include "c6/city_yield.hpp"
#include "c6/great_people.hpp"

#include <algorithm>
#include <cstring>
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

// Linux XP2 RVA 0x2a2c6c0
GameTechs::GameTechs(Int speed_percent)
    : archive_id(NotificationTarget{-1, 0x51, 0}.GetBits()), economic_(speed_percent) {
    // Reject unsupported speeds before any player state can change.
    (void)economic_.AdjustForGameSpeed(0);
}

// Linux XP2 RVA 0x2189530
auto GameTechs::begin() const -> std::vector<TechId>::const_iterator { return iteration.begin(); }

// Linux XP2 RVA 0x2189540
auto GameTechs::end() const -> std::vector<TechId>::const_iterator { return iteration.end(); }

// Linux XP2 RVA 0x276a270
TechId TechNode::GetType() const { return type; }

// Linux XP2 RVA 0x276a280
Int TechNode::GetCost() const { return cost_q8; }

// Linux XP2 RVA 0x276a2a0
std::span<const TechId> TechNode::GetPrereqs() const { return prerequisites; }

// Linux XP2 RVA 0x2a2e460
bool TechNode::IsActive() const { return active; }

// Linux XP2 RVA 0x2a2e470
Int Technology::GetCost() const { return cost; }

// Linux XP2 RVA 0x2a2e480
Int GameTechs::TechCostPercentChangeAfterGameEra() const { return after_era_percent_change; }

// Linux XP2 RVA 0x2a2e490
Int GameTechs::TechCostPercentChangeBeforeGameEra() const { return before_era_percent_change; }

// Linux XP2 RVA 0x2a2e560
std::uint32_t Technology::GetTechnologyTypeHash() const { return hash; }

// Linux XP2 RVA 0x20165d0
std::uint32_t Technology::GetTypeHash() const { return hash; }

// Linux XP2 RVA 0x1fcec00
const char* Technology::GetTechnologyType() const { return type_name.c_str(); }

// Linux XP2 RVA 0x2b8e830
const char* Boost::GetTechnologyType() const {
    return technology_name ? technology_name->c_str() : nullptr;
}

// XP2's auxiliary index is hash sorted. The resolved definitions have unique hashes.
// Linux XP2 RVA 0x20164b0
const Technology* GameTechs::FindTechnology(std::uint32_t key) const {
    if (key < definitions.size()) return definitions[key].present ? &definitions[key] : nullptr;
    for (const auto& row : definitions) {
        if (row.present && row.GetTypeHash() == key) return &row;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2a2d740
bool detail::MatchesTech(const TechNode& node, TechId id) { return node.GetType() == id; }

// Linux XP2 RVA 0x2a2d180
const TechNode* GameTechs::GetTechNode(TechId id) const {
    if (id == no_tech) {
        return nullptr;
    }
    if (InRange(nodes, id) && nodes[id].GetType() == id) {
        return &nodes[id];
    }
    for (const auto& node : nodes) if (detail::MatchesTech(node, id)) return &node;
    return nullptr;
}

// Linux XP2 RVA 0x2a2d3e0
std::span<const TechId> GameTechs::GetTechPrerequisites(TechId id) const {
    const auto* node = GetTechNode(id);
    if (!node) return {};
    return node->GetPrereqs();
}

// Linux XP2 RVA 0x2a2d160
bool GameTechs::HasTech(TechId id) const {
    const auto* node = GetTechNode(id);
    return node && node->IsActive();
}

// Linux XP2 RVA 0x2a2d210
Int GameTechs::GetTechCost(TechId id, bool base_cost) const {
    const auto* node = GetTechNode(id);
    const auto* definition = FindTechnology(id);
    if (!node || !definition) return -1;
    const auto whole = node->GetCost() >> 8;
    auto cost = Q8(whole == -1 ? definition->GetCost() : whole);
    if (!base_cost) {
        const auto era = definition->era;
        if (era != current_era && InRange(eras, era)
            && InRange(eras, current_era)) {
            const auto change = great_people::GetMaxEra(eras, era, current_era) == era
                ? TechCostPercentChangeAfterGameEra() : TechCostPercentChangeBeforeGameEra();
            cost = ScaleByPercentage(cost, Q8(Wrap(100LL + change)));
        }
        cost = economic_.AdjustForGameSpeed(cost);
    }
    return cost <= 0 ? 1 : cost >> 8;
}

// Linux XP2 RVA 0x2842870
bool GameTechs::HasBoost(TechId id) const {
    if (!InRange(definitions, id) || !definitions[id].present) return false;
    const auto& refs = definitions[id].boost_refs;
    if (!refs) return std::ranges::find(boosts, id, &Boost::technology) != boosts.end();
    return std::ranges::any_of(*refs, [&](Int row) { return InRange(boosts, row); });
}

// Linux XP2 RVA 0x2842cd0
Int GameTechs::GetBoostValue(const Boost& boost) const {
    Int cost = boost.technology == no_tech ? 0 : GetTechCost(boost.technology);
    if (boost.civic != civics::no_civic) {
        if (!culture) throw std::invalid_argument("mixed boost requires the civic graph");
        cost = culture->GetCivicCost(boost.civic);
    }
    return ScaleByPercentage(Q8(cost), Q8(boost.percent)) >> 8;
}

// Linux XP2 RVA 0x2b8e860
Int PlayerTechs::GetModifiedBoost() const {
    return modified_boost;
}

// Linux XP2 RVA 0x2422400
void PlayerTechs::ChangeModifiedBoost(Int change) {
    modified_boost = Wrap(Wide{modified_boost} + change);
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

// Linux XP2 RVA 0x2b8c830
Int PlayerTechs::NumTechs(const GameTechs& game) const { return game.GetNumTechs(); }

// Linux XP2 RVA 0x2b8ac60
bool PlayerTechs::HasTech(const GameTechs& game, TechId id) const {
    return InRange(acquired, id) && game.HasTech(id) && acquired[id];
}

namespace {
bool HasPrerequisite(const PlayerTechs& player, const GameTechs& game,
                     const std::vector<std::optional<std::string>>& rows, Int object,
                     bool (*matches)(const Technology&, std::uint32_t)) {
    if (!InRange(rows, object)) return false;
    if (!rows[object]) return true;
    const auto hash = initialization::MakeHash(rows[object]->c_str());
    for (TechId id = 0; id < game.GetNumTechs(); ++id) {
        const auto& row = game.definitions[id];
        if (row.present && matches(row, hash)) return player.HasTech(game, id);
    }
    return true;
}
} // namespace

// Linux XP2 RVA 0x2b8dc70
bool detail::UnitTechMatches(const Technology& row, std::uint32_t hash) {
    return row.GetTypeHash() == hash;
}

// Linux XP2 RVA 0x2b8c840
bool PlayerTechs::HasTechForUnit(const GameTechs& game, Int id) const {
    return HasPrerequisite(*this, game, game.unit_techs, id, detail::UnitTechMatches);
}

// Linux XP2 RVA 0x2b8dc90
bool detail::BuildingTechMatches(const Technology& row, std::uint32_t hash) {
    return row.GetTypeHash() == hash;
}

// Linux XP2 RVA 0x2b8c940
bool PlayerTechs::HasTechForBuilding(const GameTechs& game, Int id) const {
    return HasPrerequisite(*this, game, game.building_techs, id, detail::BuildingTechMatches);
}

// Linux XP2 RVA 0x2b8dcb0
bool detail::ImprovementTechMatches(const Technology& row, std::uint32_t hash) {
    return row.GetTypeHash() == hash;
}

// Linux XP2 RVA 0x2b8ca40
bool PlayerTechs::HasTechForImprovement(const GameTechs& game, Int id) const {
    return HasPrerequisite(*this, game, game.improvement_techs, id, detail::ImprovementTechMatches);
}

// Linux XP2 RVA 0x2b8dcd0
bool detail::DistrictTechMatches(const Technology& row, std::uint32_t hash) {
    return row.GetTypeHash() == hash;
}

// Linux XP2 RVA 0x2b8cb40
bool PlayerTechs::HasTechForDistrict(const GameTechs& game, Int id) const {
    return HasPrerequisite(*this, game, game.district_techs, id, detail::DistrictTechMatches);
}

// The grant and eligibility paths perform the same ordered string search.
// Rows with only a resolved collection index use that identity directly.
const Boost* GameTechs::FindBoost(TechId id) const {
    if (!InRange(definitions, id) || !definitions[id].present) return nullptr;
    for (const auto& row : boosts) {
        if (!InRange(definitions, row.technology) || !definitions[row.technology].present) continue;
        const auto* name = row.GetTechnologyType();
        if (name ? std::strcmp(name, definitions[id].GetTechnologyType()) == 0 : row.technology == id)
            return &row;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2b8cc40
bool PlayerTechs::CanTriggerBoost(const GameTechs& game, TechId id, const civics::GameCulture& civics,
    const civics::PlayerCulture& culture, Int districts) const {
    if (!game.HasTech(id)) return false;
    const auto* row = game.FindBoost(id);
    if (!row) return false;
    const civics::Boost criteria{row->civic, row->percent, row->requirements,
        row->boosting_tech, row->boost_kind, row->num_items};
    return culture.CanTriggerThisBoost(civics, criteria, game, *this, districts);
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

// Linux XP2 RVA 0x2b8d970
Int PlayerTechs::GetNumTechsResearched(bool include_repeats) const {
    const auto count = std::ranges::count(acquired, true);
    return Wrap(count + (include_repeats ? repeated : 0));
}

// Linux XP2 RVA 0x2b8d8e0
Int PlayerTechs::GetPercentCompleteAllTechs(const GameTechs& game) const {
    const auto total = static_cast<Int>(game.definitions.size());
    if (total == 0) {
        return 100;
    }
    const auto count = std::ranges::count_if(game,
        [&](TechId id) { return HasTech(game, id); });
    return count > total ? 100 : Wrap(count * 100) / total;
}

// Linux XP2 RVA 0x2b8dc20
bool PlayerTechs::IsRemainingTech(const GameTechs& game, TechId id) const {
    const auto* row = game.FindTechnology(id);
    return row && (row->repeatable || !HasTech(game, id));
}

// Linux XP2 RVA 0x2b8b010
bool PlayerTechs::MoreToResearch(const GameTechs& game) const {
    return std::ranges::any_of(game, [&](TechId id) { return IsRemainingTech(game, id); });
}

// Linux XP2 RVA 0x2b8c080
bool PlayerTechs::IsTechRevealed(const GameTechs& game, TechId id) const {
    const auto* row = game.FindTechnology(id);
    if (!row) return false;
    if (!row->hidden_until_prereq_complete || HasTech(game, id)
        || HasBoostBeenTriggered(game, id)) {
        return true;
    }
    const auto* node = game.GetTechNode(id);
    return node && node->active && (node->prerequisites.empty()
        || std::ranges::any_of(node->prerequisites, [&](TechId prereq) { return HasTech(game, prereq); }));
}

// Linux XP2 RVA 0x2b8bfb0
bool PlayerTechs::CanResearch(const GameTechs& game, TechId id) const {
    if (!InRange(game.definitions, id) || !game.definitions[id].present
        || !game.HasTech(id) || !IsTechRevealed(game, id)
        || (HasTech(game, id) && !game.definitions[id].repeatable)) {
        return false;
    }
    return std::ranges::all_of(game.GetTechPrerequisites(id),
        [&](TechId prereq) { return HasTech(game, prereq); });
}

// Linux XP2 RVA 0x2189570
const std::vector<TechId>& PlayerTechs::GetResearchQueue() const noexcept { return queue; }

// Linux XP2 RVA 0x2b8aa50
TechId PlayerTechs::GetResearchingTech() const {
    return queue.empty() ? no_tech : queue.front();
}

// Linux XP2 RVA 0x2b8b890
bool PlayerTechs::IsResearchingTech(TechId id) const {
    return !queue.empty() && queue.front() == id;
}

// Linux XP2 RVA 0x2b8e360
void detail::RemoveByValue(std::vector<TechId>& queue, TechId id) {
    const auto found = std::ranges::find(queue, id);
    if (found != queue.end()) queue.erase(found);
}

// Linux XP2 RVA 0x2b8e530
void detail::Remove(std::vector<TechId>& queue, std::span<const TechId> other) {
    for (const auto id : other) std::erase(queue, id);
}

// Linux XP2 RVA 0x2b8ba90
void PlayerTechs::SetResearchingTech(const GameTechs& game, TechId id, InsertMode mode,
    const Observer& report) {
    if (!InRange(game.definitions, id) || !game.definitions[id].present || !game.HasTech(id)) return;
    const bool available = !HasTech(game, id) || game.definitions[id].repeatable;
    const bool current = IsResearchingTech(id);
    switch (mode) {
    case InsertMode::Replace:
        if (current ? queue.size() == 1 : !available) return;
        queue.assign(1, id);
        break;
    case InsertMode::Front:
        if (!available || current) return;
        detail::RemoveByValue(queue, id);
        queue.insert(queue.begin(), id);
        break;
    case InsertMode::Back:
        if (!available || std::ranges::find(queue, id) != queue.end()) return;
        queue.push_back(id);
        break;
    default:
        return;
    }
    if (report) {
        if (!current && queue.front() == id) report(Report::progress_changed, id);
        report(Report::queue_changed, no_tech);
    }
}

// Linux XP2 RVA 0x2b8bcf0
void PlayerTechs::SetResearchingTech(std::vector<TechId> incoming, InsertMode mode,
    const Observer& report) {
    if (incoming == queue) return;
    const auto previous = GetResearchingTech();
    bool publish_front;
    switch (mode) {
    case InsertMode::Replace:
        publish_front = queue.empty() || incoming.empty() || previous != incoming.front();
        queue = std::move(incoming);
        break;
    case InsertMode::Front:
        detail::Remove(queue, incoming);
        queue.insert(queue.begin(), incoming.begin(), incoming.end());
        publish_front = GetResearchingTech() != previous;
        break;
    case InsertMode::Back:
        detail::Remove(incoming, queue);
        queue.insert(queue.end(), incoming.begin(), incoming.end());
        publish_front = GetResearchingTech() != previous;
        break;
    default:
        return;
    }
    if (report) {
        if (publish_front) report(Report::progress_changed, GetResearchingTech());
        report(Report::queue_changed, no_tech);
    }
}

// Linux XP2 RVA 0x2b92830
detail::Pool::iterator detail::Erase(Pool& pool, std::size_t index) {
    if (index >= pool.size()) return pool.end();
    return pool.erase(pool.begin() + index);
}

// Linux XP2 RVA 0x2b8e870
TechId detail::RemoveAtRandom(Pool& pool, Random& gameplay) {
    if (pool.empty()) throw std::invalid_argument("cannot draw from an empty pool");
    const auto index = gameplay.Get(static_cast<std::uint16_t>(pool.size()));
    const auto selected = pool[index];
    Erase(pool, index);
    return selected.id;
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
    if (effects.game_signals) effects.game_signals->tech_researched.Emit(effects.player, id);
    else if (effects.resources) effects.resources->OnPlayerTechResearched(effects.player, id);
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
    if (const auto* boost = game.FindBoost(id)) {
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
            const auto percent = Wrap(Wide{ratio} * 100 + Q8(GetModifiedBoost()));
            const auto award = Q8(ScaleByPercentage(cost, percent) >> 8);
            ChangeResearchProgress(game, id, std::min(Wrap(Wide{cost} - before), award), effects);
        }
    }
    if (effects.dispatch) {
        effects.dispatch(ResearchStep::early_research_agreement, id);
    }
}

// Linux XP2 RVA 0x2b8cd10
void PlayerTechs::ReverseBoost(const GameTechs& game, TechId id) {
    CheckStorage(game);
    if (!InRange(game.definitions, id)) {
        throw std::invalid_argument("reversing a boost requires a valid technology index");
    }
    boost_triggered[id] = false;
    SetResearchProgress(game, id, 0);
}

detail::Pool PlayerTechs::BoostCandidates(const GameTechs& game, Int first, Int last) const {
    CheckStorage(game);
    detail::Pool pool;
    if (!InRange(game.eras, first) || !InRange(game.eras, last)) return pool;
    for (const auto& era : game.eras) {
        if (era.chronology < game.eras[first].chronology
            || era.chronology > game.eras[last].chronology) continue;
        for (const auto id : era.technologies) {
            if (game.HasBoost(id) && game.HasTech(id) && !HasTech(game, id)
                && !HasBoostBeenTriggered(game, id)) pool.push_back({id, 1});
        }
    }
    return pool;
}

// Linux XP2 RVA 0x2b8d010
void PlayerTechs::GrantAllBoostsByEra(const GameTechs& game, Int first, Int last,
    const ResearchEffects& effects) {
    for (const auto& item : BoostCandidates(game, first, last)) {
        TriggerBoost(game, item.id, 2, effects);
    }
}

// Linux XP2 RVA 0x2421250
void PlayerTechs::ChangeFreeTechBoostWonderEra(Int delta) {
    free_boost_wonder_era = Wrap(Wide{free_boost_wonder_era} + delta);
}

// Linux XP2 RVA 0x2b8d500
void PlayerTechs::GrantRandomTechs(const GameTechs& game, Int count, Random& gameplay,
    const ResearchEffects& effects) {
    detail::Pool pool;
    for (const auto id : game.iteration) {
        if (InRange(game.definitions, id) && game.definitions[id].present
            && !HasTech(game, id) && CanResearch(game, id)) pool.push_back({id, 1});
    }
    for (Int n = 0; n < count && !pool.empty(); ++n) {
        const auto id = detail::RemoveAtRandom(pool, gameplay);
        if (!HasTech(game, id)) {
            SetResearchProgress(game, id, Q8(GetResearchCost(game, id)), effects);
        }
    }
}

// Linux XP2 RVA 0x2b8d680
void PlayerTechs::SetNumFreeTechBoostOnNewEra(const GameTechs& game, Int change,
    bool immediate, Int player_era, Random& gameplay, const ResearchEffects& effects) {
    free_boosts_on_new_era = Wrap(Wide{free_boosts_on_new_era} + change);
    if (immediate && change > 0 && player_era != -1) {
        GrantRandomBoostsByEra(game, change, player_era, player_era, gameplay, effects);
    }
}

// Linux XP2 RVA 0x2b8cd70
void PlayerTechs::GrantRandomBoostsByEra(const GameTechs& game, Int count,
    Int first, Int last, Random& gameplay, const ResearchEffects& effects) {
    auto pool = BoostCandidates(game, first, last);
    for (Int n = 0; n < count && !pool.empty(); ++n) {
        TriggerBoost(game, detail::RemoveAtRandom(pool, gameplay), 3, effects);
    }
}

// Linux XP2 RVA 0x2b8d220
void PlayerTechs::GrantRandomBoostGoodyHut(const GameTechs& game, Int count, Random& gameplay,
    Int source, const ResearchEffects& effects) {
    Int earliest = -1;
    for (const auto id : game.iteration) {
        if (!InRange(game.definitions, id) || !game.definitions[id].present
            || HasTech(game, id) || HasBoostBeenTriggered(game, id)) continue;
        const auto& definition = game.definitions[id];
        const auto era = definition.era;
        // The first pass counts even null references. The pool requires a live one.
        if (InRange(game.eras, era)
            && (earliest == -1 || game.eras[era].chronology < game.eras[earliest].chronology)
            && (definition.boost_refs ? !definition.boost_refs->empty() : game.HasBoost(id))) {
            earliest = era;
        }
    }
    auto pool = BoostCandidates(game, earliest, earliest);
    for (Int n = 0; n < count && !pool.empty(); ++n) {
        const auto id = detail::RemoveAtRandom(pool, gameplay);
        if (!HasBoostBeenTriggered(game, id)) TriggerBoost(game, id, source, effects);
    }
}

// Linux XP2 RVA 0x2b8da30
void PlayerTechs::OnPlayerTechResearched(const GameTechs& game, TechId id, PlayerKind source,
    PlayerKind recipient, std::span<const PlayerTechs> alive_majors,
    const initialization::Initializer* live) {
    if (source != PlayerKind::Major || HasTech(game, id) || recipient != PlayerKind::Other) {
        return;
    }
    const auto count = live ? live->GetAliveMajors().size() : alive_majors.size();
    const auto needed = std::max<std::size_t>(1, (count + 1) / 2);
    const auto known = live
        ? std::ranges::count_if(live->GetAliveMajors(), [&](Int major) {
              const auto* state = live->players.at(major).GetTechs();
              return state && state->HasTech(game, id);
          })
        : std::ranges::count_if(alive_majors,
              [&](const PlayerTechs& player) { return player.HasTech(game, id); });
    if (static_cast<std::size_t>(known) >= needed) {
        SetResearchProgress(game, id, Q8(GetResearchCost(game, id) - 1));
    }
}

}  // namespace c6::research

#if 0 // XP2 scaffold
// GameCore::Definition::Boost
// XP2 pending 0x2223520
c6::research::Boost::Boost() {
    throw "TODO: reconstruct 0x2223520";
}
// XP2 pending 0x2278cd0
c6::research::Boost::~Boost() {
    throw "TODO: reconstruct 0x2278cd0";
}
// XP2 pending 0x2278da0
c6::research::Boost::~Boost() {
    throw "TODO: reconstruct 0x2278da0";
}
// XP2 pending 0x2284260
int32 c6::research::Boost::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x2284260";
}
// XP2 pending 0x2223760
void c6::research::Boost::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x2223760";
}
// XP2 pending 0x22afba0
void c6::research::Boost::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x22afba0";
}
// XP2 pending 0x2849bd0
int32 c6::research::Boost::GetBoost() const {
    throw "TODO: reconstruct 0x2849bd0";
}
// XP2 pending 0x2223770
void c6::research::Boost::SetBoost(int32 boost) {
    throw "TODO: reconstruct 0x2223770";
}
// XP2 pending 0x21eb5a0
void c6::research::Boost::SetBoostClass(const char * boostClass) {
    throw "TODO: reconstruct 0x21eb5a0";
}
// XP2 pending 0x2223780
void c6::research::Boost::SetBoostID(int32 boostID) {
    throw "TODO: reconstruct 0x2223780";
}
// XP2 pending 0x21eb5c0
void c6::research::Boost::SetBoostingCivicType(const char * boostingCivicType) {
    throw "TODO: reconstruct 0x21eb5c0";
}
// XP2 pending 0x21eb620
void c6::research::Boost::SetBoostingTechType(const char * boostingTechType) {
    throw "TODO: reconstruct 0x21eb620";
}
// XP2 pending 0x21eb680
void c6::research::Boost::SetBuildingType(const char * buildingType) {
    throw "TODO: reconstruct 0x21eb680";
}
// XP2 pending 0x2a81140
const char * c6::research::Boost::GetCivicType() const {
    throw "TODO: reconstruct 0x2a81140";
}
// XP2 pending 0x21eb6e0
void c6::research::Boost::SetCivicType(const char * civicType) {
    throw "TODO: reconstruct 0x21eb6e0";
}
// XP2 pending 0x21eb740
void c6::research::Boost::SetDistrictType(const char * districtType) {
    throw "TODO: reconstruct 0x21eb740";
}
// XP2 pending 0x2849c60
const char * c6::research::Boost::GetGovernmentSlotType() const {
    throw "TODO: reconstruct 0x2849c60";
}
// XP2 pending 0x21eb7a0
void c6::research::Boost::SetGovernmentSlotType(const char * governmentSlotType) {
    throw "TODO: reconstruct 0x21eb7a0";
}
// XP2 pending 0x21eb810
void c6::research::Boost::SetGovernmentTierType(const char * governmentTierType) {
    throw "TODO: reconstruct 0x21eb810";
}
// XP2 pending 0x21eb880
void c6::research::Boost::SetImprovementType(const char * improvementType) {
    throw "TODO: reconstruct 0x21eb880";
}
// XP2 pending 0x1fcd100
int32 c6::research::Boost::GetNumItems() const {
    throw "TODO: reconstruct 0x1fcd100";
}
// XP2 pending 0x2223790
void c6::research::Boost::SetNumItems(int32 numItems) {
    throw "TODO: reconstruct 0x2223790";
}
// XP2 pending 0x28499a0
const char * c6::research::Boost::GetRequirementSetId() const {
    throw "TODO: reconstruct 0x28499a0";
}
// XP2 pending 0x21eb8f0
void c6::research::Boost::SetRequirementSetId(const char * requirementSetId) {
    throw "TODO: reconstruct 0x21eb8f0";
}
// XP2 pending 0x1fcd180
bool c6::research::Boost::IsRequiresResource() const {
    throw "TODO: reconstruct 0x1fcd180";
}
// XP2 pending 0x22237a0
void c6::research::Boost::SetIsRequiresResource(bool requiresResource) {
    throw "TODO: reconstruct 0x22237a0";
}
// XP2 pending 0x21eb960
void c6::research::Boost::SetResourceType(const char * resourceType) {
    throw "TODO: reconstruct 0x21eb960";
}
// XP2 pending 0x21eb9d0
void c6::research::Boost::SetTechnologyType(const char * technologyType) {
    throw "TODO: reconstruct 0x21eb9d0";
}
// XP2 pending 0x21eba40
void c6::research::Boost::SetTriggerDescription(const char * triggerDescription) {
    throw "TODO: reconstruct 0x21eba40";
}
// XP2 pending 0x22237c0
void c6::research::Boost::SetTriggerId(int32 triggerId) {
    throw "TODO: reconstruct 0x22237c0";
}
// XP2 pending 0x21eba60
void c6::research::Boost::SetTriggerLongDescription(const char * triggerLongDescription) {
    throw "TODO: reconstruct 0x21eba60";
}
// XP2 pending 0x21eba80
void c6::research::Boost::SetUnit1Type(const char * unit1Type) {
    throw "TODO: reconstruct 0x21eba80";
}
// XP2 pending 0x21ebaf0
void c6::research::Boost::SetUnit2Type(const char * unit2Type) {
    throw "TODO: reconstruct 0x21ebaf0";
}
// XP2 pending 0x2849c50
const GameCore::Definition::Civic * c6::research::Boost::GetBoostingCivicReference() const {
    throw "TODO: reconstruct 0x2849c50";
}
// XP2 pending 0x2284280
void c6::research::Boost::SetBoostingCivicReference(const GameCore::Definition::Civic * boostingCivicReference) {
    throw "TODO: reconstruct 0x2284280";
}
// XP2 pending 0x1fccd20
const GameCore::Definition::Technology * c6::research::Boost::GetBoostingTechReference() const {
    throw "TODO: reconstruct 0x1fccd20";
}
// XP2 pending 0x22842b0
void c6::research::Boost::SetBoostingTechReference(const GameCore::Definition::Technology * boostingTechReference) {
    throw "TODO: reconstruct 0x22842b0";
}
// XP2 pending 0x1fccb90
const GameCore::Definition::BoostName * c6::research::Boost::GetBoostReference() const {
    throw "TODO: reconstruct 0x1fccb90";
}
// XP2 pending 0x2284340
void c6::research::Boost::SetBoostReference(const GameCore::Definition::BoostName * boostReference) {
    throw "TODO: reconstruct 0x2284340";
}
// XP2 pending 0x1fccc50
const GameCore::Definition::Building * c6::research::Boost::GetBuildingReference() const {
    throw "TODO: reconstruct 0x1fccc50";
}
// XP2 pending 0x2284370
void c6::research::Boost::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    throw "TODO: reconstruct 0x2284370";
}
// XP2 pending 0x1fccdc0
const GameCore::Definition::Civic * c6::research::Boost::GetCivicReference() const {
    throw "TODO: reconstruct 0x1fccdc0";
}
// XP2 pending 0x22843a0
void c6::research::Boost::SetCivicReference(const GameCore::Definition::Civic * civicReference) {
    throw "TODO: reconstruct 0x22843a0";
}
// XP2 pending 0x1fccce0
const GameCore::Definition::District * c6::research::Boost::GetDistrictReference() const {
    throw "TODO: reconstruct 0x1fccce0";
}
// XP2 pending 0x22843d0
void c6::research::Boost::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    throw "TODO: reconstruct 0x22843d0";
}
// XP2 pending 0x2849ca0
const GameCore::Definition::GovernmentTier * c6::research::Boost::GetGovernmentTierReference() const {
    throw "TODO: reconstruct 0x2849ca0";
}
// XP2 pending 0x2284460
void c6::research::Boost::SetGovernmentTierReference(const GameCore::Definition::GovernmentTier * governmentTierReference) {
    throw "TODO: reconstruct 0x2284460";
}
// XP2 pending 0x1fccd00
const GameCore::Definition::Improvement * c6::research::Boost::GetImprovementReference() const {
    throw "TODO: reconstruct 0x1fccd00";
}
// XP2 pending 0x2284490
void c6::research::Boost::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    throw "TODO: reconstruct 0x2284490";
}
// XP2 pending 0x1fcd1b0
const GameCore::Definition::Resource * c6::research::Boost::GetResourceReference() const {
    throw "TODO: reconstruct 0x1fcd1b0";
}
// XP2 pending 0x22844c0
void c6::research::Boost::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    throw "TODO: reconstruct 0x22844c0";
}
// XP2 pending 0x1fccd40
const GameCore::Definition::Technology * c6::research::Boost::GetTechnologyReference() const {
    throw "TODO: reconstruct 0x1fccd40";
}
// XP2 pending 0x22844f0
void c6::research::Boost::SetTechnologyReference(const GameCore::Definition::Technology * technologyReference) {
    throw "TODO: reconstruct 0x22844f0";
}
// XP2 pending 0x1fccca0
const GameCore::Definition::Unit * c6::research::Boost::GetUnit1Reference() const {
    throw "TODO: reconstruct 0x1fccca0";
}
// XP2 pending 0x2284520
void c6::research::Boost::SetUnit1Reference(const GameCore::Definition::Unit * unit1Reference) {
    throw "TODO: reconstruct 0x2284520";
}
// XP2 pending 0x1fcccc0
const GameCore::Definition::Unit * c6::research::Boost::GetUnit2Reference() const {
    throw "TODO: reconstruct 0x1fcccc0";
}
// XP2 pending 0x2284550
void c6::research::Boost::SetUnit2Reference(const GameCore::Definition::Unit * unit2Reference) {
    throw "TODO: reconstruct 0x2284550";
}
// XP2 pending 0x231af20
void c6::research::Boost::ResolveProperties(Database::IDatabaseQuery1 * db) {
    throw "TODO: reconstruct 0x231af20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>
// XP2 pending 0x2247580
c6::research::GameTechs::DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2247580";
}
// XP2 pending 0x2247d10
c6::research::GameTechs::~DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2247d10";
}
// XP2 pending 0x22a5610
void c6::research::GameTechs::clear() {
    throw "TODO: reconstruct 0x22a5610";
}
// XP2 pending 0x2309e40
void c6::research::GameTechs::reserve(uint32_t count) {
    throw "TODO: reconstruct 0x2309e40";
}
// XP2 pending 0x2309e80
void c6::research::GameTechs::push_back(GameCore::Definition::Technology * value) {
    throw "TODO: reconstruct 0x2309e80";
}
// XP2 pending 0x231e840
c6::research::GameTechs::iterator c6::research::GameTechs::begin() {
    throw "TODO: reconstruct 0x231e840";
}
// XP2 pending 0x20de430
c6::research::GameTechs::const_iterator c6::research::GameTechs::begin() const {
    throw "TODO: reconstruct 0x20de430";
}
// XP2 pending 0x231e850
c6::research::GameTechs::iterator c6::research::GameTechs::end() {
    throw "TODO: reconstruct 0x231e850";
}
// XP2 pending 0x20de440
c6::research::GameTechs::const_iterator c6::research::GameTechs::end() const {
    throw "TODO: reconstruct 0x20de440";
}
// XP2 pending 0x1fcca30
const GameCore::Definition::Technology * c6::research::GameTechs::At(uint32_t index) const {
    throw "TODO: reconstruct 0x1fcca30";
}
// XP2 pending 0x210cdd0
const GameCore::Definition::Technology * c6::research::GameTechs::AtRow(int32_t rowid) const {
    throw "TODO: reconstruct 0x210cdd0";
}
// XP2 pending 0x2016740
uint32_t c6::research::GameTechs::size() const {
    throw "TODO: reconstruct 0x2016740";
}
// XP2 pending 0x2016730
uint32_t c6::research::GameTechs::GetCount() const {
    throw "TODO: reconstruct 0x2016730";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Technology
// XP2 pending 0x22709c0
c6::research::Technology::Technology() {
    throw "TODO: reconstruct 0x22709c0";
}
// XP2 pending 0x2280a80
c6::research::Technology::~Technology() {
    throw "TODO: reconstruct 0x2280a80";
}
// XP2 pending 0x2280b60
c6::research::Technology::~Technology() {
    throw "TODO: reconstruct 0x2280b60";
}
// XP2 pending 0x210ce20
int32 c6::research::Technology::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x210ce20";
}
// XP2 pending 0x2270b20
void c6::research::Technology::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x2270b20";
}
// XP2 pending 0x1fccd30
uint32 c6::research::Technology::GetCollectionIndex() const {
    throw "TODO: reconstruct 0x1fccd30";
}
// XP2 pending 0x2309e70
void c6::research::Technology::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x2309e70";
}
// XP2 pending 0x231e890
const char * c6::research::Technology::GetTypeName() const {
    throw "TODO: reconstruct 0x231e890";
}
// XP2 pending 0x22194c0
void c6::research::Technology::SetAdvisorType(const char * advisorType) {
    throw "TODO: reconstruct 0x22194c0";
}
// XP2 pending 0x2832d30
bool c6::research::Technology::IsBarbarianFree() const {
    throw "TODO: reconstruct 0x2832d30";
}
// XP2 pending 0x2270b30
void c6::research::Technology::SetIsBarbarianFree(bool barbarianFree) {
    throw "TODO: reconstruct 0x2270b30";
}
// XP2 pending 0x2270b40
void c6::research::Technology::SetCost(int32 cost) {
    throw "TODO: reconstruct 0x2270b40";
}
// XP2 pending 0x263d620
bool c6::research::Technology::IsCritical() const {
    throw "TODO: reconstruct 0x263d620";
}
// XP2 pending 0x2270b50
void c6::research::Technology::SetIsCritical(bool critical) {
    throw "TODO: reconstruct 0x2270b50";
}
// XP2 pending 0x2219520
void c6::research::Technology::SetDescription(const char * description) {
    throw "TODO: reconstruct 0x2219520";
}
// XP2 pending 0x21d6240
bool c6::research::Technology::IsEmbarkAll() const {
    throw "TODO: reconstruct 0x21d6240";
}
// XP2 pending 0x2270b60
void c6::research::Technology::SetIsEmbarkAll(bool embarkAll) {
    throw "TODO: reconstruct 0x2270b60";
}
// XP2 pending 0x2baaa60
const char * c6::research::Technology::GetEmbarkUnitType() const {
    throw "TODO: reconstruct 0x2baaa60";
}
// XP2 pending 0x2219580
void c6::research::Technology::SetEmbarkUnitType(const char * embarkUnitType) {
    throw "TODO: reconstruct 0x2219580";
}
// XP2 pending 0x21e3a00
const char * c6::research::Technology::GetEraType() const {
    throw "TODO: reconstruct 0x21e3a00";
}
// XP2 pending 0x22195e0
void c6::research::Technology::SetEraType(const char * eraType) {
    throw "TODO: reconstruct 0x22195e0";
}
// XP2 pending 0x21e39f0
const char * c6::research::Technology::GetName() const {
    throw "TODO: reconstruct 0x21e39f0";
}
// XP2 pending 0x2219600
void c6::research::Technology::SetName(const char * name) {
    throw "TODO: reconstruct 0x2219600";
}
// XP2 pending 0x2189420
bool c6::research::Technology::IsRepeatable() const {
    throw "TODO: reconstruct 0x2189420";
}
// XP2 pending 0x2270b70
void c6::research::Technology::SetIsRepeatable(bool repeatable) {
    throw "TODO: reconstruct 0x2270b70";
}
// XP2 pending 0x2270b80
void c6::research::Technology::SetUITreeRow(const GameCore::Optional<int> & uITreeRow) {
    throw "TODO: reconstruct 0x2270b80";
}
// XP2 pending 0x1fcca50
const GameCore::Definition::BoostReferenceCollection & c6::research::Technology::GetBoostCollectionReference() const {
    throw "TODO: reconstruct 0x1fcca50";
}
// XP2 pending 0x2321ef0
void c6::research::Technology::SetBoostCollectionReference(GameCore::Definition::BoostReferenceCollection && boostCollectionReference) {
    throw "TODO: reconstruct 0x2321ef0";
}
// XP2 pending 0x21d62a0
const GameCore::Definition::BuildingReferenceCollection & c6::research::Technology::GetBuildingCollectionReference() const {
    throw "TODO: reconstruct 0x21d62a0";
}
// XP2 pending 0x2321f20
void c6::research::Technology::SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference) {
    throw "TODO: reconstruct 0x2321f20";
}
// XP2 pending 0x21d62b0
const GameCore::Definition::DistrictReferenceCollection & c6::research::Technology::GetDistrictCollectionReference() const {
    throw "TODO: reconstruct 0x21d62b0";
}
// XP2 pending 0x2321f50
void c6::research::Technology::SetDistrictCollectionReference(GameCore::Definition::DistrictReferenceCollection && districtCollectionReference) {
    throw "TODO: reconstruct 0x2321f50";
}
// XP2 pending 0x21d6230
const GameCore::Definition::Unit * c6::research::Technology::GetEmbarkUnitReference() const {
    throw "TODO: reconstruct 0x21d6230";
}
// XP2 pending 0x2321f80
void c6::research::Technology::SetEmbarkUnitReference(const GameCore::Definition::Unit * embarkUnitReference) {
    throw "TODO: reconstruct 0x2321f80";
}
// XP2 pending 0x20de450
const GameCore::Definition::Era * c6::research::Technology::GetEraReference() const {
    throw "TODO: reconstruct 0x20de450";
}
// XP2 pending 0x2321fb0
void c6::research::Technology::SetEraReference(const GameCore::Definition::Era * eraReference) {
    throw "TODO: reconstruct 0x2321fb0";
}
// XP2 pending 0x21d62d0
const GameCore::Definition::ImprovementReferenceCollection & c6::research::Technology::GetImprovementCollection() const {
    throw "TODO: reconstruct 0x21d62d0";
}
// XP2 pending 0x2322240
void c6::research::Technology::SetImprovementCollection(GameCore::Definition::ImprovementReferenceCollection && improvementCollection) {
    throw "TODO: reconstruct 0x2322240";
}
// XP2 pending 0x21d6280
const GameCore::Definition::Improvement_TourismReferenceCollection & c6::research::Technology::GetImprovementTourismCollection() const {
    throw "TODO: reconstruct 0x21d6280";
}
// XP2 pending 0x2322300
void c6::research::Technology::SetImprovementTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection) {
    throw "TODO: reconstruct 0x2322300";
}
// XP2 pending 0x2322330
void c6::research::Technology::SetMandatoryObsoleteTechCollection(GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteTechCollection) {
    throw "TODO: reconstruct 0x2322330";
}
// XP2 pending 0x2322360
void c6::research::Technology::SetObsoleteTechCollection(GameCore::Definition::UnitReferenceCollection && obsoleteTechCollection) {
    throw "TODO: reconstruct 0x2322360";
}
// XP2 pending 0x21d6300
const GameCore::Definition::PolicyReferenceCollection & c6::research::Technology::GetPolicyCollection() const {
    throw "TODO: reconstruct 0x21d6300";
}
// XP2 pending 0x2322390
void c6::research::Technology::SetPolicyCollection(GameCore::Definition::PolicyReferenceCollection && policyCollection) {
    throw "TODO: reconstruct 0x2322390";
}
// XP2 pending 0x252ad20
const GameCore::Definition::TechnologyPrereqReferenceCollection & c6::research::Technology::GetPrereqTechCollection() const {
    throw "TODO: reconstruct 0x252ad20";
}
// XP2 pending 0x2322680
void c6::research::Technology::SetPrereqTechCollection(GameCore::Definition::TechnologyPrereqReferenceCollection && prereqTechCollection) {
    throw "TODO: reconstruct 0x2322680";
}
// XP2 pending 0x21d62c0
const GameCore::Definition::ProjectReferenceCollection & c6::research::Technology::GetProjectCollection() const {
    throw "TODO: reconstruct 0x21d62c0";
}
// XP2 pending 0x2322740
void c6::research::Technology::SetProjectCollection(GameCore::Definition::ProjectReferenceCollection && projectCollection) {
    throw "TODO: reconstruct 0x2322740";
}
// XP2 pending 0x21d6270
const GameCore::Definition::UnitReferenceCollection & c6::research::Technology::GetUnitCollection() const {
    throw "TODO: reconstruct 0x21d6270";
}
// XP2 pending 0x2322770
void c6::research::Technology::SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection) {
    throw "TODO: reconstruct 0x2322770";
}
// XP2 pending 0x231e860
void c6::research::Technology::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231e860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::TechNode
// XP2 pending 0x2a2e620
c6::research::TechNode::~TechNode() {
    throw "TODO: reconstruct 0x2a2e620";
}
// XP2 pending 0x2a2ed40
c6::research::TechNode::TechNode(GameCore::Game::TechNode &&) {
    throw "TODO: reconstruct 0x2a2ed40";
}
// XP2 pending 0x2a2eec0
GameCore::Game::TechNode & c6::research::TechNode::operator=(GameCore::Game::TechNode &&) {
    throw "TODO: reconstruct 0x2a2eec0";
}
// XP2 pending 0x2a30b40
c6::research::TechNode::TechNode(const GameCore::Game::TechNode &) {
    throw "TODO: reconstruct 0x2a30b40";
}
// XP2 pending 0x2a30ca0
GameCore::Game::TechNode & c6::research::TechNode::operator=(const GameCore::Game::TechNode &) {
    throw "TODO: reconstruct 0x2a30ca0";
}
// XP2 pending 0x2a2c630
AutoVariableString c6::research::TechNode::toString() const {
    throw "TODO: reconstruct 0x2a2c630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Techs
// XP2 pending 0x2a2c840
c6::research::GameTechs::~GameTechs() {
    throw "TODO: reconstruct 0x2a2c840";
}
// XP2 pending 0x2a2c890
c6::research::GameTechs::~GameTechs() {
    throw "TODO: reconstruct 0x2a2c890";
}
// XP2 pending 0x276a2e0
const GameCore::Game::TechList & c6::research::GameTechs::GetActiveTechs() const {
    throw "TODO: reconstruct 0x276a2e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Techs
// XP2 pending 0x2b8a800
c6::research::PlayerTechs::~PlayerTechs() {
    throw "TODO: reconstruct 0x2b8a800";
}
// XP2 pending 0x2b8b9b0
int c6::research::PlayerTechs::EstimateTurnsTo(GameCore::TechTypes eTech) const {
    throw "TODO: reconstruct 0x2b8b9b0";
}
// XP2 pending 0x2b8e8e0
int c6::research::PlayerTechs::GetFreeTechBoostWonderEra() const {
    throw "TODO: reconstruct 0x2b8e8e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::Queue<GameCore::TechTypes, 4>
// XP2 pending 0x21e5f80
GameCore::Utilities::Queue<GameCore::TechTypes, 4>::~Queue() {
    throw "TODO: reconstruct 0x21e5f80";
}
// XP2 pending 0x2b8f880
GameCore::Utilities::Queue<GameCore::TechTypes, 4> & GameCore::Utilities::Queue<GameCore::TechTypes, 4>::operator=(GameCore::Utilities::Queue<GameCore::TechTypes, 4> &&) {
    throw "TODO: reconstruct 0x2b8f880";
}
// XP2 pending 0x21e5dc0
GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Queue() {
    throw "TODO: reconstruct 0x21e5dc0";
}
// XP2 pending 0x2b596c0
GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Queue(const GameCore::TechTypes * pkArray, uint uiSize) {
    throw "TODO: reconstruct 0x2b596c0";
}
// XP2 pending 0x2b8e300
const GameCore::TechTypes * GameCore::Utilities::Queue<GameCore::TechTypes, 4>::GetAt(uint uiIndex) const {
    throw "TODO: reconstruct 0x2b8e300";
}
// XP2 pending 0x2b925d0
GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Find(const GameCore::TechTypes & cmp) const {
    throw "TODO: reconstruct 0x2b925d0";
}
// XP2 pending 0x2b8e330
bool GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Contains(const GameCore::TechTypes & cmp) const {
    throw "TODO: reconstruct 0x2b8e330";
}
// XP2 pending 0x2189580
const GameCore::TechTypes * GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Front() const {
    throw "TODO: reconstruct 0x2189580";
}
// XP2 pending 0x21e5e10
GameCore::TechTypes * GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Front() {
    throw "TODO: reconstruct 0x21e5e10";
}
// XP2 pending 0x27eccf0
uint GameCore::Utilities::Queue<GameCore::TechTypes, 4>::GetSize() const {
    throw "TODO: reconstruct 0x27eccf0";
}
// XP2 pending 0x21e5e00
bool GameCore::Utilities::Queue<GameCore::TechTypes, 4>::IsEmpty() const {
    throw "TODO: reconstruct 0x21e5e00";
}
// XP2 pending 0x2b8f6f0
GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Begin() const {
    throw "TODO: reconstruct 0x2b8f6f0";
}
// XP2 pending 0x2b8f700
GameCore::Utilities::Queue<GameCore::TechTypes, 4>::NodeArrayIterator GameCore::Utilities::Queue<GameCore::TechTypes, 4>::End() const {
    throw "TODO: reconstruct 0x2b8f700";
}
// XP2 pending 0x2b8e2d0
void GameCore::Utilities::Queue<GameCore::TechTypes, 4>::Clear() {
    throw "TODO: reconstruct 0x2b8e2d0";
}
// XP2 pending 0x21e5e70
void GameCore::Utilities::Queue<GameCore::TechTypes, 4>::PopFront() {
    throw "TODO: reconstruct 0x21e5e70";
}
// XP2 pending 0x21e5df0
void GameCore::Utilities::Queue<GameCore::TechTypes, 4>::PushBack(const GameCore::TechTypes & kNode) {
    throw "TODO: reconstruct 0x21e5df0";
}
// XP2 pending 0x2b8e4c0
void GameCore::Utilities::Queue<GameCore::TechTypes, 4>::PushBack(const GameCore::Utilities::Queue<GameCore::TechTypes, 4> & kArray) {
    throw "TODO: reconstruct 0x2b8e4c0";
}
// XP2 pending 0x2b8e3b0
void GameCore::Utilities::Queue<GameCore::TechTypes, 4>::PushFront(const GameCore::TechTypes & kNode) {
    throw "TODO: reconstruct 0x2b8e3b0";
}
// XP2 pending 0x2b8e5b0
void GameCore::Utilities::Queue<GameCore::TechTypes, 4>::PushFront(const GameCore::Utilities::Queue<GameCore::TechTypes, 4> & kArray) {
    throw "TODO: reconstruct 0x2b8e5b0";
}
// XP2 pending 0x2b8e440
bool GameCore::Utilities::Queue<GameCore::TechTypes, 4>::operator!=(const GameCore::Utilities::Queue<GameCore::TechTypes, 4> & rhs) const {
    throw "TODO: reconstruct 0x2b8e440";
}
// XP2 pending 0x2b8f7a0
AutoVariableString GameCore::Utilities::Queue<GameCore::TechTypes, 4>::toString() const {
    throw "TODO: reconstruct 0x2b8f7a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>
// XP2 pending 0x2a2e650
GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedVector() {
    throw "TODO: reconstruct 0x2a2e650";
}
// XP2 pending 0x2a2e7f0
GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::~WeightedVector() {
    throw "TODO: reconstruct 0x2a2e7f0";
}
// XP2 pending 0x2a2e7d0
const GameCore::TechTypes & GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::GetElement(unsigned int iIndex) const {
    throw "TODO: reconstruct 0x2a2e7d0";
}
// XP2 pending 0x2a2e7e0
void GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::SetWeight(unsigned int iIndex, int iWeight) {
    throw "TODO: reconstruct 0x2a2e7e0";
}
// XP2 pending 0x2a316f0
int GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::GetTotalWeight() {
    throw "TODO: reconstruct 0x2a316f0";
}
// XP2 pending 0x2a2e680
unsigned int GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::push_back(const GameCore::TechTypes & element, int iWeight) {
    throw "TODO: reconstruct 0x2a2e680";
}
// XP2 pending 0x2c99df0
void GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::clear() {
    throw "TODO: reconstruct 0x2c99df0";
}
// XP2 pending 0x2a2e660
int GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::size() const {
    throw "TODO: reconstruct 0x2a2e660";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement
// XP2 pending 0x2a31350
GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement::WeightedElement() {
    throw "TODO: reconstruct 0x2a31350";
}
// XP2 pending 0x2a314d0
GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement::WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement & source) {
    throw "TODO: reconstruct 0x2a314d0";
}
#endif // XP2 scaffold
