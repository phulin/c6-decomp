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

// Linux XP2 RVA 0x22709c0
Technology Technology::Create() {
    Technology row{};
    row.database_row_id = 0;
    row.boost_refs.emplace();
    return row;
}

// Linux XP2 RVA 0x22194c0
void Technology::SetAdvisorType(const char* value) {
    if (value) advisor_type = std::string(value);
    else advisor_type.reset();
}

// Linux XP2 RVA 0x2219520
void Technology::SetDescription(const char* value) {
    if (value) description = std::string(value);
    else description.reset();
}

// Linux XP2 RVA 0x2219600
void Technology::SetName(const char* value) { name = value ? value : ""; }

// Linux XP2 RVA 0x2270b80
void Technology::SetUITreeRow(const std::optional<Int>& value) { ui_tree_row = value; }

// Linux XP2 RVA 0x2270b30
void Technology::SetIsBarbarianFree(bool value) { barbarian_free = value; }

// Linux XP2 RVA 0x2270b50
void Technology::SetIsCritical(bool value) { critical = value; }

// Linux XP2 RVA 0x2270b60
void Technology::SetIsEmbarkAll(bool value) { embark_all = value; }

// Linux XP2 RVA 0x2219580
void Technology::SetEmbarkUnitType(const char* value) {
    if (value) embark_unit_type = std::string(value);
    else embark_unit_type.reset();
}

// Linux XP2 RVA 0x1fcca30
const Technology* TechnologyCollection::At(std::uint32_t index) const {
    if (index >= rows.size() || !rows[index].present) return nullptr;
    return &rows[index];
}

// Linux XP2 RVA 0x2016740
std::uint32_t TechnologyCollection::size() const { return static_cast<std::uint32_t>(rows.size()); }

// Linux XP2 RVA 0x2016730
std::uint32_t TechnologyCollection::GetCount() const { return size(); }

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

// Linux XP2 RVA 0x210ce20
std::int32_t Technology::GetDatabaseRowId() const { return database_row_id; }

// Linux XP2 RVA 0x2270b20
void Technology::SetDatabaseRowId(std::int32_t value) { database_row_id = value; }

// Linux XP2 RVA 0x1fccd30
std::uint32_t Technology::GetCollectionIndex() const { return collection_index; }

// Linux XP2 RVA 0x2309e70
void Technology::SetCollectionIndex(std::uint32_t value) { collection_index = value; }

// Linux XP2 RVA 0x231e890
const char* Technology::GetTypeName() const { return type_name.c_str(); }

// Linux XP2 RVA 0x2832d30
bool Technology::IsBarbarianFree() const { return barbarian_free; }

// Linux XP2 RVA 0x2270b40
void Technology::SetCost(std::int32_t value) { cost = value; }

// Linux XP2 RVA 0x263d620
bool Technology::IsCritical() const { return critical; }

// Linux XP2 RVA 0x21d6240
bool Technology::IsEmbarkAll() const { return embark_all; }

// Linux XP2 RVA 0x2baaa60
const char* Technology::GetEmbarkUnitType() const {
    return embark_unit_type ? embark_unit_type->c_str() : nullptr;
}

// Linux XP2 RVA 0x21e3a00
const char* Technology::GetEraType() const { return era_type.c_str(); }

// Linux XP2 RVA 0x22195e0
void Technology::SetEraType(const char* value) { era_type = value ? value : ""; }

// Linux XP2 RVA 0x2189420
bool Technology::IsRepeatable() const { return repeatable; }

// Linux XP2 RVA 0x2270b70
void Technology::SetIsRepeatable(bool value) { repeatable = value; }

// Linux XP2 RVA 0x1fcca50
const std::optional<std::vector<std::int32_t>>& Technology::GetBoostCollectionReference() const {
    return boost_refs;
}

// Linux XP2 RVA 0x20de450
std::int32_t Technology::GetEraReference() const { return era; }

// Linux XP2 RVA 0x2321fb0
void Technology::SetEraReference(std::int32_t value) { era = value; }

// Linux XP2 RVA 0x252ad20
const std::vector<TechId>& Technology::GetPrereqTechCollection() const { return prerequisites; }

// Linux XP2 RVA 0x2b8e830
const char* Boost::GetTechnologyType() const {
    return technology_name ? technology_name->c_str() : nullptr;
}

// Linux XP2 RVA 0x2849bd0
std::int32_t Boost::GetBoost() const { return percent; }

// Linux XP2 RVA 0x2a81140
const char* Boost::GetCivicType() const { return civic_name ? civic_name->c_str() : nullptr; }

// Linux XP2 RVA 0x1fcd100
std::int32_t Boost::GetNumItems() const { return num_items; }

// Linux XP2 RVA 0x28499a0
const char* Boost::GetRequirementSetId() const {
    return requirement_set_id ? requirement_set_id->c_str() : nullptr;
}

// Linux XP2 RVA 0x1fcd180
bool Boost::IsRequiresResource() const { return requires_resource; }

// Linux XP2 RVA 0x2849c50
std::int32_t Boost::GetBoostingCivicReference() const { return boosting_civic; }

// Linux XP2 RVA 0x1fccd20
TechId Boost::GetBoostingTechReference() const { return boosting_tech; }

// Linux XP2 RVA 0x1fccb90
std::int32_t Boost::GetBoostReference() const { return boost_name; }

// Linux XP2 RVA 0x1fccc50
std::int32_t Boost::GetBuildingReference() const { return building; }

// Linux XP2 RVA 0x1fccdc0
std::int32_t Boost::GetCivicReference() const { return civic; }

// Linux XP2 RVA 0x1fccce0
std::int32_t Boost::GetDistrictReference() const { return district; }

// Linux XP2 RVA 0x2849ca0
std::int32_t Boost::GetGovernmentTierReference() const { return government_tier; }

// Linux XP2 RVA 0x1fccd00
std::int32_t Boost::GetImprovementReference() const { return improvement; }

// Linux XP2 RVA 0x1fcd1b0
std::int32_t Boost::GetResourceReference() const { return resource; }

// Linux XP2 RVA 0x1fccd40
TechId Boost::GetTechnologyReference() const { return technology; }

// Linux XP2 RVA 0x1fccca0
std::int32_t Boost::GetUnit1Reference() const { return unit1; }

// Linux XP2 RVA 0x1fcccc0
std::int32_t Boost::GetUnit2Reference() const { return unit2; }

// XP2's auxiliary index is hash sorted. The resolved definitions have unique hashes.
// Linux XP2 RVA 0x20164b0
const Technology* GameTechs::FindTechnology(std::uint32_t key) const {
    const TechnologyCollection collection{definitions};
    if (key < collection.GetCount()) return collection.At(key);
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
        const auto era = definition->GetEraReference();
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
    const auto& refs = definitions[id].GetBoostCollectionReference();
    if (!refs) return std::ranges::find(boosts, id, &Boost::GetTechnologyReference) != boosts.end();
    return std::ranges::any_of(*refs, [&](Int row) { return InRange(boosts, row); });
}

// Linux XP2 RVA 0x2842cd0
Int GameTechs::GetBoostValue(const Boost& boost) const {
    const auto technology = boost.GetTechnologyReference();
    const auto civic = boost.GetCivicReference();
    Int cost = technology == no_tech ? 0 : GetTechCost(technology);
    if (civic != civics::no_civic) {
        if (!culture) throw std::invalid_argument("mixed boost requires the civic graph");
        cost = culture->GetCivicCost(civic);
    }
    return ScaleByPercentage(Q8(cost), Q8(boost.GetBoost())) >> 8;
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
        const auto technology = row.GetTechnologyReference();
        if (!InRange(definitions, technology) || !definitions[technology].present) continue;
        const auto* name = row.GetTechnologyType();
        if (name ? std::strcmp(name, definitions[id].GetTechnologyType()) == 0 : technology == id)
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
    const civics::Boost criteria{row->GetCivicReference(), row->GetBoost(), row->requirements,
        row->GetBoostingTechReference(), row->boost_kind, row->GetNumItems()};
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
    return row && (row->IsRepeatable() || !HasTech(game, id));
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
        || (HasTech(game, id) && !game.definitions[id].IsRepeatable())) {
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
    const bool available = !HasTech(game, id) || game.definitions[id].IsRepeatable();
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
    if (was_acquired && game.definitions[id].IsRepeatable()) {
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
        || (HasTech(game, id) && !game.definitions[id].IsRepeatable())) {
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

// Linux XP2 RVA 0x2b8e8e0
Int PlayerTechs::GetFreeTechBoostWonderEra() const { return free_boost_wonder_era; }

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
        const auto era = definition.GetEraReference();
        const auto& refs = definition.GetBoostCollectionReference();
        // The first pass counts even null references. The pool requires a live one.
        if (InRange(game.eras, era)
            && (earliest == -1 || game.eras[era].chronology < game.eras[earliest].chronology)
            && (refs ? !refs->empty() : game.HasBoost(id))) {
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
    /* XP2 assembly
    0x2223520: push   rbp
    0x2223521: push   r15
    0x2223523: push   r14
    0x2223525: push   r13
    0x2223527: push   r12
    0x2223529: push   rbx
    0x222352a: sub    rsp,0x58
    0x222352e: mov    r12,rdi
    0x2223531: call   1f00ce0 <GameCore::Definition::IProperties::IProperties()@plt>
    0x2223536: mov    rax,QWORD PTR [rip+0x18f3613]        # 3b16b50 <vtable for GameCore::Definition::Boost+0xf30e8>
    0x222353d: add    rax,0x10
    0x2223541: mov    QWORD PTR [r12],rax
    0x2223545: lea    r14,[r12+0x28]
    0x222354a: mov    rdi,r14
    0x222354d: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2223552: lea    r15,[r12+0x30]
    0x2223557: mov    rdi,r15
    0x222355a: mov    QWORD PTR [rsp+0x50],r14
    0x222355f: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2223564: lea    r13,[r12+0x38]
    0x2223569: mov    rdi,r13
    0x222356c: mov    QWORD PTR [rsp+0x48],r15
    0x2223571: call   1f90560 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT()@plt>
    0x2223576: lea    rbp,[r12+0x40]
    0x222357b: mov    rdi,rbp
    0x222357e: mov    QWORD PTR [rsp+0x40],r13
    0x2223583: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2223588: lea    rbx,[r12+0x50]
    0x222358d: mov    rdi,rbx
    0x2223590: mov    QWORD PTR [rsp+0x38],rbp
    0x2223595: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222359a: lea    rdi,[r12+0x60]
    0x222359f: mov    QWORD PTR [rsp+0x28],rdi
    0x22235a4: mov    QWORD PTR [rsp+0x30],rbx
    0x22235a9: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22235ae: lea    rbp,[r12+0x70]
    0x22235b3: mov    rdi,rbp
    0x22235b6: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22235bb: mov    rbx,r12
    0x22235be: sub    rbx,0xffffffffffffff80
    0x22235c2: mov    rdi,rbx
    0x22235c5: mov    QWORD PTR [rsp+0x20],rbp
    0x22235ca: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22235cf: lea    rdi,[r12+0x90]
    0x22235d7: mov    QWORD PTR [rsp+0x10],rdi
    0x22235dc: mov    QWORD PTR [rsp+0x18],rbx
    0x22235e1: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22235e6: lea    rdi,[r12+0xa0]
    0x22235ee: mov    QWORD PTR [rsp+0x8],rdi
    0x22235f3: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x22235f8: lea    rbx,[r12+0xb0]
    0x2223600: mov    rdi,rbx
    0x2223603: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2223608: mov    QWORD PTR [rsp],rbx
    0x222360c: lea    rbx,[r12+0xc0]
    0x2223614: mov    rdi,rbx
    0x2223617: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222361c: lea    r13,[r12+0xd0]
    0x2223624: mov    rdi,r13
    0x2223627: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222362c: lea    rbp,[r12+0xe0]
    0x2223634: mov    rdi,rbp
    0x2223637: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222363c: lea    r14,[r12+0xf0]
    0x2223644: mov    rdi,r14
    0x2223647: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x222364c: lea    rdi,[r12+0x100]
    0x2223654: call   1f511a0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Optional()@plt>
    0x2223659: add    rsp,0x58
    0x222365d: pop    rbx
    0x222365e: pop    r12
    0x2223660: pop    r13
    0x2223662: pop    r14
    0x2223664: pop    r15
    0x2223666: pop    rbp
    0x2223667: ret
    0x2223668: mov    r15,rax
    0x222366b: mov    rdi,r14
    0x222366e: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2223673: jmp    2223678
    0x2223675: mov    r15,rax
    0x2223678: mov    rdi,rbp
    0x222367b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2223680: jmp    2223685
    0x2223682: mov    r15,rax
    0x2223685: mov    rdi,r13
    0x2223688: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222368d: jmp    2223692
    0x222368f: mov    r15,rax
    0x2223692: mov    rdi,rbx
    0x2223695: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x222369a: jmp    222369f
    0x222369c: mov    r15,rax
    0x222369f: mov    rdi,QWORD PTR [rsp]
    0x22236a3: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22236a8: mov    rdi,QWORD PTR [rsp+0x8]
    0x22236ad: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22236b2: mov    rdi,QWORD PTR [rsp+0x10]
    0x22236b7: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22236bc: mov    rdi,QWORD PTR [rsp+0x18]
    0x22236c1: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22236c6: mov    rdi,QWORD PTR [rsp+0x20]
    0x22236cb: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22236d0: mov    rdi,QWORD PTR [rsp+0x28]
    0x22236d5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22236da: mov    rdi,QWORD PTR [rsp+0x30]
    0x22236df: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22236e4: mov    rdi,QWORD PTR [rsp+0x38]
    0x22236e9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x22236ee: mov    rdi,QWORD PTR [rsp+0x40]
    0x22236f3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x22236f8: mov    rdi,QWORD PTR [rsp+0x48]
    0x22236fd: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2223702: mov    rdi,QWORD PTR [rsp+0x50]
    0x2223707: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x222370c: mov    rdi,r12
    0x222370f: call   1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    0x2223714: mov    rdi,r15
    0x2223717: call   1f76d40 <_Unwind_Resume@plt>
    0x222371c: mov    r15,rax
    0x222371f: jmp    22236a8
    0x2223721: mov    r15,rax
    0x2223724: jmp    22236b2
    0x2223726: mov    r15,rax
    0x2223729: jmp    22236bc
    0x222372b: mov    r15,rax
    0x222372e: jmp    22236c6
    0x2223730: mov    r15,rax
    0x2223733: jmp    22236d0
    0x2223735: mov    r15,rax
    0x2223738: jmp    22236da
    0x222373a: mov    r15,rax
    0x222373d: jmp    22236e4
    0x222373f: mov    r15,rax
    0x2223742: jmp    22236ee
    0x2223744: mov    r15,rax
    0x2223747: jmp    22236f8
    0x2223749: mov    r15,rax
    0x222374c: jmp    2223702
    0x222374e: mov    r15,rax
    0x2223751: jmp    222370c
    */
    throw "TODO: reconstruct 0x2223520";
}
// XP2 pending 0x2278cd0
c6::research::Boost::~Boost() {
    /* XP2 assembly
    0x2278cd0: push   rbx
    0x2278cd1: mov    rbx,rdi
    0x2278cd4: mov    rax,QWORD PTR [rip+0x189de75]        # 3b16b50 <vtable for GameCore::Definition::Boost+0xf30e8>
    0x2278cdb: add    rax,0x10
    0x2278cdf: mov    QWORD PTR [rbx],rax
    0x2278ce2: lea    rdi,[rbx+0x100]
    0x2278ce9: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278cee: lea    rdi,[rbx+0xf0]
    0x2278cf5: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278cfa: lea    rdi,[rbx+0xe0]
    0x2278d01: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d06: lea    rdi,[rbx+0xd0]
    0x2278d0d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d12: lea    rdi,[rbx+0xc0]
    0x2278d19: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d1e: lea    rdi,[rbx+0xb0]
    0x2278d25: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d2a: lea    rdi,[rbx+0xa0]
    0x2278d31: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d36: lea    rdi,[rbx+0x90]
    0x2278d3d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d42: mov    rdi,rbx
    0x2278d45: sub    rdi,0xffffffffffffff80
    0x2278d49: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d4e: lea    rdi,[rbx+0x70]
    0x2278d52: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d57: lea    rdi,[rbx+0x60]
    0x2278d5b: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d60: lea    rdi,[rbx+0x50]
    0x2278d64: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d69: lea    rdi,[rbx+0x40]
    0x2278d6d: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2278d72: lea    rdi,[rbx+0x38]
    0x2278d76: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278d7b: lea    rdi,[rbx+0x30]
    0x2278d7f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278d84: lea    rdi,[rbx+0x28]
    0x2278d88: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2278d8d: mov    rdi,rbx
    0x2278d90: pop    rbx
    0x2278d91: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2278cd0";
}
// XP2 pending 0x2278da0
c6::research::Boost::~Boost() {
    /* XP2 assembly
    0x2278da0: push   rbx
    0x2278da1: mov    rbx,rdi
    0x2278da4: call   1f5dea0 <GameCore::Definition::Boost::~Boost()@plt>
    0x2278da9: mov    rdi,rbx
    0x2278dac: pop    rbx
    0x2278dad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2278da0";
}
// XP2 pending 0x2284260
int32 c6::research::Boost::GetDatabaseRowId() const {
    /* XP2 assembly
    0x2284260: mov    eax,DWORD PTR [rdi+0x10]
    0x2284263: ret
    */
    throw "TODO: reconstruct 0x2284260";
}
// XP2 pending 0x2223760
void c6::research::Boost::SetDatabaseRowId(int32 rowId) {
    /* XP2 assembly
    0x2223760: mov    DWORD PTR [rdi+0x10],esi
    0x2223763: ret
    */
    throw "TODO: reconstruct 0x2223760";
}
// XP2 pending 0x22afba0
void c6::research::Boost::SetCollectionIndex(uint32 index) {
    /* XP2 assembly
    0x22afba0: mov    DWORD PTR [rdi+0x14],esi
    0x22afba3: ret
    */
    throw "TODO: reconstruct 0x22afba0";
}
// XP2 pending 0x2223770
void c6::research::Boost::SetBoost(int32 boost) {
    /* XP2 assembly
    0x2223770: mov    DWORD PTR [rdi+0x18],esi
    0x2223773: ret
    */
    throw "TODO: reconstruct 0x2223770";
}
// XP2 pending 0x21eb5a0
void c6::research::Boost::SetBoostClass(const char * boostClass) {
    /* XP2 assembly
    0x21eb5a0: add    rdi,0x28
    0x21eb5a4: test   rsi,rsi
    0x21eb5a7: je     21eb5ae
    0x21eb5a9: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eb5ae: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21eb5a0";
}
// XP2 pending 0x2223780
void c6::research::Boost::SetBoostID(int32 boostID) {
    /* XP2 assembly
    0x2223780: mov    DWORD PTR [rdi+0x1c],esi
    0x2223783: ret
    */
    throw "TODO: reconstruct 0x2223780";
}
// XP2 pending 0x21eb5c0
void c6::research::Boost::SetBoostingCivicType(const char * boostingCivicType) {
    /* XP2 assembly
    0x21eb5c0: push   r14
    0x21eb5c2: push   rbx
    0x21eb5c3: push   rax
    0x21eb5c4: mov    rbx,rdi
    0x21eb5c7: test   rsi,rsi
    0x21eb5ca: je     21eb5f6
    0x21eb5cc: mov    r14,rsp
    0x21eb5cf: mov    rdi,r14
    0x21eb5d2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb5d7: add    rbx,0x40
    0x21eb5db: mov    rdi,rbx
    0x21eb5de: mov    rsi,r14
    0x21eb5e1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb5e6: mov    rdi,rsp
    0x21eb5e9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb5ee: add    rsp,0x8
    0x21eb5f2: pop    rbx
    0x21eb5f3: pop    r14
    0x21eb5f5: ret
    0x21eb5f6: add    rbx,0x40
    0x21eb5fa: mov    rdi,rbx
    0x21eb5fd: add    rsp,0x8
    0x21eb601: pop    rbx
    0x21eb602: pop    r14
    0x21eb604: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb609: mov    rbx,rax
    0x21eb60c: mov    rdi,rsp
    0x21eb60f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb614: mov    rdi,rbx
    0x21eb617: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eb5c0";
}
// XP2 pending 0x21eb620
void c6::research::Boost::SetBoostingTechType(const char * boostingTechType) {
    /* XP2 assembly
    0x21eb620: push   r14
    0x21eb622: push   rbx
    0x21eb623: push   rax
    0x21eb624: mov    rbx,rdi
    0x21eb627: test   rsi,rsi
    0x21eb62a: je     21eb656
    0x21eb62c: mov    r14,rsp
    0x21eb62f: mov    rdi,r14
    0x21eb632: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb637: add    rbx,0x50
    0x21eb63b: mov    rdi,rbx
    0x21eb63e: mov    rsi,r14
    0x21eb641: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb646: mov    rdi,rsp
    0x21eb649: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb64e: add    rsp,0x8
    0x21eb652: pop    rbx
    0x21eb653: pop    r14
    0x21eb655: ret
    0x21eb656: add    rbx,0x50
    0x21eb65a: mov    rdi,rbx
    0x21eb65d: add    rsp,0x8
    0x21eb661: pop    rbx
    0x21eb662: pop    r14
    0x21eb664: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb669: mov    rbx,rax
    0x21eb66c: mov    rdi,rsp
    0x21eb66f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb674: mov    rdi,rbx
    0x21eb677: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eb620";
}
// XP2 pending 0x21eb680
void c6::research::Boost::SetBuildingType(const char * buildingType) {
    /* XP2 assembly
    0x21eb680: push   r14
    0x21eb682: push   rbx
    0x21eb683: push   rax
    0x21eb684: mov    rbx,rdi
    0x21eb687: test   rsi,rsi
    0x21eb68a: je     21eb6b6
    0x21eb68c: mov    r14,rsp
    0x21eb68f: mov    rdi,r14
    0x21eb692: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb697: add    rbx,0x60
    0x21eb69b: mov    rdi,rbx
    0x21eb69e: mov    rsi,r14
    0x21eb6a1: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb6a6: mov    rdi,rsp
    0x21eb6a9: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb6ae: add    rsp,0x8
    0x21eb6b2: pop    rbx
    0x21eb6b3: pop    r14
    0x21eb6b5: ret
    0x21eb6b6: add    rbx,0x60
    0x21eb6ba: mov    rdi,rbx
    0x21eb6bd: add    rsp,0x8
    0x21eb6c1: pop    rbx
    0x21eb6c2: pop    r14
    0x21eb6c4: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb6c9: mov    rbx,rax
    0x21eb6cc: mov    rdi,rsp
    0x21eb6cf: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb6d4: mov    rdi,rbx
    0x21eb6d7: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eb680";
}
// XP2 pending 0x21eb6e0
void c6::research::Boost::SetCivicType(const char * civicType) {
    /* XP2 assembly
    0x21eb6e0: push   r14
    0x21eb6e2: push   rbx
    0x21eb6e3: push   rax
    0x21eb6e4: mov    rbx,rdi
    0x21eb6e7: test   rsi,rsi
    0x21eb6ea: je     21eb716
    0x21eb6ec: mov    r14,rsp
    0x21eb6ef: mov    rdi,r14
    0x21eb6f2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb6f7: add    rbx,0x70
    0x21eb6fb: mov    rdi,rbx
    0x21eb6fe: mov    rsi,r14
    0x21eb701: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb706: mov    rdi,rsp
    0x21eb709: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb70e: add    rsp,0x8
    0x21eb712: pop    rbx
    0x21eb713: pop    r14
    0x21eb715: ret
    0x21eb716: add    rbx,0x70
    0x21eb71a: mov    rdi,rbx
    0x21eb71d: add    rsp,0x8
    0x21eb721: pop    rbx
    0x21eb722: pop    r14
    0x21eb724: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb729: mov    rbx,rax
    0x21eb72c: mov    rdi,rsp
    0x21eb72f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb734: mov    rdi,rbx
    0x21eb737: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eb6e0";
}
// XP2 pending 0x21eb740
void c6::research::Boost::SetDistrictType(const char * districtType) {
    /* XP2 assembly
    0x21eb740: push   r14
    0x21eb742: push   rbx
    0x21eb743: push   rax
    0x21eb744: mov    rbx,rdi
    0x21eb747: test   rsi,rsi
    0x21eb74a: je     21eb776
    0x21eb74c: mov    r14,rsp
    0x21eb74f: mov    rdi,r14
    0x21eb752: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb757: sub    rbx,0xffffffffffffff80
    0x21eb75b: mov    rdi,rbx
    0x21eb75e: mov    rsi,r14
    0x21eb761: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb766: mov    rdi,rsp
    0x21eb769: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb76e: add    rsp,0x8
    0x21eb772: pop    rbx
    0x21eb773: pop    r14
    0x21eb775: ret
    0x21eb776: sub    rbx,0xffffffffffffff80
    0x21eb77a: mov    rdi,rbx
    0x21eb77d: add    rsp,0x8
    0x21eb781: pop    rbx
    0x21eb782: pop    r14
    0x21eb784: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb789: mov    rbx,rax
    0x21eb78c: mov    rdi,rsp
    0x21eb78f: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb794: mov    rdi,rbx
    0x21eb797: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eb740";
}
// XP2 pending 0x2849c60
const char * c6::research::Boost::GetGovernmentSlotType() const {
    /* XP2 assembly
    0x2849c60: push   rbx
    0x2849c61: mov    rbx,rdi
    0x2849c64: add    rbx,0x90
    0x2849c6b: mov    rdi,rbx
    0x2849c6e: call   1e8df60 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::IsValid() const@plt>
    0x2849c73: test   al,al
    0x2849c75: je     2849c88
    0x2849c77: mov    rdi,rbx
    0x2849c7a: call   1e63aa0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Get() const@plt>
    0x2849c7f: mov    rdi,rax
    0x2849c82: pop    rbx
    0x2849c83: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2849c88: xor    eax,eax
    0x2849c8a: pop    rbx
    0x2849c8b: ret
    */
    throw "TODO: reconstruct 0x2849c60";
}
// XP2 pending 0x21eb7a0
void c6::research::Boost::SetGovernmentSlotType(const char * governmentSlotType) {
    /* XP2 assembly
    0x21eb7a0: push   r14
    0x21eb7a2: push   rbx
    0x21eb7a3: push   rax
    0x21eb7a4: mov    rbx,rdi
    0x21eb7a7: test   rsi,rsi
    0x21eb7aa: je     21eb7d9
    0x21eb7ac: mov    r14,rsp
    0x21eb7af: mov    rdi,r14
    0x21eb7b2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb7b7: add    rbx,0x90
    0x21eb7be: mov    rdi,rbx
    0x21eb7c1: mov    rsi,r14
    0x21eb7c4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb7c9: mov    rdi,rsp
    0x21eb7cc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb7d1: add    rsp,0x8
    0x21eb7d5: pop    rbx
    0x21eb7d6: pop    r14
    0x21eb7d8: ret
    0x21eb7d9: add    rbx,0x90
    0x21eb7e0: mov    rdi,rbx
    0x21eb7e3: add    rsp,0x8
    0x21eb7e7: pop    rbx
    0x21eb7e8: pop    r14
    0x21eb7ea: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb7ef: mov    rbx,rax
    0x21eb7f2: mov    rdi,rsp
    0x21eb7f5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb7fa: mov    rdi,rbx
    0x21eb7fd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eb7a0";
}
// XP2 pending 0x21eb810
void c6::research::Boost::SetGovernmentTierType(const char * governmentTierType) {
    /* XP2 assembly
    0x21eb810: push   r14
    0x21eb812: push   rbx
    0x21eb813: push   rax
    0x21eb814: mov    rbx,rdi
    0x21eb817: test   rsi,rsi
    0x21eb81a: je     21eb849
    0x21eb81c: mov    r14,rsp
    0x21eb81f: mov    rdi,r14
    0x21eb822: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb827: add    rbx,0xa0
    0x21eb82e: mov    rdi,rbx
    0x21eb831: mov    rsi,r14
    0x21eb834: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb839: mov    rdi,rsp
    0x21eb83c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb841: add    rsp,0x8
    0x21eb845: pop    rbx
    0x21eb846: pop    r14
    0x21eb848: ret
    0x21eb849: add    rbx,0xa0
    0x21eb850: mov    rdi,rbx
    0x21eb853: add    rsp,0x8
    0x21eb857: pop    rbx
    0x21eb858: pop    r14
    0x21eb85a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb85f: mov    rbx,rax
    0x21eb862: mov    rdi,rsp
    0x21eb865: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb86a: mov    rdi,rbx
    0x21eb86d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eb810";
}
// XP2 pending 0x21eb880
void c6::research::Boost::SetImprovementType(const char * improvementType) {
    /* XP2 assembly
    0x21eb880: push   r14
    0x21eb882: push   rbx
    0x21eb883: push   rax
    0x21eb884: mov    rbx,rdi
    0x21eb887: test   rsi,rsi
    0x21eb88a: je     21eb8b9
    0x21eb88c: mov    r14,rsp
    0x21eb88f: mov    rdi,r14
    0x21eb892: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb897: add    rbx,0xb0
    0x21eb89e: mov    rdi,rbx
    0x21eb8a1: mov    rsi,r14
    0x21eb8a4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb8a9: mov    rdi,rsp
    0x21eb8ac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb8b1: add    rsp,0x8
    0x21eb8b5: pop    rbx
    0x21eb8b6: pop    r14
    0x21eb8b8: ret
    0x21eb8b9: add    rbx,0xb0
    0x21eb8c0: mov    rdi,rbx
    0x21eb8c3: add    rsp,0x8
    0x21eb8c7: pop    rbx
    0x21eb8c8: pop    r14
    0x21eb8ca: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb8cf: mov    rbx,rax
    0x21eb8d2: mov    rdi,rsp
    0x21eb8d5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb8da: mov    rdi,rbx
    0x21eb8dd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eb880";
}
// XP2 pending 0x2223790
void c6::research::Boost::SetNumItems(int32 numItems) {
    /* XP2 assembly
    0x2223790: mov    DWORD PTR [rdi+0x20],esi
    0x2223793: ret
    */
    throw "TODO: reconstruct 0x2223790";
}
// XP2 pending 0x21eb8f0
void c6::research::Boost::SetRequirementSetId(const char * requirementSetId) {
    /* XP2 assembly
    0x21eb8f0: push   r14
    0x21eb8f2: push   rbx
    0x21eb8f3: push   rax
    0x21eb8f4: mov    rbx,rdi
    0x21eb8f7: test   rsi,rsi
    0x21eb8fa: je     21eb929
    0x21eb8fc: mov    r14,rsp
    0x21eb8ff: mov    rdi,r14
    0x21eb902: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb907: add    rbx,0xc0
    0x21eb90e: mov    rdi,rbx
    0x21eb911: mov    rsi,r14
    0x21eb914: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb919: mov    rdi,rsp
    0x21eb91c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb921: add    rsp,0x8
    0x21eb925: pop    rbx
    0x21eb926: pop    r14
    0x21eb928: ret
    0x21eb929: add    rbx,0xc0
    0x21eb930: mov    rdi,rbx
    0x21eb933: add    rsp,0x8
    0x21eb937: pop    rbx
    0x21eb938: pop    r14
    0x21eb93a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb93f: mov    rbx,rax
    0x21eb942: mov    rdi,rsp
    0x21eb945: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb94a: mov    rdi,rbx
    0x21eb94d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eb8f0";
}
// XP2 pending 0x22237a0
void c6::research::Boost::SetIsRequiresResource(bool requiresResource) {
    /* XP2 assembly
    0x22237a0: mov    al,BYTE PTR [rdi+0x110]
    0x22237a6: and    al,0xfe
    0x22237a8: or     al,sil
    0x22237ab: mov    BYTE PTR [rdi+0x110],al
    0x22237b1: ret
    */
    throw "TODO: reconstruct 0x22237a0";
}
// XP2 pending 0x21eb960
void c6::research::Boost::SetResourceType(const char * resourceType) {
    /* XP2 assembly
    0x21eb960: push   r14
    0x21eb962: push   rbx
    0x21eb963: push   rax
    0x21eb964: mov    rbx,rdi
    0x21eb967: test   rsi,rsi
    0x21eb96a: je     21eb999
    0x21eb96c: mov    r14,rsp
    0x21eb96f: mov    rdi,r14
    0x21eb972: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb977: add    rbx,0xd0
    0x21eb97e: mov    rdi,rbx
    0x21eb981: mov    rsi,r14
    0x21eb984: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb989: mov    rdi,rsp
    0x21eb98c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb991: add    rsp,0x8
    0x21eb995: pop    rbx
    0x21eb996: pop    r14
    0x21eb998: ret
    0x21eb999: add    rbx,0xd0
    0x21eb9a0: mov    rdi,rbx
    0x21eb9a3: add    rsp,0x8
    0x21eb9a7: pop    rbx
    0x21eb9a8: pop    r14
    0x21eb9aa: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eb9af: mov    rbx,rax
    0x21eb9b2: mov    rdi,rsp
    0x21eb9b5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eb9ba: mov    rdi,rbx
    0x21eb9bd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eb960";
}
// XP2 pending 0x21eb9d0
void c6::research::Boost::SetTechnologyType(const char * technologyType) {
    /* XP2 assembly
    0x21eb9d0: push   r14
    0x21eb9d2: push   rbx
    0x21eb9d3: push   rax
    0x21eb9d4: mov    rbx,rdi
    0x21eb9d7: test   rsi,rsi
    0x21eb9da: je     21eba09
    0x21eb9dc: mov    r14,rsp
    0x21eb9df: mov    rdi,r14
    0x21eb9e2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eb9e7: add    rbx,0xe0
    0x21eb9ee: mov    rdi,rbx
    0x21eb9f1: mov    rsi,r14
    0x21eb9f4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21eb9f9: mov    rdi,rsp
    0x21eb9fc: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eba01: add    rsp,0x8
    0x21eba05: pop    rbx
    0x21eba06: pop    r14
    0x21eba08: ret
    0x21eba09: add    rbx,0xe0
    0x21eba10: mov    rdi,rbx
    0x21eba13: add    rsp,0x8
    0x21eba17: pop    rbx
    0x21eba18: pop    r14
    0x21eba1a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21eba1f: mov    rbx,rax
    0x21eba22: mov    rdi,rsp
    0x21eba25: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21eba2a: mov    rdi,rbx
    0x21eba2d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eb9d0";
}
// XP2 pending 0x21eba40
void c6::research::Boost::SetTriggerDescription(const char * triggerDescription) {
    /* XP2 assembly
    0x21eba40: add    rdi,0x30
    0x21eba44: test   rsi,rsi
    0x21eba47: je     21eba4e
    0x21eba49: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eba4e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21eba40";
}
// XP2 pending 0x22237c0
void c6::research::Boost::SetTriggerId(int32 triggerId) {
    /* XP2 assembly
    0x22237c0: mov    DWORD PTR [rdi+0x24],esi
    0x22237c3: ret
    */
    throw "TODO: reconstruct 0x22237c0";
}
// XP2 pending 0x21eba60
void c6::research::Boost::SetTriggerLongDescription(const char * triggerLongDescription) {
    /* XP2 assembly
    0x21eba60: add    rdi,0x38
    0x21eba64: test   rsi,rsi
    0x21eba67: je     21eba6e
    0x21eba69: jmp    1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x21eba6e: jmp    1e500c0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Empty()@plt>
    */
    throw "TODO: reconstruct 0x21eba60";
}
// XP2 pending 0x21eba80
void c6::research::Boost::SetUnit1Type(const char * unit1Type) {
    /* XP2 assembly
    0x21eba80: push   r14
    0x21eba82: push   rbx
    0x21eba83: push   rax
    0x21eba84: mov    rbx,rdi
    0x21eba87: test   rsi,rsi
    0x21eba8a: je     21ebab9
    0x21eba8c: mov    r14,rsp
    0x21eba8f: mov    rdi,r14
    0x21eba92: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21eba97: add    rbx,0xf0
    0x21eba9e: mov    rdi,rbx
    0x21ebaa1: mov    rsi,r14
    0x21ebaa4: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ebaa9: mov    rdi,rsp
    0x21ebaac: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ebab1: add    rsp,0x8
    0x21ebab5: pop    rbx
    0x21ebab6: pop    r14
    0x21ebab8: ret
    0x21ebab9: add    rbx,0xf0
    0x21ebac0: mov    rdi,rbx
    0x21ebac3: add    rsp,0x8
    0x21ebac7: pop    rbx
    0x21ebac8: pop    r14
    0x21ebaca: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ebacf: mov    rbx,rax
    0x21ebad2: mov    rdi,rsp
    0x21ebad5: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ebada: mov    rdi,rbx
    0x21ebadd: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21eba80";
}
// XP2 pending 0x21ebaf0
void c6::research::Boost::SetUnit2Type(const char * unit2Type) {
    /* XP2 assembly
    0x21ebaf0: push   r14
    0x21ebaf2: push   rbx
    0x21ebaf3: push   rax
    0x21ebaf4: mov    rbx,rdi
    0x21ebaf7: test   rsi,rsi
    0x21ebafa: je     21ebb29
    0x21ebafc: mov    r14,rsp
    0x21ebaff: mov    rdi,r14
    0x21ebb02: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x21ebb07: add    rbx,0x100
    0x21ebb0e: mov    rdi,rbx
    0x21ebb11: mov    rsi,r14
    0x21ebb14: call   1e20eb0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x21ebb19: mov    rdi,rsp
    0x21ebb1c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ebb21: add    rsp,0x8
    0x21ebb25: pop    rbx
    0x21ebb26: pop    r14
    0x21ebb28: ret
    0x21ebb29: add    rbx,0x100
    0x21ebb30: mov    rdi,rbx
    0x21ebb33: add    rsp,0x8
    0x21ebb37: pop    rbx
    0x21ebb38: pop    r14
    0x21ebb3a: jmp    1e16cd0 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::Clear()@plt>
    0x21ebb3f: mov    rbx,rax
    0x21ebb42: mov    rdi,rsp
    0x21ebb45: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x21ebb4a: mov    rdi,rbx
    0x21ebb4d: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21ebaf0";
}
// XP2 pending 0x2284280
void c6::research::Boost::SetBoostingCivicReference(const GameCore::Definition::Civic * boostingCivicReference) {
    /* XP2 assembly
    0x2284280: mov    QWORD PTR [rdi+0x118],rsi
    0x2284287: ret
    */
    throw "TODO: reconstruct 0x2284280";
}
// XP2 pending 0x22842b0
void c6::research::Boost::SetBoostingTechReference(const GameCore::Definition::Technology * boostingTechReference) {
    /* XP2 assembly
    0x22842b0: mov    QWORD PTR [rdi+0x120],rsi
    0x22842b7: ret
    */
    throw "TODO: reconstruct 0x22842b0";
}
// XP2 pending 0x2284340
void c6::research::Boost::SetBoostReference(const GameCore::Definition::BoostName * boostReference) {
    /* XP2 assembly
    0x2284340: mov    QWORD PTR [rdi+0x128],rsi
    0x2284347: ret
    */
    throw "TODO: reconstruct 0x2284340";
}
// XP2 pending 0x2284370
void c6::research::Boost::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    /* XP2 assembly
    0x2284370: mov    QWORD PTR [rdi+0x130],rsi
    0x2284377: ret
    */
    throw "TODO: reconstruct 0x2284370";
}
// XP2 pending 0x22843a0
void c6::research::Boost::SetCivicReference(const GameCore::Definition::Civic * civicReference) {
    /* XP2 assembly
    0x22843a0: mov    QWORD PTR [rdi+0x138],rsi
    0x22843a7: ret
    */
    throw "TODO: reconstruct 0x22843a0";
}
// XP2 pending 0x22843d0
void c6::research::Boost::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    /* XP2 assembly
    0x22843d0: mov    QWORD PTR [rdi+0x140],rsi
    0x22843d7: ret
    */
    throw "TODO: reconstruct 0x22843d0";
}
// XP2 pending 0x2284460
void c6::research::Boost::SetGovernmentTierReference(const GameCore::Definition::GovernmentTier * governmentTierReference) {
    /* XP2 assembly
    0x2284460: mov    QWORD PTR [rdi+0x148],rsi
    0x2284467: ret
    */
    throw "TODO: reconstruct 0x2284460";
}
// XP2 pending 0x2284490
void c6::research::Boost::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    /* XP2 assembly
    0x2284490: mov    QWORD PTR [rdi+0x150],rsi
    0x2284497: ret
    */
    throw "TODO: reconstruct 0x2284490";
}
// XP2 pending 0x22844c0
void c6::research::Boost::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    /* XP2 assembly
    0x22844c0: mov    QWORD PTR [rdi+0x158],rsi
    0x22844c7: ret
    */
    throw "TODO: reconstruct 0x22844c0";
}
// XP2 pending 0x22844f0
void c6::research::Boost::SetTechnologyReference(const GameCore::Definition::Technology * technologyReference) {
    /* XP2 assembly
    0x22844f0: mov    QWORD PTR [rdi+0x160],rsi
    0x22844f7: ret
    */
    throw "TODO: reconstruct 0x22844f0";
}
// XP2 pending 0x2284520
void c6::research::Boost::SetUnit1Reference(const GameCore::Definition::Unit * unit1Reference) {
    /* XP2 assembly
    0x2284520: mov    QWORD PTR [rdi+0x168],rsi
    0x2284527: ret
    */
    throw "TODO: reconstruct 0x2284520";
}
// XP2 pending 0x2284550
void c6::research::Boost::SetUnit2Reference(const GameCore::Definition::Unit * unit2Reference) {
    /* XP2 assembly
    0x2284550: mov    QWORD PTR [rdi+0x170],rsi
    0x2284557: ret
    */
    throw "TODO: reconstruct 0x2284550";
}
// XP2 pending 0x231af20
void c6::research::Boost::ResolveProperties(Database::IDatabaseQuery1 * db) {
    /* XP2 assembly
    0x231af20: ret
    */
    throw "TODO: reconstruct 0x231af20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>
// XP2 pending 0x2247580
c6::research::GameTechs::DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247580: xorps  xmm0,xmm0
    0x2247583: movups XMMWORD PTR [rdi+0x20],xmm0
    0x2247587: movups XMMWORD PTR [rdi+0x10],xmm0
    0x224758b: movups XMMWORD PTR [rdi],xmm0
    0x224758e: ret
    */
    throw "TODO: reconstruct 0x2247580";
}
// XP2 pending 0x2247d10
c6::research::GameTechs::~DefinitionCollectionWithTypeIndex() {
    /* XP2 assembly
    0x2247d10: push   rbx
    0x2247d11: mov    rbx,rdi
    0x2247d14: call   1e27510 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::clear()@plt>
    0x2247d19: lea    rdi,[rbx+0x18]
    0x2247d1d: call   1f7a7b0 <std::__1::__vector_base<GameCore::Definition::Technology*, std::__1::allocator<GameCore::Definition::Technology*> >::~__vector_base()@plt>
    0x2247d22: mov    rdi,rbx
    0x2247d25: pop    rbx
    0x2247d26: jmp    1f7a7b0 <std::__1::__vector_base<GameCore::Definition::Technology*, std::__1::allocator<GameCore::Definition::Technology*> >::~__vector_base()@plt>
    */
    throw "TODO: reconstruct 0x2247d10";
}
// XP2 pending 0x22a5610
void c6::research::GameTechs::clear() {
    /* XP2 assembly
    0x22a5610: push   r15
    0x22a5612: push   r14
    0x22a5614: push   rbx
    0x22a5615: mov    r14,rdi
    0x22a5618: mov    rbx,QWORD PTR [r14]
    0x22a561b: mov    r15,QWORD PTR [r14+0x8]
    0x22a561f: cmp    rbx,r15
    0x22a5622: je     22a5647
    0x22a5624: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x22a5630: mov    rdi,QWORD PTR [rbx]
    0x22a5633: test   rdi,rdi
    0x22a5636: je     22a563e
    0x22a5638: mov    rax,QWORD PTR [rdi]
    0x22a563b: call   QWORD PTR [rax+0x8]
    0x22a563e: add    rbx,0x8
    0x22a5642: cmp    r15,rbx
    0x22a5645: jne    22a5630
    0x22a5647: mov    rax,QWORD PTR [r14]
    0x22a564a: mov    rcx,QWORD PTR [r14+0x18]
    0x22a564e: mov    QWORD PTR [r14+0x8],rax
    0x22a5652: mov    QWORD PTR [r14+0x20],rcx
    0x22a5656: pop    rbx
    0x22a5657: pop    r14
    0x22a5659: pop    r15
    0x22a565b: ret
    */
    throw "TODO: reconstruct 0x22a5610";
}
// XP2 pending 0x2309e40
void c6::research::GameTechs::reserve(uint32_t count) {
    /* XP2 assembly
    0x2309e40: push   r14
    0x2309e42: push   rbx
    0x2309e43: push   rax
    0x2309e44: mov    rbx,rdi
    0x2309e47: mov    r14d,esi
    0x2309e4a: mov    rsi,r14
    0x2309e4d: call   1f2e610 <std::__1::vector<GameCore::Definition::Technology*, std::__1::allocator<GameCore::Definition::Technology*> >::reserve(unsigned long)@plt>
    0x2309e52: add    rbx,0x18
    0x2309e56: mov    rdi,rbx
    0x2309e59: mov    rsi,r14
    0x2309e5c: add    rsp,0x8
    0x2309e60: pop    rbx
    0x2309e61: pop    r14
    0x2309e63: jmp    1f2e610 <std::__1::vector<GameCore::Definition::Technology*, std::__1::allocator<GameCore::Definition::Technology*> >::reserve(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2309e40";
}
// XP2 pending 0x2309e80
void c6::research::GameTechs::push_back(GameCore::Definition::Technology * value) {
    /* XP2 assembly
    0x2309e80: push   r14
    0x2309e82: push   rbx
    0x2309e83: push   rax
    0x2309e84: mov    rbx,rdi
    0x2309e87: mov    QWORD PTR [rsp],rsi
    0x2309e8b: test   rsi,rsi
    0x2309e8e: je     2309ed8
    0x2309e90: mov    rax,QWORD PTR [rbx+0x8]
    0x2309e94: cmp    rax,QWORD PTR [rbx+0x10]
    0x2309e98: jae    2309ea8
    0x2309e9a: mov    rcx,QWORD PTR [rsp]
    0x2309e9e: mov    QWORD PTR [rax],rcx
    0x2309ea1: add    QWORD PTR [rbx+0x8],0x8
    0x2309ea6: jmp    2309eb3
    0x2309ea8: mov    rsi,rsp
    0x2309eab: mov    rdi,rbx
    0x2309eae: call   1e30880 <void std::__1::vector<GameCore::Definition::Technology*, std::__1::allocator<GameCore::Definition::Technology*> >::__emplace_back_slow_path<GameCore::Definition::Technology*&>(GameCore::Definition::Technology*&)@plt>
    0x2309eb3: mov    rdi,QWORD PTR [rbx+0x18]
    0x2309eb7: mov    rsi,QWORD PTR [rbx+0x20]
    0x2309ebb: lea    rbx,[rbx+0x18]
    0x2309ebf: mov    r14,rsp
    0x2309ec2: mov    rdx,r14
    0x2309ec5: call   1e74850 <std::__1::__wrap_iter<GameCore::Definition::Technology**> ASL::StdLib::Lower_bound::lower_bound<std::__1::__wrap_iter<GameCore::Definition::Technology**>, GameCore::Definition::Technology*, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::push_back(GameCore::Definition::Technology*)::{lambda(GameCore::Definition::Technology const*, GameCore::Definition::Technology const*)#1}>(std::__1::__wrap_iter<GameCore::Definition::Technology**>, std::__1::__wrap_iter<GameCore::Definition::Technology**>, GameCore::Definition::Technology* const&, GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::push_back(GameCore::Definition::Technology*)::{lambda(GameCore::Definition::Technology const*, GameCore::Definition::Technology const*)#1})@plt>
    0x2309eca: mov    rdi,rbx
    0x2309ecd: mov    rsi,rax
    0x2309ed0: mov    rdx,r14
    0x2309ed3: call   1f37570 <std::__1::__wrap_iter<GameCore::Definition::Technology**> std::__1::vector<GameCore::Definition::Technology*, std::__1::allocator<GameCore::Definition::Technology*> >::emplace<GameCore::Definition::Technology*&>(std::__1::__wrap_iter<GameCore::Definition::Technology* const*>, GameCore::Definition::Technology*&)@plt>
    0x2309ed8: add    rsp,0x8
    0x2309edc: pop    rbx
    0x2309edd: pop    r14
    0x2309edf: ret
    */
    throw "TODO: reconstruct 0x2309e80";
}
// XP2 pending 0x231e840
c6::research::GameTechs::iterator c6::research::GameTechs::begin() {
    /* XP2 assembly
    0x231e840: mov    rax,QWORD PTR [rdi]
    0x231e843: ret
    */
    throw "TODO: reconstruct 0x231e840";
}
// XP2 pending 0x20de430
c6::research::GameTechs::const_iterator c6::research::GameTechs::begin() const {
    /* XP2 assembly
    0x20de430: mov    rax,QWORD PTR [rdi]
    0x20de433: ret
    */
    throw "TODO: reconstruct 0x20de430";
}
// XP2 pending 0x231e850
c6::research::GameTechs::iterator c6::research::GameTechs::end() {
    /* XP2 assembly
    0x231e850: mov    rax,QWORD PTR [rdi+0x8]
    0x231e854: ret
    */
    throw "TODO: reconstruct 0x231e850";
}
// XP2 pending 0x20de440
c6::research::GameTechs::const_iterator c6::research::GameTechs::end() const {
    /* XP2 assembly
    0x20de440: mov    rax,QWORD PTR [rdi+0x8]
    0x20de444: ret
    */
    throw "TODO: reconstruct 0x20de440";
}
// XP2 pending 0x210cdd0
const GameCore::Definition::Technology * c6::research::GameTechs::AtRow(int32_t rowid) const {
    /* XP2 assembly
    0x210cdd0: push   rbp
    0x210cdd1: push   r15
    0x210cdd3: push   r14
    0x210cdd5: push   rbx
    0x210cdd6: push   rax
    0x210cdd7: mov    r15d,esi
    0x210cdda: mov    rbx,QWORD PTR [rdi]
    0x210cddd: mov    rbp,QWORD PTR [rdi+0x8]
    0x210cde1: xor    r14d,r14d
    0x210cde4: cmp    rbx,rbp
    0x210cde7: je     210ce0b
    0x210cde9: nop    DWORD PTR [rax+0x0]
    0x210cdf0: mov    rdi,QWORD PTR [rbx]
    0x210cdf3: call   1f2cd00 <GameCore::Definition::Technology::GetDatabaseRowId() const@plt>
    0x210cdf8: cmp    eax,r15d
    0x210cdfb: je     210ce08
    0x210cdfd: add    rbx,0x8
    0x210ce01: cmp    rbp,rbx
    0x210ce04: jne    210cdf0
    0x210ce06: jmp    210ce0b
    0x210ce08: mov    r14,QWORD PTR [rbx]
    0x210ce0b: mov    rax,r14
    0x210ce0e: add    rsp,0x8
    0x210ce12: pop    rbx
    0x210ce13: pop    r14
    0x210ce15: pop    r15
    0x210ce17: pop    rbp
    0x210ce18: ret
    */
    throw "TODO: reconstruct 0x210cdd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::Technology
// XP2 pending 0x2280a80
c6::research::Technology::~Technology() {
    /* XP2 assembly
    0x2280a80: push   rbx
    0x2280a81: mov    rbx,rdi
    0x2280a84: mov    rax,QWORD PTR [rip+0x188d525]        # 3b0dfb0 <vtable for GameCore::Definition::Technology+0xe6548>
    0x2280a8b: add    rax,0x10
    0x2280a8f: mov    QWORD PTR [rbx],rax
    0x2280a92: lea    rdi,[rbx+0x178]
    0x2280a99: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2280a9e: lea    rdi,[rbx+0x160]
    0x2280aa5: call   1e58300 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::~DefinitionReferenceCollection()@plt>
    0x2280aaa: lea    rdi,[rbx+0x148]
    0x2280ab1: call   1ebdb30 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::~DefinitionReferenceCollection()@plt>
    0x2280ab6: lea    rdi,[rbx+0x130]
    0x2280abd: call   1e3b950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::~DefinitionReferenceCollection()@plt>
    0x2280ac2: lea    rdi,[rbx+0x118]
    0x2280ac9: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2280ace: lea    rdi,[rbx+0x100]
    0x2280ad5: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2280ada: lea    rdi,[rbx+0xe8]
    0x2280ae1: call   1e83130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::~DefinitionReferenceCollection()@plt>
    0x2280ae6: lea    rdi,[rbx+0xd0]
    0x2280aed: call   1fa4670 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>::~DefinitionReferenceCollection()@plt>
    0x2280af2: lea    rdi,[rbx+0xa8]
    0x2280af9: call   1f87b20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::~DefinitionReferenceCollection()@plt>
    0x2280afe: lea    rdi,[rbx+0x90]
    0x2280b05: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2280b0a: lea    rdi,[rbx+0x78]
    0x2280b0e: call   1f41690 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::~DefinitionReferenceCollection()@plt>
    0x2280b13: lea    rdi,[rbx+0x60]
    0x2280b17: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2280b1c: lea    rdi,[rbx+0x50]
    0x2280b20: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2280b25: lea    rdi,[rbx+0x40]
    0x2280b29: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2280b2e: lea    rdi,[rbx+0x38]
    0x2280b32: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280b37: lea    rdi,[rbx+0x30]
    0x2280b3b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280b40: lea    rdi,[rbx+0x28]
    0x2280b44: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2280b49: mov    rdi,rbx
    0x2280b4c: pop    rbx
    0x2280b4d: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    throw "TODO: reconstruct 0x2280a80";
}
// XP2 pending 0x2280b60
c6::research::Technology::~Technology() {
    /* XP2 assembly
    0x2280b60: push   rbx
    0x2280b61: mov    rbx,rdi
    0x2280b64: call   1e02020 <GameCore::Definition::Technology::~Technology()@plt>
    0x2280b69: mov    rdi,rbx
    0x2280b6c: pop    rbx
    0x2280b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2280b60";
}
// XP2 pending 0x21e39f0
const char * c6::research::Technology::GetName() const {
    /* XP2 assembly
    0x21e39f0: add    rdi,0x30
    0x21e39f4: jmp    1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    */
    throw "TODO: reconstruct 0x21e39f0";
}
// XP2 pending 0x2321ef0
void c6::research::Technology::SetBoostCollectionReference(GameCore::Definition::BoostReferenceCollection && boostCollectionReference) {
    /* XP2 assembly
    0x2321ef0: add    rdi,0x78
    0x2321ef4: jmp    1f89e40 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>&&)@plt>
    */
    throw "TODO: reconstruct 0x2321ef0";
}
// XP2 pending 0x21d62a0
const GameCore::Definition::BuildingReferenceCollection & c6::research::Technology::GetBuildingCollectionReference() const {
    /* XP2 assembly
    0x21d62a0: lea    rax,[rdi+0x90]
    0x21d62a7: ret
    */
    throw "TODO: reconstruct 0x21d62a0";
}
// XP2 pending 0x2321f20
void c6::research::Technology::SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference) {
    /* XP2 assembly
    0x2321f20: add    rdi,0x90
    0x2321f27: jmp    1e12350 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>&&)@plt>
    */
    throw "TODO: reconstruct 0x2321f20";
}
// XP2 pending 0x21d62b0
const GameCore::Definition::DistrictReferenceCollection & c6::research::Technology::GetDistrictCollectionReference() const {
    /* XP2 assembly
    0x21d62b0: lea    rax,[rdi+0xa8]
    0x21d62b7: ret
    */
    throw "TODO: reconstruct 0x21d62b0";
}
// XP2 pending 0x2321f50
void c6::research::Technology::SetDistrictCollectionReference(GameCore::Definition::DistrictReferenceCollection && districtCollectionReference) {
    /* XP2 assembly
    0x2321f50: add    rdi,0xa8
    0x2321f57: jmp    1e352f0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>&&)@plt>
    */
    throw "TODO: reconstruct 0x2321f50";
}
// XP2 pending 0x21d6230
const GameCore::Definition::Unit * c6::research::Technology::GetEmbarkUnitReference() const {
    /* XP2 assembly
    0x21d6230: mov    rax,QWORD PTR [rdi+0xc0]
    0x21d6237: ret
    */
    throw "TODO: reconstruct 0x21d6230";
}
// XP2 pending 0x2321f80
void c6::research::Technology::SetEmbarkUnitReference(const GameCore::Definition::Unit * embarkUnitReference) {
    /* XP2 assembly
    0x2321f80: mov    QWORD PTR [rdi+0xc0],rsi
    0x2321f87: ret
    */
    throw "TODO: reconstruct 0x2321f80";
}
// XP2 pending 0x21d62d0
const GameCore::Definition::ImprovementReferenceCollection & c6::research::Technology::GetImprovementCollection() const {
    /* XP2 assembly
    0x21d62d0: lea    rax,[rdi+0xd0]
    0x21d62d7: ret
    */
    throw "TODO: reconstruct 0x21d62d0";
}
// XP2 pending 0x2322240
void c6::research::Technology::SetImprovementCollection(GameCore::Definition::ImprovementReferenceCollection && improvementCollection) {
    /* XP2 assembly
    0x2322240: add    rdi,0xd0
    0x2322247: jmp    1ee1400 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement>&&)@plt>
    */
    throw "TODO: reconstruct 0x2322240";
}
// XP2 pending 0x21d6280
const GameCore::Definition::Improvement_TourismReferenceCollection & c6::research::Technology::GetImprovementTourismCollection() const {
    /* XP2 assembly
    0x21d6280: lea    rax,[rdi+0xe8]
    0x21d6287: ret
    */
    throw "TODO: reconstruct 0x21d6280";
}
// XP2 pending 0x2322300
void c6::research::Technology::SetImprovementTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection) {
    /* XP2 assembly
    0x2322300: add    rdi,0xe8
    0x2322307: jmp    1f74820 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>&&)@plt>
    */
    throw "TODO: reconstruct 0x2322300";
}
// XP2 pending 0x2322330
void c6::research::Technology::SetMandatoryObsoleteTechCollection(GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteTechCollection) {
    /* XP2 assembly
    0x2322330: add    rdi,0x100
    0x2322337: jmp    1e52970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    throw "TODO: reconstruct 0x2322330";
}
// XP2 pending 0x2322360
void c6::research::Technology::SetObsoleteTechCollection(GameCore::Definition::UnitReferenceCollection && obsoleteTechCollection) {
    /* XP2 assembly
    0x2322360: add    rdi,0x118
    0x2322367: jmp    1e52970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    throw "TODO: reconstruct 0x2322360";
}
// XP2 pending 0x21d6300
const GameCore::Definition::PolicyReferenceCollection & c6::research::Technology::GetPolicyCollection() const {
    /* XP2 assembly
    0x21d6300: lea    rax,[rdi+0x130]
    0x21d6307: ret
    */
    throw "TODO: reconstruct 0x21d6300";
}
// XP2 pending 0x2322390
void c6::research::Technology::SetPolicyCollection(GameCore::Definition::PolicyReferenceCollection && policyCollection) {
    /* XP2 assembly
    0x2322390: add    rdi,0x130
    0x2322397: jmp    1eeff60 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>&&)@plt>
    */
    throw "TODO: reconstruct 0x2322390";
}
// XP2 pending 0x2322680
void c6::research::Technology::SetPrereqTechCollection(GameCore::Definition::TechnologyPrereqReferenceCollection && prereqTechCollection) {
    /* XP2 assembly
    0x2322680: add    rdi,0x148
    0x2322687: jmp    1f57710 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::TechnologyPrereq>&&)@plt>
    */
    throw "TODO: reconstruct 0x2322680";
}
// XP2 pending 0x21d62c0
const GameCore::Definition::ProjectReferenceCollection & c6::research::Technology::GetProjectCollection() const {
    /* XP2 assembly
    0x21d62c0: lea    rax,[rdi+0x160]
    0x21d62c7: ret
    */
    throw "TODO: reconstruct 0x21d62c0";
}
// XP2 pending 0x2322740
void c6::research::Technology::SetProjectCollection(GameCore::Definition::ProjectReferenceCollection && projectCollection) {
    /* XP2 assembly
    0x2322740: add    rdi,0x160
    0x2322747: jmp    1f74000 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Project>&&)@plt>
    */
    throw "TODO: reconstruct 0x2322740";
}
// XP2 pending 0x21d6270
const GameCore::Definition::UnitReferenceCollection & c6::research::Technology::GetUnitCollection() const {
    /* XP2 assembly
    0x21d6270: lea    rax,[rdi+0x178]
    0x21d6277: ret
    */
    throw "TODO: reconstruct 0x21d6270";
}
// XP2 pending 0x2322770
void c6::research::Technology::SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection) {
    /* XP2 assembly
    0x2322770: add    rdi,0x178
    0x2322777: jmp    1e52970 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::operator=(GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>&&)@plt>
    */
    throw "TODO: reconstruct 0x2322770";
}
// XP2 pending 0x231e860
void c6::research::Technology::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    /* XP2 assembly
    0x231e860: push   r14
    0x231e862: push   rbx
    0x231e863: push   rax
    0x231e864: mov    r14,rsi
    0x231e867: mov    rbx,rdi
    0x231e86a: call   1e6a670 <GameCore::Definition::Technology::GetTypeName() const@plt>
    0x231e86f: mov    rdi,rbx
    0x231e872: mov    rsi,r14
    0x231e875: mov    rdx,rax
    0x231e878: add    rsp,0x8
    0x231e87c: pop    rbx
    0x231e87d: pop    r14
    0x231e87f: jmp    1ebf150 <GameCore::Definition::IProperties::_ResolveProperties(Database::IDatabaseQuery1*, char const*)@plt>
    */
    throw "TODO: reconstruct 0x231e860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::TechNode
// XP2 pending 0x2a2e620
c6::research::TechNode::~TechNode() {
    /* XP2 assembly
    0x2a2e620: add    rdi,0x10
    0x2a2e624: jmp    1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    */
    throw "TODO: reconstruct 0x2a2e620";
}
// XP2 pending 0x2a2ed40
c6::research::TechNode::TechNode(GameCore::Game::TechNode &&) {
    /* XP2 assembly
    0x2a2ed40: push   r14
    0x2a2ed42: push   rbx
    0x2a2ed43: push   rax
    0x2a2ed44: mov    r14,rsi
    0x2a2ed47: mov    rbx,rdi
    0x2a2ed4a: mov    al,BYTE PTR [r14+0x4]
    0x2a2ed4e: mov    BYTE PTR [rbx+0x4],al
    0x2a2ed51: mov    eax,DWORD PTR [r14]
    0x2a2ed54: mov    DWORD PTR [rbx],eax
    0x2a2ed56: lea    rdi,[rbx+0x8]
    0x2a2ed5a: lea    rsi,[r14+0x8]
    0x2a2ed5e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2a2ed63: add    rbx,0x10
    0x2a2ed67: add    r14,0x10
    0x2a2ed6b: mov    rdi,rbx
    0x2a2ed6e: mov    rsi,r14
    0x2a2ed71: add    rsp,0x8
    0x2a2ed75: pop    rbx
    0x2a2ed76: pop    r14
    0x2a2ed78: jmp    1e73d50 <eastl::vector<GameCore::TechTypes, eastl::allocator>::vector(eastl::vector<GameCore::TechTypes, eastl::allocator>&&)@plt>
    */
    throw "TODO: reconstruct 0x2a2ed40";
}
// XP2 pending 0x2a2eec0
GameCore::Game::TechNode & c6::research::TechNode::operator=(GameCore::Game::TechNode &&) {
    /* XP2 assembly
    0x2a2eec0: push   r14
    0x2a2eec2: push   rbx
    0x2a2eec3: push   rax
    0x2a2eec4: mov    rbx,rsi
    0x2a2eec7: mov    r14,rdi
    0x2a2eeca: mov    al,BYTE PTR [rbx+0x4]
    0x2a2eecd: mov    BYTE PTR [r14+0x4],al
    0x2a2eed1: mov    eax,DWORD PTR [rbx]
    0x2a2eed3: mov    DWORD PTR [r14],eax
    0x2a2eed6: lea    rdi,[r14+0x8]
    0x2a2eeda: lea    rsi,[rbx+0x8]
    0x2a2eede: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2a2eee3: lea    rdi,[r14+0x10]
    0x2a2eee7: add    rbx,0x10
    0x2a2eeeb: mov    rsi,rbx
    0x2a2eeee: call   1f98730 <eastl::vector<GameCore::TechTypes, eastl::allocator>::operator=(eastl::vector<GameCore::TechTypes, eastl::allocator>&&)@plt>
    0x2a2eef3: mov    rax,r14
    0x2a2eef6: add    rsp,0x8
    0x2a2eefa: pop    rbx
    0x2a2eefb: pop    r14
    0x2a2eefd: ret
    */
    throw "TODO: reconstruct 0x2a2eec0";
}
// XP2 pending 0x2a30b40
c6::research::TechNode::TechNode(const GameCore::Game::TechNode &) {
    /* XP2 assembly
    0x2a30b40: push   r14
    0x2a30b42: push   rbx
    0x2a30b43: push   rax
    0x2a30b44: mov    r14,rsi
    0x2a30b47: mov    rbx,rdi
    0x2a30b4a: mov    al,BYTE PTR [r14+0x4]
    0x2a30b4e: mov    BYTE PTR [rbx+0x4],al
    0x2a30b51: mov    eax,DWORD PTR [r14]
    0x2a30b54: mov    DWORD PTR [rbx],eax
    0x2a30b56: lea    rdi,[rbx+0x8]
    0x2a30b5a: lea    rsi,[r14+0x8]
    0x2a30b5e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2a30b63: add    rbx,0x10
    0x2a30b67: add    r14,0x10
    0x2a30b6b: mov    rdi,rbx
    0x2a30b6e: mov    rsi,r14
    0x2a30b71: add    rsp,0x8
    0x2a30b75: pop    rbx
    0x2a30b76: pop    r14
    0x2a30b78: jmp    1e470d0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::vector(eastl::vector<GameCore::TechTypes, eastl::allocator> const&)@plt>
    */
    throw "TODO: reconstruct 0x2a30b40";
}
// XP2 pending 0x2a30ca0
GameCore::Game::TechNode & c6::research::TechNode::operator=(const GameCore::Game::TechNode &) {
    /* XP2 assembly
    0x2a30ca0: push   r14
    0x2a30ca2: push   rbx
    0x2a30ca3: push   rax
    0x2a30ca4: mov    rbx,rsi
    0x2a30ca7: mov    r14,rdi
    0x2a30caa: mov    al,BYTE PTR [rbx+0x4]
    0x2a30cad: mov    BYTE PTR [r14+0x4],al
    0x2a30cb1: mov    eax,DWORD PTR [rbx]
    0x2a30cb3: mov    DWORD PTR [r14],eax
    0x2a30cb6: lea    rdi,[r14+0x8]
    0x2a30cba: lea    rsi,[rbx+0x8]
    0x2a30cbe: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2a30cc3: lea    rdi,[r14+0x10]
    0x2a30cc7: add    rbx,0x10
    0x2a30ccb: mov    rsi,rbx
    0x2a30cce: call   1e872e0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::operator=(eastl::vector<GameCore::TechTypes, eastl::allocator> const&)@plt>
    0x2a30cd3: mov    rax,r14
    0x2a30cd6: add    rsp,0x8
    0x2a30cda: pop    rbx
    0x2a30cdb: pop    r14
    0x2a30cdd: ret
    */
    throw "TODO: reconstruct 0x2a30ca0";
}
// XP2 pending 0x2a2c630
AutoVariableString c6::research::TechNode::toString() const {
    /* XP2 assembly
    0x2a2c630: push   rbp
    0x2a2c631: push   r15
    0x2a2c633: push   r14
    0x2a2c635: push   rbx
    0x2a2c636: push   rax
    0x2a2c637: mov    rbx,rsi
    0x2a2c63a: mov    r14,rdi
    0x2a2c63d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a2c642: mov    esi,0x200
    0x2a2c647: mov    rdi,r14
    0x2a2c64a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a2c64f: mov    r15d,DWORD PTR [rbx]
    0x2a2c652: movzx  ebp,BYTE PTR [rbx+0x4]
    0x2a2c656: lea    rdi,[rbx+0x8]
    0x2a2c65a: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2a2c65f: cvtss2sd xmm0,xmm0
    0x2a2c663: lea    rsi,[rip+0x50ac77]        # 2f372e1 <typeinfo name for GameCore::Game::Culture+0x61>
    0x2a2c66a: mov    al,0x1
    0x2a2c66c: mov    rdi,r14
    0x2a2c66f: mov    edx,r15d
    0x2a2c672: mov    ecx,ebp
    0x2a2c674: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a2c679: lea    rsi,[rip+0x50ac8c]        # 2f3730c <typeinfo name for GameCore::Game::Culture+0x8c>
    0x2a2c680: mov    rdi,r14
    0x2a2c683: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2a2c688: add    rbx,0x10
    0x2a2c68c: mov    rdi,r14
    0x2a2c68f: mov    rsi,rbx
    0x2a2c692: call   1f5e520 <AutoVariableString& AutoVariable::toStringVec<eastl::vector<GameCore::TechTypes, eastl::allocator> >(AutoVariableString&, eastl::vector<GameCore::TechTypes, eastl::allocator> const&)@plt>
    0x2a2c697: mov    rax,r14
    0x2a2c69a: add    rsp,0x8
    0x2a2c69e: pop    rbx
    0x2a2c69f: pop    r14
    0x2a2c6a1: pop    r15
    0x2a2c6a3: pop    rbp
    0x2a2c6a4: ret
    0x2a2c6a5: mov    rbx,rax
    0x2a2c6a8: mov    rdi,r14
    0x2a2c6ab: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a2c6b0: mov    rdi,rbx
    0x2a2c6b3: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a2c630";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Techs
// XP2 pending 0x2a2c840
c6::research::GameTechs::~GameTechs() {
    /* XP2 assembly
    0x2a2c840: push   rbx
    0x2a2c841: mov    rbx,rdi
    0x2a2c844: mov    rax,QWORD PTR [rip+0x10f5575]        # 3b21dc0 <vtable for GameCore::Game::Techs+0x4d660>
    0x2a2c84b: add    rax,0x10
    0x2a2c84f: mov    QWORD PTR [rbx],rax
    0x2a2c852: lea    rdi,[rbx+0x110]
    0x2a2c859: call   1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    0x2a2c85e: lea    rdi,[rbx+0xe0]
    0x2a2c865: call   1e99f30 <FAutoVariable<eastl::vector<GameCore::TechTypes, eastl::allocator>, GameCore::Game::Techs>::~FAutoVariable()@plt>
    0x2a2c86a: lea    rdi,[rbx+0xb0]
    0x2a2c871: call   1e6b710 <FAutoVariable<eastl::vector<GameCore::Game::TechNode, eastl::allocator>, GameCore::Game::Techs>::~FAutoVariable()@plt>
    0x2a2c876: lea    rdi,[rbx+0x18]
    0x2a2c87a: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a2c87f: mov    rdi,rbx
    0x2a2c882: pop    rbx
    0x2a2c883: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x2a2c840";
}
// XP2 pending 0x2a2c890
c6::research::GameTechs::~GameTechs() {
    /* XP2 assembly
    0x2a2c890: push   rbx
    0x2a2c891: mov    rbx,rdi
    0x2a2c894: call   1eea5e0 <GameCore::Game::Techs::~Techs()@plt>
    0x2a2c899: mov    rdi,rbx
    0x2a2c89c: pop    rbx
    0x2a2c89d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2a2c890";
}
// XP2 pending 0x276a2e0
const GameCore::Game::TechList & c6::research::GameTechs::GetActiveTechs() const {
    /* XP2 assembly
    0x276a2e0: lea    rax,[rdi+0xf0]
    0x276a2e7: ret
    */
    throw "TODO: reconstruct 0x276a2e0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Techs
// XP2 pending 0x2b8a800
c6::research::PlayerTechs::~PlayerTechs() {
    /* XP2 assembly
    0x2b8a800: push   rbx
    0x2b8a801: mov    rbx,rdi
    0x2b8a804: lea    rdi,[rbx+0x1d8]
    0x2b8a80b: call   1ef2a40 <FAutoVariable<int, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a810: lea    rdi,[rbx+0x1c0]
    0x2b8a817: call   1ef2a40 <FAutoVariable<int, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a81c: lea    rdi,[rbx+0x1a8]
    0x2b8a823: call   1ef2a40 <FAutoVariable<int, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a828: lea    rdi,[rbx+0x180]
    0x2b8a82f: call   1eeaa90 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a834: lea    rdi,[rbx+0x158]
    0x2b8a83b: call   1e43be0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a840: lea    rdi,[rbx+0x130]
    0x2b8a847: call   1e43be0 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a84c: lea    rdi,[rbx+0x118]
    0x2b8a853: call   1e7ee30 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a858: lea    rdi,[rbx+0x100]
    0x2b8a85f: call   1e7ee30 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a864: lea    rdi,[rbx+0xb8]
    0x2b8a86b: call   1f4b020 <FAutoVariable<GameCore::Utilities::Queue<GameCore::TechTypes, 4>, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a870: lea    rdi,[rbx+0xa0]
    0x2b8a877: call   1ef2a40 <FAutoVariable<int, GameCore::Player::Techs>::~FAutoVariable()@plt>
    0x2b8a87c: lea    rdi,[rbx+0x98]
    0x2b8a883: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b8a888: mov    rdi,rbx
    0x2b8a88b: pop    rbx
    0x2b8a88c: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x2b8a800";
}
// XP2 pending 0x2b8b9b0
int c6::research::PlayerTechs::EstimateTurnsTo(GameCore::TechTypes eTech) const {
    /* XP2 assembly
    0x2b8b9b0: push   rbp
    0x2b8b9b1: push   r15
    0x2b8b9b3: push   r14
    0x2b8b9b5: push   r12
    0x2b8b9b7: push   rbx
    0x2b8b9b8: mov    r14d,esi
    0x2b8b9bb: mov    r12,rdi
    0x2b8b9be: call   1f7b1f0 <GameCore::Definitions::GetTechnologyDefinitions()@plt>
    0x2b8b9c3: mov    rbx,rax
    0x2b8b9c6: call   1f5c360 <GameCore::Game::Techs::Get()@plt>
    0x2b8b9cb: mov    r15,rax
    0x2b8b9ce: xor    ebp,ebp
    0x2b8b9d0: cmp    r14d,0xffffffff
    0x2b8b9d4: je     2b8ba76
    0x2b8b9da: mov    rdi,r12
    0x2b8b9dd: mov    esi,r14d
    0x2b8b9e0: call   1fb8900 <GameCore::Player::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2b8b9e5: test   al,al
    0x2b8b9e7: jne    2b8ba76
    0x2b8b9ed: mov    rdi,rbx
    0x2b8b9f0: mov    esi,r14d
    0x2b8b9f3: call   1f14090 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Technology>::At(unsigned int) const@plt>
    0x2b8b9f8: test   rax,rax
    0x2b8b9fb: je     2b8ba76
    0x2b8b9fd: mov    rdi,r15
    0x2b8ba00: mov    esi,r14d
    0x2b8ba03: call   1e19410 <GameCore::Game::Techs::HasTech(GameCore::TechTypes) const@plt>
    0x2b8ba08: test   al,al
    0x2b8ba0a: je     2b8ba76
    0x2b8ba0c: mov    rdi,r15
    0x2b8ba0f: mov    esi,r14d
    0x2b8ba12: call   1e47180 <GameCore::Game::Techs::GetTechPrerequisites(GameCore::TechTypes) const@plt>
    0x2b8ba17: mov    rbx,rax
    0x2b8ba1a: mov    rdi,rbx
    0x2b8ba1d: call   1e0ed30 <eastl::vector<GameCore::TechTypes, eastl::allocator>::begin() const@plt>
    0x2b8ba22: mov    rbp,rax
    0x2b8ba25: mov    rdi,rbx
    0x2b8ba28: call   1f7d9b0 <eastl::vector<GameCore::TechTypes, eastl::allocator>::end() const@plt>
    0x2b8ba2d: mov    r15,rax
    0x2b8ba30: xor    ebx,ebx
    0x2b8ba32: cmp    rbp,r15
    0x2b8ba35: je     2b8ba56
    0x2b8ba37: nop    WORD PTR [rax+rax*1+0x0]
    0x2b8ba40: mov    esi,DWORD PTR [rbp+0x0]
    0x2b8ba43: mov    rdi,r12
    0x2b8ba46: call   1ed2a70 <GameCore::Player::Techs::EstimateTurnsTo(GameCore::TechTypes) const@plt>
    0x2b8ba4b: add    ebx,eax
    0x2b8ba4d: add    rbp,0x4
    0x2b8ba51: cmp    r15,rbp
    0x2b8ba54: jne    2b8ba40
    0x2b8ba56: mov    rdi,r12
    0x2b8ba59: mov    esi,r14d
    0x2b8ba5c: call   1e81dd0 <GameCore::Player::Techs::GetTurnsLeft(GameCore::TechTypes) const@plt>
    0x2b8ba61: mov    ebp,eax
    0x2b8ba63: test   ebp,ebp
    0x2b8ba65: jns    2b8ba74
    0x2b8ba67: mov    esi,r14d
    0x2b8ba6a: call   1fb9178 <GameCore::Player::Techs::GetResearchCost(GameCore::TechTypes) const@plt>
    0x2b8ba6f: add    eax,eax
    0x2b8ba71: lea    ebp,[rax+rax*4]
    0x2b8ba74: add    ebp,ebx
    0x2b8ba76: mov    eax,ebp
    0x2b8ba78: pop    rbx
    0x2b8ba79: pop    r12
    0x2b8ba7b: pop    r14
    0x2b8ba7d: pop    r15
    0x2b8ba7f: pop    rbp
    0x2b8ba80: ret
    */
    throw "TODO: reconstruct 0x2b8b9b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement
// XP2 pending 0x2a31350
GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement::WeightedElement() {
    /* XP2 assembly
    0x2a31350: mov    QWORD PTR [rdi],0x0
    0x2a31357: ret
    */
    throw "TODO: reconstruct 0x2a31350";
}
// XP2 pending 0x2a314d0
GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement::WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::TechTypes, 1>::WeightedElement & source) {
    /* XP2 assembly
    0x2a314d0: mov    eax,DWORD PTR [rsi]
    0x2a314d2: mov    DWORD PTR [rdi],eax
    0x2a314d4: mov    eax,DWORD PTR [rsi+0x4]
    0x2a314d7: mov    DWORD PTR [rdi+0x4],eax
    0x2a314da: ret
    */
    throw "TODO: reconstruct 0x2a314d0";
}
#endif // XP2 scaffold
