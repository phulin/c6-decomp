#include "c6/Types/vector.hpp"
#include "GameCore/Utilities/queue.hpp"
#include "c6/research/research.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/research/research_init.hpp"
#include "c6/initialization/starting_grants.hpp"
#include "c6/resource_reveal/resource_reveal.hpp"
#include "c6/city_yield.hpp"
#include "c6/great_people/great_people.hpp"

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
    GameCore::Utilities::Queue<TechId>::RemoveByValue(queue, id);
}

// Linux XP2 RVA 0x2b8e530
void detail::Remove(std::vector<TechId>& queue, std::span<const TechId> other) {
    GameCore::Utilities::Queue<TechId>::Remove(queue, other);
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
    return c6::Types::Vector<Pool::value_type>::Erase(pool, index);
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
