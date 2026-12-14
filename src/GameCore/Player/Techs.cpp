#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/GovernmentTier.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/ReferenceIndices.hpp"
#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Map/Plot/Yields.hpp"
#include "Types/VectorErase.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/Player/Techs.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Player/Techs/Costs.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Game/GreatPeople.hpp"

#include <algorithm>
#include <cstring>
#include <stdexcept>
#include <utility>

namespace Simulation::Research {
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

}

namespace GameCore::Definition {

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
void Technology::SetUITreeRow(const std::optional<Simulation::Research::Int>& value) { ui_tree_row = value; }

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

} // namespace GameCore::Definition

namespace Simulation::Research {

// Linux XP2 RVA 0x1fcca30
const GameCore::Definition::Technology* TechnologyCollection::At(std::uint32_t index) const {
    if (index >= rows.size() || !rows[index].present) return nullptr;
    return &rows[index];
}

// Linux XP2 RVA 0x2016740
std::uint32_t TechnologyCollection::size() const { return static_cast<std::uint32_t>(rows.size()); }

// Linux XP2 RVA 0x2016730
std::uint32_t TechnologyCollection::GetCount() const { return size(); }

}

namespace GameCore::Game {

// Linux XP2 RVA 0x2a2c6c0
Techs::Techs(Simulation::Research::Int speed_percent)
    : archive_id(GameCore::Player::ComponentID{-1, 0x51, 0}.GetBits()), economic_(speed_percent) {
    // Reject unsupported speeds before any player state can change.
    (void)economic_.AdjustForGameSpeed(0);
}

// Linux XP2 RVA 0x2189530
auto Techs::begin() const -> std::vector<Simulation::Research::TechId>::const_iterator { return iteration.begin(); }

// Linux XP2 RVA 0x2189540
auto Techs::end() const -> std::vector<Simulation::Research::TechId>::const_iterator { return iteration.end(); }

// Linux XP2 RVA 0x276a270
Simulation::Research::TechId TechNode::GetType() const { return type; }

// Linux XP2 RVA 0x276a280
Simulation::Research::Int TechNode::GetCost() const { return cost_q8; }

// Linux XP2 RVA 0x276a2a0
std::span<const Simulation::Research::TechId> TechNode::GetPrereqs() const { return prerequisites; }

// Linux XP2 RVA 0x2a2e460
bool TechNode::IsActive() const { return active; }

} // namespace GameCore::Game

namespace GameCore::Definition {

// Linux XP2 RVA 0x2a2e470
Simulation::Research::Int Technology::GetCost() const { return cost; }

} // namespace GameCore::Definition

namespace GameCore::Game {

// Linux XP2 RVA 0x2a2e480
Simulation::Research::Int Techs::TechCostPercentChangeAfterGameEra() const { return after_era_percent_change; }

// Linux XP2 RVA 0x2a2e490
Simulation::Research::Int Techs::TechCostPercentChangeBeforeGameEra() const { return before_era_percent_change; }

} // namespace GameCore::Game

namespace GameCore::Definition {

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
const GameCore::Definition::TechnologyPrereqReferenceCollection& Technology::GetPrereqTechCollection() const { return prerequisites; }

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
Simulation::Research::TechId Boost::GetBoostingTechReference() const { return boosting_tech; }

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
Simulation::Research::TechId Boost::GetTechnologyReference() const { return technology; }

// Linux XP2 RVA 0x1fccca0
std::int32_t Boost::GetUnit1Reference() const { return unit1; }

// Linux XP2 RVA 0x1fcccc0
std::int32_t Boost::GetUnit2Reference() const { return unit2; }

} // namespace GameCore::Definition

namespace GameCore::Game {

// XP2's auxiliary index is hash sorted. The resolved definitions have unique hashes.
// Linux XP2 RVA 0x20164b0
const GameCore::Definition::Technology* Techs::FindTechnology(std::uint32_t key) const {
    const Simulation::Research::TechnologyCollection collection{definitions};
    if (key < collection.GetCount()) return collection.At(key);
    for (const auto& row : definitions) {
        if (row.present && row.GetTypeHash() == key) return &row;
    }
    return nullptr;
}

} // namespace GameCore::Game

namespace Simulation::Research {

// Linux XP2 RVA 0x2a2d740
bool Detail::MatchesTech(const GameCore::Game::TechNode& node, TechId id) { return node.GetType() == id; }

}

namespace GameCore::Game {

// Linux XP2 RVA 0x2a2d180
const TechNode* Techs::GetTechNode(Simulation::Research::TechId id) const {
    if (id == Simulation::Research::no_tech) {
        return nullptr;
    }
    if (Simulation::Research::InRange(nodes, id) && nodes[id].GetType() == id) {
        return &nodes[id];
    }
    for (const auto& node : nodes) if (Simulation::Research::Detail::MatchesTech(node, id)) return &node;
    return nullptr;
}

// Linux XP2 RVA 0x2a2d3e0
std::span<const Simulation::Research::TechId> Techs::GetTechPrerequisites(Simulation::Research::TechId id) const {
    const auto* node = GetTechNode(id);
    if (!node) return {};
    return node->GetPrereqs();
}

// Linux XP2 RVA 0x2a2d160
bool Techs::HasTech(Simulation::Research::TechId id) const {
    const auto* node = GetTechNode(id);
    return node && node->IsActive();
}

// Linux XP2 RVA 0x2a2d210
Simulation::Research::Int Techs::GetTechCost(Simulation::Research::TechId id, bool base_cost) const {
    const auto* node = GetTechNode(id);
    const auto* definition = FindTechnology(id);
    if (!node || !definition) return -1;
    const auto whole = node->GetCost() >> 8;
    auto cost = Simulation::Research::Q8(whole == -1 ? definition->GetCost() : whole);
    if (!base_cost) {
        const auto era = definition->GetEraReference();
        if (era != current_era && Simulation::Research::InRange(eras, era)
            && Simulation::Research::InRange(eras, current_era)) {
            const auto change = Simulation::GreatPeople::GetMaxEra(eras, era, current_era) == era
                ? TechCostPercentChangeAfterGameEra() : TechCostPercentChangeBeforeGameEra();
            cost = Simulation::Research::ScaleByPercentage(cost, Simulation::Research::Q8(Simulation::Research::Wrap(100LL + change)));
        }
        cost = economic_.AdjustForGameSpeed(cost);
    }
    return cost <= 0 ? 1 : cost >> 8;
}

// Linux XP2 RVA 0x2842870
bool Techs::HasBoost(Simulation::Research::TechId id) const {
    if (!Simulation::Research::InRange(definitions, id) || !definitions[id].present) return false;
    const auto& refs = definitions[id].GetBoostCollectionReference();
    if (!refs) return std::ranges::find(boosts, id, &GameCore::Definition::Boost::GetTechnologyReference) != boosts.end();
    return std::ranges::any_of(*refs, [&](Simulation::Research::Int row) { return Simulation::Research::InRange(boosts, row); });
}

// Linux XP2 RVA 0x2842cd0
Simulation::Research::Int Techs::GetBoostValue(const GameCore::Definition::Boost& boost) const {
    const auto technology = boost.GetTechnologyReference();
    const auto civic = boost.GetCivicReference();
    Simulation::Research::Int cost = technology == Simulation::Research::no_tech ? 0 : GetTechCost(technology);
    if (civic != Simulation::Civics::no_civic) {
        if (!culture) throw std::invalid_argument("mixed boost requires the civic graph");
        cost = culture->GetCivicCost(civic);
    }
    return Simulation::Research::ScaleByPercentage(Simulation::Research::Q8(cost), Simulation::Research::Q8(boost.GetBoost())) >> 8;
}

} // namespace GameCore::Game

namespace GameCore::Player {

// Linux XP2 RVA 0x2b8e860
Simulation::Research::Int Techs::GetModifiedBoost() const {
    return modified_boost;
}

// Linux XP2 RVA 0x2422400
void Techs::ChangeModifiedBoost(Simulation::Research::Int change) {
    modified_boost = Simulation::Research::Wrap(Simulation::Research::Wide{modified_boost} + change);
}

Techs::Techs(const GameCore::Game::Techs& game) {
    Reset(game);
}

void Techs::CheckStorage(const GameCore::Game::Techs& game) const {
    const auto count = game.definitions.size();
    if (acquired.size() != count || boost_triggered.size() != count || progress_q8.size() != count) {
        throw std::invalid_argument("player research arrays must match the technology definitions");
    }
}

// Linux XP2 RVA 0x2b8c830
Simulation::Research::Int Techs::NumTechs(const GameCore::Game::Techs& game) const { return game.GetNumTechs(); }

// Linux XP2 RVA 0x2b8ac60
bool Techs::HasTech(const GameCore::Game::Techs& game, Simulation::Research::TechId id) const {
    return Simulation::Research::InRange(acquired, id) && game.HasTech(id) && acquired[id];
}

} // namespace GameCore::Player

namespace Simulation::Research {

namespace {
bool HasPrerequisite(const GameCore::Player::Techs& player, const GameCore::Game::Techs& game,
                     const std::vector<std::optional<std::string>>& rows, Int object,
                     bool (*matches)(const GameCore::Definition::Technology&, std::uint32_t)) {
    if (!InRange(rows, object)) return false;
    if (!rows[object]) return true;
    const auto hash = GameCore::Utilities::MakeHash(rows[object]->c_str());
    for (TechId id = 0; id < game.GetNumTechs(); ++id) {
        const auto& row = game.definitions[id];
        if (row.present && matches(row, hash)) return player.HasTech(game, id);
    }
    return true;
}
} // namespace

// Linux XP2 RVA 0x2b8dc70
bool Detail::UnitTechMatches(const GameCore::Definition::Technology& row, std::uint32_t hash) {
    return row.GetTypeHash() == hash;
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b8c840
bool Techs::HasTechForUnit(const GameCore::Game::Techs& game, Simulation::Research::Int id) const {
    return Simulation::Research::HasPrerequisite(*this, game, game.unit_techs, id, Simulation::Research::Detail::UnitTechMatches);
}

} // namespace GameCore::Player

namespace Simulation::Research {

// Linux XP2 RVA 0x2b8dc90
bool Detail::BuildingTechMatches(const GameCore::Definition::Technology& row, std::uint32_t hash) {
    return row.GetTypeHash() == hash;
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b8c940
bool Techs::HasTechForBuilding(const GameCore::Game::Techs& game, Simulation::Research::Int id) const {
    return Simulation::Research::HasPrerequisite(*this, game, game.building_techs, id, Simulation::Research::Detail::BuildingTechMatches);
}

} // namespace GameCore::Player

namespace Simulation::Research {

// Linux XP2 RVA 0x2b8dcb0
bool Detail::ImprovementTechMatches(const GameCore::Definition::Technology& row, std::uint32_t hash) {
    return row.GetTypeHash() == hash;
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b8ca40
bool Techs::HasTechForImprovement(const GameCore::Game::Techs& game, Simulation::Research::Int id) const {
    return Simulation::Research::HasPrerequisite(*this, game, game.improvement_techs, id, Simulation::Research::Detail::ImprovementTechMatches);
}

} // namespace GameCore::Player

namespace Simulation::Research {

// Linux XP2 RVA 0x2b8dcd0
bool Detail::DistrictTechMatches(const GameCore::Definition::Technology& row, std::uint32_t hash) {
    return row.GetTypeHash() == hash;
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b8cb40
bool Techs::HasTechForDistrict(const GameCore::Game::Techs& game, Simulation::Research::Int id) const {
    return Simulation::Research::HasPrerequisite(*this, game, game.district_techs, id, Simulation::Research::Detail::DistrictTechMatches);
}

} // namespace GameCore::Player

namespace GameCore::Game {

// The grant and eligibility paths perform the same ordered string search.
// Rows with only a resolved collection index use that identity directly.
const GameCore::Definition::Boost* Techs::FindBoost(Simulation::Research::TechId id) const {
    if (!Simulation::Research::InRange(definitions, id) || !definitions[id].present) return nullptr;
    for (const auto& row : boosts) {
        const auto technology = row.GetTechnologyReference();
        if (!Simulation::Research::InRange(definitions, technology) || !definitions[technology].present) continue;
        const auto* name = row.GetTechnologyType();
        if (name ? std::strcmp(name, definitions[id].GetTechnologyType()) == 0 : technology == id)
            return &row;
    }
    return nullptr;
}

} // namespace GameCore::Game

namespace GameCore::Player {

// Linux XP2 RVA 0x2b8cc40
bool Techs::CanTriggerBoost(const GameCore::Game::Techs& game, Simulation::Research::TechId id, const GameCore::Game::Culture& civics,
    const Culture& culture, Simulation::Research::Int districts) const {
    if (!game.HasTech(id)) return false;
    const auto* row = game.FindBoost(id);
    if (!row) return false;
    const Simulation::Civics::Boost criteria{row->GetCivicReference(), row->GetBoost(), row->requirements,
        row->GetBoostingTechReference(), row->boost_kind, row->GetNumItems()};
    return culture.CanTriggerThisBoost(civics, criteria, game, *this, districts);
}

// Linux XP2 RVA 0x2b8c170
bool Techs::HasBoostBeenTriggered(const GameCore::Game::Techs& game, Simulation::Research::TechId id) const {
    return Simulation::Research::InRange(boost_triggered, id) && game.HasTech(id) && boost_triggered[id];
}

// Linux XP2 RVA 0x2b8b080
Simulation::Research::Int Techs::GetResearchProgress(const GameCore::Game::Techs& game, Simulation::Research::TechId id) const {
    return Simulation::Research::InRange(progress_q8, id) && game.HasTech(id) ? progress_q8[id] : 0;
}

// Linux XP2 RVA 0x2b8acb0
Simulation::Research::Int Techs::GetResearchCost(const GameCore::Game::Techs& game, Simulation::Research::TechId id) const {
    return game.GetTechCost(id);
}

// Linux XP2 RVA 0x2b8b8f0
Simulation::Research::Int Techs::GetTurnsLeft(const GameCore::Game::Techs& game, Simulation::Research::TechId id, Simulation::Research::Int yield_q8) const {
    if (id == Simulation::Research::no_tech) {
        return -1;
    }
    const auto progress = Simulation::Research::Wide{GetResearchProgress(game, id)} + std::max(0, overflow_q8);
    return GameCore::Utilities::ComputeTurnsLeft(GetResearchCost(game, id), Simulation::Research::Wrap(progress), yield_q8);
}

// Linux XP2 RVA 0x21895d0
Simulation::Research::Int Techs::GetTurnsLeft(const GameCore::Game::Techs& game, Simulation::Research::TechId id, const Simulation::Research::ScienceInputs& input) const {
    return GetTurnsLeft(game, id, GetScienceYield(input));
}

// Linux XP2 RVA 0x2b8b8d0
Simulation::Research::Int Techs::GetTurnsLeft(const GameCore::Game::Techs& game, const Simulation::Research::ScienceInputs& input) const {
    const auto id = GetResearchingTech();
    return id == Simulation::Research::no_tech ? -1 : GetTurnsLeft(game, id, input);
}

// Linux XP2 RVA 0x2b8d970
Simulation::Research::Int Techs::GetNumTechsResearched(bool include_repeats) const {
    const auto count = std::ranges::count(acquired, true);
    return Simulation::Research::Wrap(count + (include_repeats ? repeated : 0));
}

// Linux XP2 RVA 0x2b8d8e0
Simulation::Research::Int Techs::GetPercentCompleteAllTechs(const GameCore::Game::Techs& game) const {
    const auto total = game.GetNumTechs();
    if (total == 0) {
        return 100;
    }
    const auto count = std::ranges::count_if(game,
        [&](Simulation::Research::TechId id) { return HasTech(game, id); });
    return count > total ? 100 : Simulation::Research::Wrap(count * 100) / total;
}

// Linux XP2 RVA 0x2b8dc20
bool Techs::IsRemainingTech(const GameCore::Game::Techs& game, Simulation::Research::TechId id) const {
    const auto* row = game.FindTechnology(id);
    return row && (row->IsRepeatable() || !HasTech(game, id));
}

// Linux XP2 RVA 0x2b8b010
bool Techs::MoreToResearch(const GameCore::Game::Techs& game) const {
    return std::ranges::any_of(game, [&](Simulation::Research::TechId id) { return IsRemainingTech(game, id); });
}

// Linux XP2 RVA 0x2b8c080
bool Techs::IsTechRevealed(const GameCore::Game::Techs& game, Simulation::Research::TechId id) const {
    const auto* row = game.FindTechnology(id);
    if (!row) return false;
    if (!row->hidden_until_prereq_complete || HasTech(game, id)
        || HasBoostBeenTriggered(game, id)) {
        return true;
    }
    const auto* node = game.GetTechNode(id);
    return node && node->active && (node->prerequisites.empty()
        || std::ranges::any_of(node->prerequisites, [&](Simulation::Research::TechId prereq) { return HasTech(game, prereq); }));
}

// Linux XP2 RVA 0x2b8bfb0
bool Techs::CanResearch(const GameCore::Game::Techs& game, Simulation::Research::TechId id) const {
    if (!Simulation::Research::InRange(game.definitions, id) || !game.definitions[id].present
        || !game.HasTech(id) || !IsTechRevealed(game, id)
        || (HasTech(game, id) && !game.definitions[id].IsRepeatable())) {
        return false;
    }
    return std::ranges::all_of(game.GetTechPrerequisites(id),
        [&](Simulation::Research::TechId prereq) { return HasTech(game, prereq); });
}

// Linux XP2 RVA 0x2189570
const std::vector<Simulation::Research::TechId>& Techs::GetResearchQueue() const noexcept { return queue; }

// Linux XP2 RVA 0x2b8aa50
Simulation::Research::TechId Techs::GetResearchingTech() const {
    return queue.empty() ? Simulation::Research::no_tech : queue.front();
}

// Linux XP2 RVA 0x2b8b890
bool Techs::IsResearchingTech(Simulation::Research::TechId id) const {
    return !queue.empty() && queue.front() == id;
}

} // namespace GameCore::Player

namespace Simulation::Research {

// Linux XP2 RVA 0x2b8e360
void Detail::RemoveByValue(std::vector<TechId>& queue, TechId id) {
    GameCore::Utilities::Queue<TechId>::RemoveByValue(queue, id);
}

// Linux XP2 RVA 0x2b8e530
void Detail::Remove(std::vector<TechId>& queue, std::span<const TechId> other) {
    GameCore::Utilities::Queue<TechId>::Remove(queue, other);
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b8ba90
void Techs::SetResearchingTech(const GameCore::Game::Techs& game, Simulation::Research::TechId id, Simulation::Research::InsertMode mode,
    const Simulation::Research::Observer& report) {
    if (!Simulation::Research::InRange(game.definitions, id) || !game.definitions[id].present || !game.HasTech(id)) return;
    const bool available = !HasTech(game, id) || game.definitions[id].IsRepeatable();
    const bool current = IsResearchingTech(id);
    switch (mode) {
    case Simulation::Research::InsertMode::Replace:
        if (current ? queue.size() == 1 : !available) return;
        queue.assign(1, id);
        break;
    case Simulation::Research::InsertMode::Front:
        if (!available || current) return;
        Simulation::Research::Detail::RemoveByValue(queue, id);
        queue.insert(queue.begin(), id);
        break;
    case Simulation::Research::InsertMode::Back:
        if (!available || std::ranges::find(queue, id) != queue.end()) return;
        queue.push_back(id);
        break;
    default:
        return;
    }
    if (report) {
        if (!current && queue.front() == id) report(Simulation::Research::Report::progress_changed, id);
        report(Simulation::Research::Report::queue_changed, Simulation::Research::no_tech);
    }
}

// Linux XP2 RVA 0x2b8bcf0
void Techs::SetResearchingTech(std::vector<Simulation::Research::TechId> incoming, Simulation::Research::InsertMode mode,
    const Simulation::Research::Observer& report) {
    if (incoming == queue) return;
    const auto previous = GetResearchingTech();
    bool publish_front;
    switch (mode) {
    case Simulation::Research::InsertMode::Replace:
        publish_front = queue.empty() || incoming.empty() || previous != incoming.front();
        queue = std::move(incoming);
        break;
    case Simulation::Research::InsertMode::Front:
        Simulation::Research::Detail::Remove(queue, incoming);
        queue.insert(queue.begin(), incoming.begin(), incoming.end());
        publish_front = GetResearchingTech() != previous;
        break;
    case Simulation::Research::InsertMode::Back:
        Simulation::Research::Detail::Remove(incoming, queue);
        queue.insert(queue.end(), incoming.begin(), incoming.end());
        publish_front = GetResearchingTech() != previous;
        break;
    default:
        return;
    }
    if (report) {
        if (publish_front) report(Simulation::Research::Report::progress_changed, GetResearchingTech());
        report(Simulation::Research::Report::queue_changed, Simulation::Research::no_tech);
    }
}

} // namespace GameCore::Player

namespace Simulation::Research {

// Linux XP2 RVA 0x2b92830
Detail::Pool::iterator Detail::Erase(Pool& pool, std::size_t index) {
    return Simulation::Types::Vector<Pool::value_type>::Erase(pool, index);
}

// Linux XP2 RVA 0x2b8e870
TechId Detail::RemoveAtRandom(Pool& pool, GameCore::Random& gameplay) {
    if (pool.empty()) throw std::invalid_argument("cannot draw from an empty pool");
    const auto index = gameplay.Get(static_cast<std::uint16_t>(pool.size()));
    const auto selected = pool[index];
    Erase(pool, index);
    return selected.id;
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2b8b0f0
void Techs::SetTech(const GameCore::Game::Techs& game, Simulation::Research::TechId id, bool value,
                          const Simulation::Research::ResearchEffects& effects) {
    CheckStorage(game);
    if (!Simulation::Research::InRange(game.definitions, id) || !game.HasTech(id)) {
        return;
    }
    const bool was_acquired = acquired[id];
    acquired[id] = value;
    if (!value) return;
    if (was_acquired && game.definitions[id].IsRepeatable()) {
        repeated = Simulation::Research::Wrap(Simulation::Research::Wide{repeated} + 1);
    }
    using enum Simulation::Research::ResearchStep;
    const auto emit = [&](Simulation::Research::ResearchStep step) {
        if (effects.dispatch) effects.dispatch(step, id);
    };
    if (parent_ && parent_->player_signals) EditPlayer().GetSignals().tech_added.Emit(id);
    emit(player_acquired);
    emit(ai_gain_tech);
    if (parent_) Simulation::Initialization::RecomputeUnitCosts(EditPlayer());
    emit(unit_costs);
    if (parent_) Simulation::Initialization::UpdateUnitTechs(EditPlayer());
    emit(unit_tech_updates);
    if (parent_) Simulation::Initialization::RecomputeDistrictCosts(EditPlayer());
    emit(district_costs);
    emit(early_research_agreement);
    for (const auto& major : effects.alive_majors) {
        if (major.effects.player != effects.player && major.effects.team == effects.team &&
            !major.techs.HasBoostBeenTriggered(game, id)) {
            major.techs.TriggerBoost(game, id, 6, major.effects);
        }
    }
    emit(game_acquired);
    if (effects.boost_manager) effects.boost_manager->TechAcquired(effects.player, id);
    if (effects.game_signals) effects.game_signals->tech_researched.Emit(effects.player, id);
    else if (effects.resources) effects.resources->OnPlayerTechResearched(effects.player, id);
}

// Linux XP2 RVA 0x2b8acd0
bool Techs::SetResearchProgress(const GameCore::Game::Techs& game, Simulation::Research::TechId id, Simulation::Research::Int value_q8,
                                      const Simulation::Research::ResearchEffects& effects) {
    const auto& observe = effects.report;
    CheckStorage(game);
    if (!Simulation::Research::InRange(game.definitions, id) || !game.HasTech(id)) {
        return false;
    }
    progress_q8[id] = value_q8;
    if (value_q8 < Simulation::Research::Q8(GetResearchCost(game, id))) {
        if (observe) observe(Simulation::Research::Report::progress_changed, id);
        return false;
    }

    SetTech(game, id, true, effects);
    progress_q8[id] = 0;
    if (observe) {
        observe(Simulation::Research::Report::completed, id);
        observe(Simulation::Research::Report::completed_notification, id);
    }
    if (IsResearchingTech(id)) {
        const auto next = std::find_if_not(queue.begin() + 1, queue.end(),
            [&](Simulation::Research::TechId queued) { return HasTech(game, queued); });
        queue.erase(queue.begin(), next);
    }
    return true;
}

// Linux XP2 RVA 0x2b8aa80
bool Techs::ChangeResearchProgress(const GameCore::Game::Techs& game, Simulation::Research::TechId id, Simulation::Research::Int delta_q8,
                                         const Simulation::Research::ResearchEffects& effects) {
    CheckStorage(game);
    if (!Simulation::Research::InRange(game.definitions, id) || !game.HasTech(id)
        || (HasTech(game, id) && !game.definitions[id].IsRepeatable())) {
        overflow_q8 = Simulation::Research::Wrap(Simulation::Research::Wide{overflow_q8} + delta_q8);
        if (effects.report) effects.report(Simulation::Research::Report::science_changed, Simulation::Research::no_tech);
        return false;
    }
    const auto next = Simulation::Research::Wrap(Simulation::Research::Wide{progress_q8[id]} + delta_q8);
    const auto cost = Simulation::Research::Q8(GetResearchCost(game, id));
    if (next > cost) {
        overflow_q8 = Simulation::Research::Wrap(Simulation::Research::Wide{next} - cost);
    }
    return SetResearchProgress(game, id, next, effects);
}

// Linux XP2 RVA 0x2b8ac20
bool Techs::ChangeCurrentResearchProgress(const GameCore::Game::Techs& game, Simulation::Research::Int delta_q8,
                                                const Simulation::Research::ResearchEffects& effects) {
    return ChangeResearchProgress(game, GetResearchingTech(), delta_q8, effects);
}

// Linux XP2 RVA 0x2b3d430
Simulation::Research::Int Techs::GetScienceRateChange() const noexcept {
    return science_rate_change_q8;
}

// Linux XP2 RVA 0x2b8b830
void Techs::SetScienceRateChange(Simulation::Research::Int value_q8, const Simulation::Research::Observer& observe) {
    if (science_rate_change_q8 == value_q8) return;
    science_rate_change_q8 = value_q8;
    if (observe) observe(Simulation::Research::Report::science_changed, Simulation::Research::no_tech);
}

// Linux XP2 RVA 0x2b355e0
void Techs::ChangeScienceRateChange(Simulation::Research::Int delta_q8, const Simulation::Research::Observer& observe) {
    SetScienceRateChange(Simulation::Research::Wrap(Simulation::Research::Wide{GetScienceRateChange()} + delta_q8), observe);
}

// Linux XP2 RVA 0x2b8b390
Simulation::GameAttribute Techs::CalculateScienceYield(const Simulation::Research::ScienceInputs& input) const {
    Simulation::GameAttribute result;
    if (input.in_anarchy) return result;
    Simulation::Research::Wide base = 0;
    if (input.cities.empty()) {
        for (auto value : input.cities_q8) base = Simulation::Research::Wrap(base + value);
    } else {
        for (const auto* city : input.cities) {
            base = Simulation::Research::Wrap(base + city->GetYield(city->rules.defs.types.science));
        }
    }
    base += Simulation::Research::Wide{input.beliefs_q8} + input.tokens_q8 + input.tributaries_q8;
    base += Simulation::Research::Wide{Simulation::Research::Q8(input.delegations)} + Simulation::Research::Q8(input.embassies) + GetScienceRateChange();
    result.base.total_q8 = Simulation::Research::Wrap(base);
    result.modifier.total_q8 = Simulation::Research::Wrap(Simulation::Research::Wide{input.tributaries_percent_q8} +
        input.great_people_percent_q8 + input.alliances_percent_q8);
    return result;
}

// Linux XP2 RVA 0x2b8aa00
Simulation::Research::Int Techs::GetScienceYield(const Simulation::Research::ScienceInputs& input) const {
    return CalculateScienceYield(input).Value();
}

// Linux XP2 RVA 0x2b8abe0
void Techs::NotifyIfTechChange(const Simulation::Research::Observer& observe) const {
    if (observe) observe(Simulation::Research::Report::choose_tech, Simulation::Research::no_tech);
}

// Linux XP2 RVA 0x2b8a950
void Techs::DoResearch(const GameCore::Game::Techs& game, const Simulation::Research::ScienceInputs& input,
                             const Simulation::Research::ResearchEffects& effects) {
    DoResearch(game, GetScienceYield(input), effects);
}

// Linux XP2 RVA 0x2b8a950 (after the science yield call)
void Techs::DoResearch(const GameCore::Game::Techs& game, Simulation::Research::Int yield_q8, const Simulation::Research::ResearchEffects& effects) {
    CheckStorage(game);
    const auto science = Simulation::Research::Wrap(Simulation::Research::Wide{yield_q8} + overflow_q8);
    overflow_q8 = 0;
    const auto current = GetResearchingTech();
    if (current == Simulation::Research::no_tech) {
        overflow_q8 = science;
    } else {
        ChangeResearchProgress(game, current, science, effects);
    }
    NotifyIfTechChange(effects.report);
}

// Linux XP2 RVA 0x2b8c1c0
void Techs::TriggerBoost(const GameCore::Game::Techs& game, Simulation::Research::TechId id, Simulation::Research::Int source,
                               const Simulation::Research::ResearchEffects& effects) {
    CheckStorage(game);
    if (!Simulation::Research::InRange(game.definitions, id) || !game.HasTech(id)
        || HasBoostBeenTriggered(game, id) || HasTech(game, id)) {
        return;
    }

    boost_triggered[id] = true;
    const auto before = GetResearchProgress(game, id);
    if (const auto* boost = game.FindBoost(id)) {
        if (effects.boost) {
            effects.boost(Simulation::Research::BoostReport::triggered, id, before >> 8, source);
            effects.boost(Simulation::Research::BoostReport::notification, id, before >> 8, source);
        }
        if (effects.game_present && effects.dispatch) {
            effects.dispatch(Simulation::Research::ResearchStep::game_boosted, id);
        }
        const auto cost = Simulation::Research::Q8(GetResearchCost(game, id));
        if (cost > 0) {
            // XP2 snapshots progress before signaling but resolves the cost afterward.
            const auto ratio = Simulation::Research::Divide(Simulation::Research::Q8(game.GetBoostValue(*boost)), cost);
            const auto percent = Simulation::Research::Wrap(Simulation::Research::Wide{ratio} * 100 + Simulation::Research::Q8(GetModifiedBoost()));
            const auto award = Simulation::Research::Q8(Simulation::Research::ScaleByPercentage(cost, percent) >> 8);
            ChangeResearchProgress(game, id, std::min(Simulation::Research::Wrap(Simulation::Research::Wide{cost} - before), award), effects);
        }
    }
    if (effects.dispatch) {
        effects.dispatch(Simulation::Research::ResearchStep::early_research_agreement, id);
    }
}

// Linux XP2 RVA 0x2b8cd10
void Techs::ReverseBoost(const GameCore::Game::Techs& game, Simulation::Research::TechId id) {
    CheckStorage(game);
    if (!Simulation::Research::InRange(game.definitions, id)) {
        throw std::invalid_argument("reversing a boost requires a valid technology index");
    }
    boost_triggered[id] = false;
    SetResearchProgress(game, id, 0);
}

Simulation::Research::Detail::Pool Techs::BoostCandidates(const GameCore::Game::Techs& game, Simulation::Research::Int first, Simulation::Research::Int last) const {
    CheckStorage(game);
    Simulation::Research::Detail::Pool pool;
    if (!Simulation::Research::InRange(game.eras, first) || !Simulation::Research::InRange(game.eras, last)) return pool;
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
void Techs::GrantAllBoostsByEra(const GameCore::Game::Techs& game, Simulation::Research::Int first, Simulation::Research::Int last,
    const Simulation::Research::ResearchEffects& effects) {
    for (const auto& item : BoostCandidates(game, first, last)) {
        TriggerBoost(game, item.id, 2, effects);
    }
}

// Linux XP2 RVA 0x2421250
void Techs::ChangeFreeTechBoostWonderEra(Simulation::Research::Int delta) {
    free_boost_wonder_era = Simulation::Research::Wrap(Simulation::Research::Wide{free_boost_wonder_era} + delta);
}

// Linux XP2 RVA 0x2b8e8e0
Simulation::Research::Int Techs::GetFreeTechBoostWonderEra() const { return free_boost_wonder_era; }

// Linux XP2 RVA 0x2b8d500
void Techs::GrantRandomTechs(const GameCore::Game::Techs& game, Simulation::Research::Int count, GameCore::Random& gameplay,
    const Simulation::Research::ResearchEffects& effects) {
    Simulation::Research::Detail::Pool pool;
    for (const auto id : game.iteration) {
        if (Simulation::Research::InRange(game.definitions, id) && game.definitions[id].present
            && !HasTech(game, id) && CanResearch(game, id)) pool.push_back({id, 1});
    }
    for (Simulation::Research::Int n = 0; n < count && !pool.empty(); ++n) {
        const auto id = Simulation::Research::Detail::RemoveAtRandom(pool, gameplay);
        if (!HasTech(game, id)) {
            SetResearchProgress(game, id, Simulation::Research::Q8(GetResearchCost(game, id)), effects);
        }
    }
}

// Linux XP2 RVA 0x2b8d680
void Techs::SetNumFreeTechBoostOnNewEra(const GameCore::Game::Techs& game, Simulation::Research::Int change,
    bool immediate, Simulation::Research::Int player_era, GameCore::Random& gameplay, const Simulation::Research::ResearchEffects& effects) {
    free_boosts_on_new_era = Simulation::Research::Wrap(Simulation::Research::Wide{free_boosts_on_new_era} + change);
    if (immediate && change > 0 && player_era != -1) {
        GrantRandomBoostsByEra(game, change, player_era, player_era, gameplay, effects);
    }
}

// Linux XP2 RVA 0x2b8cd70
void Techs::GrantRandomBoostsByEra(const GameCore::Game::Techs& game, Simulation::Research::Int count,
    Simulation::Research::Int first, Simulation::Research::Int last, GameCore::Random& gameplay, const Simulation::Research::ResearchEffects& effects) {
    auto pool = BoostCandidates(game, first, last);
    for (Simulation::Research::Int n = 0; n < count && !pool.empty(); ++n) {
        TriggerBoost(game, Simulation::Research::Detail::RemoveAtRandom(pool, gameplay), 3, effects);
    }
}

// Linux XP2 RVA 0x2b8d220
void Techs::GrantRandomBoostGoodyHut(const GameCore::Game::Techs& game, Simulation::Research::Int count, GameCore::Random& gameplay,
    Simulation::Research::Int source, const Simulation::Research::ResearchEffects& effects) {
    Simulation::Research::Int earliest = -1;
    for (const auto id : game.iteration) {
        if (!Simulation::Research::InRange(game.definitions, id) || !game.definitions[id].present
            || HasTech(game, id) || HasBoostBeenTriggered(game, id)) continue;
        const auto& definition = game.definitions[id];
        const auto era = definition.GetEraReference();
        const auto& refs = definition.GetBoostCollectionReference();
        // The first pass counts even null references. The pool requires a live one.
        if (Simulation::Research::InRange(game.eras, era)
            && (earliest == -1 || game.eras[era].chronology < game.eras[earliest].chronology)
            && (refs ? !refs->empty() : game.HasBoost(id))) {
            earliest = era;
        }
    }
    auto pool = BoostCandidates(game, earliest, earliest);
    for (Simulation::Research::Int n = 0; n < count && !pool.empty(); ++n) {
        const auto id = Simulation::Research::Detail::RemoveAtRandom(pool, gameplay);
        if (!HasBoostBeenTriggered(game, id)) TriggerBoost(game, id, source, effects);
    }
}

// Linux XP2 RVA 0x2b8da30
void Techs::OnPlayerTechResearched(const GameCore::Game::Techs& game, Simulation::Research::TechId id, Simulation::Research::PlayerKind source,
    Simulation::Research::PlayerKind recipient, std::span<const Techs> alive_majors,
    const Simulation::Initialization::Initializer* live) {
    if (source != Simulation::Research::PlayerKind::Major || HasTech(game, id) || recipient != Simulation::Research::PlayerKind::Other) {
        return;
    }
    const auto count = live ? live->GetAliveMajors().size() : alive_majors.size();
    const auto needed = std::max<std::size_t>(1, (count + 1) / 2);
    const auto known = live
        ? std::ranges::count_if(live->GetAliveMajors(), [&](Simulation::Research::Int major) {
              const auto* state = live->players.at(major).GetTechs();
              return state && state->HasTech(game, id);
          })
        : std::ranges::count_if(alive_majors,
              [&](const Techs& player) { return player.HasTech(game, id); });
    if (static_cast<std::size_t>(known) >= needed) {
        SetResearchProgress(game, id, Simulation::Research::Q8(GetResearchCost(game, id) - 1));
    }
}

} // namespace GameCore::Player

namespace GameCore::Definition {

// Linux XP2 RVA 0x21eb5a0
void Boost::SetBoostClass(const char* value) {
    boost_class = value ? value : "";
}

// Linux XP2 RVA 0x21eb5c0
void Boost::SetBoostingCivicType(const char* value) {
    if (value) boosting_civic_type = value;
    else boosting_civic_type.reset();
}

// Linux XP2 RVA 0x21eb620
void Boost::SetBoostingTechType(const char* value) {
    if (value) boosting_tech_type = value;
    else boosting_tech_type.reset();
}

// Linux XP2 RVA 0x21eb680
void Boost::SetBuildingType(const char* value) {
    if (value) building_type = value;
    else building_type.reset();
}

// Linux XP2 RVA 0x21eb6e0
void Boost::SetCivicType(const char* value) {
    if (value) civic_name = value;
    else civic_name.reset();
}

// Linux XP2 RVA 0x21eb740
void Boost::SetDistrictType(const char* value) {
    if (value) district_type = value;
    else district_type.reset();
}

// Linux XP2 RVA 0x21eb7a0
void Boost::SetGovernmentSlotType(const char* value) {
    if (value) government_slot_type = value;
    else government_slot_type.reset();
}

// Linux XP2 RVA 0x21eb810
void Boost::SetGovernmentTierType(const char* value) {
    if (value) government_tier_type = value;
    else government_tier_type.reset();
}

// Linux XP2 RVA 0x21eb880
void Boost::SetImprovementType(const char* value) {
    if (value) improvement_type = value;
    else improvement_type.reset();
}

// Linux XP2 RVA 0x21eb8f0
void Boost::SetRequirementSetId(const char* value) {
    if (value) requirement_set_id = value;
    else requirement_set_id.reset();
}

// Linux XP2 RVA 0x21eb960
void Boost::SetResourceType(const char* value) {
    if (value) resource_type = value;
    else resource_type.reset();
}

// Linux XP2 RVA 0x21eb9d0
void Boost::SetTechnologyType(const char* value) {
    if (value) technology_name = value;
    else technology_name.reset();
}

// Linux XP2 RVA 0x21eba40
void Boost::SetTriggerDescription(const char* value) {
    trigger_description = value ? value : "";
}

// Linux XP2 RVA 0x21eba60
void Boost::SetTriggerLongDescription(const char* value) {
    trigger_long_description = value ? value : "";
}

// Linux XP2 RVA 0x21eba80
void Boost::SetUnit1Type(const char* value) {
    if (value) unit1_type = value;
    else unit1_type.reset();
}

// Linux XP2 RVA 0x21ebaf0
void Boost::SetUnit2Type(const char* value) {
    if (value) unit2_type = value;
    else unit2_type.reset();
}

// XP2 pending 0x2223520
void Boost::Construct() {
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
    ::xp2::unimplemented(0x2223520);
}

// Linux XP2 RVA 0x2223760
void Boost::SetDatabaseRowId(std::int32_t value) {
    database_row_id = value;
}

// Linux XP2 RVA 0x2223770
void Boost::SetBoost(std::int32_t value) {
    percent = value;
}

// Linux XP2 RVA 0x2223780
void Boost::SetBoostID(std::int32_t value) {
    boost_id = value;
}

// Linux XP2 RVA 0x2223790
void Boost::SetNumItems(std::int32_t value) {
    num_items = value;
}

// Linux XP2 RVA 0x22237a0
void Boost::SetIsRequiresResource(bool value) {
    requires_resource = value;
}

// Linux XP2 RVA 0x22237c0
void Boost::SetTriggerId(std::int32_t value) {
    trigger_id = value;
}

// XP2 pending 0x2278cd0
// XP2 pending 0x2278da0
void Boost::Destruct() {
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
    /* XP2 assembly
    0x2278da0: push   rbx
    0x2278da1: mov    rbx,rdi
    0x2278da4: call   1f5dea0 <GameCore::Definition::Boost::~Boost()@plt>
    0x2278da9: mov    rdi,rbx
    0x2278dac: pop    rbx
    0x2278dad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2278cd0);
}

// Linux XP2 RVA 0x2284260
std::int32_t Boost::GetDatabaseRowId() const {
    return database_row_id;
}

// Linux XP2 RVA 0x2284280
void Boost::SetBoostingCivicReference(const GameCore::Definition::Civic * boostingCivicReference) {
    boosting_civic = GameCore::Definition::reference_index(boostingCivicReference);
}

// Linux XP2 RVA 0x22842b0
void Boost::SetBoostingTechReference(const GameCore::Definition::Technology * boostingTechReference) {
    boosting_tech = GameCore::Definition::reference_index(boostingTechReference);
}

// Linux XP2 RVA 0x2284340
void Boost::SetBoostReference(const GameCore::Definition::BoostName * boostReference) {
    boost_name = GameCore::Definition::reference_index(boostReference);
}

// Linux XP2 RVA 0x2284370
void Boost::SetBuildingReference(const GameCore::Definition::Building * buildingReference) {
    building = GameCore::Definition::reference_index(buildingReference);
}

// Linux XP2 RVA 0x22843a0
void Boost::SetCivicReference(const GameCore::Definition::Civic * civicReference) {
    civic = GameCore::Definition::reference_index(civicReference);
}

// Linux XP2 RVA 0x22843d0
void Boost::SetDistrictReference(const GameCore::Definition::District * districtReference) {
    district = GameCore::Definition::reference_index(districtReference);
}

// Linux XP2 RVA 0x2284460
void Boost::SetGovernmentTierReference(const GameCore::Definition::GovernmentTier * governmentTierReference) {
    government_tier = GameCore::Definition::reference_index(governmentTierReference);
}

// Linux XP2 RVA 0x2284490
void Boost::SetImprovementReference(const GameCore::Definition::Improvement * improvementReference) {
    improvement = GameCore::Definition::reference_index(improvementReference);
}

// Linux XP2 RVA 0x22844c0
void Boost::SetResourceReference(const GameCore::Definition::Resource * resourceReference) {
    resource = GameCore::Definition::reference_index(resourceReference);
}

// Linux XP2 RVA 0x22844f0
void Boost::SetTechnologyReference(const GameCore::Definition::Technology * technologyReference) {
    technology = GameCore::Definition::reference_index(technologyReference);
}

// Linux XP2 RVA 0x2284520
void Boost::SetUnit1Reference(const GameCore::Definition::Unit * unit1Reference) {
    unit1 = GameCore::Definition::reference_index(unit1Reference);
}

// Linux XP2 RVA 0x2284550
void Boost::SetUnit2Reference(const GameCore::Definition::Unit * unit2Reference) {
    unit2 = GameCore::Definition::reference_index(unit2Reference);
}

// Linux XP2 RVA 0x22afba0
void Boost::SetCollectionIndex(uint32_t index) {
    collection_index = index;
}

// Linux XP2 RVA 0x231af20
void Boost::ResolveProperties(Database::IDatabaseQuery1*) {}

// Linux XP2 RVA 0x2849c60
const char* Boost::GetGovernmentSlotType() const {
    return government_slot_type ? government_slot_type->c_str() : nullptr;
}

// Linux XP2 RVA 0x21d6230
const GameCore::Definition::Unit * Technology::GetEmbarkUnitReference() const {
    return embark_unit_reference;
}

// XP2 pending 0x21d6270
const GameCore::Definition::UnitReferenceCollection & Technology::GetUnitCollection() const {
    /* XP2 assembly
    0x21d6270: lea    rax,[rdi+0x178]
    0x21d6277: ret
    */
    ::xp2::unimplemented(0x21d6270);
}

// XP2 pending 0x21d6280
const GameCore::Definition::Improvement_TourismReferenceCollection & Technology::GetImprovementTourismCollection() const {
    /* XP2 assembly
    0x21d6280: lea    rax,[rdi+0xe8]
    0x21d6287: ret
    */
    ::xp2::unimplemented(0x21d6280);
}

// XP2 pending 0x21d62a0
const GameCore::Definition::BuildingReferenceCollection & Technology::GetBuildingCollectionReference() const {
    /* XP2 assembly
    0x21d62a0: lea    rax,[rdi+0x90]
    0x21d62a7: ret
    */
    ::xp2::unimplemented(0x21d62a0);
}

// XP2 pending 0x21d62b0
const GameCore::Definition::DistrictReferenceCollection & Technology::GetDistrictCollectionReference() const {
    /* XP2 assembly
    0x21d62b0: lea    rax,[rdi+0xa8]
    0x21d62b7: ret
    */
    ::xp2::unimplemented(0x21d62b0);
}

// XP2 pending 0x21d62c0
const GameCore::Definition::ProjectReferenceCollection & Technology::GetProjectCollection() const {
    /* XP2 assembly
    0x21d62c0: lea    rax,[rdi+0x160]
    0x21d62c7: ret
    */
    ::xp2::unimplemented(0x21d62c0);
}

// XP2 pending 0x21d62d0
const GameCore::Definition::ImprovementReferenceCollection & Technology::GetImprovementCollection() const {
    /* XP2 assembly
    0x21d62d0: lea    rax,[rdi+0xd0]
    0x21d62d7: ret
    */
    ::xp2::unimplemented(0x21d62d0);
}

// XP2 pending 0x21d6300
const GameCore::Definition::PolicyReferenceCollection & Technology::GetPolicyCollection() const {
    /* XP2 assembly
    0x21d6300: lea    rax,[rdi+0x130]
    0x21d6307: ret
    */
    ::xp2::unimplemented(0x21d6300);
}

// Linux XP2 RVA 0x21e39f0
const char* Technology::GetName() const { return name.c_str(); }

// XP2 pending 0x2280a80
// XP2 pending 0x2280b60
void Technology::Destruct() {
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
    /* XP2 assembly
    0x2280b60: push   rbx
    0x2280b61: mov    rbx,rdi
    0x2280b64: call   1e02020 <GameCore::Definition::Technology::~Technology()@plt>
    0x2280b69: mov    rdi,rbx
    0x2280b6c: pop    rbx
    0x2280b6d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2280a80);
}

// Linux XP2 RVA 0x231e860
void Technology::ResolveProperties(Database::IDatabaseQuery1* query) {
    GameCore::Definition::ResolveViewProperties(definition_properties, query, GetTypeName());
}

// Linux XP2 RVA 0x2321ef0
void Technology::SetBoostCollectionReference(GameCore::Definition::BoostReferenceCollection && boostCollectionReference) {
    boost_refs = GameCore::Definition::reference_indices(boostCollectionReference);
}

// Linux XP2 RVA 0x2321f20
void Technology::SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference) {
    buildings = GameCore::Definition::reference_indices(buildingCollectionReference);
}

// Linux XP2 RVA 0x2321f50
void Technology::SetDistrictCollectionReference(GameCore::Definition::DistrictReferenceCollection && districtCollectionReference) {
    districts = GameCore::Definition::reference_indices(districtCollectionReference);
}

// Linux XP2 RVA 0x2321f80
void Technology::SetEmbarkUnitReference(const GameCore::Definition::Unit * embarkUnitReference) {
    embark_unit_reference = embarkUnitReference;
}

// Linux XP2 RVA 0x2322240
void Technology::SetImprovementCollection(GameCore::Definition::ImprovementReferenceCollection && improvementCollection) {
    improvements = GameCore::Definition::reference_indices(improvementCollection);
}

// Linux XP2 RVA 0x2322300
void Technology::SetImprovementTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection) {
    improvement_tourism = GameCore::Definition::reference_indices(improvementTourismCollection);
}

// Linux XP2 RVA 0x2322330
void Technology::SetMandatoryObsoleteTechCollection(GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteTechCollection) {
    mandatory_obsolete_units = GameCore::Definition::reference_indices(mandatoryObsoleteTechCollection);
}

// Linux XP2 RVA 0x2322360
void Technology::SetObsoleteTechCollection(GameCore::Definition::UnitReferenceCollection && obsoleteTechCollection) {
    obsolete_units = GameCore::Definition::reference_indices(obsoleteTechCollection);
}

// Linux XP2 RVA 0x2322390
void Technology::SetPolicyCollection(GameCore::Definition::PolicyReferenceCollection && policyCollection) {
    policies = GameCore::Definition::reference_indices(policyCollection);
}

// Linux XP2 RVA 0x2322680
void Technology::SetPrereqTechCollection(GameCore::Definition::TechnologyPrereqReferenceCollection&& value) {
    prerequisites = std::move(value);
}

// Linux XP2 RVA 0x2322740
void Technology::SetProjectCollection(GameCore::Definition::ProjectReferenceCollection && projectCollection) {
    projects = GameCore::Definition::reference_indices(projectCollection);
}

// Linux XP2 RVA 0x2322770
void Technology::SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection) {
    units = GameCore::Definition::reference_indices(unitCollection);
}

} // namespace GameCore::Definition

namespace GameCore::Game {

// XP2 pending 0x2a2c630
AutoVariableString TechNode::toString() const {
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
    ::xp2::unimplemented(0x2a2c630);
}

// XP2 pending 0x2a2e620
void TechNode::Destruct() {
    /* XP2 assembly
    0x2a2e620: add    rdi,0x10
    0x2a2e624: jmp    1f88920 <eastl::vector<GameCore::TechTypes, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x2a2e620);
}

// XP2 pending 0x2a2ed40
void TechNode::Construct(GameCore::Game::TechNode &&) {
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
    ::xp2::unimplemented(0x2a2ed40);
}

// XP2 pending 0x2a2eec0
GameCore::Game::TechNode & TechNode::Assign(GameCore::Game::TechNode &&) {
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
    ::xp2::unimplemented(0x2a2eec0);
}

// XP2 pending 0x2a30b40
void TechNode::Construct(const GameCore::Game::TechNode &) {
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
    ::xp2::unimplemented(0x2a30b40);
}

// XP2 pending 0x2a30ca0
GameCore::Game::TechNode & TechNode::Assign(const GameCore::Game::TechNode &) {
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
    ::xp2::unimplemented(0x2a30ca0);
}

// XP2 pending 0x276a2e0
const GameCore::Game::TechList & Techs::GetActiveTechs() const {
    /* XP2 assembly
    0x276a2e0: lea    rax,[rdi+0xf0]
    0x276a2e7: ret
    */
    ::xp2::unimplemented(0x276a2e0);
}

// XP2 pending 0x2a2c840
// XP2 pending 0x2a2c890
void Techs::Destruct() {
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
    /* XP2 assembly
    0x2a2c890: push   rbx
    0x2a2c891: mov    rbx,rdi
    0x2a2c894: call   1eea5e0 <GameCore::Game::Techs::~Techs()@plt>
    0x2a2c899: mov    rdi,rbx
    0x2a2c89c: pop    rbx
    0x2a2c89d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2a2c840);
}

} // namespace GameCore::Game

namespace GameCore::Player {

// XP2 pending 0x2b8a800
void Techs::Destruct() {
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
    ::xp2::unimplemented(0x2b8a800);
}

// XP2 pending 0x2b8b9b0
int Techs::EstimateTurnsTo(GameCore::TechTypes eTech) const {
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
    ::xp2::unimplemented(0x2b8b9b0);
}

} // namespace GameCore::Player
