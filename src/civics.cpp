#include "c6/civics.hpp"
#include "c6/score.hpp"
#include "c6/player_events.hpp"
#include "c6/research_init.hpp"
#include "c6/resource_reveal.hpp"
#include "c6/city_yield.hpp"
#include "c6/great_people.hpp"
#include "c6/policies.hpp"
#include "c6/found_city.hpp"
#include "c6/starting_grants.hpp"
#include "c6/tourism.hpp"
#include "c6/culture_operations.hpp"
#include "tourism_sort.hpp"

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

// Native whole-percent calculations wrap the multiply before signed division.
constexpr Int WholePercent(Int amount, Wide percent) {
    return Wrap(Wide{amount} * Wrap(percent)) / 100;
}

template<class T>
bool Valid(const std::vector<T>& values, Int index) {
    return index >= 0 && static_cast<std::size_t>(index) < values.size();
}

}  // namespace

GameCulture::GameCulture(Int speed_percent) : economic_(speed_percent) {
    (void)economic_.AdjustForGameSpeed(0);
}

// Linux XP2 RVA 0x2746770
CivicId CivicNode::GetType() const { return type; }

// Linux XP2 RVA 0x2746780
Int CivicNode::GetCost() const { return cost_q8; }

// Linux XP2 RVA 0x27467a0
const std::vector<CivicId>& CivicNode::GetPrereqs() const { return prerequisites; }

// Linux XP2 RVA 0x297a950
bool CivicNode::IsActive() const { return active; }

// Resolved rows have unique hashes. An in-range key never falls through to the hash index.
// Linux XP2 RVA 0x2017180
const Civic* GameCulture::FindCivic(std::uint32_t key) const {
    if (key < definitions.size()) return definitions[key].present ? &definitions[key] : nullptr;
    for (const auto& row : definitions)
        if (row.present && row.hash == key) return &row;
    return nullptr;
}

// Linux XP2 RVA 0x29798d0
bool detail::MatchesCivic(const CivicNode& node, CivicId id) { return node.GetType() == id; }

// Linux XP2 RVA 0x2978330
const CivicNode* GameCulture::GetCivicNode(CivicId id) const {
    if (id == no_civic) {
        return nullptr;
    }
    if (Valid(nodes, id) && nodes[id].GetType() == id) {
        return &nodes[id];
    }
    const auto match = std::ranges::find_if(nodes, [id](const CivicNode& node) {
        return detail::MatchesCivic(node, id);
    });
    return match == nodes.end() ? nullptr : &*match;
}

// Linux XP2 RVA 0x29785a0
std::span<const CivicId> GameCulture::GetCivicPrerequisites(CivicId id) const {
    const auto* node = GetCivicNode(id);
    if (!node) return {};
    return node->GetPrereqs();
}

// Linux XP2 RVA 0x2978310
bool GameCulture::HasCivic(CivicId id) const {
    const auto* node = GetCivicNode(id);
    return node && node->IsActive();
}

// Linux XP2 RVA 0x29783d0
Int GameCulture::GetCivicCost(CivicId id, bool base_cost) const {
    const auto* node = GetCivicNode(id);
    const auto* row = FindCivic(id);
    if (!node || !row) return -1;
    const auto& civic = *row;
    const Int whole = node->GetCost() >> 8;
    Int cost = Q8(whole == -1 ? civic.cost : whole);
    if (!base_cost) {
        if (current_era != civic.era && Valid(eras, current_era) && Valid(eras, civic.era)) {
            const bool later = great_people::GetMaxEra(eras, civic.era, current_era) == civic.era;
            const Int change = later ? after_era_percent_change : before_era_percent_change;
            cost = Scale(cost, Q8(Wrap(100LL + change)));
        }
        cost = economic_.AdjustForGameSpeed(cost);
    }
    return cost <= 0 ? 1 : cost >> 8;
}

// Linux XP2 RVA 0x28428c0
bool GameCulture::HasBoost(CivicId id) const {
    if (!Valid(definitions, id) || !definitions[id].present) return false;
    const auto& refs = definitions[id].boost_refs;
    if (!refs) return std::ranges::find(boosts, id, &Boost::civic) != boosts.end();
    return std::ranges::any_of(*refs, [&](Int row) { return Valid(boosts, row); });
}

// Linux XP2 RVA 0x2842cd0
Int GameCulture::GetBoostValue(const Boost& boost) const {
    const Int cost = boost.civic == no_civic ? 0 : GetCivicCost(boost.civic);
    return Scale(Q8(cost), Q8(boost.percent)) >> 8;
}

// Linux XP2 RVA 0x2a81170
Int PlayerCulture::GetModifiedBoost() const {
    return modified_boost;
}

// Linux XP2 RVA 0x24211f0
void PlayerCulture::ChangeFreeCivicBoostWonderEra(Int delta) {
    free_civic_boost_wonder_era = Wrap(Wide{free_civic_boost_wonder_era} + delta);
}

// Linux XP2 RVA 0x2a81530
Int PlayerCulture::GetFreeCivicBoostWonderEra() const { return free_civic_boost_wonder_era; }

// Linux XP2 RVA 0x2421540
void PlayerCulture::SetAlwaysFullReligiousTourism(bool enabled) {
    always_full_religious_tourism = enabled;
}

// Linux XP2 RVA 0x2a81430
bool PlayerCulture::IsAlwaysFullReligiousTourism() const { return always_full_religious_tourism; }

// Linux XP2 RVA 0x2421570
void PlayerCulture::SetAutoThemedBuilding(Int type) { auto_themed_building = type; }

// Linux XP2 RVA 0x27cb5e0
Int PlayerCulture::GetAutoThemedBuilding() const { return auto_themed_building; }

// Linux XP2 RVA 0x24217c0
void PlayerCulture::ChangeOtherGovernmentIntoleranceMultiplier(Int whole) {
    other_government_intolerance_multiplier_q8 =
        Wrap(Wide{other_government_intolerance_multiplier_q8} + Q8(whole));
}

// Linux XP2 RVA 0x2a7c610
Int PlayerCulture::GetOtherGovernmentIntoleranceMultiplier() const {
    return other_government_intolerance_multiplier_q8;
}

// Linux XP2 RVA 0x2421810
void PlayerCulture::ChangeOtherGovernmentIntoleranceModifier(Int delta) {
    other_government_intolerance_modifier = Wrap(Wide{other_government_intolerance_modifier} + delta);
}

// Linux XP2 RVA 0x2a7c630
Int PlayerCulture::GetOtherGovernmentIntoleranceModifier(
    const policies::Rules& rules, Int first, Int second) const {
    if (first == second) return 0;
    const auto count = rules.governments.at(first).slots.size();
    return count == rules.governments.at(second).slots.size() ? other_government_intolerance_modifier : 0;
}

// Linux XP2 RVA 0x2a812e0
Int PlayerCulture::GetTurnAdopted(const policies::PlayerPolicies& state) { return state.adopted; }

// Linux XP2 RVA 0x2421950
void PlayerCulture::ChangeReligiousTourismReduction(Int delta) {
    religious_tourism_reduction = Wrap(Wide{religious_tourism_reduction} + delta);
}

// Linux XP2 RVA 0x2a81420
Int PlayerCulture::GetReligiousTourismReduction() const { return religious_tourism_reduction; }

// Linux XP2 RVA 0x2421b70
void PlayerCulture::ChangeExtraTradeRouteTourismModifier(Int delta) {
    extra_trade_route_modifier = Wrap(Wide{extra_trade_route_modifier} + delta);
}

// Linux XP2 RVA 0x27cb430
Int PlayerCulture::GetExtraTradeRouteTourismModifier() const { return extra_trade_route_modifier; }

// Linux XP2 RVA 0x242ae70
void PlayerCulture::ChangeAllGreatWorksTourismReplacement(Int value) {
    all_great_works_tourism_modifier = value;
}

// Linux XP2 RVA 0x242aea0
void PlayerCulture::ChangeAllGreatWorksYieldReplacement(Int value) {
    all_great_works_yield_modifier = value;
}

// Linux XP2 RVA 0x2869d60
Int PlayerCulture::GetAllGreatWorksYieldReplacement() const { return all_great_works_yield_modifier; }

// Linux XP2 RVA 0x242b050
void PlayerCulture::ChangeAutoThemedWondersWithXSlots(Int count) { auto_themed_wonder_slots = count; }

// Linux XP2 RVA 0x2869c00
Int PlayerCulture::GetAutoThemedWondersWithXSlots() const { return auto_themed_wonder_slots; }

// Linux XP2 RVA 0x242b070
void PlayerCulture::ChangeAutoThemedBuildingsWithXSlots(Int count) { auto_themed_building_slots = count; }

// Linux XP2 RVA 0x2869c10
Int PlayerCulture::GetAutoThemedBuildingsWithXSlots() const { return auto_themed_building_slots; }

// Linux XP2 RVA 0x242c550
void PlayerCulture::ChangeOverallTourismReduction(Int delta) {
    overall_tourism_reduction = Wrap(Wide{overall_tourism_reduction} + delta);
}

// Linux XP2 RVA 0x2a814a0
Int PlayerCulture::GetOverallTourismReduction() const { return overall_tourism_reduction; }

// Linux XP2 RVA 0x2a7cc60
void PlayerCulture::SetGreatWorkObjectTourismModifier(Int type, Int value) {
    if (type == -1) return;
    const auto it = std::ranges::find(great_work_tourism, type, &GreatWorkObjectTourismModifier::type);
    if (it != great_work_tourism.end()) it->modifier = value;
}

// Linux XP2 RVA 0x2a7ccc0
void PlayerCulture::ChangeGreatWorkObjectTourismModifier(Int type, Int delta) {
    if (type == -1) return;
    const auto it = std::ranges::find(great_work_tourism, type, &GreatWorkObjectTourismModifier::type);
    if (it != great_work_tourism.end()) it->modifier = Wrap(Wide{it->modifier} + delta);
}

// Linux XP2 RVA 0x2a7cd90
void PlayerCulture::SetGreatWorkObjectNoTourism(Int type, bool enabled) {
    if (type == -1) return;
    const auto it = std::ranges::find(great_work_tourism, type, &GreatWorkObjectTourismModifier::type);
    if (it != great_work_tourism.end()) it->no_tourism = enabled;
}

// Linux XP2 RVA 0x2a7c6a0
void PlayerCulture::AddTourismIntoFavor(Int tourism, Int favor) {
    tourism_into_favor.emplace_back(tourism, favor);
}

// Linux XP2 RVA 0x2a7c6f0
void PlayerCulture::RemoveTourismIntoFavor(Int tourism, Int favor) {
    std::erase(tourism_into_favor, std::pair{tourism, favor});
}

// Linux XP2 RVA 0x2a7c7b0
Int PlayerCulture::GetTourismIntoFavorCalculated(const tourism::Player& player) const {
    if (tourism_into_favor.empty()) return 0;
    auto amount = player.GetTourism();
    for (const auto& [tourism, favor] : tourism_into_favor) {
        const auto product = Wrap((Wide{amount} * Q8(favor)) >> 8);
        const auto divisor = Q8(tourism);
        if (!divisor) throw std::invalid_argument("zero tourism divisor");
        amount = Wrap(Wide{product} * 256 / divisor);
    }
    return amount >> 8;
}

// Linux XP2 RVA 0x2a7ca10
void PlayerCulture::SetFavorPerTurnFromBuilding(Int building, Int value) {
    if (building == -1) return;
    for (auto& [type, amount] : building_favor) {
        if (type != building) continue;
        amount = value;
        return;
    }
    building_favor.emplace_back(building, value);
}

// Linux XP2 RVA 0x2a7cab0
Int PlayerCulture::GetFavorPerTurnFromBuilding(Int building) const {
    if (building != -1) {
        for (const auto& [type, value] : building_favor)
            if (type == building) return value;
    }
    return 0;
}

// Linux XP2 RVA 0x2a7cb20
Int PlayerCulture::CalcFavorPerTurnFromCurrentBuildings(
    const tourism::Player& player, Int building_count) const {
    Int total = 0;
    for (Int type = 0; type < building_count; ++type) {
        const auto amount = GetFavorPerTurnFromBuilding(type);
        if (amount <= 0) continue;
        for (const auto& city : player.cities) {
            const auto& buildings = city.record.buildings;
            if (buildings.HasBuilding(type) && !buildings.IsPillaged(type))
                total = Wrap(Wide{total} + amount);
        }
    }
    return total;
}

// Linux XP2 RVA 0x2420870
void PlayerCulture::ChangeModifiedBoost(Int change) {
    modified_boost = Wrap(Wide{modified_boost} + change);
}

// Linux XP2 RVA 0x2a7efa0
GreatWorkObjectTourismModifier::GreatWorkObjectTourismModifier()
    : type(-1), modifier(0), no_tourism(false) {}

PlayerCulture::PlayerCulture(const GameCulture& game)
    : acquired(game.GetNumCivics()), boost_triggered(acquired.size()), progress_q8(acquired.size()) {
    turns_until_dominant.fill(-1);
    for (auto type : game.great_work_object_types) great_work_tourism.emplace_back().type = type;
}

// Linux XP2 RVA 0x2a80080
const initialization::Player& PlayerCulture::GetPlayer() const { return *parent; }

// Linux XP2 RVA 0x2a80c00
initialization::Player& PlayerCulture::EditPlayer() { return *parent; }

// Linux XP2 RVA 0x203b960
std::vector<CivicId>& PlayerCulture::EditCivicQueue() { return queue; }

// Linux XP2 RVA 0x2a71d60
void PlayerCulture::Initialize(initialization::Player& player, const GameCulture& game,
                               policies::PlayerPolicies& state, const policies::Rules& rules) {
    parent = &player;
    owner = GetPlayer().id;
    archive_id = player.IsParticipant() ? 0x170000u | static_cast<std::uint16_t>(owner) : UINT32_MAX;
    Reset(game, state, rules);
}

// Linux XP2 RVA 0x2a71e00
void PlayerCulture::Uninitialize() { archive_id = UINT32_MAX; }

// Linux XP2 RVA 0x2a6f5e0
void PlayerCulture::Reset(const GameCulture& game, policies::PlayerPolicies& state,
                          const policies::Rules& rules) {
    // The native ban vector alone is resized without a preceding clear.
    auto bans = std::move(state.banned);
    state = policies::PlayerPolicies(rules);
    bans.resize(rules.policies.size(), false);
    state.banned = std::move(bans);

    // These bindings live outside the native culture fields being reset.
    PlayerCulture fresh(game);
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
void PlayerCulture::SetCivicCompletedThisTurn(bool value, const Observer& report) {
    completed_this_turn = value;
    if (report) report(Report::civic_completion_changed, no_civic);
}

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

// Linux XP2 RVA 0x2a750f0
void PlayerCulture::SetGovernmentChangeConsidered(bool value, const std::function<void()>& update_blocking) {
    if (government_change_considered == value) return;
    government_change_considered = value;
    if (value) update_blocking();
}

// Linux XP2 RVA 0x2a7d590
bool detail::UnitCivicMatches(const Civic& civic, std::uint32_t hash) { return civic.hash == hash; }

// Linux XP2 RVA 0x2a77f50
bool PlayerCulture::HasCivicsForUnit(const GameCulture& game, Int unit) const {
    if (!Valid(game.unit_civics, unit)) return false;
    const auto& prerequisite = game.unit_civics[unit];
    if (!prerequisite) return true;
    const auto hash = initialization::MakeHash(prerequisite->c_str());
    for (Int i = 0; i < Int(game.definitions.size()); ++i) {
        const auto& civic = game.definitions[i];
        if (civic.present && detail::UnitCivicMatches(civic, hash)) return HasCivic(game, i);
    }
    return true;
}

// Linux XP2 RVA 0x2a7d5d0
bool detail::ImprovementCivicMatches(const Civic& civic, std::uint32_t hash) { return civic.hash == hash; }

// Linux XP2 RVA 0x2a78150
bool PlayerCulture::HasCivicsForImprovement(const GameCulture& game, Int improvement) const {
    if (!Valid(game.improvement_civics, improvement)) return false;
    const auto& prerequisite = game.improvement_civics[improvement];
    if (!prerequisite) return true;
    const auto hash = initialization::MakeHash(prerequisite->c_str());
    for (Int i = 0; i < Int(game.definitions.size()); ++i) {
        const auto& civic = game.definitions[i];
        if (civic.present && detail::ImprovementCivicMatches(civic, hash)) return HasCivic(game, i);
    }
    return true;
}

// Linux XP2 RVA 0x2420a90
void PlayerCulture::SetCultureBombConvertsCity(bool value) { culture_bomb_converts_city = value; }

// Linux XP2 RVA 0x2be5b40
bool PlayerCulture::DoesCultureBombConvertsCity() const { return culture_bomb_converts_city; }

// Linux XP2 RVA 0x2a78750
void PlayerCulture::AddBuildingCultureBombTrigger(Int type, bool capture_owned) {
    culture_bomb_triggers.push_back({type, -1, -1, capture_owned});
}

// Linux XP2 RVA 0x2a787a0
void PlayerCulture::AddDistrictCultureBombTrigger(Int type, bool capture_owned) {
    culture_bomb_triggers.push_back({-1, type, -1, capture_owned});
}

// Linux XP2 RVA 0x2a787f0
void PlayerCulture::AddImprovementCultureBombTrigger(Int type, bool capture_owned) {
    culture_bomb_triggers.push_back({-1, -1, type, capture_owned});
}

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

// Linux XP2 RVA 0x2a78840
void PlayerCulture::RemoveBuildingCultureBombTrigger(Int type, bool capture_owned) {
    RemoveTrigger(culture_bomb_triggers, &CultureBombTrigger::building, type, capture_owned);
}

// Linux XP2 RVA 0x2a788e0
void PlayerCulture::RemoveDistrictCultureBombTrigger(Int type, bool capture_owned) {
    RemoveTrigger(culture_bomb_triggers, &CultureBombTrigger::district, type, capture_owned);
}

// Linux XP2 RVA 0x2a78980
void PlayerCulture::RemoveImprovementCultureBombTrigger(Int type, bool capture_owned) {
    RemoveTrigger(culture_bomb_triggers, &CultureBombTrigger::improvement, type, capture_owned);
}

// Linux XP2 RVA 0x2a78a20
bool PlayerCulture::IsBuildingCultureBombTrigger(Int type, bool* capture_owned) const {
    return FindTrigger(culture_bomb_triggers, type, capture_owned,
        [](const auto& row) { return row.building; });
}

// Linux XP2 RVA 0x2a78aa0
bool PlayerCulture::IsDistrictCultureBombTrigger(const PlayerDistrictProduction& districts,
                                                 Int type, bool* capture_owned) const {
    return FindTrigger(culture_bomb_triggers, type, capture_owned,
        [&](const auto& row) { return districts.GetBuildDistrict(row.district); });
}

// Linux XP2 RVA 0x2a78b50
bool PlayerCulture::IsImprovementCultureBombTrigger(Int type, bool* capture_owned) const {
    return FindTrigger(culture_bomb_triggers, type, capture_owned,
        [](const auto& row) { return row.improvement; });
}

// Linux XP2 RVA 0x2343a00
bool AddCultureBombTrigger::Initialize(const CultureBombTrigger& arguments) {
    trigger = arguments;
    return true;
}

// Linux XP2 RVA 0x2343b30
bool AddCultureBombTrigger::Apply(PlayerCulture& culture) const {
    if (trigger.building != -1) culture.AddBuildingCultureBombTrigger(trigger.building, trigger.capture_owned);
    else if (trigger.district != -1) culture.AddDistrictCultureBombTrigger(trigger.district, trigger.capture_owned);
    else if (trigger.improvement != -1) culture.AddImprovementCultureBombTrigger(trigger.improvement, trigger.capture_owned);
    return true;
}

// Linux XP2 RVA 0x2343ba0
bool AddCultureBombTrigger::Remove(PlayerCulture&) const { return false; }

// Linux XP2 RVA 0x2343bb0
bool AddCultureBombTrigger::SupportsRemove() const { return false; }

// Linux XP2 RVA 0x23d8ae0
bool AllDistrictsCultureBomb::Initialize() { return true; }

// Linux XP2 RVA 0x23d8b00
bool AllDistrictsCultureBomb::Apply(PlayerCulture& culture, std::span<const ZoningDefinition> rows) const {
    for (std::size_t i = 0; i < rows.size(); ++i)
        if (rows[i].present && !rows[i].internal && !rows[i].city_center)
            culture.AddDistrictCultureBombTrigger(static_cast<Int>(i), true);
    return true;
}

// Linux XP2 RVA 0x23d8b80
bool AllDistrictsCultureBomb::Remove(PlayerCulture& culture, std::span<const ZoningDefinition> rows) const {
    for (std::size_t i = 0; i < rows.size(); ++i)
        if (rows[i].present && !rows[i].internal && !rows[i].city_center)
            culture.RemoveDistrictCultureBombTrigger(static_cast<Int>(i), true);
    return true;
}

// Linux XP2 RVA 0x2a73e70
bool PlayerCulture::HasCivic(const GameCulture& game, CivicId id) const {
    return Valid(acquired, id) && game.HasCivic(id) && acquired[id];
}

// Linux XP2 RVA 0x2a76710
bool PlayerCulture::HasBoostBeenTriggered(const GameCulture& game, CivicId id) const {
    return Valid(boost_triggered, id) && game.HasCivic(id) && boost_triggered[id];
}

// Linux XP2 RVA 0x2a73d20
Int PlayerCulture::GetCulturalProgress(const GameCulture& game, CivicId id) const {
    return Valid(progress_q8, id) && game.HasCivic(id) ? progress_q8[id] : 0;
}

// Linux XP2 RVA 0x2a73d00
Int PlayerCulture::GetCultureCost(const GameCulture& game, CivicId id) const {
    return game.GetCivicCost(id);
}

// Linux XP2 RVA 0x2a73c60
Int PlayerCulture::GetTurnsLeft(const GameCulture& game, CivicId id, Int yield_q8) const {
    if (id == no_civic) {
        return -1;
    }
    const auto progress = Wrap(Wide{GetCulturalProgress(game, id)} + overflow_q8);
    return research::ComputeTurnsLeft(GetCultureCost(game, id), progress, yield_q8);
}

// Linux XP2 RVA 0x2036610
Int PlayerCulture::GetTurnsLeft(const GameCulture& game, CivicId id, const CultureInputs& input) const {
    return GetTurnsLeft(game, id, GetCultureYield(input));
}

// Linux XP2 RVA 0x2a73c40
Int PlayerCulture::GetTurnsLeftOnCurrentCivic(const GameCulture& game, const CultureInputs& input) const {
    const auto id = GetProgressingCivic();
    return id == no_civic ? -1 : GetTurnsLeft(game, id, input);
}

// Linux XP2 RVA 0x2a73d90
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
        for (const auto prereq : game.GetCivicPrerequisites(target)) {
            total = Wrap(Wide{total} + self(self, prereq));
        }
        visiting[target] = false;
        const auto turns = GetTurnsLeft(game, target, yield_q8);
        return Wrap(Wide{total} + (turns < 0 ? 10LL * GetCultureCost(game, target) : turns));
    };
    return estimate(estimate, id);
}

// Linux XP2 RVA 0x2a77590
Int PlayerCulture::GetNumCivicsCompleted(const GameCulture& game, bool repeats) const {
    Int count = repeats ? repeated : 0;
    for (std::size_t i = 0; i < game.definitions.size(); ++i) {
        if (HasCivic(game, static_cast<CivicId>(i))) {
            count = Wrap(Wide{count} + 1);
        }
    }
    return count;
}

// Linux XP2 RVA 0x2a77500
Int PlayerCulture::GetPercentCompleteAllCivics(const GameCulture& game) const {
    const auto n = static_cast<Int>(game.definitions.size());
    const auto owned = std::ranges::count_if(game.iteration,
        [&](CivicId id) { return HasCivic(game, id); });
    return n == 0 || owned > n ? 100 : Wrap(owned * 100) / n;
}

// Linux XP2 RVA 0x2a7d540
bool PlayerCulture::IsRemainingCivic(const GameCulture& game, CivicId id) const {
    return Valid(game.definitions, id) && game.definitions[id].present
        && (game.definitions[id].repeatable || !HasCivic(game, id));
}

// Linux XP2 RVA 0x2a77ee0
bool PlayerCulture::MoreCivics(const GameCulture& game) const {
    return std::ranges::any_of(game.iteration, [&](CivicId id) { return IsRemainingCivic(game, id); });
}

// Linux XP2 RVA 0x2a773d0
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

// Linux XP2 RVA 0x2a77300
bool PlayerCulture::CanProgress(const GameCulture& game, CivicId id) const {
    const auto* node = game.GetCivicNode(id);
    return node && node->active && IsCivicRevealed(game, id)
        && (!HasCivic(game, id) || game.definitions[id].repeatable)
        && std::ranges::all_of(game.GetCivicPrerequisites(id), [&](CivicId p) { return HasCivic(game, p); });
}

// Linux XP2 RVA 0x2036530
const std::vector<CivicId>& PlayerCulture::GetCivicQueue() const noexcept { return queue; }

// Linux XP2 RVA 0x2a72420
CivicId PlayerCulture::GetProgressingCivic() const {
    return queue.empty() ? no_civic : queue.front();
}

// Linux XP2 RVA 0x2a73c00
bool PlayerCulture::IsProgressingCivic(CivicId id) const {
    return !queue.empty() && queue.front() == id;
}

// Linux XP2 RVA 0x2a80560
void detail::RemoveByValue(std::vector<CivicId>& queue, CivicId id) {
    const auto found = std::ranges::find(queue, id);
    if (found != queue.end()) queue.erase(found);
}

// Linux XP2 RVA 0x2a80730
void detail::Remove(std::vector<CivicId>& queue, std::span<const CivicId> other) {
    for (const auto id : other) std::erase(queue, id);
}

// Linux XP2 RVA 0x2a73ed0
void PlayerCulture::SetProgressingCivic(const GameCulture& game, CivicId id, InsertMode mode,
    const Observer& report) {
    if (!Valid(game.definitions, id) || !game.definitions[id].present || !game.HasCivic(id)) return;
    const bool available = !HasCivic(game, id) || game.definitions[id].repeatable;
    const bool current = IsProgressingCivic(id);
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
        report(Report::queue_changed, no_civic);
    }
}

// Linux XP2 RVA 0x2a74130
void PlayerCulture::SetProgressingCivic(std::vector<CivicId> incoming, InsertMode mode,
    const Observer& report) {
    if (incoming == queue) return;
    const auto previous = GetProgressingCivic();
    bool publish_front;
    switch (mode) {
    case InsertMode::Replace:
        publish_front = queue.empty() || incoming.empty() || previous != incoming.front();
        queue = std::move(incoming);
        break;
    case InsertMode::Front:
        detail::Remove(queue, incoming);
        queue.insert(queue.begin(), incoming.begin(), incoming.end());
        publish_front = GetProgressingCivic() != previous;
        break;
    case InsertMode::Back:
        detail::Remove(incoming, queue);
        queue.insert(queue.end(), incoming.begin(), incoming.end());
        publish_front = true; // The civic append path always publishes the front.
        break;
    default:
        return;
    }
    if (report) {
        if (publish_front) report(Report::progress_changed, GetProgressingCivic());
        report(Report::queue_changed, no_civic);
    }
}

// Linux XP2 RVA 0x2a9b3b0
detail::Pool::iterator detail::Erase(Pool& pool, std::size_t index) {
    if (index >= pool.size()) return pool.end();
    return pool.erase(pool.begin() + index);
}

// Linux XP2 RVA 0x2a81180
CivicId detail::RemoveAtRandom(Pool& pool, Random& gameplay) {
    if (pool.empty()) throw std::invalid_argument("cannot draw from an empty pool");
    const auto index = gameplay.Get(static_cast<std::uint16_t>(pool.size()));
    const auto selected = pool[index];
    Erase(pool, index);
    return selected.id;
}

// Linux XP2 RVA 0x2a764b0
void PlayerCulture::SetCivic(const GameCulture& game, CivicId id, bool value) {
    CheckStorage(game);
    if (!Valid(acquired, id)) {
        return;
    }
    // The raw civic bit changes before checking graph activity.
    const bool owned = acquired[id];
    acquired[id] = value;
    if (!game.HasCivic(id) || !value) return;
    if (owned && game.definitions[id].present && game.definitions[id].repeatable) {
        repeated = Wrap(Wide{repeated} + 1);
    }
    if (effects) {
        using enum CivicStep;
        if (effects->dispatch) {
            for (const auto step : {player_acquired, ai_gain_civic, unit_costs, district_costs}) {
                effects->dispatch(step, id);
            }
        }
        for (const auto& major : effects->alive_majors) {
            if (major.id != owner && major.team == effects->team
                && !major.culture.HasBoostBeenTriggered(game, id)) {
                major.culture.TriggerBoost(game, id, 6);
            }
        }
        if (effects->dispatch) effects->dispatch(game_acquired, id);
    }
    if (boost_manager) boost_manager->CivicAcquired(owner, id);
    if (game_signals) game_signals->civic_culturevated.Emit(owner, id);
    else if (resources) resources->OnPlayerCivicCulturevated(owner, id);
}

// Linux XP2 RVA 0x2a76d90
bool PlayerCulture::SetCulturalProgress(const GameCulture& game, CivicId id, Int value_q8,
    const TourismWorld* tourism, const Observer& report) {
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
                - (tourism ? GetTotalTouristsFromMyCiv(game, *tourism) : total_tourists_from_my_civ))
            : 0;
    }
    if (capped < cost) {
        if (report) report(Report::progress_changed, id);
        CheckGovernmentNotifications(report);
        return false;
    }

    SetCivic(game, id, true);
    progress_q8[id] = 0;
    if (report) {
        report(Report::completed, id);
        report(Report::completed_notification, id);
    }
    completed_this_turn = true;
    completed_civic = id;
    if (IsProgressingCivic(id)) {
        const auto next = std::find_if_not(queue.begin() + 1, queue.end(),
            [&](CivicId queued) { return HasCivic(game, queued); });
        queue.erase(queue.begin(), next);
    }
    CheckGovernmentNotifications(report);
    return true;
}

// Linux XP2 RVA 0x2a72450
bool PlayerCulture::ChangeCulturalProgress(const GameCulture& game, CivicId id, Int delta_q8,
    const TourismWorld* tourism, const Observer& report) {
    CheckStorage(game);
    if (!Valid(progress_q8, id) || !game.HasCivic(id)
        || (HasCivic(game, id) && !game.definitions[id].repeatable)) {
        overflow_q8 = Wrap(Wide{overflow_q8} + delta_q8);
        if (report) report(Report::culture_changed, -1);
        return false;
    }
    const Int next = Wrap(Wide{progress_q8[id]} + delta_q8);
    const Int cost = Q8(GetCultureCost(game, id));
    if (next > cost) {
        overflow_q8 = Wrap(Wide{next} - cost);
    }
    return SetCulturalProgress(game, id, next, tourism, report);
}

// Linux XP2 RVA 0x2a774c0
bool PlayerCulture::ChangeCurrentCulturalProgress(const GameCulture& game, Int delta_q8) {
    return ChangeCulturalProgress(game, GetProgressingCivic(), delta_q8);
}

// Linux XP2 RVA 0x2a804e0
Int PlayerCulture::GetCultureRateChange() const {
    return culture_rate_change_q8;
}

// Linux XP2 RVA 0x2a73ba0
void PlayerCulture::SetCultureRateChange(Int value_q8, const Observer& report) {
    if (culture_rate_change_q8 == value_q8) return;
    culture_rate_change_q8 = value_q8;
    if (report) report(Report::culture_changed, -1);
}

// Linux XP2 RVA 0x2b35540
void PlayerCulture::ChangeCultureRateChange(Int delta_q8, const Observer& report) {
    SetCultureRateChange(Wrap(Wide{GetCultureRateChange()} + delta_q8), report);
}

// Linux XP2 RVA 0x2a736e0
GameAttribute PlayerCulture::CalculateCultureYield(const CultureInputs& input) const {
    GameAttribute result;
    if (input.in_anarchy) return result;
    Wide base = 0;
    if (input.cities.empty()) {
        for (auto value : input.cities_q8) base = Wrap(base + value);
    } else {
        for (const auto* city : input.cities) {
            base = Wrap(base + city->GetYield(city->rules.defs.types.culture));
        }
    }
    base += Wide{input.beliefs_q8} + input.tokens_q8 + input.tributaries_q8;
    base += Wide{Q8(input.delegations)} + Q8(input.embassies) + GetCultureRateChange();
    result.base.total_q8 = Wrap(base);
    auto& modifier = result.modifier.total_q8;
    modifier = Wrap(Wide{input.tributaries_percent_q8} + input.great_people_percent_q8);
    const Int before_alliances = result.Value();
    if (before_alliances != 0) {
        const Int numerator = Wrap(100LL * input.alliances_q8);
        modifier = Wrap(Wide{modifier} + Wide{numerator} * 256 / before_alliances);
    }
    return result;
}

// Linux XP2 RVA 0x2a723d0
Int PlayerCulture::GetCultureYield(const CultureInputs& input) const {
    return CalculateCultureYield(input).Value();
}

// Linux XP2 RVA 0x27cb420
bool PlayerCulture::IsInAnarchy(const policies::PlayerPolicies& state) {
    return state.anarchy_end >= 0;
}

// Linux XP2 RVA 0x2a803f0
void PlayerCulture::EndAnarchy(policies::PlayerPolicies& state) {
    state.anarchy_end = -1;
}

// Linux XP2 RVA 0x2a734c0
void PlayerCulture::CheckGovernmentNotifications(const Observer& report) const {
    if (report) {
        report(Report::consider_government, -1);
        report(Report::fill_civic_slot, -1);
    }
}

void PlayerCulture::CheckContext(const GameCulture& game, const CultureTurn& input) const {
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
void PlayerCulture::DoCulture(const GameCulture& game, const CultureTurn& input) {
    CheckContext(game, input);
    const auto* context = input.context;
    auto* state = input.policies;
    const auto* world = input.tourism;
    const auto& report = input.report;
    const Int turn = context ? context->turn : input.turn;
    if (world) SetLastTurnStaycationers(GetStaycationers());
    completed_civic = no_civic;
    government_change_considered = false;
    if (state && IsInAnarchy(*state) && turn >= state->anarchy_end) {
        EndAnarchy(*state);
        if (report) report(Report::anarchy_ended, -1);
        completed_this_turn = true;
        state->SetCurrentGovernment(*context, state->pending, input.policy_signal, report);
    }

    auto sources = input.yield;
    if (state) sources.in_anarchy = IsInAnarchy(*state);
    const Int available = Wrap(Wide{GetCultureYield(sources)} + overflow_q8);
    overflow_q8 = 0;
    const auto current = GetProgressingCivic();
    if (current != no_civic) {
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
        report(Report::choose_civic, -1);
        report(Report::culture_turn, -1);
    }
}

// Linux XP2 RVA 0x2a81400
void PlayerCulture::ChangeStaycationers(Int delta) {
    staycationers = Wrap(Wide{staycationers} + delta);
}

// Linux XP2 RVA 0x2a81510
Int PlayerCulture::GetLastTurnStaycationers() const {
    return last_turn_staycationers;
}

// Linux XP2 RVA 0x2a803d0
void PlayerCulture::SetLastTurnStaycationers(Int value) {
    last_turn_staycationers = value;
}

// Linux XP2 RVA 0x2a81520
Int PlayerCulture::GetLastTurnTouristsTo() const {
    return last_turn_tourists_to;
}

// Linux XP2 RVA 0x2a80410
void PlayerCulture::SetLastTurnTouristsTo(Int value) {
    last_turn_tourists_to = value;
}

// Linux XP2 RVA 0x2a79410
Int PlayerCulture::GetTourismModifier() const {
    return std::max(-100, tourism_modifier);
}

// Linux XP2 RVA 0x2a79430
void PlayerCulture::ChangeTourismModifier(Int delta) {
    tourism_modifier = Wrap(Wide{tourism_modifier} + delta);
}

// Linux XP2 RVA 0x2a7d610
bool TourismLocation::MatchesPlot(Int index) const { return plot == index; }

// Linux XP2 RVA 0x2a7de10
bool TourismLocation::MatchesVisitorPlot(Int index) const { return plot == index; }

// Linux XP2 RVA 0x2a79df0
Int PlayerCulture::GetTouristsAt(Int plot) const {
    for (const auto& location : locations)
        if (location.MatchesVisitorPlot(plot)) return location.visitors.value_or(0);
    return 0;
}

// Linux XP2 RVA 0x2a79c70
void PlayerCulture::AddTourismAtPlot(Int plot, Int amount) {
    const Int value = WholePercent(amount, 100LL + GetTourismModifier());
    const auto found = std::ranges::find_if(locations, [=](const auto& location) {
        return location.MatchesPlot(plot);
    });
    if (found == locations.end()) {
        locations.push_back({plot, value});
    } else {
        found->tourism = Wrap(Wide{found->tourism} + value);
    }
}

// Linux XP2 RVA 0x2a725c0
void PlayerCulture::RecordTourism(const TourismWorld& world) {
    for (const auto& city : world.cities) {
        if (city.live) city.live->RecordTourism();
        else if (city.record) city.record(*this);
    }
    if (world.parks) world.parks->RecordTourismFromParks(world.owner.id);
    else if (world.record_parks) world.record_parks(*this);
}

// Linux XP2 RVA 0x2a78be0
Int PlayerCulture::ComputeTourismOn(const GameCulture& game, const TourismWorld& world,
    const Major& other) const {
    Int total = 0;
    for (const auto& city : world.cities) {
        Int religious = city.live ? city.live->GetReligiousTourism() : city.religious;
        if (religious > 0) {
            const Int reduction = other.culture.GetReligiousTourismReduction();
            if (reduction > 0 && !IsAlwaysFullReligiousTourism()) {
                religious = WholePercent(religious, 100LL - reduction);
            }
            if (world.religion_created != -1 && other.majority_religion != -1
                && world.religion_created != other.majority_religion) {
                religious = WholePercent(religious, 100LL - game.different_religion_reduction);
            }
        }
        const Int nonreligious = city.live ? city.live->GetNonreligiousTourism() : city.nonreligious;
        Int amount = Wrap(Wide{religious} + nonreligious);
        if (amount <= 0) continue;
        const auto* culture = city.live ? &city.live->record.GetCulture() : nullptr;
        const Int era = culture ? culture->GetMinEraEnhancedTourism() : city.min_era;
        if (Valid(game.eras, era) && Valid(game.eras, other.era)
            && game.eras[other.era].chronology >= game.eras[era].chronology) {
            const Int rate = culture ? culture->GetEnhancedTourismModifier() : city.enhanced_percent;
            amount = WholePercent(amount, 100LL + rate);
        }
        total = Wrap(Wide{total} + Q8(amount));
    }
    if (total > 0) {
        Wide modifier = 0;
        if (other.trade_route) modifier += Wide{game.trade_route_bonus} + GetExtraTradeRouteTourismModifier();
        if (other.open_borders_from) modifier += game.open_borders_bonus;
        const auto& owner = world.owner;
        if (owner.government != -1 && other.government != -1 && owner.government != other.government) {
            const Int combined = Wrap(Wide{owner.intolerance} + other.intolerance);
            modifier += Wide{combined} * game.conflicting_government_multiplier;
        }
        modifier += std::max(0, world.monopoly_bonus.value_or(0));
        const Int change = std::max(-100, Wrap(modifier - other.culture.GetOverallTourismReduction()));
        // The Q8 product is narrowed before the division by 100.
        total = Wrap((Wide{total} * Q8(Wrap(100LL + change))) >> 8) / 100;
    }
    return Wrap(Wide{total} + alliance_tourism_q8);
}

// Linux XP2 RVA 0x2a79450
Int PlayerCulture::GetTourismOn(Int player) const {
    return player >= 0 && player < 22 ? tourism_on_q8[player] : 0;
}

// Linux XP2 RVA 0x2a790d0
void PlayerCulture::ChangeTourismOn(Int player, Int delta_q8) {
    if (player >= 0 && player < 22) {
        tourism_on_q8[player] = Wrap(Wide{tourism_on_q8[player]} + delta_q8);
    }
}

// Linux XP2 RVA 0x27cb520
Int PlayerCulture::GetTouristsFrom(Int player) const {
    return tourists_from.at(player);
}

// Linux XP2 RVA 0x2a79960
Int PlayerCulture::GetTheoreticalTouristsFrom(const GameCulture& game, const TourismWorld& world,
    const Major& origin) const {
    Int total = 0;
    if (world.ever_alive_majors <= 0 || game.tourism_to_move_citizen < 0) return 0;
    for (const auto& destination : world.alive_majors) {
        if (destination.id == origin.id || !origin.met.test(destination.id)) continue;
        if (game.tourism_to_move_citizen == 0) {
            throw std::invalid_argument("zero tourism divisor");
        }
        const Int tourism = destination.culture.GetTourismOn(origin.id) >> 8;
        total = Wrap(Wide{total} + tourism / game.tourism_to_move_citizen / world.ever_alive_majors);
    }
    return total;
}

// Linux XP2 RVA 0x2a791b0
Int PlayerCulture::ComputeTouristsFrom(const GameCulture& game, const TourismWorld& world,
    const Major& origin) const {
    if (game.culture_per_citizen <= 0 || game.tourism_to_move_citizen <= 0
        || world.ever_alive_majors <= 0) return 0;
    const Int citizens = (origin.culture.GetLifetimeCulture() >> 8) / game.culture_per_citizen;
    const Int demand = GetTheoreticalTouristsFrom(game, world, origin);
    const Int count = (GetTourismOn(origin.id) >> 8) / game.tourism_to_move_citizen
        / world.ever_alive_majors;
    return citizens < demand ? Wrap(Wide{count} * citizens) / std::max(1, demand) : count;
}

// Linux XP2 RVA 0x2a77240
Int PlayerCulture::GetTotalTouristsFromMyCiv(const GameCulture& game, const TourismWorld& world) const {
    Int total = 0;
    for (const auto& destination : world.alive_majors) {
        if (destination.id != world.owner.id && world.owner.met.test(destination.id)) {
            total = Wrap(Wide{total} + destination.culture.ComputeTouristsFrom(game, world, world.owner));
        }
    }
    return total;
}

// Linux XP2 RVA 0x2a79140
void PlayerCulture::RecomputeTourismOn(const GameCulture& game, const TourismWorld& world,
    const Major& other) {
    const Int next = ComputeTouristsFrom(game, world, other);
    const Int previous = GetTouristsFrom(other.id);
    tourists_from.at(other.id) = next;
    other.culture.ChangeStaycationers(Wrap(Wide{previous} - next));
}

// Linux XP2 RVA 0x2a726a0
void PlayerCulture::ApplyTourism(const GameCulture& game, const TourismWorld& world) {
    for (const auto& other : world.alive_majors) {
        if (!world.owner.met.test(other.id)) continue;
        alliance_tourism_q8 = world.alliances_q8;
        ChangeTourismOn(other.id, ComputeTourismOn(game, world, other));
        RecomputeTourismOn(game, world, other);
    }
}

// Linux XP2 RVA 0x2a7dae0
bool TourismLocation::HigherTourism(const TourismLocation& first, const TourismLocation& second) {
    return first.tourism > second.tourism;
}

// The order of tied plots affects which plots receive the remaining tourists.
// Linux XP2 RVA 0x2a7d620
void TourismLocation::Sort(std::span<TourismLocation> plots) {
    c6::detail::SortTourismEntries(plots, HigherTourism);
}

// Linux XP2 RVA 0x2a727f0
void PlayerCulture::DistributeTourists(const TourismWorld& world) {
    Int total = 0;
    for (auto& location : locations) {
        location.visitors.reset();
        location.visitor_player = -1;
        location.other_visitors.clear();
        total = Wrap(Wide{total} + location.tourism);
    }
    Int tourists = 0;
    for (const auto& other : world.alive_majors) {
        if (other.id != world.owner.id) tourists = Wrap(Wide{tourists} + GetTouristsFrom(other.id));
    }
    if (total <= 0 || tourists <= 0) return;
    TourismLocation::Sort(locations);
    Int left = tourists;
    for (auto& location : locations) {
        const Int share = Wrap(Wide{location.tourism} * tourists + total / 2) / total;
        location.visitors = std::clamp(share, 1, left);
        left -= *location.visitors;
        if (left == 0) return;
    }
    *locations.front().visitors += left;
}

// Linux XP2 RVA 0x2a73080
Int PlayerCulture::GetTouristsTo(const TourismWorld& world) const {
    Int total = 0;
    for (const auto& other : world.alive_majors) {
        if (other.id != world.owner.id && world.owner.met.test(other.id)) {
            total = Wrap(Wide{total} + GetTouristsFrom(other.id));
        }
    }
    return total;
}

// Linux XP2 RVA 0x20de340
bool PlayerCulture::IsDominantOver(Int player) const {
    return dominant_over.at(player);
}

// Linux XP2 RVA 0x2a814e0
void PlayerCulture::SetDominantOver(Int player, bool value) {
    dominant_over.at(player) = value;
}

// Linux XP2 RVA 0x27cb540
Int PlayerCulture::GetTurnsUntilDominant(Int player) const {
    return turns_until_dominant.at(player);
}

// Linux XP2 RVA 0x2a814b0
void PlayerCulture::SetTurnsUntilDominant(Int player, Int turns) {
    turns_until_dominant.at(player) = turns;
}

// Linux XP2 RVA 0x2a792e0
Int PlayerCulture::ComputeTurnsUntilDominant(const TourismWorld& world, const Major& other) const {
    const Int previous = other.culture.GetLastTurnStaycationers();
    const Int current = other.culture.GetStaycationers();
    const Int last = GetLastTurnTouristsTo();
    const Int tourists = GetTouristsTo(world);
    const Int rate = Wrap(Wide{previous} - current + tourists - last);
    if (last <= 0 || rate <= 0) return -1;
    return Wrap(1LL + Wrap(Wide{current} + 1 - tourists) / rate);
}

// Linux XP2 RVA 0x2a79360
Int PlayerCulture::GetTurnsUntilVictory(const TourismWorld& world) const {
    Int result = -1;
    for (const auto& other : world.alive_majors) {
        if (other.team == world.owner.team) continue;
        const Int turns = GetTurnsUntilDominant(other.id);
        if (turns == -1) return -1;
        result = std::max(result, turns);
    }
    return result;
}

// Linux XP2 RVA 0x2a72a70
void PlayerCulture::CheckForDominance(const TourismWorld& world, const Observer& report) {
    const Int tourists = GetTouristsTo(world);
    for (const auto& other : world.alive_majors) {
        const Int id = other.id;
        if (other.team == world.owner.team || !world.owner.met.test(id)) {
            SetDominantOver(id, false);
            SetTurnsUntilDominant(id, -1);
            continue;
        }
        const Int domestic = other.culture.GetStaycationers();
        if (tourists > domestic) {
            SetTurnsUntilDominant(id, 0);
            if (IsDominantOver(id)) continue;
            SetDominantOver(id, true);
            if (report) {
                report(Report::my_dominant_culture, id);
                report(Report::other_dominant_culture, id);
            }
        } else if (tourists < domestic) {
            SetDominantOver(id, false);
            SetTurnsUntilDominant(id, std::max(-1, ComputeTurnsUntilDominant(world, other)));
        }
        // Equality preserves both stored fields.
    }
    if (!world.game_present || world.winning_team || !world.culture_victory_enabled) return;
    const Int turns = GetTurnsUntilVictory(world);
    if (turns < 0 || turns > 10 || !report) return;
    report(Report::my_victory_soon, -1);
    for (const auto& other : world.alive_majors) {
        if (world.owner.met.test(other.id)) report(Report::other_victory_soon, other.id);
    }
}

// Linux XP2 RVA 0x2a71e10 (partial, resolved civic phase)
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

// Linux XP2 RVA 0x2a736c0
void PlayerCulture::DoEndTurn() {
    completed_this_turn = false;
}

// Linux XP2 RVA 0x2a794e0
void PlayerCulture::OnPlayerCivicCulturevated(const GameCulture& game, CivicId id,
    PlayerKind source, PlayerKind recipient, std::span<const PlayerCulture> alive_majors,
    const initialization::Initializer* live) {
    if (source != PlayerKind::Major || HasCivic(game, id) || recipient != PlayerKind::Other) {
        return;
    }
    const auto count = live ? live->GetAliveMajors().size() : alive_majors.size();
    const auto needed = std::max<std::size_t>(1, (count + 1) / 2);
    const auto known = live
        ? std::ranges::count_if(live->GetAliveMajors(), [&](Int major) {
              const auto* state = live->players.at(major).GetCulture();
              return state && state->HasCivic(game, id);
          })
        : std::ranges::count_if(alive_majors,
              [&](const PlayerCulture& player) { return player.HasCivic(game, id); });
    if (static_cast<std::size_t>(known) >= needed) {
        SetCulturalProgress(game, id, Q8(GetCultureCost(game, id) - 1));
    }
}

// Linux XP2 RVA 0x2a77600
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
    return CanTriggerThisBoost(game, *boost, techs, player_techs, unique_districts_available);
}

// Linux XP2 RVA 0x2842910
bool PlayerCulture::CanTriggerThisBoost(const GameCulture& game, const Boost& boost,
    const research::GameTechs& techs, const research::PlayerTechs& player_techs,
    Int unique_districts_available) const {
    const auto known = [&](research::TechId tech) { return player_techs.HasTech(techs, tech); };
    for (const auto& requirement : boost.requirements) {
        if ((requirement.tech != research::no_tech && !known(requirement.tech))
            || (requirement.civic != no_civic && !HasCivic(game, requirement.civic))) {
            return false;
        }
    }
    if (boost.boosting_tech != research::no_tech) {
        return !known(boost.boosting_tech)
            && std::ranges::all_of(techs.GetTechPrerequisites(boost.boosting_tech), known);
    }
    if (boost.boost_kind != 33) return true;
    if (const auto* districts = parent ? GetPlayer().GetDistricts() : nullptr) {
        const score::Player stats{.zoning = districts};
        return stats.GetNumUniqueDistrictsAvailable(true) >= boost.num_items;
    }
    return unique_districts_available >= boost.num_items;
}

// Linux XP2 RVA 0x2a76770
void PlayerCulture::TriggerBoost(const GameCulture& game, CivicId id, Int source) {
    CheckStorage(game);
    if (!Valid(boost_triggered, id) || !game.HasCivic(id) || HasBoostBeenTriggered(game, id)
        || HasCivic(game, id)) {
        return;
    }

    boost_triggered[id] = true;
    const Int before = GetCulturalProgress(game, id);
    const auto boost = std::ranges::find(game.boosts, id, &Boost::civic);
    if (boost == game.boosts.end()) {
        return;
    }
    if (effects && effects->boost) {
        effects->boost(BoostReport::triggered, id, before >> 8, source);
        effects->boost(BoostReport::notification, id, before >> 8, source);
    }
    if (effects && effects->game_present && effects->dispatch) {
        effects->dispatch(CivicStep::game_boosted, id);
    }
    const Int cost = Q8(GetCultureCost(game, id));
    if (cost <= 0) {
        return;
    }
    // Convert the whole nominal award back to a truncated Q8 ratio first.
    const Int ratio = Wrap(Wide{Q8(game.GetBoostValue(*boost))} * 256 / cost);
    const Int percent = Wrap(Wide{ratio} * 100 + Q8(GetModifiedBoost()));
    const Int award = Q8(Scale(cost, percent) >> 8);
    const Int remaining = Wrap(Wide{cost} - before);
    if (effects) {
        ChangeCulturalProgress(game, id, std::min(remaining, award), effects->tourism, effects->report);
    } else {
        ChangeCulturalProgress(game, id, std::min(remaining, award));
    }
}

// Linux XP2 RVA 0x2a776e0
void PlayerCulture::ReverseBoost(const GameCulture& game, CivicId id) {
    CheckStorage(game);
    if (!Valid(boost_triggered, id)) {
        throw std::invalid_argument("reversing an inspiration requires a valid civic index");
    }
    boost_triggered[id] = false;
    SetCulturalProgress(game, id, 0);
}

detail::Pool PlayerCulture::BoostCandidates(const GameCulture& game, Int first, Int last) const {
    CheckStorage(game);
    detail::Pool pool;
    if (!Valid(game.eras, first) || !Valid(game.eras, last)) return pool;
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
void PlayerCulture::GrantRandomBoostsByEra(const GameCulture& game, Int count,
    Int first, Int last, Random& gameplay) {
    auto pool = BoostCandidates(game, first, last);
    for (Int n = 0; n < count && !pool.empty(); ++n) {
        TriggerBoost(game, detail::RemoveAtRandom(pool, gameplay), 2);
    }
}

// Linux XP2 RVA 0x2a779e0
void PlayerCulture::GrantRandomBoostGoodyHut(const GameCulture& game, Int count, Random& gameplay,
    Int source) {
    Int earliest = -1;
    for (const auto id : game.iteration) {
        if (!Valid(game.definitions, id) || !game.definitions[id].present
            || HasCivic(game, id) || HasBoostBeenTriggered(game, id)) continue;
        const auto& definition = game.definitions[id];
        const auto era = definition.era;
        // The first pass counts even null references. The pool requires a live one.
        if (Valid(game.eras, era)
            && (earliest == -1 || game.eras[era].chronology < game.eras[earliest].chronology)
            && (definition.boost_refs ? !definition.boost_refs->empty() : game.HasBoost(id))) {
            earliest = era;
        }
    }
    auto pool = BoostCandidates(game, earliest, earliest);
    for (Int n = 0; n < count && !pool.empty(); ++n) {
        const auto id = detail::RemoveAtRandom(pool, gameplay);
        if (!HasBoostBeenTriggered(game, id)) TriggerBoost(game, id, source);
    }
}

// Linux XP2 RVA 0x2a77cc0
void PlayerCulture::GrantRandomCivics(const GameCulture& game, Int count, Random& gameplay,
    const CultureTurn& input) {
    CheckContext(game, input);
    detail::Pool pool;
    for (const auto id : game.iteration) {
        if (Valid(game.definitions, id) && game.definitions[id].present
            && !HasCivic(game, id) && CanProgress(game, id)) pool.push_back({id, 1});
    }
    for (Int n = 0; n < count && !pool.empty(); ++n) {
        const auto id = detail::RemoveAtRandom(pool, gameplay);
        if (!HasCivic(game, id)) {
            SetCulturalProgress(game, id, Q8(GetCultureCost(game, id)), input.tourism, input.report);
        }
    }
    if (input.policies) input.policies->ObsoletePolicies(*input.context, input.policy_signal, input.report);
}

// Linux XP2 RVA 0x2a77e50
void PlayerCulture::SetNumFreeCivicBoostOnNewEra(const GameCulture& game, Int change,
    bool immediate, Int player_era, Random& gameplay) {
    CheckStorage(game);
    free_boosts_on_new_era = Wrap(Wide{free_boosts_on_new_era} + change);
    if (immediate && change > 0 && player_era != -1) {
        GrantRandomBoostsByEra(game, change, player_era, player_era, gameplay);
    }
}

}  // namespace c6::civics

#if 0 // XP2 scaffold
// GameCore::Definition::Civic
// XP2 pending 0x2228540
c6::civics::Civic::Civic() {
    throw "TODO: reconstruct 0x2228540";
}
// XP2 pending 0x22799e0
c6::civics::Civic::~Civic() {
    throw "TODO: reconstruct 0x22799e0";
}
// XP2 pending 0x2279ac0
c6::civics::Civic::~Civic() {
    throw "TODO: reconstruct 0x2279ac0";
}
// XP2 pending 0x210bf90
int32 c6::civics::Civic::GetDatabaseRowId() const {
    throw "TODO: reconstruct 0x210bf90";
}
// XP2 pending 0x22286a0
void c6::civics::Civic::SetDatabaseRowId(int32 rowId) {
    throw "TODO: reconstruct 0x22286a0";
}
// XP2 pending 0x1fccdd0
uint32 c6::civics::Civic::GetCollectionIndex() const {
    throw "TODO: reconstruct 0x1fccdd0";
}
// XP2 pending 0x22b5ec0
void c6::civics::Civic::SetCollectionIndex(uint32 index) {
    throw "TODO: reconstruct 0x22b5ec0";
}
// XP2 pending 0x20172a0
uint32 c6::civics::Civic::GetTypeHash() const {
    throw "TODO: reconstruct 0x20172a0";
}
// XP2 pending 0x231b2a0
const char * c6::civics::Civic::GetTypeName() const {
    throw "TODO: reconstruct 0x231b2a0";
}
// XP2 pending 0x21ef140
void c6::civics::Civic::SetAdvisorType(const char * advisorType) {
    throw "TODO: reconstruct 0x21ef140";
}
// XP2 pending 0x2832d40
bool c6::civics::Civic::IsBarbarianFree() const {
    throw "TODO: reconstruct 0x2832d40";
}
// XP2 pending 0x22286b0
void c6::civics::Civic::SetIsBarbarianFree(bool barbarianFree) {
    throw "TODO: reconstruct 0x22286b0";
}
// XP2 pending 0x1fcebc0
const char * c6::civics::Civic::GetCivicType() const {
    throw "TODO: reconstruct 0x1fcebc0";
}
// XP2 pending 0x297acd0
uint32 c6::civics::Civic::GetCivicTypeHash() const {
    throw "TODO: reconstruct 0x297acd0";
}
// XP2 pending 0x20a0e60
int32 c6::civics::Civic::GetCost() const {
    throw "TODO: reconstruct 0x20a0e60";
}
// XP2 pending 0x22286c0
void c6::civics::Civic::SetCost(int32 cost) {
    throw "TODO: reconstruct 0x22286c0";
}
// XP2 pending 0x21ef1e0
void c6::civics::Civic::SetDescription(const char * description) {
    throw "TODO: reconstruct 0x21ef1e0";
}
// XP2 pending 0x2baaa90
bool c6::civics::Civic::IsEmbarkAll() const {
    throw "TODO: reconstruct 0x2baaa90";
}
// XP2 pending 0x22286d0
void c6::civics::Civic::SetIsEmbarkAll(bool embarkAll) {
    throw "TODO: reconstruct 0x22286d0";
}
// XP2 pending 0x2baaaa0
const char * c6::civics::Civic::GetEmbarkUnitType() const {
    throw "TODO: reconstruct 0x2baaaa0";
}
// XP2 pending 0x21ef240
void c6::civics::Civic::SetEmbarkUnitType(const char * embarkUnitType) {
    throw "TODO: reconstruct 0x21ef240";
}
// XP2 pending 0x21e3a60
const char * c6::civics::Civic::GetEraType() const {
    throw "TODO: reconstruct 0x21e3a60";
}
// XP2 pending 0x21ef2a0
void c6::civics::Civic::SetEraType(const char * eraType) {
    throw "TODO: reconstruct 0x21ef2a0";
}
// XP2 pending 0x21e3a50
const char * c6::civics::Civic::GetName() const {
    throw "TODO: reconstruct 0x21e3a50";
}
// XP2 pending 0x21ef2c0
void c6::civics::Civic::SetName(const char * name) {
    throw "TODO: reconstruct 0x21ef2c0";
}
// XP2 pending 0x2035480
bool c6::civics::Civic::IsRepeatable() const {
    throw "TODO: reconstruct 0x2035480";
}
// XP2 pending 0x22286e0
void c6::civics::Civic::SetIsRepeatable(bool repeatable) {
    throw "TODO: reconstruct 0x22286e0";
}
// XP2 pending 0x22286f0
void c6::civics::Civic::SetUITreeRow(const GameCore::Optional<int> & uITreeRow) {
    throw "TODO: reconstruct 0x22286f0";
}
// XP2 pending 0x1fcc9f0
const GameCore::Definition::BoostReferenceCollection & c6::civics::Civic::GetBoostCollectionRef() const {
    throw "TODO: reconstruct 0x1fcc9f0";
}
// XP2 pending 0x2288020
void c6::civics::Civic::SetBoostCollectionRef(GameCore::Definition::BoostReferenceCollection && boostCollectionRef) {
    throw "TODO: reconstruct 0x2288020";
}
// XP2 pending 0x21d5620
const GameCore::Definition::BuildingReferenceCollection & c6::civics::Civic::GetBuildingCollectionReference() const {
    throw "TODO: reconstruct 0x21d5620";
}
// XP2 pending 0x22880e0
void c6::civics::Civic::SetBuildingCollectionReference(GameCore::Definition::BuildingReferenceCollection && buildingCollectionReference) {
    throw "TODO: reconstruct 0x22880e0";
}
// XP2 pending 0x21d5630
const GameCore::Definition::DistrictReferenceCollection & c6::civics::Civic::GetDistrictCollectionReference() const {
    throw "TODO: reconstruct 0x21d5630";
}
// XP2 pending 0x2288370
void c6::civics::Civic::SetDistrictCollectionReference(GameCore::Definition::DistrictReferenceCollection && districtCollectionReference) {
    throw "TODO: reconstruct 0x2288370";
}
// XP2 pending 0x20de400
const GameCore::Definition::Era * c6::civics::Civic::GetEraReference() const {
    throw "TODO: reconstruct 0x20de400";
}
// XP2 pending 0x2288430
void c6::civics::Civic::SetEraReference(const GameCore::Definition::Era * eraReference) {
    throw "TODO: reconstruct 0x2288430";
}
// XP2 pending 0x20363d0
const GameCore::Definition::GovernmentReferenceCollection & c6::civics::Civic::GetGovernmentCollection() const {
    throw "TODO: reconstruct 0x20363d0";
}
// XP2 pending 0x2288720
void c6::civics::Civic::SetGovernmentCollection(GameCore::Definition::GovernmentReferenceCollection && governmentCollection) {
    throw "TODO: reconstruct 0x2288720";
}
// XP2 pending 0x2288aa0
void c6::civics::Civic::SetImprovementTourismCollection(GameCore::Definition::Improvement_TourismReferenceCollection && improvementTourismCollection) {
    throw "TODO: reconstruct 0x2288aa0";
}
// XP2 pending 0x2288b60
void c6::civics::Civic::SetMandatoryObsoleteCivicCollection(GameCore::Definition::UnitReferenceCollection && mandatoryObsoleteCivicCollection) {
    throw "TODO: reconstruct 0x2288b60";
}
// XP2 pending 0x2288b90
void c6::civics::Civic::SetObsoleteCivicCollection(GameCore::Definition::UnitReferenceCollection && obsoleteCivicCollection) {
    throw "TODO: reconstruct 0x2288b90";
}
// XP2 pending 0x2036490
const GameCore::Definition::PolicyReferenceCollection & c6::civics::Civic::GetPolicyCollection() const {
    throw "TODO: reconstruct 0x2036490";
}
// XP2 pending 0x2288e20
void c6::civics::Civic::SetPolicyCollection(GameCore::Definition::PolicyReferenceCollection && policyCollection) {
    throw "TODO: reconstruct 0x2288e20";
}
// XP2 pending 0x25200d0
const GameCore::Definition::CivicPrereqReferenceCollection & c6::civics::Civic::GetPrereqCivicCollection() const {
    throw "TODO: reconstruct 0x25200d0";
}
// XP2 pending 0x22891a0
void c6::civics::Civic::SetPrereqCivicCollection(GameCore::Definition::CivicPrereqReferenceCollection && prereqCivicCollection) {
    throw "TODO: reconstruct 0x22891a0";
}
// XP2 pending 0x2289520
void c6::civics::Civic::SetStartingCivicCollection(GameCore::Definition::StartingCivicReferenceCollection && startingCivicCollection) {
    throw "TODO: reconstruct 0x2289520";
}
// XP2 pending 0x21d55d0
const GameCore::Definition::UnitReferenceCollection & c6::civics::Civic::GetUnitCollection() const {
    throw "TODO: reconstruct 0x21d55d0";
}
// XP2 pending 0x22895e0
void c6::civics::Civic::SetUnitCollection(GameCore::Definition::UnitReferenceCollection && unitCollection) {
    throw "TODO: reconstruct 0x22895e0";
}
// XP2 pending 0x231b270
void c6::civics::Civic::ResolveProperties(Database::IDatabaseQuery1 * pQuery) {
    throw "TODO: reconstruct 0x231b270";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civic>
// XP2 pending 0x22466d0
c6::civics::GameCulture::DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x22466d0";
}
// XP2 pending 0x2249a70
c6::civics::GameCulture::~DefinitionCollectionWithTypeIndex() {
    throw "TODO: reconstruct 0x2249a70";
}
// XP2 pending 0x229ef40
void c6::civics::GameCulture::clear() {
    throw "TODO: reconstruct 0x229ef40";
}
// XP2 pending 0x22b5e90
void c6::civics::GameCulture::reserve(uint32_t count) {
    throw "TODO: reconstruct 0x22b5e90";
}
// XP2 pending 0x22b5ed0
void c6::civics::GameCulture::push_back(GameCore::Definition::Civic * value) {
    throw "TODO: reconstruct 0x22b5ed0";
}
// XP2 pending 0x2287d40
c6::civics::GameCulture::iterator c6::civics::GameCulture::begin() {
    throw "TODO: reconstruct 0x2287d40";
}
// XP2 pending 0x203b150
c6::civics::GameCulture::const_iterator c6::civics::GameCulture::begin() const {
    throw "TODO: reconstruct 0x203b150";
}
// XP2 pending 0x2287d50
c6::civics::GameCulture::iterator c6::civics::GameCulture::end() {
    throw "TODO: reconstruct 0x2287d50";
}
// XP2 pending 0x203b160
c6::civics::GameCulture::const_iterator c6::civics::GameCulture::end() const {
    throw "TODO: reconstruct 0x203b160";
}
// XP2 pending 0x1fcc9d0
const GameCore::Definition::Civic * c6::civics::GameCulture::At(uint32_t index) const {
    throw "TODO: reconstruct 0x1fcc9d0";
}
// XP2 pending 0x210bf40
const GameCore::Definition::Civic * c6::civics::GameCulture::AtRow(int32_t rowid) const {
    throw "TODO: reconstruct 0x210bf40";
}
// XP2 pending 0x2017410
uint32_t c6::civics::GameCulture::size() const {
    throw "TODO: reconstruct 0x2017410";
}
// XP2 pending 0x2017400
uint32_t c6::civics::GameCulture::GetCount() const {
    throw "TODO: reconstruct 0x2017400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::CivicNode
// XP2 pending 0x297ae50
c6::civics::CivicNode::~CivicNode() {
    throw "TODO: reconstruct 0x297ae50";
}
// XP2 pending 0x297b730
GameCore::Game::CivicNode & c6::civics::CivicNode::operator=(const GameCore::Game::CivicNode &) {
    throw "TODO: reconstruct 0x297b730";
}
// XP2 pending 0x297b860
c6::civics::CivicNode::CivicNode(const GameCore::Game::CivicNode &) {
    throw "TODO: reconstruct 0x297b860";
}
// XP2 pending 0x297bb80
c6::civics::CivicNode::CivicNode(GameCore::Game::CivicNode &&) {
    throw "TODO: reconstruct 0x297bb80";
}
// XP2 pending 0x297bcf0
GameCore::Game::CivicNode & c6::civics::CivicNode::operator=(GameCore::Game::CivicNode &&) {
    throw "TODO: reconstruct 0x297bcf0";
}
// XP2 pending 0x29773f0
c6::civics::CivicNode::CivicNode() {
    throw "TODO: reconstruct 0x29773f0";
}
// XP2 pending 0x2977420
c6::civics::CivicNode::CivicNode(GameCore::CivicTypes eType, bool bActive, GameCore::FixedPoint xCost) {
    throw "TODO: reconstruct 0x2977420";
}
// XP2 pending 0x2977500
AutoVariableString c6::civics::CivicNode::toString() const {
    throw "TODO: reconstruct 0x2977500";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Culture
// XP2 pending 0x29772c0
const GameCore::Game::Culture & c6::civics::GameCulture::Get() {
    throw "TODO: reconstruct 0x29772c0";
}
// XP2 pending 0x29772e0
GameCore::Game::Culture & c6::civics::GameCulture::Edit() {
    throw "TODO: reconstruct 0x29772e0";
}
// XP2 pending 0x2977300
void c6::civics::GameCulture::RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc) {
    throw "TODO: reconstruct 0x2977300";
}
// XP2 pending 0x2977380
GameCore::Game::Culture * c6::civics::GameCulture::CreateComponent() {
    throw "TODO: reconstruct 0x2977380";
}
// XP2 pending 0x2977680
c6::civics::GameCulture::GameCulture() {
    throw "TODO: reconstruct 0x2977680";
}
// XP2 pending 0x2977850
c6::civics::GameCulture::~GameCulture() {
    throw "TODO: reconstruct 0x2977850";
}
// XP2 pending 0x29778b0
c6::civics::GameCulture::~GameCulture() {
    throw "TODO: reconstruct 0x29778b0";
}
// XP2 pending 0x21dffe0
eastl::vector<GameCore::CivicTypes, eastl::allocator>::const_iterator c6::civics::GameCulture::begin() const {
    throw "TODO: reconstruct 0x21dffe0";
}
// XP2 pending 0x21dfff0
eastl::vector<GameCore::CivicTypes, eastl::allocator>::const_iterator c6::civics::GameCulture::end() const {
    throw "TODO: reconstruct 0x21dfff0";
}
// XP2 pending 0x27467b0
const GameCore::Game::CivicList & c6::civics::GameCulture::GetActiveCivics() const {
    throw "TODO: reconstruct 0x27467b0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Culture
// XP2 pending 0x2a6fdd0
c6::civics::PlayerCulture::PlayerCulture(GameCore::Player::Instance * pPlayer) {
    throw "TODO: reconstruct 0x2a6fdd0";
}
// XP2 pending 0x2a71590
c6::civics::PlayerCulture::~PlayerCulture() {
    throw "TODO: reconstruct 0x2a71590";
}
// XP2 pending 0x2a718a0
GameCore::Player::Culture & c6::civics::PlayerCulture::operator=(const GameCore::Player::Culture & rhs) {
    throw "TODO: reconstruct 0x2a718a0";
}
// XP2 pending 0x2a75ba0
bool c6::civics::PlayerCulture::DoesLockExist(GameCore::PolicyTypes ePolicy) const {
    throw "TODO: reconstruct 0x2a75ba0";
}
// XP2 pending 0x2a75bb0
bool c6::civics::PlayerCulture::DoesLockExist(GameCore::GovernmentTypes eGovernment) const {
    throw "TODO: reconstruct 0x2a75bb0";
}
// XP2 pending 0x2a76420
const char * c6::civics::PlayerCulture::GetTypeName(GameCore::PolicyTypes ePolicy) {
    throw "TODO: reconstruct 0x2a76420";
}
// XP2 pending 0x2a76450
const char * c6::civics::PlayerCulture::GetTypeName(GameCore::GovernmentTypes eGovernment) {
    throw "TODO: reconstruct 0x2a76450";
}
// XP2 pending 0x2a76480
const char * c6::civics::PlayerCulture::GetTypeName(GameCore::CivicTypes eCivic) {
    throw "TODO: reconstruct 0x2a76480";
}
// XP2 pending 0x2a78050
bool c6::civics::PlayerCulture::HasCivicsFor(GameCore::BuildingTypes building) const {
    throw "TODO: reconstruct 0x2a78050";
}
// XP2 pending 0x2a78250
bool c6::civics::PlayerCulture::HasCivicsFor(GameCore::DistrictTypes district) const {
    throw "TODO: reconstruct 0x2a78250";
}
// XP2 pending 0x2a783c0
GameCore::CivicTypes c6::civics::PlayerCulture::FindFeatureModifiedUnlock(GameCore::FeatureTypes eFeature) const {
    throw "TODO: reconstruct 0x2a783c0";
}
// XP2 pending 0x2a78410
void c6::civics::PlayerCulture::SetFeatureModifiedUnlock(GameCore::FeatureTypes eFeature, GameCore::CivicTypes eCivic) {
    throw "TODO: reconstruct 0x2a78410";
}
// XP2 pending 0x2a7b700
Localization::String c6::civics::PlayerCulture::GetTouristsFromTooltip(GameCore::PlayerTypes ePlayer) const {
    throw "TODO: reconstruct 0x2a7b700";
}
// XP2 pending 0x2a79b40
bool c6::civics::PlayerCulture::IsEverAutoThemable(GameCore::BuildingTypes eBuilding) const {
    throw "TODO: reconstruct 0x2a79b40";
}
// XP2 pending 0x2a79ed0
Localization::String c6::civics::PlayerCulture::GetTourismTooltipAt(int iPlotIndex) const {
    throw "TODO: reconstruct 0x2a79ed0";
}
// XP2 pending 0x2a79f20
int c6::civics::PlayerCulture::GetTourismAt(int iPlotIndex, Localization::String * pkDetailsString) const {
    throw "TODO: reconstruct 0x2a79f20";
}
// XP2 pending 0x2a7bee0
bool c6::civics::PlayerCulture::HasGreatWork(GameCore::GreatWorkListIndex iIndex, GameCore::Player::CityID * pCityId, GameCore::BuildingTypes * pBuilding, int * pSlot) const {
    throw "TODO: reconstruct 0x2a7bee0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::GreatWorkObjectTourismModifier
// XP2 pending 0x2a81ca0
AutoVariableString c6::civics::GreatWorkObjectTourismModifier::toString() const {
    throw "TODO: reconstruct 0x2a81ca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::Queue<GameCore::CivicTypes, 4>
// XP2 pending 0x21dffa0
GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::~Queue() {
    throw "TODO: reconstruct 0x21dffa0";
}
// XP2 pending 0x2a8a9e0
GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::operator=(GameCore::Utilities::Queue<GameCore::CivicTypes, 4> &&) {
    throw "TODO: reconstruct 0x2a8a9e0";
}
// XP2 pending 0x2a98820
GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::operator=(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> &) {
    throw "TODO: reconstruct 0x2a98820";
}
// XP2 pending 0x21dfdf0
GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Queue() {
    throw "TODO: reconstruct 0x21dfdf0";
}
// XP2 pending 0x2b59710
GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Queue(const GameCore::CivicTypes * pkArray, uint uiSize) {
    throw "TODO: reconstruct 0x2b59710";
}
// XP2 pending 0x2a80500
const GameCore::CivicTypes * GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::GetAt(uint uiIndex) const {
    throw "TODO: reconstruct 0x2a80500";
}
// XP2 pending 0x2a9a1e0
GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Find(const GameCore::CivicTypes & cmp) const {
    throw "TODO: reconstruct 0x2a9a1e0";
}
// XP2 pending 0x2a80530
bool GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Contains(const GameCore::CivicTypes & cmp) const {
    throw "TODO: reconstruct 0x2a80530";
}
// XP2 pending 0x2036540
const GameCore::CivicTypes * GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Front() const {
    throw "TODO: reconstruct 0x2036540";
}
// XP2 pending 0x21dfe30
GameCore::CivicTypes * GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Front() {
    throw "TODO: reconstruct 0x21dfe30";
}
// XP2 pending 0x27cb440
uint GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::GetSize() const {
    throw "TODO: reconstruct 0x27cb440";
}
// XP2 pending 0x21dfe20
bool GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::IsEmpty() const {
    throw "TODO: reconstruct 0x21dfe20";
}
// XP2 pending 0x2a8a850
GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Begin() const {
    throw "TODO: reconstruct 0x2a8a850";
}
// XP2 pending 0x2a8a860
GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::NodeArrayIterator GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::End() const {
    throw "TODO: reconstruct 0x2a8a860";
}
// XP2 pending 0x2a80190
void GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::Clear() {
    throw "TODO: reconstruct 0x2a80190";
}
// XP2 pending 0x21dfe90
void GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::PopFront() {
    throw "TODO: reconstruct 0x21dfe90";
}
// XP2 pending 0x203b970
void GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::PushBack(const GameCore::CivicTypes & kNode) {
    throw "TODO: reconstruct 0x203b970";
}
// XP2 pending 0x2a806c0
void GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::PushBack(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & kArray) {
    throw "TODO: reconstruct 0x2a806c0";
}
// XP2 pending 0x2a805b0
void GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::PushFront(const GameCore::CivicTypes & kNode) {
    throw "TODO: reconstruct 0x2a805b0";
}
// XP2 pending 0x2a807b0
void GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::PushFront(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & kArray) {
    throw "TODO: reconstruct 0x2a807b0";
}
// XP2 pending 0x2a80640
bool GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::operator!=(const GameCore::Utilities::Queue<GameCore::CivicTypes, 4> & rhs) const {
    throw "TODO: reconstruct 0x2a80640";
}
// XP2 pending 0x2a8a900
AutoVariableString GameCore::Utilities::Queue<GameCore::CivicTypes, 4>::toString() const {
    throw "TODO: reconstruct 0x2a8a900";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>
// XP2 pending 0x297ae90
GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedVector() {
    throw "TODO: reconstruct 0x297ae90";
}
// XP2 pending 0x297b030
GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::~WeightedVector() {
    throw "TODO: reconstruct 0x297b030";
}
// XP2 pending 0x297b010
const GameCore::CivicTypes & GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::GetElement(unsigned int iIndex) const {
    throw "TODO: reconstruct 0x297b010";
}
// XP2 pending 0x297b020
void GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::SetWeight(unsigned int iIndex, int iWeight) {
    throw "TODO: reconstruct 0x297b020";
}
// XP2 pending 0x2980620
int GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::GetTotalWeight() {
    throw "TODO: reconstruct 0x2980620";
}
// XP2 pending 0x297aec0
unsigned int GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::push_back(const GameCore::CivicTypes & element, int iWeight) {
    throw "TODO: reconstruct 0x297aec0";
}
// XP2 pending 0x2c99490
void GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::clear() {
    throw "TODO: reconstruct 0x2c99490";
}
// XP2 pending 0x297aea0
int GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::size() const {
    throw "TODO: reconstruct 0x297aea0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement
// XP2 pending 0x2980280
GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement::WeightedElement() {
    throw "TODO: reconstruct 0x2980280";
}
// XP2 pending 0x2980400
GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement::WeightedElement(const GameCore::Utilities::WeightedVector<GameCore::CivicTypes, 1>::WeightedElement & source) {
    throw "TODO: reconstruct 0x2980400";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AddCultureBombTrigger
// XP2 pending 0x2430e50
c6::civics::AddCultureBombTrigger::~AddCultureBombTrigger() {
    throw "TODO: reconstruct 0x2430e50";
}
// XP2 pending 0x2468ff0
c6::civics::AddCultureBombTrigger::AddCultureBombTrigger() {
    throw "TODO: reconstruct 0x2468ff0";
}
// XP2 pending 0x23439e0
const char * c6::civics::AddCultureBombTrigger::GetTypeName() {
    throw "TODO: reconstruct 0x23439e0";
}
// XP2 pending 0x23439f0
void c6::civics::AddCultureBombTrigger::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23439f0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Effects::AllDistrictsCultureBomb
// XP2 pending 0x2438720
c6::civics::AllDistrictsCultureBomb::~AllDistrictsCultureBomb() {
    throw "TODO: reconstruct 0x2438720";
}
// XP2 pending 0x2616910
c6::civics::AllDistrictsCultureBomb::AllDistrictsCultureBomb() {
    throw "TODO: reconstruct 0x2616910";
}
// XP2 pending 0x23d8ac0
const char * c6::civics::AllDistrictsCultureBomb::GetTypeName() {
    throw "TODO: reconstruct 0x23d8ac0";
}
// XP2 pending 0x23d8ad0
void c6::civics::AllDistrictsCultureBomb::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23d8ad0";
}
#endif // XP2 scaffold
