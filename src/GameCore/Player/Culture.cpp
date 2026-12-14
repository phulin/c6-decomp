#include "GameCore/Context/Globals.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Definition/Collections.hpp"
#include "Serialization/GameStream.hpp"
#include "GameCore/Definition/IProperties.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement_Tourism.hpp"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definition/ReferenceIndices.hpp"
#include "GameCore/Definition/References.hpp"
#include "GameCore/Definition/StartingCivic.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Influence.hpp"
#include "Types/VectorErase.hpp"
#include "GameCore/Utilities/Queue.hpp"
#include "GameCore/Player/Culture.hpp"
#include "GameCore/Player/Signals/Collectors.hpp"
#include "GameCore/Player/Stats/Score.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Player/Techs/Costs.hpp"
#include "GameCore/Boost/Manager.hpp"
#include "GameCore/Map/Resource/Builder.hpp"
#include "GameCore/City/Yields.hpp"
#include "GameCore/Game/GreatPeople.hpp"
#include "GameCore/Player/Culture/Policies.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/Buildings/Relics.hpp"
#include "GameCore/Diplomacy/Deal/Item/Terms.hpp"
#include "GameCore/City/Culture.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/City/Culture/TourismSort.hpp"

#include <algorithm>
#include <stdexcept>
#include <utility>

namespace Simulation::Civics {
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

// Native whole-percent calculations wrap the multiply before signed division.
constexpr Int WholePercent(Int amount, Wide percent) {
    return Wrap(Wide{amount} * Wrap(percent)) / 100;
}

template<class T>
bool Valid(const std::vector<T>& values, Int index) {
    return index >= 0 && static_cast<std::size_t>(index) < values.size();
}

}  // namespace

}

namespace GameCore::Definition {

// Linux XP2 RVA 0x2228540
Civic Civic::Create() {
    Civic row{};
    row.database_row_id = 0;
    row.boost_refs.emplace();
    return row;
}

// Linux XP2 RVA 0x21ef140
void Civic::SetAdvisorType(const char* value) {
    if (value) advisor_type = std::string(value);
    else advisor_type.reset();
}

// Linux XP2 RVA 0x21ef1e0
void Civic::SetDescription(const char* value) {
    if (value) description = std::string(value);
    else description.reset();
}

// Linux XP2 RVA 0x21ef2c0
void Civic::SetName(const char* value) { name = value ? value : ""; }

// Linux XP2 RVA 0x22286f0
void Civic::SetUITreeRow(const std::optional<Simulation::Civics::Int>& value) { ui_tree_row = value; }

} // namespace GameCore::Definition

namespace GameCore::Game {

// Linux XP2 RVA 0x2977300
void Culture::RegisterComponent(Simulation::Components::Game& game, const char* name, Simulation::Components::Factory create) {
    game.culture_index = game.RegisterComponent(name, std::move(create));
    game.culture_hash = GameCore::Utilities::MakeHash(name);
}

// Linux XP2 RVA 0x29772c0
const Culture* Culture::Get(const Simulation::Components::Game& game) {
    return dynamic_cast<const Culture*>(game.GetComponentByIndex(game.culture_index));
}

// Linux XP2 RVA 0x29772e0
Culture* Culture::Edit(Simulation::Components::Game& game) {
    return dynamic_cast<Culture*>(game.EditComponentByIndex(game.culture_index));
}

// Linux XP2 RVA 0x2977680
Culture::Culture(Simulation::Civics::Int speed_percent)
    : archive_id(GameCore::Player::ComponentID{-1, 5, 0}.GetBits()), economic_(speed_percent) {
    (void)economic_.AdjustForGameSpeed(0);
}

} // namespace GameCore::Game

namespace GameCore::Definition {

// Linux XP2 RVA 0x210bf90
std::int32_t Civic::GetDatabaseRowId() const { return database_row_id; }

// Linux XP2 RVA 0x22286a0
void Civic::SetDatabaseRowId(std::int32_t value) { database_row_id = value; }

// Linux XP2 RVA 0x1fccdd0
std::uint32_t Civic::GetCollectionIndex() const { return collection_index; }

// Linux XP2 RVA 0x22b5ec0
void Civic::SetCollectionIndex(std::uint32_t value) { collection_index = value; }

// Linux XP2 RVA 0x20172a0
std::uint32_t Civic::GetTypeHash() const { return hash; }

// Linux XP2 RVA 0x231b2a0
const char* Civic::GetTypeName() const { return type_name.c_str(); }

// Linux XP2 RVA 0x2832d40
bool Civic::IsBarbarianFree() const { return barbarian_free; }

// Linux XP2 RVA 0x22286b0
void Civic::SetIsBarbarianFree(bool value) { barbarian_free = value; }

// Linux XP2 RVA 0x1fcebc0
const char* Civic::GetCivicType() const { return type_name.c_str(); }

// Linux XP2 RVA 0x297acd0
std::uint32_t Civic::GetCivicTypeHash() const { return hash; }

// Linux XP2 RVA 0x20a0e60
std::int32_t Civic::GetCost() const { return cost; }

// Linux XP2 RVA 0x22286c0
void Civic::SetCost(std::int32_t value) { cost = value; }

// Linux XP2 RVA 0x2baaa90
bool Civic::IsEmbarkAll() const { return embark_all; }

// Linux XP2 RVA 0x22286d0
void Civic::SetIsEmbarkAll(bool value) { embark_all = value; }

// Linux XP2 RVA 0x2baaaa0
const char* Civic::GetEmbarkUnitType() const { return embark_unit_type ? embark_unit_type->c_str() : nullptr; }

// Linux XP2 RVA 0x21ef240
void Civic::SetEmbarkUnitType(const char* value) {
    if (value) embark_unit_type = std::string(value);
    else embark_unit_type.reset();
}

// Linux XP2 RVA 0x21e3a60
const char* Civic::GetEraType() const { return era_type.c_str(); }

// Linux XP2 RVA 0x21ef2a0
void Civic::SetEraType(const char* value) { era_type = value ? value : ""; }

// Linux XP2 RVA 0x2035480
bool Civic::IsRepeatable() const { return repeatable; }

// Linux XP2 RVA 0x22286e0
void Civic::SetIsRepeatable(bool value) { repeatable = value; }

// Linux XP2 RVA 0x1fcc9f0
const std::optional<std::vector<std::int32_t>>& Civic::GetBoostCollectionRef() const { return boost_refs; }

// Linux XP2 RVA 0x2288020
void Civic::SetBoostCollectionRef(std::vector<std::int32_t>&& value) { boost_refs = std::move(value); }

// Linux XP2 RVA 0x20de400
std::int32_t Civic::GetEraReference() const { return era; }

// Linux XP2 RVA 0x2288430
void Civic::SetEraReference(std::int32_t value) { era = value; }

// Linux XP2 RVA 0x25200d0
const GameCore::Definition::CivicPrereqReferenceCollection& Civic::GetPrereqCivicCollection() const { return prerequisites; }

// Linux XP2 RVA 0x22891a0
void Civic::SetPrereqCivicCollection(GameCore::Definition::CivicPrereqReferenceCollection&& value) { prerequisites = std::move(value); }

} // namespace GameCore::Definition

namespace Simulation::Civics {

// Linux XP2 RVA 0x1fcc9d0
const GameCore::Definition::Civic* CivicCollection::At(std::uint32_t index) const {
    if (index >= rows.size() || !rows[index].present) return nullptr;
    return &rows[index];
}

// Linux XP2 RVA 0x210bf40
const GameCore::Definition::Civic* CivicCollection::AtRow(std::int32_t row_id) const {
    for (const auto& row : rows) {
        if (row.present && row.GetDatabaseRowId() == row_id) return &row;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2017410
std::uint32_t CivicCollection::size() const { return static_cast<std::uint32_t>(rows.size()); }

// Linux XP2 RVA 0x2017400
std::uint32_t CivicCollection::GetCount() const { return size(); }

}

namespace GameCore::Game {

// Linux XP2 RVA 0x2746770
Simulation::Civics::CivicId CivicNode::GetType() const { return type; }

// Linux XP2 RVA 0x2746780
Simulation::Civics::Int CivicNode::GetCost() const { return cost_q8; }

// Linux XP2 RVA 0x27467a0
const std::vector<Simulation::Civics::CivicId>& CivicNode::GetPrereqs() const { return prerequisites; }

// Linux XP2 RVA 0x297a950
bool CivicNode::IsActive() const { return active; }

// Resolved rows have unique hashes. An in-range key never falls through to the hash index.
// Linux XP2 RVA 0x2017180
const GameCore::Definition::Civic* Culture::FindCivic(std::uint32_t key) const {
    if (key < definitions.size()) return Simulation::Civics::CivicCollection{definitions}.At(key);
    for (const auto& row : definitions)
        if (row.present && row.GetTypeHash() == key) return &row;
    return nullptr;
}

} // namespace GameCore::Game

namespace Simulation::Civics {

// Linux XP2 RVA 0x29798d0
bool Detail::MatchesCivic(const GameCore::Game::CivicNode& node, CivicId id) { return node.GetType() == id; }

}

namespace GameCore::Game {

// Linux XP2 RVA 0x2978330
const CivicNode* Culture::GetCivicNode(Simulation::Civics::CivicId id) const {
    if (id == Simulation::Civics::no_civic) {
        return nullptr;
    }
    if (Simulation::Civics::Valid(nodes, id) && nodes[id].GetType() == id) {
        return &nodes[id];
    }
    const auto match = std::ranges::find_if(nodes, [id](const CivicNode& node) {
        return Simulation::Civics::Detail::MatchesCivic(node, id);
    });
    return match == nodes.end() ? nullptr : &*match;
}

// Linux XP2 RVA 0x29785a0
std::span<const Simulation::Civics::CivicId> Culture::GetCivicPrerequisites(Simulation::Civics::CivicId id) const {
    const auto* node = GetCivicNode(id);
    if (!node) return {};
    return node->GetPrereqs();
}

// Linux XP2 RVA 0x2978310
bool Culture::HasCivic(Simulation::Civics::CivicId id) const {
    const auto* node = GetCivicNode(id);
    return node && node->IsActive();
}

// Linux XP2 RVA 0x29783d0
Simulation::Civics::Int Culture::GetCivicCost(Simulation::Civics::CivicId id, bool base_cost) const {
    const auto* node = GetCivicNode(id);
    const auto* row = FindCivic(id);
    if (!node || !row) return -1;
    const auto& civic = *row;
    const Simulation::Civics::Int whole = node->GetCost() >> 8;
    Simulation::Civics::Int cost = Simulation::Civics::Q8(whole == -1 ? civic.GetCost() : whole);
    if (!base_cost) {
        const auto era = civic.GetEraReference();
        if (current_era != era && Simulation::Civics::Valid(eras, current_era) && Simulation::Civics::Valid(eras, era)) {
            const bool later = Simulation::GreatPeople::GetMaxEra(eras, era, current_era) == era;
            const Simulation::Civics::Int change = later ? after_era_percent_change : before_era_percent_change;
            cost = Simulation::Civics::Scale(cost, Simulation::Civics::Q8(Simulation::Civics::Wrap(100LL + change)));
        }
        cost = economic_.AdjustForGameSpeed(cost);
    }
    return cost <= 0 ? 1 : cost >> 8;
}

// Linux XP2 RVA 0x28428c0
bool Culture::HasBoost(Simulation::Civics::CivicId id) const {
    if (!Simulation::Civics::Valid(definitions, id) || !definitions[id].present) return false;
    const auto& refs = definitions[id].GetBoostCollectionRef();
    if (!refs) return std::ranges::find(boosts, id, &Simulation::Civics::Boost::civic) != boosts.end();
    return std::ranges::any_of(*refs, [&](Simulation::Civics::Int row) { return Simulation::Civics::Valid(boosts, row); });
}

// Linux XP2 RVA 0x2842cd0
Simulation::Civics::Int Culture::GetBoostValue(const Simulation::Civics::Boost& boost) const {
    const Simulation::Civics::Int cost = boost.civic == Simulation::Civics::no_civic ? 0 : GetCivicCost(boost.civic);
    return Simulation::Civics::Scale(Simulation::Civics::Q8(cost), Simulation::Civics::Q8(boost.percent)) >> 8;
}

} // namespace GameCore::Game

namespace GameCore::Player {

// Linux XP2 RVA 0x2a78410
void Culture::SetFeatureModifiedUnlock(Simulation::Civics::Int feature, Simulation::Civics::CivicId civic) {
    feature_unlocks.emplace_back(feature, civic);
}

// Linux XP2 RVA 0x2a81170
Simulation::Civics::Int Culture::GetModifiedBoost() const {
    return modified_boost;
}

// Linux XP2 RVA 0x24211f0
void Culture::ChangeFreeCivicBoostWonderEra(Simulation::Civics::Int delta) {
    free_civic_boost_wonder_era = Simulation::Civics::Wrap(Simulation::Civics::Wide{free_civic_boost_wonder_era} + delta);
}

// Linux XP2 RVA 0x2a81530
Simulation::Civics::Int Culture::GetFreeCivicBoostWonderEra() const { return free_civic_boost_wonder_era; }

// Linux XP2 RVA 0x2421540
void Culture::SetAlwaysFullReligiousTourism(bool enabled) {
    always_full_religious_tourism = enabled;
}

// Linux XP2 RVA 0x2a81430
bool Culture::IsAlwaysFullReligiousTourism() const { return always_full_religious_tourism; }

// Linux XP2 RVA 0x2421570
void Culture::SetAutoThemedBuilding(Simulation::Civics::Int type) { auto_themed_building = type; }

// Linux XP2 RVA 0x27cb5e0
Simulation::Civics::Int Culture::GetAutoThemedBuilding() const { return auto_themed_building; }

// Linux XP2 RVA 0x24217c0
void Culture::ChangeOtherGovernmentIntoleranceMultiplier(Simulation::Civics::Int whole) {
    other_government_intolerance_multiplier_q8 =
        Simulation::Civics::Wrap(Simulation::Civics::Wide{other_government_intolerance_multiplier_q8} + Simulation::Civics::Q8(whole));
}

// Linux XP2 RVA 0x2a7c610
Simulation::Civics::Int Culture::GetOtherGovernmentIntoleranceMultiplier() const {
    return other_government_intolerance_multiplier_q8;
}

// Linux XP2 RVA 0x2421810
void Culture::ChangeOtherGovernmentIntoleranceModifier(Simulation::Civics::Int delta) {
    other_government_intolerance_modifier = Simulation::Civics::Wrap(Simulation::Civics::Wide{other_government_intolerance_modifier} + delta);
}

// Linux XP2 RVA 0x2a7c630
Simulation::Civics::Int Culture::GetOtherGovernmentIntoleranceModifier(
    const Simulation::Policies::Rules& rules, Simulation::Civics::Int first, Simulation::Civics::Int second) const {
    if (first == second) return 0;
    const auto count = rules.governments.at(first).slots.size();
    return count == rules.governments.at(second).slots.size() ? other_government_intolerance_modifier : 0;
}

// Linux XP2 RVA 0x2a812e0
Simulation::Civics::Int Culture::GetTurnAdopted(const Simulation::Policies::PlayerPolicies& state) { return state.adopted; }

// Linux XP2 RVA 0x2421950
void Culture::ChangeReligiousTourismReduction(Simulation::Civics::Int delta) {
    religious_tourism_reduction = Simulation::Civics::Wrap(Simulation::Civics::Wide{religious_tourism_reduction} + delta);
}

// Linux XP2 RVA 0x2a81420
Simulation::Civics::Int Culture::GetReligiousTourismReduction() const { return religious_tourism_reduction; }

// Linux XP2 RVA 0x2421b70
void Culture::ChangeExtraTradeRouteTourismModifier(Simulation::Civics::Int delta) {
    extra_trade_route_modifier = Simulation::Civics::Wrap(Simulation::Civics::Wide{extra_trade_route_modifier} + delta);
}

// Linux XP2 RVA 0x27cb430
Simulation::Civics::Int Culture::GetExtraTradeRouteTourismModifier() const { return extra_trade_route_modifier; }

// Linux XP2 RVA 0x242ae70
void Culture::ChangeAllGreatWorksTourismReplacement(Simulation::Civics::Int value) {
    all_great_works_tourism_modifier = value;
}

// Linux XP2 RVA 0x242aea0
void Culture::ChangeAllGreatWorksYieldReplacement(Simulation::Civics::Int value) {
    all_great_works_yield_modifier = value;
}

// Linux XP2 RVA 0x2869d60
Simulation::Civics::Int Culture::GetAllGreatWorksYieldReplacement() const { return all_great_works_yield_modifier; }

// Linux XP2 RVA 0x242b050
void Culture::ChangeAutoThemedWondersWithXSlots(Simulation::Civics::Int count) { auto_themed_wonder_slots = count; }

// Linux XP2 RVA 0x2869c00
Simulation::Civics::Int Culture::GetAutoThemedWondersWithXSlots() const { return auto_themed_wonder_slots; }

// Linux XP2 RVA 0x242b070
void Culture::ChangeAutoThemedBuildingsWithXSlots(Simulation::Civics::Int count) { auto_themed_building_slots = count; }

// Linux XP2 RVA 0x2869c10
Simulation::Civics::Int Culture::GetAutoThemedBuildingsWithXSlots() const { return auto_themed_building_slots; }

// Linux XP2 RVA 0x242c550
void Culture::ChangeOverallTourismReduction(Simulation::Civics::Int delta) {
    overall_tourism_reduction = Simulation::Civics::Wrap(Simulation::Civics::Wide{overall_tourism_reduction} + delta);
}

// Linux XP2 RVA 0x2a814a0
Simulation::Civics::Int Culture::GetOverallTourismReduction() const { return overall_tourism_reduction; }

// Linux XP2 RVA 0x2a7cc60
void Culture::SetGreatWorkObjectTourismModifier(Simulation::Civics::Int type, Simulation::Civics::Int value) {
    if (type == -1) return;
    const auto it = std::ranges::find(great_work_tourism, type, &GreatWorkObjectTourismModifier::type);
    if (it != great_work_tourism.end()) it->modifier = value;
}

// Linux XP2 RVA 0x2a7ccc0
void Culture::ChangeGreatWorkObjectTourismModifier(Simulation::Civics::Int type, Simulation::Civics::Int delta) {
    if (type == -1) return;
    const auto it = std::ranges::find(great_work_tourism, type, &GreatWorkObjectTourismModifier::type);
    if (it != great_work_tourism.end()) it->modifier = Simulation::Civics::Wrap(Simulation::Civics::Wide{it->modifier} + delta);
}

// Linux XP2 RVA 0x2a7cd90
void Culture::SetGreatWorkObjectNoTourism(Simulation::Civics::Int type, bool enabled) {
    if (type == -1) return;
    const auto it = std::ranges::find(great_work_tourism, type, &GreatWorkObjectTourismModifier::type);
    if (it != great_work_tourism.end()) it->no_tourism = enabled;
}

// Linux XP2 RVA 0x2a7c6a0
void Culture::AddTourismIntoFavor(Simulation::Civics::Int tourism, Simulation::Civics::Int favor) {
    tourism_into_favor.emplace_back(tourism, favor);
}

// Linux XP2 RVA 0x2a7c6f0
void Culture::RemoveTourismIntoFavor(Simulation::Civics::Int tourism, Simulation::Civics::Int favor) {
    std::erase(tourism_into_favor, std::pair{tourism, favor});
}

// Linux XP2 RVA 0x2a7c7b0
Simulation::Civics::Int Culture::GetTourismIntoFavorCalculated(const Simulation::Tourism::Player& player) const {
    if (tourism_into_favor.empty()) return 0;
    auto amount = player.GetTourism();
    for (const auto& [tourism, favor] : tourism_into_favor) {
        const auto product = Simulation::Civics::Wrap((Simulation::Civics::Wide{amount} * Simulation::Civics::Q8(favor)) >> 8);
        const auto divisor = Simulation::Civics::Q8(tourism);
        if (!divisor) throw std::invalid_argument("zero tourism divisor");
        amount = Simulation::Civics::Wrap(Simulation::Civics::Wide{product} * 256 / divisor);
    }
    return amount >> 8;
}

// Linux XP2 RVA 0x2a7ca10
void Culture::SetFavorPerTurnFromBuilding(Simulation::Civics::Int building, Simulation::Civics::Int value) {
    if (building == -1) return;
    for (auto& [type, amount] : building_favor) {
        if (type != building) continue;
        amount = value;
        return;
    }
    building_favor.emplace_back(building, value);
}

// Linux XP2 RVA 0x2a7cab0
Simulation::Civics::Int Culture::GetFavorPerTurnFromBuilding(Simulation::Civics::Int building) const {
    if (building != -1) {
        for (const auto& [type, value] : building_favor)
            if (type == building) return value;
    }
    return 0;
}

// Linux XP2 RVA 0x2a7cb20
Simulation::Civics::Int Culture::CalcFavorPerTurnFromCurrentBuildings(
    const Simulation::Tourism::Player& player, Simulation::Civics::Int building_count) const {
    Simulation::Civics::Int total = 0;
    for (Simulation::Civics::Int type = 0; type < building_count; ++type) {
        const auto amount = GetFavorPerTurnFromBuilding(type);
        if (amount <= 0) continue;
        for (const auto& city : player.cities) {
            const auto& buildings = city.record.buildings;
            if (buildings.HasBuilding(type) && !buildings.IsPillaged(type))
                total = Simulation::Civics::Wrap(Simulation::Civics::Wide{total} + amount);
        }
    }
    return total;
}

// Linux XP2 RVA 0x2420870
void Culture::ChangeModifiedBoost(Simulation::Civics::Int change) {
    modified_boost = Simulation::Civics::Wrap(Simulation::Civics::Wide{modified_boost} + change);
}

// Linux XP2 RVA 0x2a7efa0
GreatWorkObjectTourismModifier::GreatWorkObjectTourismModifier()
    : type(-1), modifier(0), no_tourism(false) {}

// Linux XP2 RVA 0x2a6fdd0
Culture::Culture(Instance* player) : parent(player) {}

Culture::Culture(const GameCore::Game::Culture& game, Instance* player)
    : Culture(player) {
    acquired.resize(game.GetNumCivics());
    boost_triggered.resize(acquired.size());
    progress_q8.resize(acquired.size());
    turns_until_dominant.fill(-1);
    for (auto type : game.great_work_object_types) great_work_tourism.emplace_back().type = type;
}

// Linux XP2 RVA 0x2a80080
const Instance& Culture::GetPlayer() const { return *parent; }

// Linux XP2 RVA 0x2a80c00
Instance& Culture::EditPlayer() { return *parent; }

// Linux XP2 RVA 0x203b960
std::vector<Simulation::Civics::CivicId>& Culture::EditCivicQueue() { return queue; }

// Linux XP2 RVA 0x2a71d60
void Culture::Initialize(Instance& player, const GameCore::Game::Culture& game,
                               Simulation::Policies::PlayerPolicies& state, const Simulation::Policies::Rules& rules) {
    parent = &player;
    owner = GetPlayer().id;
    archive_id = player.IsParticipant() ? 0x170000u | static_cast<std::uint16_t>(owner) : UINT32_MAX;
    Reset(game, state, rules);
}

// Linux XP2 RVA 0x2a71e00
void Culture::Uninitialize() { archive_id = UINT32_MAX; }

// Linux XP2 RVA 0x2a6f5e0
void Culture::Reset(const GameCore::Game::Culture& game, Simulation::Policies::PlayerPolicies& state,
                          const Simulation::Policies::Rules& rules) {
    // The native ban vector alone is resized without a preceding clear.
    auto bans = std::move(state.banned);
    state = Simulation::Policies::PlayerPolicies(rules);
    bans.resize(rules.policies.size(), false);
    state.banned = std::move(bans);

    // These bindings live outside the native culture fields being reset.
    Culture fresh(game);
    fresh.effects = effects;
    fresh.boost_manager = boost_manager;
    fresh.owner = owner;
    fresh.parent = parent;
    fresh.archive_id = archive_id;
    fresh.resources = resources;
    fresh.game_signals = game_signals;
    *this = std::move(fresh);
}

// Linux XP2 RVA 0x2a75230
void Culture::SetCivicCompletedThisTurn(bool value, const Simulation::Civics::Observer& report) {
    completed_this_turn = value;
    if (report) report(Simulation::Civics::Report::civic_completion_changed, Simulation::Civics::no_civic);
}

void Culture::CheckStorage(const GameCore::Game::Culture& game) const {
    const auto n = game.definitions.size();
    if (acquired.size() != n || boost_triggered.size() != n || progress_q8.size() != n) {
        throw std::invalid_argument("player culture arrays must match the civic definitions");
    }
}

// Linux XP2 RVA 0x203f060
Simulation::Civics::Int Culture::GetStaycationers() const {
    return staycationers;
}

// Linux XP2 RVA 0x27cb400
Simulation::Civics::Int Culture::GetLifetimeCulture() const {
    return lifetime_culture_q8;
}

// Linux XP2 RVA 0x27cb5b0
bool Culture::CivicCompletedThisTurn() const {
    return completed_this_turn;
}

// Linux XP2 RVA 0x27cb5c0
Simulation::Civics::CivicId Culture::GetCivicCompletedThisTurn() const {
    return completed_civic;
}

// Linux XP2 RVA 0x27cb5d0
bool Culture::GovernmentChangeConsidered() const {
    return government_change_considered;
}

// Linux XP2 RVA 0x2a750f0
void Culture::SetGovernmentChangeConsidered(bool value, const std::function<void()>& update_blocking) {
    if (government_change_considered == value) return;
    government_change_considered = value;
    if (value) update_blocking();
}

} // namespace GameCore::Player

namespace Simulation::Civics {

// Linux XP2 RVA 0x2a7d590
bool Detail::UnitCivicMatches(const GameCore::Definition::Civic& civic, std::uint32_t hash) { return civic.GetTypeHash() == hash; }

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2a77f50
bool Culture::HasCivicsForUnit(const GameCore::Game::Culture& game, Simulation::Civics::Int unit) const {
    if (!Simulation::Civics::Valid(game.unit_civics, unit)) return false;
    const auto& prerequisite = game.unit_civics[unit];
    if (!prerequisite) return true;
    const auto hash = GameCore::Utilities::MakeHash(prerequisite->c_str());
    for (Simulation::Civics::Int i = 0; i < Simulation::Civics::Int(game.definitions.size()); ++i) {
        const auto& civic = game.definitions[i];
        if (civic.present && Simulation::Civics::Detail::UnitCivicMatches(civic, hash)) return HasCivic(game, i);
    }
    return true;
}

} // namespace GameCore::Player

namespace Simulation::Civics {

// Linux XP2 RVA 0x2a7d5d0
bool Detail::ImprovementCivicMatches(const GameCore::Definition::Civic& civic, std::uint32_t hash) { return civic.GetTypeHash() == hash; }

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2a78150
bool Culture::HasCivicsForImprovement(const GameCore::Game::Culture& game, Simulation::Civics::Int improvement) const {
    if (!Simulation::Civics::Valid(game.improvement_civics, improvement)) return false;
    const auto& prerequisite = game.improvement_civics[improvement];
    if (!prerequisite) return true;
    const auto hash = GameCore::Utilities::MakeHash(prerequisite->c_str());
    for (Simulation::Civics::Int i = 0; i < Simulation::Civics::Int(game.definitions.size()); ++i) {
        const auto& civic = game.definitions[i];
        if (civic.present && Simulation::Civics::Detail::ImprovementCivicMatches(civic, hash)) return HasCivic(game, i);
    }
    return true;
}

// Linux XP2 RVA 0x2420a90
void Culture::SetCultureBombConvertsCity(bool value) { culture_bomb_converts_city = value; }

// Linux XP2 RVA 0x2be5b40
bool Culture::DoesCultureBombConvertsCity() const { return culture_bomb_converts_city; }

// Linux XP2 RVA 0x2a78750
void Culture::AddBuildingCultureBombTrigger(Simulation::Civics::Int type, bool capture_owned) {
    culture_bomb_triggers.push_back({type, -1, -1, capture_owned});
}

// Linux XP2 RVA 0x2a787a0
void Culture::AddDistrictCultureBombTrigger(Simulation::Civics::Int type, bool capture_owned) {
    culture_bomb_triggers.push_back({-1, type, -1, capture_owned});
}

// Linux XP2 RVA 0x2a787f0
void Culture::AddImprovementCultureBombTrigger(Simulation::Civics::Int type, bool capture_owned) {
    culture_bomb_triggers.push_back({-1, -1, type, capture_owned});
}

} // namespace GameCore::Player

namespace Simulation::Civics {

namespace {
void RemoveTrigger(std::vector<CultureBombTrigger>& triggers, Int CultureBombTrigger::*field,
                   Int type, bool capture_owned) {
    const auto it = std::ranges::find_if(triggers, [&](const auto& row) {
        return row.*field == type && row.capture_owned == capture_owned;
    });
    if (it != triggers.end()) triggers.erase(it);
}

template<class Resolve>
bool FindTrigger(std::span<const CultureBombTrigger> triggers, Int type, bool* capture_owned,
                 Resolve resolve) {
    bool found = false;
    for (const auto& row : triggers) {
        if (resolve(row) != type) continue;
        if (!capture_owned) return true;
        if (row.capture_owned) {
            *capture_owned = true;
            return true;
        }
        found = true;
    }
    if (found) *capture_owned = false;
    return found;
}
} // namespace

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2a78840
void Culture::RemoveBuildingCultureBombTrigger(Simulation::Civics::Int type, bool capture_owned) {
    Simulation::Civics::RemoveTrigger(culture_bomb_triggers, &Simulation::Civics::CultureBombTrigger::building, type, capture_owned);
}

// Linux XP2 RVA 0x2a788e0
void Culture::RemoveDistrictCultureBombTrigger(Simulation::Civics::Int type, bool capture_owned) {
    Simulation::Civics::RemoveTrigger(culture_bomb_triggers, &Simulation::Civics::CultureBombTrigger::district, type, capture_owned);
}

// Linux XP2 RVA 0x2a78980
void Culture::RemoveImprovementCultureBombTrigger(Simulation::Civics::Int type, bool capture_owned) {
    Simulation::Civics::RemoveTrigger(culture_bomb_triggers, &Simulation::Civics::CultureBombTrigger::improvement, type, capture_owned);
}

// Linux XP2 RVA 0x2a78a20
bool Culture::IsBuildingCultureBombTrigger(Simulation::Civics::Int type, bool* capture_owned) const {
    return Simulation::Civics::FindTrigger(culture_bomb_triggers, type, capture_owned,
        [](const auto& row) { return row.building; });
}

// Linux XP2 RVA 0x2a78aa0
bool Culture::IsDistrictCultureBombTrigger(const Districts& districts,
                                                 Simulation::Civics::Int type, bool* capture_owned) const {
    return Simulation::Civics::FindTrigger(culture_bomb_triggers, type, capture_owned,
        [&](const auto& row) { return districts.GetBuildDistrict(row.district); });
}

// Linux XP2 RVA 0x2a78b50
bool Culture::IsImprovementCultureBombTrigger(Simulation::Civics::Int type, bool* capture_owned) const {
    return Simulation::Civics::FindTrigger(culture_bomb_triggers, type, capture_owned,
        [](const auto& row) { return row.improvement; });
}

} // namespace GameCore::Player

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2343a00
bool AddCultureBombTrigger::Initialize(const Simulation::Civics::CultureBombTrigger& arguments) {
    trigger = arguments;
    return true;
}

// Linux XP2 RVA 0x2343b30
bool AddCultureBombTrigger::Apply(GameCore::Player::Culture& culture) const {
    if (trigger.building != -1) culture.AddBuildingCultureBombTrigger(trigger.building, trigger.capture_owned);
    else if (trigger.district != -1) culture.AddDistrictCultureBombTrigger(trigger.district, trigger.capture_owned);
    else if (trigger.improvement != -1) culture.AddImprovementCultureBombTrigger(trigger.improvement, trigger.capture_owned);
    return true;
}

// Linux XP2 RVA 0x2343ba0
bool AddCultureBombTrigger::Remove(GameCore::Player::Culture&) const { return false; }

// Linux XP2 RVA 0x2343bb0
bool AddCultureBombTrigger::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23d8ae0
bool AllDistrictsCultureBomb::Initialize() { return true; }

// Linux XP2 RVA 0x23d8b00
bool AllDistrictsCultureBomb::Apply(GameCore::Player::Culture& culture, std::span<const Simulation::ZoningDefinition> rows) const {
    for (std::size_t i = 0; i < rows.size(); ++i)
        if (rows[i].present && !rows[i].internal && !rows[i].city_center)
            culture.AddDistrictCultureBombTrigger(static_cast<Simulation::Civics::Int>(i), true);
    return true;
}

// Linux XP2 RVA 0x23d8b80
bool AllDistrictsCultureBomb::Remove(GameCore::Player::Culture& culture, std::span<const Simulation::ZoningDefinition> rows) const {
    for (std::size_t i = 0; i < rows.size(); ++i)
        if (rows[i].present && !rows[i].internal && !rows[i].city_center)
            culture.RemoveDistrictCultureBombTrigger(static_cast<Simulation::Civics::Int>(i), true);
    return true;
}

} // namespace GameEffects::Effects

namespace GameCore::Player {

// Linux XP2 RVA 0x2a73e70
bool Culture::HasCivic(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id) const {
    return Simulation::Civics::Valid(acquired, id) && game.HasCivic(id) && acquired[id];
}

// Linux XP2 RVA 0x2a76710
bool Culture::HasBoostBeenTriggered(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id) const {
    return Simulation::Civics::Valid(boost_triggered, id) && game.HasCivic(id) && boost_triggered[id];
}

// Linux XP2 RVA 0x2a73d20
Simulation::Civics::Int Culture::GetCulturalProgress(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id) const {
    return Simulation::Civics::Valid(progress_q8, id) && game.HasCivic(id) ? progress_q8[id] : 0;
}

// Linux XP2 RVA 0x2a73d00
Simulation::Civics::Int Culture::GetCultureCost(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id) const {
    return game.GetCivicCost(id);
}

// Linux XP2 RVA 0x2a73c60
Simulation::Civics::Int Culture::GetTurnsLeft(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id, Simulation::Civics::Int yield_q8) const {
    if (id == Simulation::Civics::no_civic) {
        return -1;
    }
    const auto progress = Simulation::Civics::Wrap(Simulation::Civics::Wide{GetCulturalProgress(game, id)} + overflow_q8);
    return GameCore::Utilities::ComputeTurnsLeft(GetCultureCost(game, id), progress, yield_q8);
}

// Linux XP2 RVA 0x2036610
Simulation::Civics::Int Culture::GetTurnsLeft(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id, const Simulation::Civics::CultureInputs& input) const {
    return GetTurnsLeft(game, id, GetCultureYield(input));
}

// Linux XP2 RVA 0x2a73c40
Simulation::Civics::Int Culture::GetTurnsLeftOnCurrentCivic(const GameCore::Game::Culture& game, const Simulation::Civics::CultureInputs& input) const {
    const auto id = GetProgressingCivic();
    return id == Simulation::Civics::no_civic ? -1 : GetTurnsLeft(game, id, input);
}

// Linux XP2 RVA 0x2a73d90
Simulation::Civics::Int Culture::EstimateTurnsTo(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id, Simulation::Civics::Int yield_q8) const {
    // XP2 sums every path in the prerequisite DAG, including common ancestors.
    std::vector<bool> visiting(game.definitions.size());
    const auto estimate = [&](auto&& self, Simulation::Civics::CivicId target) -> Simulation::Civics::Int {
        if (!Simulation::Civics::Valid(game.definitions, target) || !game.HasCivic(target) || HasCivic(game, target)) {
            return 0;
        }
        if (visiting[target]) {
            throw std::invalid_argument("cyclic civic prerequisites");
        }
        visiting[target] = true;
        Simulation::Civics::Int total = 0;
        for (const auto prereq : game.GetCivicPrerequisites(target)) {
            total = Simulation::Civics::Wrap(Simulation::Civics::Wide{total} + self(self, prereq));
        }
        visiting[target] = false;
        const auto turns = GetTurnsLeft(game, target, yield_q8);
        return Simulation::Civics::Wrap(Simulation::Civics::Wide{total} + (turns < 0 ? 10LL * GetCultureCost(game, target) : turns));
    };
    return estimate(estimate, id);
}

// Linux XP2 RVA 0x2a77590
Simulation::Civics::Int Culture::GetNumCivicsCompleted(const GameCore::Game::Culture& game, bool repeats) const {
    Simulation::Civics::Int count = repeats ? repeated : 0;
    for (std::size_t i = 0; i < game.definitions.size(); ++i) {
        if (HasCivic(game, static_cast<Simulation::Civics::CivicId>(i))) {
            count = Simulation::Civics::Wrap(Simulation::Civics::Wide{count} + 1);
        }
    }
    return count;
}

// Linux XP2 RVA 0x2a77500
Simulation::Civics::Int Culture::GetPercentCompleteAllCivics(const GameCore::Game::Culture& game) const {
    const auto n = game.GetNumCivics();
    const auto owned = std::ranges::count_if(game.iteration,
        [&](Simulation::Civics::CivicId id) { return HasCivic(game, id); });
    return n == 0 || owned > n ? 100 : Simulation::Civics::Wrap(owned * 100) / n;
}

// Linux XP2 RVA 0x2a7d540
bool Culture::IsRemainingCivic(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id) const {
    return Simulation::Civics::Valid(game.definitions, id) && game.definitions[id].present
        && (game.definitions[id].IsRepeatable() || !HasCivic(game, id));
}

// Linux XP2 RVA 0x2a77ee0
bool Culture::MoreCivics(const GameCore::Game::Culture& game) const {
    return std::ranges::any_of(game.iteration, [&](Simulation::Civics::CivicId id) { return IsRemainingCivic(game, id); });
}

// Linux XP2 RVA 0x2a773d0
bool Culture::IsCivicRevealed(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id) const {
    if (!Simulation::Civics::Valid(game.definitions, id)) {
        return false;
    }
    if (!game.definitions[id].hidden_until_prereq_complete || HasCivic(game, id)
        || HasBoostBeenTriggered(game, id)) {
        return true;
    }
    const auto* node = game.GetCivicNode(id);
    return node && node->active && (node->prerequisites.empty()
        || std::ranges::any_of(node->prerequisites, [&](Simulation::Civics::CivicId p) { return HasCivic(game, p); }));
}

// Linux XP2 RVA 0x2a77300
bool Culture::CanProgress(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id) const {
    const auto* node = game.GetCivicNode(id);
    return node && node->active && IsCivicRevealed(game, id)
        && (!HasCivic(game, id) || game.definitions[id].IsRepeatable())
        && std::ranges::all_of(game.GetCivicPrerequisites(id), [&](Simulation::Civics::CivicId p) { return HasCivic(game, p); });
}

// Linux XP2 RVA 0x2036530
const std::vector<Simulation::Civics::CivicId>& Culture::GetCivicQueue() const noexcept { return queue; }

// Linux XP2 RVA 0x2a72420
Simulation::Civics::CivicId Culture::GetProgressingCivic() const {
    return queue.empty() ? Simulation::Civics::no_civic : queue.front();
}

// Linux XP2 RVA 0x2a73c00
bool Culture::IsProgressingCivic(Simulation::Civics::CivicId id) const {
    return !queue.empty() && queue.front() == id;
}

} // namespace GameCore::Player

namespace Simulation::Civics {

// Linux XP2 RVA 0x2a80560
void Detail::RemoveByValue(std::vector<CivicId>& queue, CivicId id) {
    GameCore::Utilities::Queue<CivicId>::RemoveByValue(queue, id);
}

// Linux XP2 RVA 0x2a80730
void Detail::Remove(std::vector<CivicId>& queue, std::span<const CivicId> other) {
    GameCore::Utilities::Queue<CivicId>::Remove(queue, other);
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2a73ed0
void Culture::SetProgressingCivic(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id, Simulation::Civics::InsertMode mode,
    const Simulation::Civics::Observer& report) {
    if (!Simulation::Civics::Valid(game.definitions, id) || !game.definitions[id].present || !game.HasCivic(id)) return;
    const bool available = !HasCivic(game, id) || game.definitions[id].IsRepeatable();
    const bool current = IsProgressingCivic(id);
    switch (mode) {
    case Simulation::Civics::InsertMode::Replace:
        if (current ? queue.size() == 1 : !available) return;
        queue.assign(1, id);
        break;
    case Simulation::Civics::InsertMode::Front:
        if (!available || current) return;
        Simulation::Civics::Detail::RemoveByValue(queue, id);
        queue.insert(queue.begin(), id);
        break;
    case Simulation::Civics::InsertMode::Back:
        if (!available || std::ranges::find(queue, id) != queue.end()) return;
        queue.push_back(id);
        break;
    default:
        return;
    }
    if (report) {
        if (!current && queue.front() == id) report(Simulation::Civics::Report::progress_changed, id);
        report(Simulation::Civics::Report::queue_changed, Simulation::Civics::no_civic);
    }
}

// Linux XP2 RVA 0x2a74130
void Culture::SetProgressingCivic(std::vector<Simulation::Civics::CivicId> incoming, Simulation::Civics::InsertMode mode,
    const Simulation::Civics::Observer& report) {
    if (incoming == queue) return;
    const auto previous = GetProgressingCivic();
    bool publish_front;
    switch (mode) {
    case Simulation::Civics::InsertMode::Replace:
        publish_front = queue.empty() || incoming.empty() || previous != incoming.front();
        queue = std::move(incoming);
        break;
    case Simulation::Civics::InsertMode::Front:
        Simulation::Civics::Detail::Remove(queue, incoming);
        queue.insert(queue.begin(), incoming.begin(), incoming.end());
        publish_front = GetProgressingCivic() != previous;
        break;
    case Simulation::Civics::InsertMode::Back:
        Simulation::Civics::Detail::Remove(incoming, queue);
        queue.insert(queue.end(), incoming.begin(), incoming.end());
        publish_front = true; // The civic append path always publishes the front.
        break;
    default:
        return;
    }
    if (report) {
        if (publish_front) report(Simulation::Civics::Report::progress_changed, GetProgressingCivic());
        report(Simulation::Civics::Report::queue_changed, Simulation::Civics::no_civic);
    }
}

} // namespace GameCore::Player

namespace Simulation::Civics {

// Linux XP2 RVA 0x2a9b3b0
Detail::Pool::iterator Detail::Erase(Pool& pool, std::size_t index) {
    return Simulation::Types::Vector<Pool::value_type>::Erase(pool, index);
}

// Linux XP2 RVA 0x2a81180
CivicId Detail::RemoveAtRandom(Pool& pool, GameCore::Random& gameplay) {
    if (pool.empty()) throw std::invalid_argument("cannot draw from an empty pool");
    const auto index = gameplay.Get(static_cast<std::uint16_t>(pool.size()));
    const auto selected = pool[index];
    Erase(pool, index);
    return selected.id;
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2a764b0
void Culture::SetCivic(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id, bool value) {
    CheckStorage(game);
    if (!Simulation::Civics::Valid(acquired, id)) {
        return;
    }
    // The raw civic bit changes before checking graph activity.
    const bool owned = acquired[id];
    acquired[id] = value;
    if (!game.HasCivic(id) || !value) return;
    if (owned && game.definitions[id].present && game.definitions[id].IsRepeatable()) {
        repeated = Simulation::Civics::Wrap(Simulation::Civics::Wide{repeated} + 1);
    }
    using enum Simulation::Civics::CivicStep;
    const auto emit = [&](Simulation::Civics::CivicStep step) {
        if (effects && effects->dispatch) effects->dispatch(step, id);
    };
    if (parent && parent->player_signals) EditPlayer().GetSignals().civic_completed.Emit(id);
    emit(player_acquired);
    emit(ai_gain_civic);
    if (parent) Simulation::Initialization::RecomputeUnitCosts(EditPlayer());
    emit(unit_costs);
    if (parent) Simulation::Initialization::RecomputeDistrictCosts(EditPlayer());
    emit(district_costs);
    if (effects) {
        for (const auto& major : effects->alive_majors) {
            if (major.id != owner && major.team == effects->team
                && !major.culture.HasBoostBeenTriggered(game, id)) {
                major.culture.TriggerBoost(game, id, 6);
            }
        }
        emit(game_acquired);
    }
    if (boost_manager) boost_manager->CivicAcquired(owner, id);
    if (game_signals) game_signals->civic_culturevated.Emit(owner, id);
    else if (resources) resources->OnPlayerCivicCulturevated(owner, id);
}

// Linux XP2 RVA 0x2a76d90
bool Culture::SetCulturalProgress(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id, Simulation::Civics::Int value_q8,
    const Simulation::Civics::TourismWorld* tourism, const Simulation::Civics::Observer& report) {
    CheckStorage(game);
    if (!Simulation::Civics::Valid(progress_q8, id) || !game.HasCivic(id)) {
        return false;
    }
    const Simulation::Civics::Int cost = Simulation::Civics::Q8(GetCultureCost(game, id));
    const Simulation::Civics::Int capped = std::min(value_q8, cost);
    const Simulation::Civics::Int gain = Simulation::Civics::Wrap(Simulation::Civics::Wide{capped} - progress_q8[id]);
    progress_q8[id] = capped;
    if (gain > 0) {
        lifetime_culture_q8 = Simulation::Civics::Wrap(Simulation::Civics::Wide{lifetime_culture_q8} + gain);
        staycationers = game.culture_per_citizen > 0
            ? Simulation::Civics::Wrap(Simulation::Civics::Wide{lifetime_culture_q8 >> 8} / game.culture_per_citizen
                - (tourism ? GetTotalTouristsFromMyCiv(game, *tourism) : total_tourists_from_my_civ))
            : 0;
    }
    if (capped < cost) {
        if (report) report(Simulation::Civics::Report::progress_changed, id);
        CheckGovernmentNotifications(report);
        return false;
    }

    SetCivic(game, id, true);
    progress_q8[id] = 0;
    if (report) {
        report(Simulation::Civics::Report::completed, id);
        report(Simulation::Civics::Report::completed_notification, id);
    }
    completed_this_turn = true;
    completed_civic = id;
    if (IsProgressingCivic(id)) {
        const auto next = std::find_if_not(queue.begin() + 1, queue.end(),
            [&](Simulation::Civics::CivicId queued) { return HasCivic(game, queued); });
        queue.erase(queue.begin(), next);
    }
    CheckGovernmentNotifications(report);
    return true;
}

// Linux XP2 RVA 0x2a72450
bool Culture::ChangeCulturalProgress(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id, Simulation::Civics::Int delta_q8,
    const Simulation::Civics::TourismWorld* tourism, const Simulation::Civics::Observer& report) {
    CheckStorage(game);
    if (!Simulation::Civics::Valid(progress_q8, id) || !game.HasCivic(id)
        || (HasCivic(game, id) && !game.definitions[id].IsRepeatable())) {
        overflow_q8 = Simulation::Civics::Wrap(Simulation::Civics::Wide{overflow_q8} + delta_q8);
        if (report) report(Simulation::Civics::Report::culture_changed, -1);
        return false;
    }
    const Simulation::Civics::Int next = Simulation::Civics::Wrap(Simulation::Civics::Wide{progress_q8[id]} + delta_q8);
    const Simulation::Civics::Int cost = Simulation::Civics::Q8(GetCultureCost(game, id));
    if (next > cost) {
        overflow_q8 = Simulation::Civics::Wrap(Simulation::Civics::Wide{next} - cost);
    }
    return SetCulturalProgress(game, id, next, tourism, report);
}

// Linux XP2 RVA 0x2a774c0
bool Culture::ChangeCurrentCulturalProgress(const GameCore::Game::Culture& game, Simulation::Civics::Int delta_q8) {
    return ChangeCulturalProgress(game, GetProgressingCivic(), delta_q8);
}

// Linux XP2 RVA 0x2a804e0
Simulation::Civics::Int Culture::GetCultureRateChange() const {
    return culture_rate_change_q8;
}

// Linux XP2 RVA 0x2a73ba0
void Culture::SetCultureRateChange(Simulation::Civics::Int value_q8, const Simulation::Civics::Observer& report) {
    if (culture_rate_change_q8 == value_q8) return;
    culture_rate_change_q8 = value_q8;
    if (report) report(Simulation::Civics::Report::culture_changed, -1);
}

// Linux XP2 RVA 0x2b35540
void Culture::ChangeCultureRateChange(Simulation::Civics::Int delta_q8, const Simulation::Civics::Observer& report) {
    SetCultureRateChange(Simulation::Civics::Wrap(Simulation::Civics::Wide{GetCultureRateChange()} + delta_q8), report);
}

// Linux XP2 RVA 0x2a736e0
Simulation::GameAttribute Culture::CalculateCultureYield(const Simulation::Civics::CultureInputs& input) const {
    Simulation::GameAttribute result;
    if (input.in_anarchy) return result;
    Simulation::Civics::Wide base = 0;
    if (input.cities.empty()) {
        for (auto value : input.cities_q8) base = Simulation::Civics::Wrap(base + value);
    } else {
        for (const auto* city : input.cities) {
            base = Simulation::Civics::Wrap(base + city->GetYield(city->rules.defs.types.culture));
        }
    }
    base += Simulation::Civics::Wide{input.beliefs_q8} + input.tokens_q8 + input.tributaries_q8;
    base += Simulation::Civics::Wide{Simulation::Civics::Q8(input.delegations)} + Simulation::Civics::Q8(input.embassies) + GetCultureRateChange();
    result.base.total_q8 = Simulation::Civics::Wrap(base);
    auto& modifier = result.modifier.total_q8;
    modifier = Simulation::Civics::Wrap(Simulation::Civics::Wide{input.tributaries_percent_q8} + input.great_people_percent_q8);
    const Simulation::Civics::Int before_alliances = result.Value();
    if (before_alliances != 0) {
        const Simulation::Civics::Int numerator = Simulation::Civics::Wrap(100LL * input.alliances_q8);
        modifier = Simulation::Civics::Wrap(Simulation::Civics::Wide{modifier} + Simulation::Civics::Wide{numerator} * 256 / before_alliances);
    }
    return result;
}

// Linux XP2 RVA 0x2a723d0
Simulation::Civics::Int Culture::GetCultureYield(const Simulation::Civics::CultureInputs& input) const {
    return CalculateCultureYield(input).Value();
}

// Linux XP2 RVA 0x27cb420
bool Culture::IsInAnarchy(const Simulation::Policies::PlayerPolicies& state) {
    return state.anarchy_end >= 0;
}

// Linux XP2 RVA 0x2a803f0
void Culture::EndAnarchy(Simulation::Policies::PlayerPolicies& state) {
    state.anarchy_end = -1;
}

// Linux XP2 RVA 0x2a734c0
void Culture::CheckGovernmentNotifications(const Simulation::Civics::Observer& report) const {
    if (report) {
        report(Simulation::Civics::Report::consider_government, -1);
        report(Simulation::Civics::Report::fill_civic_slot, -1);
    }
}

void Culture::CheckContext(const GameCore::Game::Culture& game, const Simulation::Civics::CultureTurn& input) const {
    CheckStorage(game);
    const auto* context = input.context;
    auto* state = input.policies;
    const auto* world = input.tourism;
    if ((context == nullptr) != (state == nullptr)
        || (context && (&context->player != this || &context->culture != &game))
        || (world && &world->owner.culture != this)) {
        throw std::invalid_argument("culture turn has mismatched player or policy context");
    }
}

// Linux XP2 RVA 0x2a71e10
void Culture::DoCulture(const GameCore::Game::Culture& game, const Simulation::Civics::CultureTurn& input) {
    CheckContext(game, input);
    const auto* context = input.context;
    auto* state = input.policies;
    const auto* world = input.tourism;
    const auto& report = input.report;
    const Simulation::Civics::Int turn = context ? context->turn : input.turn;
    if (world) SetLastTurnStaycationers(GetStaycationers());
    completed_civic = Simulation::Civics::no_civic;
    government_change_considered = false;
    if (state && IsInAnarchy(*state) && turn >= state->anarchy_end) {
        EndAnarchy(*state);
        if (report) report(Simulation::Civics::Report::anarchy_ended, -1);
        completed_this_turn = true;
        state->SetCurrentGovernment(*context, state->pending, input.policy_signal, report);
    }

    auto sources = input.yield;
    if (state) sources.in_anarchy = IsInAnarchy(*state);
    const Simulation::Civics::Int available = Simulation::Civics::Wrap(Simulation::Civics::Wide{GetCultureYield(sources)} + overflow_q8);
    overflow_q8 = 0;
    const auto current = GetProgressingCivic();
    if (current != Simulation::Civics::no_civic) {
        ChangeCulturalProgress(game, current, available, world, report);
    } else {
        completed_this_turn = true;
        overflow_q8 = available;
    }
    if (world) {
        RecordTourism(*world);
        ApplyTourism(game, *world);
        DistributeTourists(*world);
        CheckForDominance(*world, report);
        SetLastTurnTouristsTo(GetTouristsTo(*world));
    }

    if (!completed_this_turn && (context ? context->dark : input.dark)
        && input.era_start_turn == turn) completed_this_turn = true;
    if (!completed_this_turn && (context ? context->golden : input.golden)
        && input.era_start_turn == turn) completed_this_turn = true;
    if (state) state->ObsoletePolicies(*context, input.policy_signal, report);
    CheckGovernmentNotifications(report);
    if (report) {
        report(Simulation::Civics::Report::choose_civic, -1);
        report(Simulation::Civics::Report::culture_turn, -1);
    }
}

// Linux XP2 RVA 0x2a81400
void Culture::ChangeStaycationers(Simulation::Civics::Int delta) {
    staycationers = Simulation::Civics::Wrap(Simulation::Civics::Wide{staycationers} + delta);
}

// Linux XP2 RVA 0x2a81510
Simulation::Civics::Int Culture::GetLastTurnStaycationers() const {
    return last_turn_staycationers;
}

// Linux XP2 RVA 0x2a803d0
void Culture::SetLastTurnStaycationers(Simulation::Civics::Int value) {
    last_turn_staycationers = value;
}

// Linux XP2 RVA 0x2a81520
Simulation::Civics::Int Culture::GetLastTurnTouristsTo() const {
    return last_turn_tourists_to;
}

// Linux XP2 RVA 0x2a80410
void Culture::SetLastTurnTouristsTo(Simulation::Civics::Int value) {
    last_turn_tourists_to = value;
}

// Linux XP2 RVA 0x2a79410
Simulation::Civics::Int Culture::GetTourismModifier() const {
    return std::max(-100, tourism_modifier);
}

// Linux XP2 RVA 0x2a79430
void Culture::ChangeTourismModifier(Simulation::Civics::Int delta) {
    tourism_modifier = Simulation::Civics::Wrap(Simulation::Civics::Wide{tourism_modifier} + delta);
}

} // namespace GameCore::Player

namespace Simulation::Civics {

// Linux XP2 RVA 0x2a7d610
bool TourismLocation::MatchesPlot(Int index) const { return plot == index; }

// Linux XP2 RVA 0x2a7de10
bool TourismLocation::MatchesVisitorPlot(Int index) const { return plot == index; }

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2a79df0
Simulation::Civics::Int Culture::GetTouristsAt(Simulation::Civics::Int plot) const {
    for (const auto& location : locations)
        if (location.MatchesVisitorPlot(plot)) return location.visitors.value_or(0);
    return 0;
}

// Linux XP2 RVA 0x2428da0
void Culture::ChangeTourismNationalParksModifier(Simulation::Civics::Int change) {
    national_park_tourism_modifier_q8 = Simulation::Civics::Wrap(Simulation::Civics::Wide{national_park_tourism_modifier_q8} + Simulation::Civics::Q8(change));
}

// Linux XP2 RVA 0x2a79a80
Simulation::Civics::Int Culture::GetTourismNationalParksModifier() const {
    return national_park_tourism_modifier_q8 > 0
        ? Simulation::Civics::Wrap(Simulation::Civics::Wide{Simulation::Civics::Q8(100)} + national_park_tourism_modifier_q8) / 100 : Simulation::Civics::Q8(1);
}

// Linux XP2 RVA 0x2a79b40
bool Culture::IsEverAutoThemable(GameCore::BuildingTypes building, const Simulation::Tourism::Player& player) const {
    if (Simulation::Civics::Int(building) == -1) return false;
    const auto* row = GameCore::Definitions::GetBuildingDefinitions().Find(std::uint32_t(building));
    const auto minimum = row->IsIsWonder() ? GetAutoThemedWondersWithXSlots() : GetAutoThemedBuildingsWithXSlots();
    for (const auto& city : player.cities) {
        const auto count = city.buildings ? city.buildings->GetNumGreatWorkSlots(row->GetCollectionIndex()) : 0;
        if (count >= minimum) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a7bee0
bool Culture::HasGreatWork(Simulation::Civics::Int work, const Simulation::Tourism::Player& player, Simulation::WorkerCityID* city,
                                 Simulation::Civics::Int* building, Simulation::Civics::Int* slot) const {
    for (const auto& current : player.cities) {
        if (!current.buildings || !Simulation::Deals::IsInCity(*current.buildings, work)) continue;
        if (!city) return true;
        *city = current.record.key;
        if (!building) return true;
        for (const auto& row : current.buildings->GetGreatWorkBuildings()) {
            for (std::size_t i = 0; i < row.slots.size(); ++i) {
                if (row.slots[i].work != work) continue;
                *building = row.building;
                if (slot) *slot = Simulation::Civics::Int(i);
                return true;
            }
        }
        return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a79c70
void Culture::AddTourismAtPlot(Simulation::Civics::Int plot, Simulation::Civics::Int amount) {
    const Simulation::Civics::Int value = Simulation::Civics::WholePercent(amount, 100LL + GetTourismModifier());
    const auto found = std::ranges::find_if(locations, [=](const auto& location) {
        return location.MatchesPlot(plot);
    });
    if (found == locations.end()) {
        locations.push_back({plot, value});
    } else {
        found->tourism = Simulation::Civics::Wrap(Simulation::Civics::Wide{found->tourism} + value);
    }
}

// Linux XP2 RVA 0x2a725c0
void Culture::RecordTourism(const Simulation::Civics::TourismWorld& world) {
    for (const auto& city : world.cities) if (city.live) city.live->RecordTourism();
    if (world.parks) world.parks->RecordTourismFromParks(world.owner.id);
}

// Linux XP2 RVA 0x2a78be0
Simulation::Civics::Int Culture::ComputeTourismOn(const GameCore::Game::Culture& game, const Simulation::Civics::TourismWorld& world,
    const Simulation::Civics::Major& other) const {
    Simulation::Civics::Int total = 0;
    for (const auto& city : world.cities) {
        Simulation::Civics::Int religious = city.live ? city.live->GetReligiousTourism() : city.religious;
        if (religious > 0) {
            const Simulation::Civics::Int reduction = other.culture.GetReligiousTourismReduction();
            if (reduction > 0 && !IsAlwaysFullReligiousTourism()) {
                religious = Simulation::Civics::WholePercent(religious, 100LL - reduction);
            }
            if (world.religion_created != -1 && other.majority_religion != -1
                && world.religion_created != other.majority_religion) {
                religious = Simulation::Civics::WholePercent(religious, 100LL - game.different_religion_reduction);
            }
        }
        const Simulation::Civics::Int nonreligious = city.live ? city.live->GetNonreligiousTourism() : city.nonreligious;
        Simulation::Civics::Int amount = Simulation::Civics::Wrap(Simulation::Civics::Wide{religious} + nonreligious);
        if (amount <= 0) continue;
        const auto* culture = city.live ? &city.live->record.GetCulture() : nullptr;
        const Simulation::Civics::Int era = culture ? culture->GetMinEraEnhancedTourism() : city.min_era;
        if (Simulation::Civics::Valid(game.eras, era) && Simulation::Civics::Valid(game.eras, other.era)
            && game.eras[other.era].chronology >= game.eras[era].chronology) {
            const Simulation::Civics::Int rate = culture ? culture->GetEnhancedTourismModifier() : city.enhanced_percent;
            amount = Simulation::Civics::WholePercent(amount, 100LL + rate);
        }
        total = Simulation::Civics::Wrap(Simulation::Civics::Wide{total} + Simulation::Civics::Q8(amount));
    }
    if (total > 0) {
        Simulation::Civics::Wide modifier = 0;
        if (other.trade_route) modifier += Simulation::Civics::Wide{game.trade_route_bonus} + GetExtraTradeRouteTourismModifier();
        if (other.open_borders_from) modifier += game.open_borders_bonus;
        const auto& owner = world.owner;
        if (owner.government != -1 && other.government != -1 && owner.government != other.government) {
            const Simulation::Civics::Int combined = Simulation::Civics::Wrap(Simulation::Civics::Wide{owner.intolerance} + other.intolerance);
            modifier += Simulation::Civics::Wide{combined} * game.conflicting_government_multiplier;
        }
        modifier += std::max(0, world.monopoly_bonus.value_or(0));
        const Simulation::Civics::Int change = std::max(-100, Simulation::Civics::Wrap(modifier - other.culture.GetOverallTourismReduction()));
        // The Q8 product is narrowed before the division by 100.
        total = Simulation::Civics::Wrap((Simulation::Civics::Wide{total} * Simulation::Civics::Q8(Simulation::Civics::Wrap(100LL + change))) >> 8) / 100;
    }
    return Simulation::Civics::Wrap(Simulation::Civics::Wide{total} + alliance_tourism_q8);
}

// Linux XP2 RVA 0x2a79450
Simulation::Civics::Int Culture::GetTourismOn(Simulation::Civics::Int player) const {
    return player >= 0 && player < 22 ? tourism_on_q8[player] : 0;
}

// Linux XP2 RVA 0x2a790d0
void Culture::ChangeTourismOn(Simulation::Civics::Int player, Simulation::Civics::Int delta_q8) {
    if (player >= 0 && player < 22) {
        tourism_on_q8[player] = Simulation::Civics::Wrap(Simulation::Civics::Wide{tourism_on_q8[player]} + delta_q8);
    }
}

// Linux XP2 RVA 0x27cb520
Simulation::Civics::Int Culture::GetTouristsFrom(Simulation::Civics::Int player) const {
    return tourists_from.at(player);
}

// Linux XP2 RVA 0x2a79960
Simulation::Civics::Int Culture::GetTheoreticalTouristsFrom(const GameCore::Game::Culture& game, const Simulation::Civics::TourismWorld& world,
    const Simulation::Civics::Major& origin) const {
    Simulation::Civics::Int total = 0;
    if (world.ever_alive_majors <= 0 || game.tourism_to_move_citizen < 0) return 0;
    for (const auto& destination : world.alive_majors) {
        if (destination.id == origin.id || !origin.met.test(destination.id)) continue;
        if (game.tourism_to_move_citizen == 0) {
            throw std::invalid_argument("zero tourism divisor");
        }
        const Simulation::Civics::Int tourism = destination.culture.GetTourismOn(origin.id) >> 8;
        total = Simulation::Civics::Wrap(Simulation::Civics::Wide{total} + tourism / game.tourism_to_move_citizen / world.ever_alive_majors);
    }
    return total;
}

// Linux XP2 RVA 0x2a791b0
Simulation::Civics::Int Culture::ComputeTouristsFrom(const GameCore::Game::Culture& game, const Simulation::Civics::TourismWorld& world,
    const Simulation::Civics::Major& origin) const {
    if (game.culture_per_citizen <= 0 || game.tourism_to_move_citizen <= 0
        || world.ever_alive_majors <= 0) return 0;
    const Simulation::Civics::Int citizens = (origin.culture.GetLifetimeCulture() >> 8) / game.culture_per_citizen;
    const Simulation::Civics::Int demand = GetTheoreticalTouristsFrom(game, world, origin);
    const Simulation::Civics::Int count = (GetTourismOn(origin.id) >> 8) / game.tourism_to_move_citizen
        / world.ever_alive_majors;
    return citizens < demand ? Simulation::Civics::Wrap(Simulation::Civics::Wide{count} * citizens) / std::max(1, demand) : count;
}

// Linux XP2 RVA 0x2a77240
Simulation::Civics::Int Culture::GetTotalTouristsFromMyCiv(const GameCore::Game::Culture& game, const Simulation::Civics::TourismWorld& world) const {
    Simulation::Civics::Int total = 0;
    for (const auto& destination : world.alive_majors) {
        if (destination.id != world.owner.id && world.owner.met.test(destination.id)) {
            total = Simulation::Civics::Wrap(Simulation::Civics::Wide{total} + destination.culture.ComputeTouristsFrom(game, world, world.owner));
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a79140
void Culture::RecomputeTourismOn(const GameCore::Game::Culture& game, const Simulation::Civics::TourismWorld& world,
    const Simulation::Civics::Major& other) {
    const Simulation::Civics::Int next = ComputeTouristsFrom(game, world, other);
    const Simulation::Civics::Int previous = GetTouristsFrom(other.id);
    tourists_from.at(other.id) = next;
    other.culture.ChangeStaycationers(Simulation::Civics::Wrap(Simulation::Civics::Wide{previous} - next));
}

// Linux XP2 RVA 0x2a726a0
void Culture::ApplyTourism(const GameCore::Game::Culture& game, const Simulation::Civics::TourismWorld& world) {
    for (const auto& other : world.alive_majors) {
        if (!world.owner.met.test(other.id)) continue;
        alliance_tourism_q8 = world.alliances_q8;
        ChangeTourismOn(other.id, ComputeTourismOn(game, world, other));
        RecomputeTourismOn(game, world, other);
    }
}

} // namespace GameCore::Player

namespace Simulation::Civics {

// Linux XP2 RVA 0x2a7dae0
bool TourismLocation::HigherTourism(const TourismLocation& first, const TourismLocation& second) {
    return first.tourism > second.tourism;
}

// The order of tied plots affects which plots receive the remaining tourists.
// Linux XP2 RVA 0x2a7d620
void TourismLocation::Sort(std::span<TourismLocation> plots) {
    Simulation::Detail::SortTourismEntries(plots, HigherTourism);
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2a727f0
void Culture::DistributeTourists(const Simulation::Civics::TourismWorld& world) {
    Simulation::Civics::Int total = 0;
    for (auto& location : locations) {
        location.visitors.reset();
        location.visitor_player = -1;
        location.other_visitors.clear();
        total = Simulation::Civics::Wrap(Simulation::Civics::Wide{total} + location.tourism);
    }
    Simulation::Civics::Int tourists = 0;
    for (const auto& other : world.alive_majors) {
        if (other.id != world.owner.id) tourists = Simulation::Civics::Wrap(Simulation::Civics::Wide{tourists} + GetTouristsFrom(other.id));
    }
    if (total <= 0 || tourists <= 0) return;
    Simulation::Civics::TourismLocation::Sort(locations);
    Simulation::Civics::Int left = tourists;
    for (auto& location : locations) {
        const Simulation::Civics::Int share = Simulation::Civics::Wrap(Simulation::Civics::Wide{location.tourism} * tourists + total / 2) / total;
        location.visitors = std::clamp(share, 1, left);
        left -= *location.visitors;
        if (left == 0) return;
    }
    *locations.front().visitors += left;
}

// Linux XP2 RVA 0x2a73080
Simulation::Civics::Int Culture::GetTouristsTo(const Simulation::Civics::TourismWorld& world) const {
    Simulation::Civics::Int total = 0;
    for (const auto& other : world.alive_majors) {
        if (other.id != world.owner.id && world.owner.met.test(other.id)) {
            total = Simulation::Civics::Wrap(Simulation::Civics::Wide{total} + GetTouristsFrom(other.id));
        }
    }
    return total;
}

// Linux XP2 RVA 0x20de340
bool Culture::IsDominantOver(Simulation::Civics::Int player) const {
    return dominant_over.at(player);
}

// Linux XP2 RVA 0x2a814e0
void Culture::SetDominantOver(Simulation::Civics::Int player, bool value) {
    dominant_over.at(player) = value;
}

// Linux XP2 RVA 0x27cb540
Simulation::Civics::Int Culture::GetTurnsUntilDominant(Simulation::Civics::Int player) const {
    return turns_until_dominant.at(player);
}

// Linux XP2 RVA 0x2a814b0
void Culture::SetTurnsUntilDominant(Simulation::Civics::Int player, Simulation::Civics::Int turns) {
    turns_until_dominant.at(player) = turns;
}

// Linux XP2 RVA 0x2a792e0
Simulation::Civics::Int Culture::ComputeTurnsUntilDominant(const Simulation::Civics::TourismWorld& world, const Simulation::Civics::Major& other) const {
    const Simulation::Civics::Int previous = other.culture.GetLastTurnStaycationers();
    const Simulation::Civics::Int current = other.culture.GetStaycationers();
    const Simulation::Civics::Int last = GetLastTurnTouristsTo();
    const Simulation::Civics::Int tourists = GetTouristsTo(world);
    const Simulation::Civics::Int rate = Simulation::Civics::Wrap(Simulation::Civics::Wide{previous} - current + tourists - last);
    if (last <= 0 || rate <= 0) return -1;
    return Simulation::Civics::Wrap(1LL + Simulation::Civics::Wrap(Simulation::Civics::Wide{current} + 1 - tourists) / rate);
}

// Linux XP2 RVA 0x2a79360
Simulation::Civics::Int Culture::GetTurnsUntilVictory(const Simulation::Civics::TourismWorld& world) const {
    Simulation::Civics::Int result = -1;
    for (const auto& other : world.alive_majors) {
        if (other.team == world.owner.team) continue;
        const Simulation::Civics::Int turns = GetTurnsUntilDominant(other.id);
        if (turns == -1) return -1;
        result = std::max(result, turns);
    }
    return result;
}

// Linux XP2 RVA 0x2a72a70
void Culture::CheckForDominance(const Simulation::Civics::TourismWorld& world, const Simulation::Civics::Observer& report) {
    const Simulation::Civics::Int tourists = GetTouristsTo(world);
    for (const auto& other : world.alive_majors) {
        const Simulation::Civics::Int id = other.id;
        if (other.team == world.owner.team || !world.owner.met.test(id)) {
            SetDominantOver(id, false);
            SetTurnsUntilDominant(id, -1);
            continue;
        }
        const Simulation::Civics::Int domestic = other.culture.GetStaycationers();
        if (tourists > domestic) {
            SetTurnsUntilDominant(id, 0);
            if (IsDominantOver(id)) continue;
            SetDominantOver(id, true);
            if (report) {
                report(Simulation::Civics::Report::my_dominant_culture, id);
                report(Simulation::Civics::Report::other_dominant_culture, id);
            }
        } else if (tourists < domestic) {
            SetDominantOver(id, false);
            SetTurnsUntilDominant(id, std::max(-1, ComputeTurnsUntilDominant(world, other)));
        }
        // Equality preserves both stored fields.
    }
    if (!world.game_present || world.winning_team || !world.culture_victory_enabled) return;
    const Simulation::Civics::Int turns = GetTurnsUntilVictory(world);
    if (turns < 0 || turns > 10 || !report) return;
    report(Simulation::Civics::Report::my_victory_soon, -1);
    for (const auto& other : world.alive_majors) {
        if (world.owner.met.test(other.id)) report(Simulation::Civics::Report::other_victory_soon, other.id);
    }
}

// Linux XP2 RVA 0x2a71e10 (partial, resolved civic phase)
void Culture::DoCulture(const GameCore::Game::Culture& game, Simulation::Civics::Int yield_q8,
    bool anarchy_ended, bool dark_or_golden_age_started) {
    CheckStorage(game);
    completed_civic = Simulation::Civics::no_civic;
    government_change_considered = false;
    if (anarchy_ended) {
        completed_this_turn = true;
    }
    const Simulation::Civics::Int available = Simulation::Civics::Wrap(Simulation::Civics::Wide{yield_q8} + overflow_q8);
    overflow_q8 = 0;
    if (GetProgressingCivic() == Simulation::Civics::no_civic) {
        completed_this_turn = true;
        overflow_q8 = available;
    } else {
        ChangeCurrentCulturalProgress(game, available);
    }
    if (dark_or_golden_age_started) {
        completed_this_turn = true;
    }
}

// Linux XP2 RVA 0x2a736c0
void Culture::DoEndTurn() {
    completed_this_turn = false;
}

// Linux XP2 RVA 0x2a794e0
void Culture::OnPlayerCivicCulturevated(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id,
    Simulation::Civics::PlayerKind source, Simulation::Civics::PlayerKind recipient, std::span<const Culture> alive_majors,
    const Simulation::Initialization::Initializer* live) {
    if (source != Simulation::Civics::PlayerKind::Major || HasCivic(game, id) || recipient != Simulation::Civics::PlayerKind::Other) {
        return;
    }
    const auto count = live ? live->GetAliveMajors().size() : alive_majors.size();
    const auto needed = std::max<std::size_t>(1, (count + 1) / 2);
    const auto known = live
        ? std::ranges::count_if(live->GetAliveMajors(), [&](Simulation::Civics::Int major) {
              const auto* state = live->players.at(major).GetCulture();
              return state && state->HasCivic(game, id);
          })
        : std::ranges::count_if(alive_majors,
              [&](const Culture& player) { return player.HasCivic(game, id); });
    if (static_cast<std::size_t>(known) >= needed) {
        SetCulturalProgress(game, id, Simulation::Civics::Q8(GetCultureCost(game, id) - 1));
    }
}

// Linux XP2 RVA 0x2a77600
bool Culture::CanTriggerBoost(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id,
    const GameCore::Game::Techs& techs, const Techs& player_techs,
    Simulation::Civics::Int unique_districts_available) const {
    if (!Simulation::Civics::Valid(game.definitions, id) || !game.HasCivic(id)) {
        return false;
    }
    const auto boost = std::ranges::find(game.boosts, id, &Simulation::Civics::Boost::civic);
    if (boost == game.boosts.end()) {
        return false;
    }
    return CanTriggerThisBoost(game, *boost, techs, player_techs, unique_districts_available);
}

// Linux XP2 RVA 0x2842910
bool Culture::CanTriggerThisBoost(const GameCore::Game::Culture& game, const Simulation::Civics::Boost& boost,
    const GameCore::Game::Techs& techs, const Techs& player_techs,
    Simulation::Civics::Int unique_districts_available) const {
    const auto known = [&](Simulation::Research::TechId tech) { return player_techs.HasTech(techs, tech); };
    for (const auto& requirement : boost.requirements) {
        if ((requirement.tech != Simulation::Research::no_tech && !known(requirement.tech))
            || (requirement.civic != Simulation::Civics::no_civic && !HasCivic(game, requirement.civic))) {
            return false;
        }
    }
    if (boost.boosting_tech != Simulation::Research::no_tech) {
        return !known(boost.boosting_tech)
            && std::ranges::all_of(techs.GetTechPrerequisites(boost.boosting_tech), known);
    }
    if (boost.boost_kind != 33) return true;
    if (const auto* districts = parent ? GetPlayer().GetDistricts() : nullptr) {
        const Simulation::Score::Player stats{.zoning = districts};
        return stats.GetNumUniqueDistrictsAvailable(true) >= boost.num_items;
    }
    return unique_districts_available >= boost.num_items;
}

// Linux XP2 RVA 0x2a76770
void Culture::TriggerBoost(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id, Simulation::Civics::Int source) {
    CheckStorage(game);
    if (!Simulation::Civics::Valid(boost_triggered, id) || !game.HasCivic(id) || HasBoostBeenTriggered(game, id)
        || HasCivic(game, id)) {
        return;
    }

    boost_triggered[id] = true;
    const Simulation::Civics::Int before = GetCulturalProgress(game, id);
    const auto boost = std::ranges::find(game.boosts, id, &Simulation::Civics::Boost::civic);
    if (boost == game.boosts.end()) {
        return;
    }
    if (effects && effects->boost) {
        effects->boost(Simulation::Civics::BoostReport::triggered, id, before >> 8, source);
        effects->boost(Simulation::Civics::BoostReport::notification, id, before >> 8, source);
    }
    if (effects && effects->game_present && effects->dispatch) {
        effects->dispatch(Simulation::Civics::CivicStep::game_boosted, id);
    }
    const Simulation::Civics::Int cost = Simulation::Civics::Q8(GetCultureCost(game, id));
    if (cost <= 0) {
        return;
    }
    // Convert the whole nominal award back to a truncated Q8 ratio first.
    const Simulation::Civics::Int ratio = Simulation::Civics::Wrap(Simulation::Civics::Wide{Simulation::Civics::Q8(game.GetBoostValue(*boost))} * 256 / cost);
    const Simulation::Civics::Int percent = Simulation::Civics::Wrap(Simulation::Civics::Wide{ratio} * 100 + Simulation::Civics::Q8(GetModifiedBoost()));
    const Simulation::Civics::Int award = Simulation::Civics::Q8(Simulation::Civics::Scale(cost, percent) >> 8);
    const Simulation::Civics::Int remaining = Simulation::Civics::Wrap(Simulation::Civics::Wide{cost} - before);
    if (effects) {
        ChangeCulturalProgress(game, id, std::min(remaining, award), effects->tourism, effects->report);
    } else {
        ChangeCulturalProgress(game, id, std::min(remaining, award));
    }
}

// Linux XP2 RVA 0x2a776e0
void Culture::ReverseBoost(const GameCore::Game::Culture& game, Simulation::Civics::CivicId id) {
    CheckStorage(game);
    if (!Simulation::Civics::Valid(boost_triggered, id)) {
        throw std::invalid_argument("reversing an inspiration requires a valid civic index");
    }
    boost_triggered[id] = false;
    SetCulturalProgress(game, id, 0);
}

Simulation::Civics::Detail::Pool Culture::BoostCandidates(const GameCore::Game::Culture& game, Simulation::Civics::Int first, Simulation::Civics::Int last) const {
    CheckStorage(game);
    Simulation::Civics::Detail::Pool pool;
    if (!Simulation::Civics::Valid(game.eras, first) || !Simulation::Civics::Valid(game.eras, last)) return pool;
    for (const auto& era : game.eras) {
        if (era.chronology < game.eras[first].chronology
            || era.chronology > game.eras[last].chronology) continue;
        for (const auto id : era.civics) {
            if (game.HasBoost(id) && game.HasCivic(id) && !HasCivic(game, id)
                && !HasBoostBeenTriggered(game, id)) pool.push_back({id, 1});
        }
    }
    return pool;
}

// Linux XP2 RVA 0x2a77740
void Culture::GrantRandomBoostsByEra(const GameCore::Game::Culture& game, Simulation::Civics::Int count,
    Simulation::Civics::Int first, Simulation::Civics::Int last, GameCore::Random& gameplay) {
    auto pool = BoostCandidates(game, first, last);
    for (Simulation::Civics::Int n = 0; n < count && !pool.empty(); ++n) {
        TriggerBoost(game, Simulation::Civics::Detail::RemoveAtRandom(pool, gameplay), 2);
    }
}

// Linux XP2 RVA 0x2a779e0
void Culture::GrantRandomBoostGoodyHut(const GameCore::Game::Culture& game, Simulation::Civics::Int count, GameCore::Random& gameplay,
    Simulation::Civics::Int source) {
    Simulation::Civics::Int earliest = -1;
    for (const auto id : game.iteration) {
        if (!Simulation::Civics::Valid(game.definitions, id) || !game.definitions[id].present
            || HasCivic(game, id) || HasBoostBeenTriggered(game, id)) continue;
        const auto& definition = game.definitions[id];
        const auto era = definition.GetEraReference();
        const auto& refs = definition.GetBoostCollectionRef();
        // The first pass counts even null references. The pool requires a live one.
        if (Simulation::Civics::Valid(game.eras, era)
            && (earliest == -1 || game.eras[era].chronology < game.eras[earliest].chronology)
            && (refs ? !refs->empty() : game.HasBoost(id))) {
            earliest = era;
        }
    }
    auto pool = BoostCandidates(game, earliest, earliest);
    for (Simulation::Civics::Int n = 0; n < count && !pool.empty(); ++n) {
        const auto id = Simulation::Civics::Detail::RemoveAtRandom(pool, gameplay);
        if (!HasBoostBeenTriggered(game, id)) TriggerBoost(game, id, source);
    }
}

// Linux XP2 RVA 0x2a77cc0
void Culture::GrantRandomCivics(const GameCore::Game::Culture& game, Simulation::Civics::Int count, GameCore::Random& gameplay,
    const Simulation::Civics::CultureTurn& input) {
    CheckContext(game, input);
    Simulation::Civics::Detail::Pool pool;
    for (const auto id : game.iteration) {
        if (Simulation::Civics::Valid(game.definitions, id) && game.definitions[id].present
            && !HasCivic(game, id) && CanProgress(game, id)) pool.push_back({id, 1});
    }
    for (Simulation::Civics::Int n = 0; n < count && !pool.empty(); ++n) {
        const auto id = Simulation::Civics::Detail::RemoveAtRandom(pool, gameplay);
        if (!HasCivic(game, id)) {
            SetCulturalProgress(game, id, Simulation::Civics::Q8(GetCultureCost(game, id)), input.tourism, input.report);
        }
    }
    if (input.policies) input.policies->ObsoletePolicies(*input.context, input.policy_signal, input.report);
}

// Linux XP2 RVA 0x2a77e50
void Culture::SetNumFreeCivicBoostOnNewEra(const GameCore::Game::Culture& game, Simulation::Civics::Int change,
    bool immediate, Simulation::Civics::Int player_era, GameCore::Random& gameplay) {
    CheckStorage(game);
    free_boosts_on_new_era = Simulation::Civics::Wrap(Simulation::Civics::Wide{free_boosts_on_new_era} + change);
    if (immediate && change > 0 && player_era != -1) {
        GrantRandomBoostsByEra(game, change, player_era, player_era, gameplay);
    }
}

} // namespace GameCore::Player

namespace GameCore::Definition {

// XP2 pending 0x20363d0
const GameCore::Definition::GovernmentReferenceCollection & Civic::GetGovernmentCollection() const {
    /* XP2 assembly
    0x20363d0: lea    rax,[rdi+0xc8]
    0x20363d7: ret
    */
    ::xp2::unimplemented(0x20363d0);
}

// XP2 pending 0x2036490
const GameCore::Definition::PolicyReferenceCollection & Civic::GetPolicyCollection() const {
    /* XP2 assembly
    0x2036490: lea    rax,[rdi+0x128]
    0x2036497: ret
    */
    ::xp2::unimplemented(0x2036490);
}

// XP2 pending 0x21d55d0
const GameCore::Definition::UnitReferenceCollection & Civic::GetUnitCollection() const {
    /* XP2 assembly
    0x21d55d0: lea    rax,[rdi+0x170]
    0x21d55d7: ret
    */
    ::xp2::unimplemented(0x21d55d0);
}

// XP2 pending 0x21d5620
const GameCore::Definition::BuildingReferenceCollection & Civic::GetBuildingCollectionReference() const {
    /* XP2 assembly
    0x21d5620: lea    rax,[rdi+0x90]
    0x21d5627: ret
    */
    ::xp2::unimplemented(0x21d5620);
}

// XP2 pending 0x21d5630
const GameCore::Definition::DistrictReferenceCollection & Civic::GetDistrictCollectionReference() const {
    /* XP2 assembly
    0x21d5630: lea    rax,[rdi+0xa8]
    0x21d5637: ret
    */
    ::xp2::unimplemented(0x21d5630);
}

// Linux XP2 RVA 0x21e3a50
const char* Civic::GetName() const { return name.c_str(); }

// XP2 pending 0x22799e0
// XP2 pending 0x2279ac0
void Civic::Destruct() {
    /* XP2 assembly
    0x22799e0: push   rbx
    0x22799e1: mov    rbx,rdi
    0x22799e4: mov    rax,QWORD PTR [rip+0x18a3ec5]        # 3b1d8b0 <vtable for GameCore::Definition::Civic+0xf9908>
    0x22799eb: add    rax,0x10
    0x22799ef: mov    QWORD PTR [rbx],rax
    0x22799f2: lea    rdi,[rbx+0x170]
    0x22799f9: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x22799fe: lea    rdi,[rbx+0x158]
    0x2279a05: call   1f92f00 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::StartingCivic>::~DefinitionReferenceCollection()@plt>
    0x2279a0a: lea    rdi,[rbx+0x140]
    0x2279a11: call   1e48040 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::CivicPrereq>::~DefinitionReferenceCollection()@plt>
    0x2279a16: lea    rdi,[rbx+0x128]
    0x2279a1d: call   1e3b950 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Policy>::~DefinitionReferenceCollection()@plt>
    0x2279a22: lea    rdi,[rbx+0x110]
    0x2279a29: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2279a2e: lea    rdi,[rbx+0xf8]
    0x2279a35: call   1fa8850 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Unit>::~DefinitionReferenceCollection()@plt>
    0x2279a3a: lea    rdi,[rbx+0xe0]
    0x2279a41: call   1e83130 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Improvement_Tourism>::~DefinitionReferenceCollection()@plt>
    0x2279a46: lea    rdi,[rbx+0xc8]
    0x2279a4d: call   1ea6d70 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Government>::~DefinitionReferenceCollection()@plt>
    0x2279a52: lea    rdi,[rbx+0xa8]
    0x2279a59: call   1f87b20 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::District>::~DefinitionReferenceCollection()@plt>
    0x2279a5e: lea    rdi,[rbx+0x90]
    0x2279a65: call   1e0d0b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Building>::~DefinitionReferenceCollection()@plt>
    0x2279a6a: lea    rdi,[rbx+0x78]
    0x2279a6e: call   1f41690 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Boost>::~DefinitionReferenceCollection()@plt>
    0x2279a73: lea    rdi,[rbx+0x60]
    0x2279a77: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279a7c: lea    rdi,[rbx+0x50]
    0x2279a80: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279a85: lea    rdi,[rbx+0x40]
    0x2279a89: call   1effb90 <GameCore::Optional<String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> >::~Optional()@plt>
    0x2279a8e: lea    rdi,[rbx+0x38]
    0x2279a92: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279a97: lea    rdi,[rbx+0x30]
    0x2279a9b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279aa0: lea    rdi,[rbx+0x28]
    0x2279aa4: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2279aa9: mov    rdi,rbx
    0x2279aac: pop    rbx
    0x2279aad: jmp    1e50d80 <GameCore::Definition::IProperties::~IProperties()@plt>
    */
    /* XP2 assembly
    0x2279ac0: push   rbx
    0x2279ac1: mov    rbx,rdi
    0x2279ac4: call   1f49910 <GameCore::Definition::Civic::~Civic()@plt>
    0x2279ac9: mov    rdi,rbx
    0x2279acc: pop    rbx
    0x2279acd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x22799e0);
}

// Linux XP2 RVA 0x22880e0
void Civic::SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference) {
    buildings = GameCore::Definition::reference_indices(buildingCollectionReference);
}

// Linux XP2 RVA 0x2288370
void Civic::SetDistrictCollectionReference(GameCore::Definition::DistrictReferenceCollection && districtCollectionReference) {
    districts = GameCore::Definition::reference_indices(districtCollectionReference);
}

// Linux XP2 RVA 0x2288720
void Civic::SetGovernmentCollection(GameCore::Definition::GovernmentReferenceCollection && governmentCollection) {
    governments = GameCore::Definition::reference_indices(governmentCollection);
}

// Linux XP2 RVA 0x2288aa0
void Civic::SetImprovementTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection) {
    improvement_tourism = GameCore::Definition::reference_indices(improvementTourismCollection);
}

// Linux XP2 RVA 0x2288b60
void Civic::SetMandatoryObsoleteCivicCollection(GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteCivicCollection) {
    mandatory_obsolete_units = GameCore::Definition::reference_indices(mandatoryObsoleteCivicCollection);
}

// Linux XP2 RVA 0x2288b90
void Civic::SetObsoleteCivicCollection(GameCore::Definition::UnitReferenceCollection && obsoleteCivicCollection) {
    obsolete_units = GameCore::Definition::reference_indices(obsoleteCivicCollection);
}

// Linux XP2 RVA 0x2288e20
void Civic::SetPolicyCollection(GameCore::Definition::PolicyReferenceCollection && policyCollection) {
    policies = GameCore::Definition::reference_indices(policyCollection);
}

// Linux XP2 RVA 0x2289520
void Civic::SetStartingCivicCollection(GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection) {
    starting_civics = GameCore::Definition::reference_indices(startingCivicCollection);
}

// Linux XP2 RVA 0x22895e0
void Civic::SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection) {
    units = GameCore::Definition::reference_indices(unitCollection);
}

// Linux XP2 RVA 0x231b270
void Civic::ResolveProperties(Database::IDatabaseQuery1* query) {
    GameCore::Definition::ResolveViewProperties(definition_properties, query, GetTypeName());
}

} // namespace GameCore::Definition

namespace GameCore::Game {

// XP2 pending 0x29773f0
void CivicNode::Construct() {
    /* XP2 assembly
    0x29773f0: push   rbx
    0x29773f1: mov    rbx,rdi
    0x29773f4: mov    DWORD PTR [rbx],0xffffffff
    0x29773fa: mov    BYTE PTR [rbx+0x4],0x1
    0x29773fe: lea    rdi,[rbx+0x8]
    0x2977402: mov    esi,0xffffffff
    0x2977407: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x297740c: add    rbx,0x10
    0x2977410: mov    rdi,rbx
    0x2977413: pop    rbx
    0x2977414: jmp    1f3afd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector()@plt>
    */
    ::xp2::unimplemented(0x29773f0);
}

// XP2 pending 0x2977420
void CivicNode::Construct(GameCore::CivicTypes eType, bool bActive, GameCore::FixedPoint xCost) {
    /* XP2 assembly
    0x2977420: push   rbx
    0x2977421: mov    rbx,rdi
    0x2977424: mov    DWORD PTR [rbx],esi
    0x2977426: mov    BYTE PTR [rbx+0x4],dl
    0x2977429: lea    rdi,[rbx+0x8]
    0x297742d: mov    rsi,rcx
    0x2977430: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2977435: add    rbx,0x10
    0x2977439: mov    rdi,rbx
    0x297743c: pop    rbx
    0x297743d: jmp    1f3afd0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector()@plt>
    */
    ::xp2::unimplemented(0x2977420);
}

// XP2 pending 0x2977500
AutoVariableString CivicNode::toString() const {
    /* XP2 assembly
    0x2977500: push   rbp
    0x2977501: push   r15
    0x2977503: push   r14
    0x2977505: push   rbx
    0x2977506: push   rax
    0x2977507: mov    rbx,rsi
    0x297750a: mov    r14,rdi
    0x297750d: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2977512: mov    esi,0x200
    0x2977517: mov    rdi,r14
    0x297751a: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x297751f: mov    r15d,DWORD PTR [rbx]
    0x2977522: movzx  ebp,BYTE PTR [rbx+0x4]
    0x2977526: lea    rdi,[rbx+0x8]
    0x297752a: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x297752f: cvtss2sd xmm0,xmm0
    0x2977533: lea    rsi,[rip+0x5bfda7]        # 2f372e1 <typeinfo name for GameCore::Game::Culture+0x61>
    0x297753a: mov    al,0x1
    0x297753c: mov    rdi,r14
    0x297753f: mov    edx,r15d
    0x2977542: mov    ecx,ebp
    0x2977544: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2977549: lea    rsi,[rip+0x5bfdbc]        # 2f3730c <typeinfo name for GameCore::Game::Culture+0x8c>
    0x2977550: mov    rdi,r14
    0x2977553: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2977558: add    rbx,0x10
    0x297755c: mov    rdi,r14
    0x297755f: mov    rsi,rbx
    0x2977562: call   1e8df30 <AutoVariableString& AutoVariable::toStringVec<eastl::vector<GameCore::CivicTypes, eastl::allocator> >(AutoVariableString&, eastl::vector<GameCore::CivicTypes, eastl::allocator> const&)@plt>
    0x2977567: mov    rax,r14
    0x297756a: add    rsp,0x8
    0x297756e: pop    rbx
    0x297756f: pop    r14
    0x2977571: pop    r15
    0x2977573: pop    rbp
    0x2977574: ret
    0x2977575: mov    rbx,rax
    0x2977578: mov    rdi,r14
    0x297757b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2977580: mov    rdi,rbx
    0x2977583: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2977500);
}

// XP2 pending 0x297ae50
void CivicNode::Destruct() {
    /* XP2 assembly
    0x297ae50: add    rdi,0x10
    0x297ae54: jmp    1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    */
    ::xp2::unimplemented(0x297ae50);
}

// XP2 pending 0x297b730
GameCore::Game::CivicNode & CivicNode::Assign(const GameCore::Game::CivicNode &) {
    /* XP2 assembly
    0x297b730: push   r14
    0x297b732: push   rbx
    0x297b733: push   rax
    0x297b734: mov    rbx,rsi
    0x297b737: mov    r14,rdi
    0x297b73a: mov    al,BYTE PTR [rbx+0x4]
    0x297b73d: mov    BYTE PTR [r14+0x4],al
    0x297b741: mov    eax,DWORD PTR [rbx]
    0x297b743: mov    DWORD PTR [r14],eax
    0x297b746: lea    rdi,[r14+0x8]
    0x297b74a: lea    rsi,[rbx+0x8]
    0x297b74e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x297b753: lea    rdi,[r14+0x10]
    0x297b757: add    rbx,0x10
    0x297b75b: mov    rsi,rbx
    0x297b75e: call   1f31f80 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CivicTypes, eastl::allocator> const&)@plt>
    0x297b763: mov    rax,r14
    0x297b766: add    rsp,0x8
    0x297b76a: pop    rbx
    0x297b76b: pop    r14
    0x297b76d: ret
    */
    ::xp2::unimplemented(0x297b730);
}

// XP2 pending 0x297b860
void CivicNode::Construct(const GameCore::Game::CivicNode &) {
    /* XP2 assembly
    0x297b860: push   r14
    0x297b862: push   rbx
    0x297b863: push   rax
    0x297b864: mov    r14,rsi
    0x297b867: mov    rbx,rdi
    0x297b86a: mov    al,BYTE PTR [r14+0x4]
    0x297b86e: mov    BYTE PTR [rbx+0x4],al
    0x297b871: mov    eax,DWORD PTR [r14]
    0x297b874: mov    DWORD PTR [rbx],eax
    0x297b876: lea    rdi,[rbx+0x8]
    0x297b87a: lea    rsi,[r14+0x8]
    0x297b87e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x297b883: add    rbx,0x10
    0x297b887: add    r14,0x10
    0x297b88b: mov    rdi,rbx
    0x297b88e: mov    rsi,r14
    0x297b891: add    rsp,0x8
    0x297b895: pop    rbx
    0x297b896: pop    r14
    0x297b898: jmp    1e3a570 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector(eastl::vector<GameCore::CivicTypes, eastl::allocator> const&)@plt>
    */
    ::xp2::unimplemented(0x297b860);
}

// XP2 pending 0x297bb80
void CivicNode::Construct(GameCore::Game::CivicNode &&) {
    /* XP2 assembly
    0x297bb80: push   r14
    0x297bb82: push   rbx
    0x297bb83: push   rax
    0x297bb84: mov    r14,rsi
    0x297bb87: mov    rbx,rdi
    0x297bb8a: mov    al,BYTE PTR [r14+0x4]
    0x297bb8e: mov    BYTE PTR [rbx+0x4],al
    0x297bb91: mov    eax,DWORD PTR [r14]
    0x297bb94: mov    DWORD PTR [rbx],eax
    0x297bb96: lea    rdi,[rbx+0x8]
    0x297bb9a: lea    rsi,[r14+0x8]
    0x297bb9e: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x297bba3: add    rbx,0x10
    0x297bba7: add    r14,0x10
    0x297bbab: mov    rdi,rbx
    0x297bbae: mov    rsi,r14
    0x297bbb1: add    rsp,0x8
    0x297bbb5: pop    rbx
    0x297bbb6: pop    r14
    0x297bbb8: jmp    1f490b0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::vector(eastl::vector<GameCore::CivicTypes, eastl::allocator>&&)@plt>
    */
    ::xp2::unimplemented(0x297bb80);
}

// XP2 pending 0x297bcf0
GameCore::Game::CivicNode & CivicNode::Assign(GameCore::Game::CivicNode &&) {
    /* XP2 assembly
    0x297bcf0: push   r14
    0x297bcf2: push   rbx
    0x297bcf3: push   rax
    0x297bcf4: mov    rbx,rsi
    0x297bcf7: mov    r14,rdi
    0x297bcfa: mov    al,BYTE PTR [rbx+0x4]
    0x297bcfd: mov    BYTE PTR [r14+0x4],al
    0x297bd01: mov    eax,DWORD PTR [rbx]
    0x297bd03: mov    DWORD PTR [r14],eax
    0x297bd06: lea    rdi,[r14+0x8]
    0x297bd0a: lea    rsi,[rbx+0x8]
    0x297bd0e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x297bd13: lea    rdi,[r14+0x10]
    0x297bd17: add    rbx,0x10
    0x297bd1b: mov    rsi,rbx
    0x297bd1e: call   1f40740 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::operator=(eastl::vector<GameCore::CivicTypes, eastl::allocator>&&)@plt>
    0x297bd23: mov    rax,r14
    0x297bd26: add    rsp,0x8
    0x297bd2a: pop    rbx
    0x297bd2b: pop    r14
    0x297bd2d: ret
    */
    ::xp2::unimplemented(0x297bcf0);
}

// XP2 pending 0x21dffe0
eastl::vector<GameCore::CivicTypes>::const_iterator Culture::begin() const {
    /* XP2 assembly
    0x21dffe0: add    rdi,0xf0
    0x21dffe7: jmp    1e6c440 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::begin() const@plt>
    */
    ::xp2::unimplemented(0x21dffe0);
}

// XP2 pending 0x21dfff0
eastl::vector<GameCore::CivicTypes>::const_iterator Culture::end() const {
    /* XP2 assembly
    0x21dfff0: add    rdi,0xf0
    0x21dfff7: jmp    1f493c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::end() const@plt>
    */
    ::xp2::unimplemented(0x21dfff0);
}

// XP2 pending 0x27467b0
const GameCore::Game::CivicList & Culture::GetActiveCivics() const {
    /* XP2 assembly
    0x27467b0: lea    rax,[rdi+0xf0]
    0x27467b7: ret
    */
    ::xp2::unimplemented(0x27467b0);
}

// XP2 pending 0x2977380
GameCore::Game::Culture * Culture::CreateComponent() {
    /* XP2 assembly
    0x2977380: push   rbp
    0x2977381: push   r14
    0x2977383: push   rbx
    0x2977384: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2977389: mov    ebp,eax
    0x297738b: lea    rdx,[rip+0x5bff07]        # 2f37299 <typeinfo name for GameCore::Game::Culture+0x19>
    0x2977392: mov    edi,0x160
    0x2977397: mov    ecx,0xa4
    0x297739c: mov    r8d,0x33
    0x29773a2: xor    r9d,r9d
    0x29773a5: mov    esi,ebp
    0x29773a7: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x29773ac: mov    rbx,rax
    0x29773af: mov    rdi,rbx
    0x29773b2: call   1f93580 <GameCore::Game::Culture::Culture()@plt>
    0x29773b7: mov    rax,rbx
    0x29773ba: pop    rbx
    0x29773bb: pop    r14
    0x29773bd: pop    rbp
    0x29773be: ret
    0x29773bf: mov    r14,rax
    0x29773c2: lea    rdx,[rip+0x5bfed0]        # 2f37299 <typeinfo name for GameCore::Game::Culture+0x19>
    0x29773c9: mov    ecx,0xa4
    0x29773ce: mov    r8d,0x33
    0x29773d4: xor    r9d,r9d
    0x29773d7: mov    rdi,rbx
    0x29773da: mov    esi,ebp
    0x29773dc: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x29773e1: mov    rdi,r14
    0x29773e4: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2977380);
}

// XP2 pending 0x2977850
// XP2 pending 0x29778b0
void Culture::Destruct() {
    /* XP2 assembly
    0x2977850: push   rbx
    0x2977851: mov    rbx,rdi
    0x2977854: mov    rax,QWORD PTR [rip+0x118ec05]        # 3b06460 <vtable for GameCore::Game::Culture+0x3da40>
    0x297785b: add    rax,0x10
    0x297785f: mov    QWORD PTR [rbx],rax
    0x2977862: lea    rdi,[rbx+0x140]
    0x2977869: call   1f954c0 <eastl::vector<GameCore::CivicTypes, eastl::allocator>::~vector()@plt>
    0x297786e: lea    rdi,[rbx+0x110]
    0x2977875: call   1fa3280 <FAutoVariable<eastl::vector<GameCore::Game::GreatWork, eastl::allocator>, GameCore::Game::Culture>::~FAutoVariable()@plt>
    0x297787a: lea    rdi,[rbx+0xe0]
    0x2977881: call   1ee1600 <FAutoVariable<eastl::vector<GameCore::CivicTypes, eastl::allocator>, GameCore::Game::Culture>::~FAutoVariable()@plt>
    0x2977886: lea    rdi,[rbx+0xb0]
    0x297788d: call   1efd1e0 <FAutoVariable<eastl::vector<GameCore::Game::CivicNode, eastl::allocator>, GameCore::Game::Culture>::~FAutoVariable()@plt>
    0x2977892: lea    rdi,[rbx+0x18]
    0x2977896: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x297789b: mov    rdi,rbx
    0x297789e: pop    rbx
    0x297789f: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x29778b0: push   rbx
    0x29778b1: mov    rbx,rdi
    0x29778b4: call   1e8fab0 <GameCore::Game::Culture::~Culture()@plt>
    0x29778b9: mov    rdi,rbx
    0x29778bc: pop    rbx
    0x29778bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x2977850);
}

} // namespace GameCore::Game

namespace GameCore::Player {

// XP2 pending 0x2a71590
void Culture::Destruct() {
    /* XP2 assembly
    0x2a71590: push   rbx
    0x2a71591: mov    rbx,rdi
    0x2a71594: lea    rdi,[rbx+0x8a8]
    0x2a7159b: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a715a0: lea    rdi,[rbx+0x890]
    0x2a715a7: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a715ac: lea    rdi,[rbx+0x878]
    0x2a715b3: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a715b8: lea    rdi,[rbx+0x860]
    0x2a715bf: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a715c4: lea    rdi,[rbx+0x848]
    0x2a715cb: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a715d0: lea    rdi,[rbx+0x830]
    0x2a715d7: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a715dc: lea    rdi,[rbx+0x818]
    0x2a715e3: call   1e70390 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a715e8: lea    rdi,[rbx+0x800]
    0x2a715ef: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a715f4: lea    rdi,[rbx+0x7e8]
    0x2a715fb: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71600: lea    rdi,[rbx+0x7d0]
    0x2a71607: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7160c: lea    rdi,[rbx+0x7a0]
    0x2a71613: call   1eeb7d0 <FAutoVariable<eastl::vector<GameCore::Player::BuildingFavor, eastl::allocator>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71618: lea    rdi,[rbx+0x770]
    0x2a7161f: call   1efdd90 <FAutoVariable<eastl::vector<GameCore::Player::PolicyFavor, eastl::allocator>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71624: lea    rdi,[rbx+0x740]
    0x2a7162b: call   1e05470 <FAutoVariable<eastl::vector<GameCore::Player::GreatWorkObjectTourismModifier, eastl::allocator>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71630: lea    rdi,[rbx+0x728]
    0x2a71637: call   1e70390 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7163c: lea    rdi,[rbx+0x6f8]
    0x2a71643: call   1f70da0 <FAutoVariable<eastl::vector<GameCore::Player::FeatureUnlock, eastl::allocator>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71648: lea    rdi,[rbx+0x6e0]
    0x2a7164f: call   1f81960 <FAutoVariable<bool, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71654: lea    rdi,[rbx+0x6b0]
    0x2a7165b: call   1e85330 <FAutoVariable<eastl::vector<GameCore::Player::TourismIntoFavor, eastl::allocator>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71660: lea    rdi,[rbx+0x680]
    0x2a71667: call   1f34630 <FAutoVariable<eastl::vector<GameCore::Player::CultureBombTrigger, eastl::allocator>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7166c: lea    rdi,[rbx+0x650]
    0x2a71673: call   1e21760 <FAutoVariable<eastl::vector<GameCore::Player::TourismLocation, eastl::allocator>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71678: lea    rdi,[rbx+0x638]
    0x2a7167f: call   1f6bb90 <FAutoVariable<GameCore::BuildingTypes, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71684: lea    rdi,[rbx+0x620]
    0x2a7168b: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71690: lea    rdi,[rbx+0x5f0]
    0x2a71697: call   1f9a270 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7169c: lea    rdi,[rbx+0x5d8]
    0x2a716a3: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a716a8: lea    rdi,[rbx+0x5c0]
    0x2a716af: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a716b4: lea    rdi,[rbx+0x5a8]
    0x2a716bb: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a716c0: lea    rdi,[rbx+0x590]
    0x2a716c7: call   1e70390 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a716cc: lea    rdi,[rbx+0x578]
    0x2a716d3: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a716d8: lea    rdi,[rbx+0x560]
    0x2a716df: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a716e4: lea    rdi,[rbx+0x548]
    0x2a716eb: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a716f0: lea    rdi,[rbx+0x530]
    0x2a716f7: call   1e70390 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a716fc: lea    rdi,[rbx+0x518]
    0x2a71703: call   1e70390 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71708: lea    rdi,[rbx+0x500]
    0x2a7170f: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71714: lea    rdi,[rbx+0x4d8]
    0x2a7171b: call   1e37220 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71720: lea    rdi,[rbx+0x4b0]
    0x2a71727: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7172c: lea    rdi,[rbx+0x488]
    0x2a71733: call   1f4b8c0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71738: lea    rdi,[rbx+0x470]
    0x2a7173f: call   1fb81e0 <FAutoVariable<GameCore::CivicTypes, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71744: lea    rdi,[rbx+0x458]
    0x2a7174b: call   1f81960 <FAutoVariable<bool, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71750: lea    rdi,[rbx+0x440]
    0x2a71757: call   1e70390 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7175c: lea    rdi,[rbx+0x428]
    0x2a71763: call   1e70390 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71768: lea    rdi,[rbx+0x3e0]
    0x2a7176f: call   1f19080 <FAutoVariable<GameCore::Utilities::Queue<GameCore::CivicTypes, 4>, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71774: lea    rdi,[rbx+0x3c8]
    0x2a7177b: call   1f88510 <FAutoVariable<unsigned int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71780: lea    rdi,[rbx+0x3a0]
    0x2a71787: call   1f4b8c0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7178c: lea    rdi,[rbx+0x378]
    0x2a71793: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71798: lea    rdi,[rbx+0x350]
    0x2a7179f: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a717a4: lea    rdi,[rbx+0x328]
    0x2a717ab: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a717b0: lea    rdi,[rbx+0x300]
    0x2a717b7: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a717bc: lea    rdi,[rbx+0x2d8]
    0x2a717c3: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a717c8: lea    rdi,[rbx+0x2b0]
    0x2a717cf: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a717d4: lea    rdi,[rbx+0x288]
    0x2a717db: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a717e0: lea    rdi,[rbx+0x260]
    0x2a717e7: call   1e38100 <FAutoVariable<Types::Vector<GameCore::Player::GovernmentTypeSlotModifier, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a717ec: lea    rdi,[rbx+0x238]
    0x2a717f3: call   1ed2930 <FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlotReplacement, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a717f8: lea    rdi,[rbx+0x210]
    0x2a717ff: call   1f1aa30 <FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71804: lea    rdi,[rbx+0x1e8]
    0x2a7180b: call   1f1aa30 <FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71810: lea    rdi,[rbx+0x1c0]
    0x2a71817: call   1f1aa30 <FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7181c: lea    rdi,[rbx+0x198]
    0x2a71823: call   1f1aa30 <FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71828: lea    rdi,[rbx+0x170]
    0x2a7182f: call   1f06150 <FAutoVariable<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71834: lea    rdi,[rbx+0x148]
    0x2a7183b: call   1e37220 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71840: lea    rdi,[rbx+0x120]
    0x2a71847: call   1f95a20 <FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7184c: lea    rdi,[rbx+0x100]
    0x2a71853: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71858: lea    rdi,[rbx+0xe8]
    0x2a7185f: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71864: lea    rdi,[rbx+0xd0]
    0x2a7186b: call   1eb05d0 <FAutoVariable<GameCore::GovernmentTypes, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71870: lea    rdi,[rbx+0xb8]
    0x2a71877: call   1eb05d0 <FAutoVariable<GameCore::GovernmentTypes, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a7187c: lea    rdi,[rbx+0xa0]
    0x2a71883: call   1ea94e0 <FAutoVariable<int, GameCore::Player::Culture>::~FAutoVariable()@plt>
    0x2a71888: lea    rdi,[rbx+0x98]
    0x2a7188f: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2a71894: mov    rdi,rbx
    0x2a71897: pop    rbx
    0x2a71898: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    ::xp2::unimplemented(0x2a71590);
}

// XP2 pending 0x2a718a0
GameCore::Player::Culture & Culture::Assign(const GameCore::Player::Culture & rhs) {
    /* XP2 assembly
    0x2a718a0: push   r14
    0x2a718a2: push   rbx
    0x2a718a3: push   rax
    0x2a718a4: mov    rbx,rsi
    0x2a718a7: mov    r14,rdi
    0x2a718aa: lea    rdi,[r14+0xb8]
    0x2a718b1: lea    rsi,[rbx+0xc8]
    0x2a718b8: call   1f4e5f0 <void CopyAssignment<GameCore::GovernmentTypes, FAutoVariable<GameCore::GovernmentTypes, GameCore::Player::Culture> >(FAutoVariable<GameCore::GovernmentTypes, GameCore::Player::Culture>&, GameCore::GovernmentTypes const&)@plt>
    0x2a718bd: lea    rdi,[r14+0xd0]
    0x2a718c4: lea    rsi,[rbx+0xe0]
    0x2a718cb: call   1f4e5f0 <void CopyAssignment<GameCore::GovernmentTypes, FAutoVariable<GameCore::GovernmentTypes, GameCore::Player::Culture> >(FAutoVariable<GameCore::GovernmentTypes, GameCore::Player::Culture>&, GameCore::GovernmentTypes const&)@plt>
    0x2a718d0: lea    rdi,[r14+0xe8]
    0x2a718d7: lea    rsi,[rbx+0xf8]
    0x2a718de: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a718e3: lea    rdi,[r14+0x100]
    0x2a718ea: lea    rsi,[rbx+0x110]
    0x2a718f1: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a718f6: mov    al,BYTE PTR [rbx+0x118]
    0x2a718fc: mov    BYTE PTR [r14+0x118],al
    0x2a71903: lea    rdi,[r14+0x120]
    0x2a7190a: lea    rsi,[rbx+0x130]
    0x2a71911: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71916: lea    rdi,[r14+0x148]
    0x2a7191d: lea    rsi,[rbx+0x158]
    0x2a71924: call   1e1e050 <void CopyAssignment<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71929: lea    rdi,[r14+0x170]
    0x2a71930: lea    rsi,[rbx+0x180]
    0x2a71937: call   1f7cb40 <void CopyAssignment<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<GameCore::GovernmentTypes, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a7193c: lea    rdi,[r14+0x198]
    0x2a71943: lea    rsi,[rbx+0x1a8]
    0x2a7194a: call   1e6f770 <void CopyAssignment<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a7194f: lea    rdi,[r14+0x1c0]
    0x2a71956: lea    rsi,[rbx+0x1d0]
    0x2a7195d: call   1e6f770 <void CopyAssignment<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71962: lea    rdi,[r14+0x1e8]
    0x2a71969: lea    rsi,[rbx+0x1f8]
    0x2a71970: call   1e6f770 <void CopyAssignment<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71975: lea    rdi,[r14+0x210]
    0x2a7197c: lea    rsi,[rbx+0x220]
    0x2a71983: call   1e6f770 <void CopyAssignment<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<GameCore::Player::GovernmentSlot, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71988: lea    rdi,[r14+0x238]
    0x2a7198f: lea    rsi,[rbx+0x248]
    0x2a71996: call   1e5ed80 <void CopyAssignment<Types::Vector<GameCore::Player::GovernmentSlotReplacement, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlotReplacement, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<GameCore::Player::GovernmentSlotReplacement, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<GameCore::Player::GovernmentSlotReplacement, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a7199b: lea    rdi,[r14+0x260]
    0x2a719a2: lea    rsi,[rbx+0x270]
    0x2a719a9: call   1e08000 <void CopyAssignment<Types::Vector<GameCore::Player::GovernmentTypeSlotModifier, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<GameCore::Player::GovernmentTypeSlotModifier, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<GameCore::Player::GovernmentTypeSlotModifier, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<GameCore::Player::GovernmentTypeSlotModifier, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a719ae: lea    rdi,[r14+0x288]
    0x2a719b5: lea    rsi,[rbx+0x298]
    0x2a719bc: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a719c1: lea    rdi,[r14+0x2b0]
    0x2a719c8: lea    rsi,[rbx+0x2c0]
    0x2a719cf: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a719d4: lea    rdi,[r14+0x2d8]
    0x2a719db: lea    rsi,[rbx+0x2e8]
    0x2a719e2: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a719e7: lea    rdi,[r14+0x300]
    0x2a719ee: lea    rsi,[rbx+0x310]
    0x2a719f5: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a719fa: lea    rdi,[r14+0x328]
    0x2a71a01: lea    rsi,[rbx+0x338]
    0x2a71a08: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71a0d: lea    rdi,[r14+0x350]
    0x2a71a14: lea    rsi,[rbx+0x360]
    0x2a71a1b: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71a20: lea    rdi,[r14+0x378]
    0x2a71a27: lea    rsi,[rbx+0x388]
    0x2a71a2e: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71a33: lea    rdi,[r14+0x3a0]
    0x2a71a3a: lea    rsi,[rbx+0x3b0]
    0x2a71a41: call   1ebe9d0 <void CopyAssignment<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71a46: lea    rdi,[r14+0x3c8]
    0x2a71a4d: lea    rsi,[rbx+0x3d8]
    0x2a71a54: call   1e37e10 <void CopyAssignment<unsigned int, FAutoVariable<unsigned int, GameCore::Player::Culture> >(FAutoVariable<unsigned int, GameCore::Player::Culture>&, unsigned int const&)@plt>
    0x2a71a59: lea    rdi,[r14+0x3e0]
    0x2a71a60: lea    rsi,[rbx+0x3f0]
    0x2a71a67: call   1e47e40 <void CopyAssignment<GameCore::Utilities::Queue<GameCore::CivicTypes, 4>, FAutoVariable<GameCore::Utilities::Queue<GameCore::CivicTypes, 4>, GameCore::Player::Culture> >(FAutoVariable<GameCore::Utilities::Queue<GameCore::CivicTypes, 4>, GameCore::Player::Culture>&, GameCore::Utilities::Queue<GameCore::CivicTypes, 4> const&)@plt>
    0x2a71a6c: lea    rdi,[r14+0x428]
    0x2a71a73: lea    rsi,[rbx+0x438]
    0x2a71a7a: call   1f54300 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture> >(FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>&, FixedPointT<8u> const&)@plt>
    0x2a71a7f: lea    rdi,[r14+0x440]
    0x2a71a86: lea    rsi,[rbx+0x450]
    0x2a71a8d: call   1f54300 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture> >(FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>&, FixedPointT<8u> const&)@plt>
    0x2a71a92: lea    rdi,[r14+0x458]
    0x2a71a99: lea    rsi,[rbx+0x468]
    0x2a71aa0: call   1f5bf50 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::Player::Culture> >(FAutoVariable<bool, GameCore::Player::Culture>&, bool const&)@plt>
    0x2a71aa5: lea    rdi,[r14+0x470]
    0x2a71aac: lea    rsi,[rbx+0x480]
    0x2a71ab3: call   1e5cb00 <void CopyAssignment<GameCore::CivicTypes, FAutoVariable<GameCore::CivicTypes, GameCore::Player::Culture> >(FAutoVariable<GameCore::CivicTypes, GameCore::Player::Culture>&, GameCore::CivicTypes const&)@plt>
    0x2a71ab8: lea    rdi,[r14+0x488]
    0x2a71abf: lea    rsi,[rbx+0x498]
    0x2a71ac6: call   1ebe9d0 <void CopyAssignment<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71acb: lea    rdi,[r14+0x4b0]
    0x2a71ad2: lea    rsi,[rbx+0x4c0]
    0x2a71ad9: call   1f1c100 <void CopyAssignment<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<bool, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71ade: lea    rdi,[r14+0x4d8]
    0x2a71ae5: lea    rsi,[rbx+0x4e8]
    0x2a71aec: call   1e1e050 <void CopyAssignment<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture> >(FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Culture>&, Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> > const&)@plt>
    0x2a71af1: lea    rdi,[r14+0x500]
    0x2a71af8: lea    rsi,[rbx+0x510]
    0x2a71aff: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71b04: lea    rdi,[r14+0x518]
    0x2a71b0b: lea    rsi,[rbx+0x528]
    0x2a71b12: call   1f54300 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture> >(FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>&, FixedPointT<8u> const&)@plt>
    0x2a71b17: lea    rdi,[r14+0x530]
    0x2a71b1e: lea    rsi,[rbx+0x540]
    0x2a71b25: call   1f54300 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture> >(FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>&, FixedPointT<8u> const&)@plt>
    0x2a71b2a: lea    rdi,[r14+0x548]
    0x2a71b31: lea    rsi,[rbx+0x558]
    0x2a71b38: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71b3d: lea    rdi,[r14+0x560]
    0x2a71b44: lea    rsi,[rbx+0x570]
    0x2a71b4b: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71b50: lea    rdi,[r14+0x578]
    0x2a71b57: lea    rsi,[rbx+0x588]
    0x2a71b5e: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71b63: lea    rdi,[r14+0x590]
    0x2a71b6a: lea    rsi,[rbx+0x5a0]
    0x2a71b71: call   1f54300 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture> >(FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>&, FixedPointT<8u> const&)@plt>
    0x2a71b76: lea    rdi,[r14+0x5a8]
    0x2a71b7d: lea    rsi,[rbx+0x5b8]
    0x2a71b84: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71b89: lea    rdi,[r14+0x5c0]
    0x2a71b90: lea    rsi,[rbx+0x5d0]
    0x2a71b97: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71b9c: lea    rdi,[r14+0x5d8]
    0x2a71ba3: lea    rsi,[rbx+0x5e8]
    0x2a71baa: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71baf: lea    rdi,[r14+0x5f0]
    0x2a71bb6: lea    rsi,[rbx+0x600]
    0x2a71bbd: call   1e28880 <void CopyAssignment<eastl::vector<int, eastl::allocator>, FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Culture> >(FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Culture>&, eastl::vector<int, eastl::allocator> const&)@plt>
    0x2a71bc2: lea    rdi,[r14+0x620]
    0x2a71bc9: lea    rsi,[rbx+0x630]
    0x2a71bd0: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71bd5: lea    rdi,[r14+0x638]
    0x2a71bdc: lea    rsi,[rbx+0x648]
    0x2a71be3: call   1ede360 <void CopyAssignment<GameCore::BuildingTypes, FAutoVariable<GameCore::BuildingTypes, GameCore::Player::Culture> >(FAutoVariable<GameCore::BuildingTypes, GameCore::Player::Culture>&, GameCore::BuildingTypes const&)@plt>
    0x2a71be8: lea    rdi,[r14+0x650]
    0x2a71bef: lea    rsi,[rbx+0x660]
    0x2a71bf6: call   1e67bf0 <void CopyAssignment<eastl::vector<GameCore::Player::TourismLocation, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Player::TourismLocation, eastl::allocator>, GameCore::Player::Culture> >(FAutoVariable<eastl::vector<GameCore::Player::TourismLocation, eastl::allocator>, GameCore::Player::Culture>&, eastl::vector<GameCore::Player::TourismLocation, eastl::allocator> const&)@plt>
    0x2a71bfb: lea    rdi,[r14+0x680]
    0x2a71c02: lea    rsi,[rbx+0x690]
    0x2a71c09: call   1f2df70 <void CopyAssignment<eastl::vector<GameCore::Player::CultureBombTrigger, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Player::CultureBombTrigger, eastl::allocator>, GameCore::Player::Culture> >(FAutoVariable<eastl::vector<GameCore::Player::CultureBombTrigger, eastl::allocator>, GameCore::Player::Culture>&, eastl::vector<GameCore::Player::CultureBombTrigger, eastl::allocator> const&)@plt>
    0x2a71c0e: lea    rdi,[r14+0x6b0]
    0x2a71c15: lea    rsi,[rbx+0x6c0]
    0x2a71c1c: call   1f95b70 <void CopyAssignment<eastl::vector<GameCore::Player::TourismIntoFavor, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Player::TourismIntoFavor, eastl::allocator>, GameCore::Player::Culture> >(FAutoVariable<eastl::vector<GameCore::Player::TourismIntoFavor, eastl::allocator>, GameCore::Player::Culture>&, eastl::vector<GameCore::Player::TourismIntoFavor, eastl::allocator> const&)@plt>
    0x2a71c21: lea    rdi,[r14+0x6e0]
    0x2a71c28: lea    rsi,[rbx+0x6f0]
    0x2a71c2f: call   1f5bf50 <void CopyAssignment<bool, FAutoVariable<bool, GameCore::Player::Culture> >(FAutoVariable<bool, GameCore::Player::Culture>&, bool const&)@plt>
    0x2a71c34: lea    rdi,[r14+0x6f8]
    0x2a71c3b: lea    rsi,[rbx+0x708]
    0x2a71c42: call   1ea3ba0 <void CopyAssignment<eastl::vector<GameCore::Player::FeatureUnlock, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Player::FeatureUnlock, eastl::allocator>, GameCore::Player::Culture> >(FAutoVariable<eastl::vector<GameCore::Player::FeatureUnlock, eastl::allocator>, GameCore::Player::Culture>&, eastl::vector<GameCore::Player::FeatureUnlock, eastl::allocator> const&)@plt>
    0x2a71c47: lea    rdi,[r14+0x728]
    0x2a71c4e: lea    rsi,[rbx+0x738]
    0x2a71c55: call   1f54300 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture> >(FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>&, FixedPointT<8u> const&)@plt>
    0x2a71c5a: lea    rdi,[r14+0x740]
    0x2a71c61: lea    rsi,[rbx+0x750]
    0x2a71c68: call   1ef0dc0 <void CopyAssignment<eastl::vector<GameCore::Player::GreatWorkObjectTourismModifier, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Player::GreatWorkObjectTourismModifier, eastl::allocator>, GameCore::Player::Culture> >(FAutoVariable<eastl::vector<GameCore::Player::GreatWorkObjectTourismModifier, eastl::allocator>, GameCore::Player::Culture>&, eastl::vector<GameCore::Player::GreatWorkObjectTourismModifier, eastl::allocator> const&)@plt>
    0x2a71c6d: lea    rdi,[r14+0x770]
    0x2a71c74: lea    rsi,[rbx+0x780]
    0x2a71c7b: call   1f0fd00 <void CopyAssignment<eastl::vector<GameCore::Player::PolicyFavor, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Player::PolicyFavor, eastl::allocator>, GameCore::Player::Culture> >(FAutoVariable<eastl::vector<GameCore::Player::PolicyFavor, eastl::allocator>, GameCore::Player::Culture>&, eastl::vector<GameCore::Player::PolicyFavor, eastl::allocator> const&)@plt>
    0x2a71c80: lea    rdi,[r14+0x7a0]
    0x2a71c87: lea    rsi,[rbx+0x7b0]
    0x2a71c8e: call   1ec8b90 <void CopyAssignment<eastl::vector<GameCore::Player::BuildingFavor, eastl::allocator>, FAutoVariable<eastl::vector<GameCore::Player::BuildingFavor, eastl::allocator>, GameCore::Player::Culture> >(FAutoVariable<eastl::vector<GameCore::Player::BuildingFavor, eastl::allocator>, GameCore::Player::Culture>&, eastl::vector<GameCore::Player::BuildingFavor, eastl::allocator> const&)@plt>
    0x2a71c93: lea    rdi,[r14+0x7d0]
    0x2a71c9a: lea    rsi,[rbx+0x7e0]
    0x2a71ca1: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71ca6: lea    rdi,[r14+0x7e8]
    0x2a71cad: lea    rsi,[rbx+0x7f8]
    0x2a71cb4: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71cb9: lea    rdi,[r14+0x800]
    0x2a71cc0: lea    rsi,[rbx+0x810]
    0x2a71cc7: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71ccc: lea    rdi,[r14+0x818]
    0x2a71cd3: lea    rsi,[rbx+0x828]
    0x2a71cda: call   1f54300 <void CopyAssignment<FixedPointT<8u>, FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture> >(FAutoVariable<FixedPointT<8u>, GameCore::Player::Culture>&, FixedPointT<8u> const&)@plt>
    0x2a71cdf: lea    rdi,[r14+0x830]
    0x2a71ce6: lea    rsi,[rbx+0x840]
    0x2a71ced: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71cf2: lea    rdi,[r14+0x848]
    0x2a71cf9: lea    rsi,[rbx+0x858]
    0x2a71d00: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71d05: lea    rdi,[r14+0x860]
    0x2a71d0c: lea    rsi,[rbx+0x870]
    0x2a71d13: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71d18: lea    rdi,[r14+0x878]
    0x2a71d1f: lea    rsi,[rbx+0x888]
    0x2a71d26: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71d2b: lea    rdi,[r14+0x890]
    0x2a71d32: lea    rsi,[rbx+0x8a0]
    0x2a71d39: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71d3e: lea    rdi,[r14+0x8a8]
    0x2a71d45: add    rbx,0x8b8
    0x2a71d4c: mov    rsi,rbx
    0x2a71d4f: call   1f25b90 <void CopyAssignment<int, FAutoVariable<int, GameCore::Player::Culture> >(FAutoVariable<int, GameCore::Player::Culture>&, int const&)@plt>
    0x2a71d54: mov    rax,r14
    0x2a71d57: add    rsp,0x8
    0x2a71d5b: pop    rbx
    0x2a71d5c: pop    r14
    0x2a71d5e: ret
    */
    ::xp2::unimplemented(0x2a718a0);
}

// Linux XP2 RVA 0x2a75ba0
bool Culture::DoesLockExist(GameCore::PolicyTypes) const {
    return true;
}

// Linux XP2 RVA 0x2a75bb0
bool Culture::DoesLockExist(GameCore::GovernmentTypes) const {
    return true;
}

// XP2 pending 0x2a76420
const char * Culture::GetTypeName(GameCore::PolicyTypes ePolicy) {
    /* XP2 assembly
    0x2a76420: push   rbx
    0x2a76421: mov    ebx,esi
    0x2a76423: cmp    ebx,0xffffffff
    0x2a76426: je     2a76445
    0x2a76428: call   1e958b0 <GameCore::Definitions::GetPolicyDefinitions()@plt>
    0x2a7642d: mov    rdi,rax
    0x2a76430: mov    esi,ebx
    0x2a76432: call   1e36410 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Policy>::At(unsigned int) const@plt>
    0x2a76437: test   rax,rax
    0x2a7643a: je     2a76445
    0x2a7643c: mov    rdi,rax
    0x2a7643f: pop    rbx
    0x2a76440: jmp    1fa6dc0 <GameCore::Definition::Policy::GetName() const@plt>
    0x2a76445: lea    rax,[rip+0x4e227b]        # 2f586c7 <Serialization::CurrentVersion+0x76b>
    0x2a7644c: pop    rbx
    0x2a7644d: ret
    */
    ::xp2::unimplemented(0x2a76420);
}

// XP2 pending 0x2a76450
const char * Culture::GetTypeName(GameCore::GovernmentTypes eGovernment) {
    /* XP2 assembly
    0x2a76450: push   rbx
    0x2a76451: mov    ebx,esi
    0x2a76453: cmp    ebx,0xffffffff
    0x2a76456: je     2a76475
    0x2a76458: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2a7645d: mov    rdi,rax
    0x2a76460: mov    esi,ebx
    0x2a76462: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2a76467: test   rax,rax
    0x2a7646a: je     2a76475
    0x2a7646c: mov    rdi,rax
    0x2a7646f: pop    rbx
    0x2a76470: jmp    1e59f20 <GameCore::Definition::Government::GetName() const@plt>
    0x2a76475: lea    rax,[rip+0x4e225f]        # 2f586db <Serialization::CurrentVersion+0x77f>
    0x2a7647c: pop    rbx
    0x2a7647d: ret
    */
    ::xp2::unimplemented(0x2a76450);
}

// XP2 pending 0x2a76480
const char * Culture::GetTypeName(GameCore::CivicTypes eCivic) {
    /* XP2 assembly
    0x2a76480: push   rbx
    0x2a76481: mov    ebx,esi
    0x2a76483: cmp    ebx,0xffffffff
    0x2a76486: je     2a764a5
    0x2a76488: call   1f22c90 <GameCore::Definitions::GetCivicDefinitions()@plt>
    0x2a7648d: mov    rdi,rax
    0x2a76490: mov    esi,ebx
    0x2a76492: call   1ec2e70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>::At(unsigned int) const@plt>
    0x2a76497: test   rax,rax
    0x2a7649a: je     2a764a5
    0x2a7649c: mov    rdi,rax
    0x2a7649f: pop    rbx
    0x2a764a0: jmp    1e33710 <GameCore::Definition::Civic::GetName() const@plt>
    0x2a764a5: lea    rax,[rip+0x4e2247]        # 2f586f3 <Serialization::CurrentVersion+0x797>
    0x2a764ac: pop    rbx
    0x2a764ad: ret
    */
    ::xp2::unimplemented(0x2a76480);
}

} // namespace GameCore::Player

namespace Simulation::Civics {

// Linux XP2 RVA 0x2a7d5b0
static bool BuildingCivicMatches(const GameCore::Definition::Civic& civic, std::uint32_t hash) {
    return civic.GetTypeHash() == hash;
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2a78050
bool Culture::HasCivicsFor(GameCore::BuildingTypes type) const {
    const auto& civics = GameCore::Definitions::GetCivicDefinitions();
    const auto* row = GameCore::Definitions::GetBuildingDefinitions().At(static_cast<unsigned>(type));
    if (!row) return false;
    if (!row->GetPrereqCivic()) return true;
    const auto hash = GameCore::Utilities::MakeHash(row->GetPrereqCivic());
    for (const auto& civic : civics) {
        if (Simulation::Civics::BuildingCivicMatches(*civic, hash)) {
            const auto& game = GameCore::Context::Globals::GetContext()->stream.game;
            return HasCivic(*GameCore::Game::Culture::Get(*game.components), Simulation::Civics::CivicId(civic->GetCollectionIndex()));
        }
    }
    return true;
}

} // namespace GameCore::Player

namespace Simulation::Civics {

// Linux XP2 RVA 0x2a7d5f0
static bool DistrictCivicMatches(const GameCore::Definition::Civic& civic, std::uint32_t hash) {
    return civic.GetTypeHash() == hash;
}

}

namespace GameCore::Player {

// Linux XP2 RVA 0x2a78250
bool Culture::HasCivicsFor(GameCore::DistrictTypes type) const {
    const auto& civics = GameCore::Definitions::GetCivicDefinitions();
    const auto* row = GameCore::Definitions::GetDistrictDefinitions().At(static_cast<unsigned>(type));
    if (!row) return false;
    if (!row->GetPrereqCivic()) return true;
    const auto hash = GameCore::Utilities::MakeHash(row->GetPrereqCivic());
    for (const auto& civic : civics) {
        if (Simulation::Civics::DistrictCivicMatches(*civic, hash)) {
            const auto& game = GameCore::Context::Globals::GetContext()->stream.game;
            return HasCivic(*GameCore::Game::Culture::Get(*game.components), Simulation::Civics::CivicId(civic->GetCollectionIndex()));
        }
    }
    return true;
}

// Linux XP2 RVA 0x2a783c0
GameCore::CivicTypes Culture::FindFeatureModifiedUnlock(GameCore::FeatureTypes feature) const {
    for (const auto& [type, civic] : feature_unlocks)
        if (type == static_cast<Simulation::Civics::Int>(feature)) return GameCore::CivicTypes(civic);
    return GameCore::CivicTypes(Simulation::Civics::no_civic);
}

// XP2 pending 0x2a79ed0
Localization::String Culture::GetTourismTooltipAt(int iPlotIndex) const {
    /* XP2 assembly
    0x2a79ed0: push   rbp
    0x2a79ed1: push   r14
    0x2a79ed3: push   rbx
    0x2a79ed4: mov    r14d,edx
    0x2a79ed7: mov    rbp,rsi
    0x2a79eda: mov    rbx,rdi
    0x2a79edd: lea    rsi,[rip+0x382e6e]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2a79ee4: call   1f58800 <Localization::String::String(char const*)@plt>
    0x2a79ee9: mov    rdi,rbp
    0x2a79eec: mov    esi,r14d
    0x2a79eef: mov    rdx,rbx
    0x2a79ef2: call   1f40fe0 <GameCore::Player::Culture::GetTourismAt(int, Localization::String*) const@plt>
    0x2a79ef7: mov    rax,rbx
    0x2a79efa: pop    rbx
    0x2a79efb: pop    r14
    0x2a79efd: pop    rbp
    0x2a79efe: ret
    0x2a79eff: mov    rbp,rax
    0x2a79f02: mov    rdi,rbx
    0x2a79f05: call   1e2f960 <Localization::String::~String()@plt>
    0x2a79f0a: mov    rdi,rbp
    0x2a79f0d: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2a79ed0);
}

// XP2 pending 0x2a7b700
Localization::String Culture::GetTouristsFromTooltip(GameCore::PlayerTypes ePlayer) const {
    /* XP2 assembly
    0x2a7b700: push   rbp
    0x2a7b701: push   r15
    0x2a7b703: push   r14
    0x2a7b705: push   r13
    0x2a7b707: push   r12
    0x2a7b709: push   rbx
    0x2a7b70a: sub    rsp,0x518
    0x2a7b711: mov    r12d,edx
    0x2a7b714: mov    r14,rsi
    0x2a7b717: mov    r13,rdi
    0x2a7b71a: call   1eeb740 <Localization::String::String()@plt>
    0x2a7b71f: lea    rdi,[rsp+0x98]
    0x2a7b727: call   1eeb740 <Localization::String::String()@plt>
    0x2a7b72c: call   1e3eb40 <GameCore::Definitions::GetGovernmentDefinitions()@plt>
    0x2a7b731: mov    QWORD PTR [rsp+0x8],rax
    0x2a7b736: mov    rdi,r14
    0x2a7b739: call   1f95070 <GameCore::Player::Culture::GetPlayer() const@plt>
    0x2a7b73e: mov    rdi,rax
    0x2a7b741: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2a7b746: mov    rdi,rax
    0x2a7b749: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x2a7b74e: mov    ebx,eax
    0x2a7b750: mov    edi,r12d
    0x2a7b753: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2a7b758: mov    QWORD PTR [rsp+0x10],rax
    0x2a7b75d: mov    rdi,rax
    0x2a7b760: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2a7b765: mov    rdi,rax
    0x2a7b768: call   1fb9168 <GameCore::Player::Religion::GetReligionInMajorityOfCities() const@plt>
    0x2a7b76d: mov    r15d,eax
    0x2a7b770: lea    rdi,[rsp+0x18]
    0x2a7b775: mov    rsi,r14
    0x2a7b778: mov    edx,r12d
    0x2a7b77b: call   1e12dd0 <GameCore::Player::Culture::ComputeTourismOn(GameCore::PlayerTypes) const@plt>
    0x2a7b780: lea    rdi,[rsp+0x18]
    0x2a7b785: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2a7b78a: mov    ebp,eax
    0x2a7b78c: lea    rsi,[rip+0x4dd4b8]        # 2f58c4b <Serialization::CurrentVersion+0xcef>
    0x2a7b793: lea    rdi,[rsp+0x18]
    0x2a7b798: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7b79d: lea    rsi,[rsp+0x18]
    0x2a7b7a2: mov    rdi,r13
    0x2a7b7a5: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b7aa: lea    rdi,[rsp+0x18]
    0x2a7b7af: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b7b4: mov    rdi,r13
    0x2a7b7b7: mov    esi,ebp
    0x2a7b7b9: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7b7be: lea    rdi,[rsp+0x18]
    0x2a7b7c3: mov    rsi,r14
    0x2a7b7c6: mov    edx,r12d
    0x2a7b7c9: call   1e03350 <GameCore::Player::Culture::GetTourismOn(GameCore::PlayerTypes) const@plt>
    0x2a7b7ce: lea    rdi,[rsp+0x18]
    0x2a7b7d3: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2a7b7d8: mov    rdi,r13
    0x2a7b7db: mov    esi,eax
    0x2a7b7dd: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7b7e2: lea    rdi,[rsp+0x18]
    0x2a7b7e7: xor    esi,esi
    0x2a7b7e9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2a7b7ee: lea    rbp,[r14+0x528]
    0x2a7b7f5: lea    rsi,[rsp+0x18]
    0x2a7b7fa: mov    rdi,rbp
    0x2a7b7fd: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x2a7b802: test   al,al
    0x2a7b804: je     2a7b891
    0x2a7b80a: mov    rdi,rsp
    0x2a7b80d: mov    rsi,rbp
    0x2a7b810: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2a7b815: lea    rdi,[rsp+0x98]
    0x2a7b81d: mov    rsi,r13
    0x2a7b820: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b825: lea    rsi,[rip+0x4dd451]        # 2f58c7d <Serialization::CurrentVersion+0xd21>
    0x2a7b82c: lea    rdi,[rsp+0x18]
    0x2a7b831: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7b836: lea    rsi,[rsp+0x18]
    0x2a7b83b: mov    rdi,r13
    0x2a7b83e: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b843: lea    rdi,[rsp+0x18]
    0x2a7b848: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b84d: lea    rdi,[rsp+0x498]
    0x2a7b855: lea    rsi,[rsp+0x98]
    0x2a7b85d: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7b862: lea    rsi,[rsp+0x498]
    0x2a7b86a: mov    rdi,r13
    0x2a7b86d: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7b872: lea    rdi,[rsp+0x498]
    0x2a7b87a: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b87f: mov    rdi,rsp
    0x2a7b882: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2a7b887: mov    rdi,r13
    0x2a7b88a: mov    esi,eax
    0x2a7b88c: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7b891: mov    rdi,QWORD PTR [rsp+0x10]
    0x2a7b896: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2a7b89b: mov    rdi,rax
    0x2a7b89e: call   1e3c230 <GameCore::Player::Culture::GetReligiousTourismReduction() const@plt>
    0x2a7b8a3: mov    ebp,eax
    0x2a7b8a5: test   ebp,ebp
    0x2a7b8a7: jle    2a7b92f
    0x2a7b8ad: mov    rdi,r14
    0x2a7b8b0: call   1e026b0 <GameCore::Player::Culture::IsAlwaysFullReligiousTourism() const@plt>
    0x2a7b8b5: test   al,al
    0x2a7b8b7: jne    2a7b92f
    0x2a7b8b9: lea    rdi,[rsp+0x98]
    0x2a7b8c1: mov    rsi,r13
    0x2a7b8c4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b8c9: lea    rsi,[rip+0x4dd3e2]        # 2f58cb2 <Serialization::CurrentVersion+0xd56>
    0x2a7b8d0: lea    rdi,[rsp+0x18]
    0x2a7b8d5: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7b8da: lea    rsi,[rsp+0x18]
    0x2a7b8df: mov    rdi,r13
    0x2a7b8e2: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b8e7: lea    rdi,[rsp+0x18]
    0x2a7b8ec: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b8f1: lea    rdi,[rsp+0x418]
    0x2a7b8f9: lea    rsi,[rsp+0x98]
    0x2a7b901: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7b906: lea    rsi,[rsp+0x418]
    0x2a7b90e: mov    rdi,r13
    0x2a7b911: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7b916: lea    rdi,[rsp+0x418]
    0x2a7b91e: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b923: neg    ebp
    0x2a7b925: mov    rdi,r13
    0x2a7b928: mov    esi,ebp
    0x2a7b92a: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7b92f: cmp    ebx,r15d
    0x2a7b932: je     2a7b9ce
    0x2a7b938: cmp    ebx,0xffffffff
    0x2a7b93b: je     2a7b9ce
    0x2a7b941: cmp    r15d,0xffffffff
    0x2a7b945: je     2a7b9ce
    0x2a7b94b: lea    rdi,[rsp+0x98]
    0x2a7b953: mov    rsi,r13
    0x2a7b956: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b95b: lea    rsi,[rip+0x4dd38d]        # 2f58cef <Serialization::CurrentVersion+0xd93>
    0x2a7b962: lea    rdi,[rsp+0x18]
    0x2a7b967: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7b96c: lea    rsi,[rsp+0x18]
    0x2a7b971: mov    rdi,r13
    0x2a7b974: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7b979: lea    rdi,[rsp+0x18]
    0x2a7b97e: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b983: lea    rdi,[rsp+0x398]
    0x2a7b98b: lea    rsi,[rsp+0x98]
    0x2a7b993: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7b998: lea    rsi,[rsp+0x398]
    0x2a7b9a0: mov    rdi,r13
    0x2a7b9a3: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7b9a8: lea    rdi,[rsp+0x398]
    0x2a7b9b0: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7b9b5: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2a7b9ba: mov    rdi,rax
    0x2a7b9bd: call   1ea2d80 <GameCore::Game::GlobalParameters::TOURISM_DIFFERENT_RELIGION_REDUCTION() const@plt>
    0x2a7b9c2: neg    eax
    0x2a7b9c4: mov    rdi,r13
    0x2a7b9c7: mov    esi,eax
    0x2a7b9c9: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7b9ce: mov    rdi,r14
    0x2a7b9d1: call   1f95070 <GameCore::Player::Culture::GetPlayer() const@plt>
    0x2a7b9d6: mov    rdi,rax
    0x2a7b9d9: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2a7b9de: mov    rdi,rax
    0x2a7b9e1: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x2a7b9e6: mov    ebp,eax
    0x2a7b9e8: mov    r15,QWORD PTR [rsp+0x10]
    0x2a7b9ed: mov    rdi,r15
    0x2a7b9f0: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2a7b9f5: mov    rdi,rax
    0x2a7b9f8: call   1eac820 <GameCore::Player::Culture::GetCurrentGovernment() const@plt>
    0x2a7b9fd: mov    ebx,eax
    0x2a7b9ff: cmp    ebx,0xffffffff
    0x2a7ba02: je     2a7bacf
    0x2a7ba08: cmp    ebp,0xffffffff
    0x2a7ba0b: je     2a7bacf
    0x2a7ba11: cmp    ebp,ebx
    0x2a7ba13: je     2a7bacf
    0x2a7ba19: mov    rdi,QWORD PTR [rsp+0x8]
    0x2a7ba1e: mov    esi,ebp
    0x2a7ba20: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2a7ba25: mov    rdi,rax
    0x2a7ba28: call   1e90050 <GameCore::Definition::Government::GetOtherGovernmentIntolerance() const@plt>
    0x2a7ba2d: mov    r12d,eax
    0x2a7ba30: mov    rdi,QWORD PTR [rsp+0x8]
    0x2a7ba35: mov    esi,ebx
    0x2a7ba37: call   1f527e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Government>::At(unsigned int) const@plt>
    0x2a7ba3c: mov    rdi,rax
    0x2a7ba3f: call   1e90050 <GameCore::Definition::Government::GetOtherGovernmentIntolerance() const@plt>
    0x2a7ba44: mov    ebx,eax
    0x2a7ba46: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2a7ba4b: mov    rdi,rax
    0x2a7ba4e: call   1f49560 <GameCore::Game::GlobalParameters::TOURISM_CONFLICTING_GOVERNMENT_MULTIPLIER() const@plt>
    0x2a7ba53: mov    ebp,eax
    0x2a7ba55: lea    rdi,[rsp+0x98]
    0x2a7ba5d: mov    rsi,r13
    0x2a7ba60: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7ba65: lea    rsi,[rip+0x4dd2c0]        # 2f58d2c <Serialization::CurrentVersion+0xdd0>
    0x2a7ba6c: lea    rdi,[rsp+0x18]
    0x2a7ba71: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7ba76: lea    rsi,[rsp+0x18]
    0x2a7ba7b: mov    rdi,r13
    0x2a7ba7e: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7ba83: lea    rdi,[rsp+0x18]
    0x2a7ba88: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7ba8d: lea    rdi,[rsp+0x318]
    0x2a7ba95: lea    rsi,[rsp+0x98]
    0x2a7ba9d: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7baa2: lea    rsi,[rsp+0x318]
    0x2a7baaa: mov    rdi,r13
    0x2a7baad: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7bab2: add    ebx,r12d
    0x2a7bab5: imul   ebp,ebx
    0x2a7bab8: lea    rdi,[rsp+0x318]
    0x2a7bac0: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bac5: mov    rdi,r13
    0x2a7bac8: mov    esi,ebp
    0x2a7baca: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7bacf: mov    rdi,r15
    0x2a7bad2: call   1f75e90 <GameCore::Player::Instance::GetCulture() const@plt>
    0x2a7bad7: mov    rdi,rax
    0x2a7bada: call   1f13110 <GameCore::Player::Culture::GetOverallTourismReduction() const@plt>
    0x2a7badf: mov    ebp,eax
    0x2a7bae1: test   ebp,ebp
    0x2a7bae3: jle    2a7bb5b
    0x2a7bae5: lea    rdi,[rsp+0x98]
    0x2a7baed: mov    rsi,r13
    0x2a7baf0: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7baf5: lea    rsi,[rip+0x4dd266]        # 2f58d62 <Serialization::CurrentVersion+0xe06>
    0x2a7bafc: lea    rdi,[rsp+0x18]
    0x2a7bb01: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7bb06: lea    rsi,[rsp+0x18]
    0x2a7bb0b: mov    rdi,r13
    0x2a7bb0e: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7bb13: lea    rdi,[rsp+0x18]
    0x2a7bb18: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bb1d: lea    rdi,[rsp+0x298]
    0x2a7bb25: lea    rsi,[rsp+0x98]
    0x2a7bb2d: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7bb32: lea    rsi,[rsp+0x298]
    0x2a7bb3a: mov    rdi,r13
    0x2a7bb3d: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7bb42: lea    rdi,[rsp+0x298]
    0x2a7bb4a: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bb4f: neg    ebp
    0x2a7bb51: mov    rdi,r13
    0x2a7bb54: mov    esi,ebp
    0x2a7bb56: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7bb5b: call   1e8de30 <GameCore::Trade::Manager::Get()@plt>
    0x2a7bb60: mov    rbx,rax
    0x2a7bb63: mov    rdi,r14
    0x2a7bb66: call   1f95070 <GameCore::Player::Culture::GetPlayer() const@plt>
    0x2a7bb6b: mov    rdi,rax
    0x2a7bb6e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a7bb73: mov    ebp,eax
    0x2a7bb75: mov    rdi,r15
    0x2a7bb78: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a7bb7d: mov    rdi,rbx
    0x2a7bb80: mov    esi,ebp
    0x2a7bb82: mov    edx,eax
    0x2a7bb84: call   1f89a50 <GameCore::Trade::Manager::HasAnyRoute(GameCore::PlayerTypes, GameCore::PlayerTypes) const@plt>
    0x2a7bb89: test   al,al
    0x2a7bb8b: je     2a7bc20
    0x2a7bb91: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2a7bb96: mov    rdi,rax
    0x2a7bb99: call   1fa5cc0 <GameCore::Game::GlobalParameters::TOURISM_TRADE_ROUTE_BONUS() const@plt>
    0x2a7bb9e: mov    ebx,eax
    0x2a7bba0: mov    rdi,r14
    0x2a7bba3: call   1f82e10 <GameCore::Player::Culture::GetExtraTradeRouteTourismModifier() const@plt>
    0x2a7bba8: mov    ebp,eax
    0x2a7bbaa: lea    rdi,[rsp+0x98]
    0x2a7bbb2: mov    rsi,r13
    0x2a7bbb5: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7bbba: lea    rsi,[rip+0x4dd1df]        # 2f58da0 <Serialization::CurrentVersion+0xe44>
    0x2a7bbc1: lea    rdi,[rsp+0x18]
    0x2a7bbc6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7bbcb: lea    rsi,[rsp+0x18]
    0x2a7bbd0: mov    rdi,r13
    0x2a7bbd3: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7bbd8: lea    rdi,[rsp+0x18]
    0x2a7bbdd: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bbe2: lea    rdi,[rsp+0x218]
    0x2a7bbea: lea    rsi,[rsp+0x98]
    0x2a7bbf2: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7bbf7: lea    rsi,[rsp+0x218]
    0x2a7bbff: mov    rdi,r13
    0x2a7bc02: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7bc07: add    ebp,ebx
    0x2a7bc09: lea    rdi,[rsp+0x218]
    0x2a7bc11: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bc16: mov    rdi,r13
    0x2a7bc19: mov    esi,ebp
    0x2a7bc1b: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7bc20: mov    rdi,r14
    0x2a7bc23: call   1f95070 <GameCore::Player::Culture::GetPlayer() const@plt>
    0x2a7bc28: mov    rdi,rax
    0x2a7bc2b: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2a7bc30: mov    rbx,rax
    0x2a7bc33: mov    rdi,r15
    0x2a7bc36: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a7bc3b: mov    rdi,rbx
    0x2a7bc3e: mov    esi,eax
    0x2a7bc40: call   1f39730 <GameCore::Player::Diplomacy::HasOpenBordersFrom(GameCore::PlayerTypes) const@plt>
    0x2a7bc45: test   al,al
    0x2a7bc47: je     2a7bcd0
    0x2a7bc4d: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x2a7bc52: mov    rdi,rax
    0x2a7bc55: call   1f50510 <GameCore::Game::GlobalParameters::TOURISM_OPEN_BORDERS_BONUS() const@plt>
    0x2a7bc5a: mov    ebx,eax
    0x2a7bc5c: lea    rdi,[rsp+0x98]
    0x2a7bc64: mov    rsi,r13
    0x2a7bc67: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7bc6c: lea    rsi,[rip+0x4dd164]        # 2f58dd7 <Serialization::CurrentVersion+0xe7b>
    0x2a7bc73: lea    rdi,[rsp+0x18]
    0x2a7bc78: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7bc7d: lea    rsi,[rsp+0x18]
    0x2a7bc82: mov    rdi,r13
    0x2a7bc85: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7bc8a: lea    rdi,[rsp+0x18]
    0x2a7bc8f: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bc94: lea    rdi,[rsp+0x198]
    0x2a7bc9c: lea    rsi,[rsp+0x98]
    0x2a7bca4: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7bca9: lea    rsi,[rsp+0x198]
    0x2a7bcb1: mov    rdi,r13
    0x2a7bcb4: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7bcb9: lea    rdi,[rsp+0x198]
    0x2a7bcc1: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bcc6: mov    rdi,r13
    0x2a7bcc9: mov    esi,ebx
    0x2a7bccb: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7bcd0: call   1e669f0 <GameCore::Game::Economic::Manager::Get()@plt>
    0x2a7bcd5: mov    rbx,rax
    0x2a7bcd8: mov    rdi,r14
    0x2a7bcdb: call   1f95070 <GameCore::Player::Culture::GetPlayer() const@plt>
    0x2a7bce0: mov    rdi,rax
    0x2a7bce3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a7bce8: mov    rdi,rbx
    0x2a7bceb: mov    esi,eax
    0x2a7bced: call   1f60820 <GameCore::Game::Economic::Manager::IsAllowedToUse(GameCore::PlayerTypes) const@plt>
    0x2a7bcf2: test   al,al
    0x2a7bcf4: je     2a7bd8e
    0x2a7bcfa: mov    rdi,r14
    0x2a7bcfd: call   1f95070 <GameCore::Player::Culture::GetPlayer() const@plt>
    0x2a7bd02: mov    rdi,rax
    0x2a7bd05: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2a7bd0a: mov    rdi,rbx
    0x2a7bd0d: mov    esi,eax
    0x2a7bd0f: call   1f801b0 <GameCore::Game::Economic::Manager::GetTourismFromMonopolies(GameCore::PlayerTypes) const@plt>
    0x2a7bd14: mov    ebp,eax
    0x2a7bd16: test   ebp,ebp
    0x2a7bd18: jle    2a7bd8e
    0x2a7bd1a: lea    rdi,[rsp+0x98]
    0x2a7bd22: mov    rsi,r13
    0x2a7bd25: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7bd2a: lea    rsi,[rip+0x4dd0de]        # 2f58e0f <Serialization::CurrentVersion+0xeb3>
    0x2a7bd31: lea    rdi,[rsp+0x18]
    0x2a7bd36: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2a7bd3b: lea    rsi,[rsp+0x18]
    0x2a7bd40: mov    rdi,r13
    0x2a7bd43: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2a7bd48: lea    rdi,[rsp+0x18]
    0x2a7bd4d: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bd52: lea    rdi,[rsp+0x118]
    0x2a7bd5a: lea    rsi,[rsp+0x98]
    0x2a7bd62: call   1e69ca0 <Localization::String::String(Localization::String const&)@plt>
    0x2a7bd67: lea    rsi,[rsp+0x118]
    0x2a7bd6f: mov    rdi,r13
    0x2a7bd72: call   1eb4db0 <Localization::String& operator<< <Localization::String>(Localization::String&, Localization::String)@plt>
    0x2a7bd77: lea    rdi,[rsp+0x118]
    0x2a7bd7f: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bd84: mov    rdi,r13
    0x2a7bd87: mov    esi,ebp
    0x2a7bd89: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2a7bd8e: lea    rdi,[rsp+0x98]
    0x2a7bd96: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bd9b: mov    rax,r13
    0x2a7bd9e: add    rsp,0x518
    0x2a7bda5: pop    rbx
    0x2a7bda6: pop    r12
    0x2a7bda8: pop    r13
    0x2a7bdaa: pop    r14
    0x2a7bdac: pop    r15
    0x2a7bdae: pop    rbp
    0x2a7bdaf: ret
    0x2a7bdb0: mov    rbp,rax
    0x2a7bdb3: lea    rdi,[rsp+0x118]
    0x2a7bdbb: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bdc0: jmp    2a7beb7
    0x2a7bdc5: jmp    2a7be84
    0x2a7bdca: jmp    2a7beb4
    0x2a7bdcf: mov    rbp,rax
    0x2a7bdd2: lea    rdi,[rsp+0x418]
    0x2a7bdda: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bddf: jmp    2a7beb7
    0x2a7bde4: jmp    2a7be84
    0x2a7bde9: jmp    2a7beb4
    0x2a7bdee: mov    rbp,rax
    0x2a7bdf1: lea    rdi,[rsp+0x198]
    0x2a7bdf9: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bdfe: jmp    2a7beb7
    0x2a7be03: jmp    2a7be84
    0x2a7be05: jmp    2a7beb4
    0x2a7be0a: mov    rbp,rax
    0x2a7be0d: lea    rdi,[rsp+0x218]
    0x2a7be15: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7be1a: jmp    2a7beb7
    0x2a7be1f: jmp    2a7be84
    0x2a7be21: jmp    2a7beb4
    0x2a7be26: mov    rbp,rax
    0x2a7be29: lea    rdi,[rsp+0x318]
    0x2a7be31: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7be36: jmp    2a7beb7
    0x2a7be38: jmp    2a7be84
    0x2a7be3a: jmp    2a7beb4
    0x2a7be3c: mov    rbp,rax
    0x2a7be3f: lea    rdi,[rsp+0x398]
    0x2a7be47: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7be4c: jmp    2a7beb7
    0x2a7be4e: jmp    2a7be84
    0x2a7be50: jmp    2a7beb4
    0x2a7be52: mov    rbp,rax
    0x2a7be55: lea    rdi,[rsp+0x498]
    0x2a7be5d: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7be62: jmp    2a7beb7
    0x2a7be64: jmp    2a7be84
    0x2a7be66: jmp    2a7beb4
    0x2a7be68: mov    rbp,rax
    0x2a7be6b: lea    rdi,[rsp+0x298]
    0x2a7be73: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7be78: jmp    2a7beb7
    0x2a7be7a: jmp    2a7be84
    0x2a7be7c: jmp    2a7beb4
    0x2a7be7e: jmp    2a7beb4
    0x2a7be80: jmp    2a7beb4
    0x2a7be82: jmp    2a7beb4
    0x2a7be84: mov    rbp,rax
    0x2a7be87: lea    rdi,[rsp+0x18]
    0x2a7be8c: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7be91: jmp    2a7beb7
    0x2a7be93: jmp    2a7beb4
    0x2a7be95: jmp    2a7beb4
    0x2a7be97: jmp    2a7beb4
    0x2a7be99: jmp    2a7beb4
    0x2a7be9b: jmp    2a7beb4
    0x2a7be9d: mov    rbp,rax
    0x2a7bea0: jmp    2a7bec4
    0x2a7bea2: jmp    2a7beb4
    0x2a7bea4: jmp    2a7beb4
    0x2a7bea6: jmp    2a7beb4
    0x2a7bea8: jmp    2a7beb4
    0x2a7beaa: jmp    2a7beb4
    0x2a7beac: jmp    2a7beb4
    0x2a7beae: jmp    2a7beb4
    0x2a7beb0: jmp    2a7beb4
    0x2a7beb2: jmp    2a7beb4
    0x2a7beb4: mov    rbp,rax
    0x2a7beb7: lea    rdi,[rsp+0x98]
    0x2a7bebf: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7bec4: mov    rdi,r13
    0x2a7bec7: call   1e2f960 <Localization::String::~String()@plt>
    0x2a7becc: mov    rdi,rbp
    0x2a7becf: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2a7b700);
}

// XP2 pending 0x2a81ca0
AutoVariableString GreatWorkObjectTourismModifier::toString() const {
    /* XP2 assembly
    0x2a81ca0: push   r14
    0x2a81ca2: push   rbx
    0x2a81ca3: push   rax
    0x2a81ca4: mov    r14,rsi
    0x2a81ca7: mov    rbx,rdi
    0x2a81caa: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a81caf: mov    esi,0x100
    0x2a81cb4: mov    rdi,rbx
    0x2a81cb7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a81cbc: mov    edx,DWORD PTR [r14]
    0x2a81cbf: mov    ecx,DWORD PTR [r14+0x4]
    0x2a81cc3: lea    rsi,[rip+0x4d72a3]        # 2f58f6d <Serialization::CurrentVersion+0x1011>
    0x2a81cca: xor    eax,eax
    0x2a81ccc: mov    rdi,rbx
    0x2a81ccf: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a81cd4: mov    rax,rbx
    0x2a81cd7: add    rsp,0x8
    0x2a81cdb: pop    rbx
    0x2a81cdc: pop    r14
    0x2a81cde: ret
    0x2a81cdf: mov    r14,rax
    0x2a81ce2: mov    rdi,rbx
    0x2a81ce5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a81cea: mov    rdi,r14
    0x2a81ced: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2a81ca0);
}

} // namespace GameCore::Player

namespace GameEffects::Effects {

// Linux XP2 RVA 0x23439e0
const char* AddCultureBombTrigger::GetTypeName() { return "EFFECT_ADD_CULTURE_BOMB_TRIGGER"; }

// Linux XP2 RVA 0x23439f0
void AddCultureBombTrigger::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2468ff0
void AddCultureBombTrigger::Construct() {
    /* XP2 assembly
    0x2468ff0: push   rbx
    0x2468ff1: mov    rbx,rdi
    0x2468ff4: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2468ff9: mov    rax,QWORD PTR [rip+0x16a2b88]        # 3b0bb88 <vtable for GameEffects::Effects::AddCultureBombTrigger+0xd21f0>
    0x2469000: add    rax,0x10
    0x2469004: mov    QWORD PTR [rbx],rax
    0x2469007: pop    rbx
    0x2469008: ret
    */
    ::xp2::unimplemented(0x2468ff0);
}

// Linux XP2 RVA 0x23d8ac0
const char* AllDistrictsCultureBomb::GetTypeName() { return "EFFECT_ADJUST_ALL_DISTRICTS_CULTURE_BOMB"; }

// Linux XP2 RVA 0x23d8ad0
void AllDistrictsCultureBomb::GetTypeInfo(GameEffects::TypeInfo&) {}

// XP2 pending 0x2616910
void AllDistrictsCultureBomb::Construct() {
    /* XP2 assembly
    0x2616910: push   rbx
    0x2616911: mov    rbx,rdi
    0x2616914: call   1f33420 <GameEffects::Effects::PlayerEffect::PlayerEffect()@plt>
    0x2616919: mov    rax,QWORD PTR [rip+0x14fafd0]        # 3b118f0 <vtable for GameEffects::Effects::AllDistrictsCultureBomb+0xb3c98>
    0x2616920: add    rax,0x10
    0x2616924: mov    QWORD PTR [rbx],rax
    0x2616927: pop    rbx
    0x2616928: ret
    */
    ::xp2::unimplemented(0x2616910);
}

} // namespace GameEffects::Effects
