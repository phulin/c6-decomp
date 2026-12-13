#include "c6/religion.hpp"
#include "c6/city_yield.hpp"
#include "c6/combat_strength.hpp"
#include "c6/production.hpp"
#include "c6/ranged_operations.hpp"
#include "c6/religious_actions.hpp"
#include "c6/requirements.hpp"
#include "c6/turn.hpp"

#include <algorithm>
#include <limits>
#include <map>
#include <stdexcept>

namespace c6::religion {
namespace {

using I32 = std::int32_t;
using I64 = std::int64_t;

I32 add(I32 a, I32 b) { return I32(I64{a} + b); }
I32 subtract(I32 a, I32 b) { return I32(I64{a} - b); }
Q8 whole(I32 n) { return Q8(I64{n} * 256); }
Q8 multiply(Q8 a, Q8 b) { return Q8((I64{a} * b) >> 8); }
Q8 divide(Q8 a, Q8 b) {
    if (!b) throw std::domain_error("zero Q8 divisor in religion");
    return Q8((I64{a} * 256) / b);
}

Q8 add_clamped(Q8 a, Q8 b) {
    return Q8(std::clamp<I64>(I64{a} + b, std::numeric_limits<Q8>::min(),
                              std::numeric_limits<Q8>::max()));
}

bool affordable(Id player, std::uint32_t city, FaithItem kind, Id type, Id formation,
                const FaithInputs& in, FaithEffects& effects) {
    if (std::ranges::find(in.cities, city, &FaithCity::id) == in.cities.end()) return false;
    const auto cost = effects.PurchaseCost(city, kind, type, formation);
    return cost <= (in.world.players.at(player).GetFaithBalance() >> 8);
}

Id religion_for_stats(const ReligionStats& stats, bool founded_only) {
    const auto type = stats.owner.GetReligionTypeCreated(stats.game);
    if (type != none || founded_only) return type;
    return stats.owner.GetReligionInMajorityOfCities(stats.game);
}

Q8 total_pressure(const List& list) {
    Q8 total = 0;
    for (const auto& row : list) total = add(total, row.pressure);
    return total;
}

// The live and simulation paths repeat this calculation with different
// handling of nonpositive total pressure.
void allocate(List& list, I32 population, Q8 total) {
    const auto quota = divide(total, whole(population));
    auto remaining = population;
    for (auto& row : list) {
        row.followers = divide(row.pressure, quota) >> 8;
        remaining = subtract(remaining, row.followers);
        row.remainder = subtract(row.pressure, multiply(whole(row.followers), quota));
    }
    for (; remaining > 0; --remaining) {
        ReligionInCity* best = nullptr;
        Q8 largest = 0;
        for (auto& row : list) {
            if (row.remainder >= largest) {
                largest = row.remainder;
                best = &row;
            }
        }
        if (largest <= 0) break;
        best->followers = add(best->followers, 1);
        best->remainder = 0;
    }
}

const ReligionData* adopted_religion(const PlayerReligion& owner, const GameReligion& game) {
    if (!owner.AdoptsAllyFoundedReligions() || owner.suzerain == none) return nullptr;
    const auto* founded = game.GetReligionCreatedByPlayer(owner.suzerain);
    return founded && founded->type > 0 ? founded : nullptr;
}

} // namespace

// Linux XP2 RVA 0x2a15870
ReligionData ReligionData::Default() { return {}; }

// Linux XP2 RVA 0x2a15920
ReligionData ReligionData::Founded(Id type, Id founder, bool, Id turn) {
    return {.type = type, .founder = founder, .founded_turn = turn};
}

// Linux XP2 RVA 0x28c55e0
ReligionData ReligionData::Copy(const ReligionData& source) { return source; }

// Linux XP2 RVA 0x2a19a20
ReligionData ReligionData::Move(ReligionData&& source) { return std::move(source); }

// Linux XP2 RVA 0x2b5d9b0
PlayerReligion PlayerReligion::Construct(initialization::Player* owner) {
    const Id id = owner ? owner->GetID() : none;
    // Archive values are zero before Reset applies the gameplay sentinels and distance rule.
    if (owner && owner->game && owner->game->grants) {
        auto& players = owner->game->grants->faith.players;
        if (id >= 0 && static_cast<std::size_t>(id) < players.size()) players[id] = {0, 0};
    }
    return {.id = id, .spread_distance = 0, .spread_tech = 0, .great_person_founder = 0,
            .start_inquisition_charges = 0, .parent = owner};
}

// Linux XP2 RVA 0x2b622f0
const initialization::Player& PlayerReligion::GetPlayer() const { return *parent; }

// Linux XP2 RVA 0x2b624b0
initialization::Player& PlayerReligion::EditPlayer() { return *parent; }

// Linux XP2 RVA 0x2b5e830
void PlayerReligion::Initialize(initialization::Player& owner, const religious_actions::Rules& rules,
                                GreatPersonActivated& activated, ranged_operations::PlayerWalls& walls,
                                std::size_t promotion_classes) {
    parent = &owner;
    actions = &rules;
    id = GetPlayer().GetID();
    archive_id = NotificationTarget{static_cast<std::int16_t>(id), 0x1f, 0}.GetBits();
    strength_by_religion.assign(actions->lifetime.world.religions.religion_hashes.size(), 0);
    auto disconnect = activated.Subscribe([this](const initialization::StartingUnit* unit, Id person) {
        OnGreatPersonActivated(unit, person);
    });
    if (unsubscribe) unsubscribe();
    unsubscribe = std::move(disconnect);
    Reset(walls, promotion_classes);
}

// Linux XP2 RVA 0x2b5eaa0
void PlayerReligion::Reset(ranged_operations::PlayerWalls& walls, std::size_t promotion_classes) {
    const auto& world = actions->lifetime.world;
    auto& faith = world.grants.faith.players.at(id);
    faith.faith_q8 = 0;
    faith_rate_change = 0;
    faith.pantheon = none;
    beliefs_earned = 0;
    great_person_founder = none;
    holy_city = PlotCoord::Default();
    belief_yields.clear();
    worship_modifiers.clear();
    building_discount = 0;
    spread_distance = world.religions.rules.adjacent_distance;
    combat_loss = 0;
    faith_harvest = 0;
    faith_chop = 0;
    faith_barbarian_plunder = 0;
    adopts_ally_religions = false;
    ally_capital_as_holy_city = 0;
    holy_sites_as_holy_cities = 0;
    launched_inquisition = 0;
    all_follower_beliefs = false;
    majority_founder_belief = false;
    faith_per_peaceful_founder = 0;
    spread_modifier = 0;
    spread_tech = none;
    tech_modifier = 0;
    natural_wonder_relic = 0;
    dispersal_faith = 0;
    great_person_pressure = 0;
    walls.same_religion = 0;
    walls.same_religion_by_class.assign(promotion_classes, 0);
    start_inquisition_charges = none;
    trade_destination = 0;
    trade_origin = 0;
}

// Linux XP2 RVA 0x2b5edc0
void PlayerReligion::Uninitialize() {
    archive_id = UINT32_MAX;
    parent = nullptr;
    id = none;
    actions = nullptr;
    if (unsubscribe) unsubscribe();
    unsubscribe = {};
}

// Linux XP2 RVA 0x2b61050
bool PlayerReligion::HasReligiousFoundingUnit(std::span<const bool> can_found) const {
    for (std::size_t index = 0; index < can_found.size(); ++index) {
        if (can_found[index] && GetPlayer().GetUnits()->GetNumUnitsOfType(Id(index)) > 0) return true;
    }
    return false;
}

// Linux XP2 RVA 0x29ecc30
Id PlayerReligion::GetGreatPersonFounder() const { return great_person_founder; }

// Linux XP2 RVA 0x2423f50
void PlayerReligion::ChangeReligiousPressurePerGreatPersonActivated(Id delta) {
    great_person_pressure = add(great_person_pressure, delta);
}

// Linux XP2 RVA 0x2b62490
Id PlayerReligion::GetReligiousPressurePerGreatPersonActivated() const { return great_person_pressure; }

// Linux XP2 RVA 0x2b5e980
void PlayerReligion::OnGreatPersonActivated(const initialization::StartingUnit* unit, Id person) const {
    if (!unit || person == none || unit->GetOwner() != GetPlayer().GetID()) return;
    const auto& game = actions->lifetime.world.religions;
    if (!unit->GetPlot(game.map) || GetReligiousPressurePerGreatPersonActivated() <= 0) return;
    Id type = GetReligionTypeCreated(game);
    if (type == none) type = GetReligionInMajorityOfCities(game);
    if (type == none) return;
    actions->SpreadReligiousPressure(type, none, unit->GetLocation(), unit->GetOwner(),
        GetReligiousPressurePerGreatPersonActivated(), whole(-1), actions->victory_range);
}

// Linux XP2 RVA 0x2421610
void PlayerReligion::ChangeFaithFromDispersal(Id delta) {
    dispersal_faith = add(dispersal_faith, delta);
}

// Linux XP2 RVA 0x2423ed0
void PlayerReligion::ChangeFaithHarvestModifier(Id delta) { faith_harvest = add(faith_harvest, delta); }

// Linux XP2 RVA 0x2d9fb70
Id PlayerReligion::GetFaithHarvestModifier() const { return faith_harvest; }

// Linux XP2 RVA 0x2423f00
void PlayerReligion::ChangeFaithChopModifier(Id delta) { faith_chop = add(faith_chop, delta); }

// Linux XP2 RVA 0x24243a0
void PlayerReligion::SetNaturalWonderRelic(Id delta) { natural_wonder_relic = add(natural_wonder_relic, delta); }

// Linux XP2 RVA 0x2422220
void PlayerReligion::ChangeReligionBuildingDiscount(Id delta) {
    building_discount = add(building_discount, delta);
}

// Linux XP2 RVA 0x2889760
Id PlayerReligion::GetReligionBuildingDiscount() const { return building_discount; }

// Linux XP2 RVA 0x2b60680
void PlayerReligion::AddReligiousBuildingModifier(Id yield, Id percent, bool founder_only) {
    worship_modifiers.push_back({yield, percent, founder_only});
}

// Linux XP2 RVA 0x2b606e0
Id PlayerReligion::GetWorshipBuilding(const GameReligion& game) const {
    const auto* founded = game.GetReligionCreatedByPlayer(id);
    return founded && !founded->enabled_buildings.empty() ? founded->enabled_buildings.front() : none;
}

// Linux XP2 RVA 0x2b61630
void PlayerReligion::SetTreatHolySitesAsHolyCities(bool value) { holy_sites_as_holy_cities = value; }

// Linux XP2 RVA 0x28c5340
bool PlayerReligion::TreatHolySitesAsHolyCities() const { return holy_sites_as_holy_cities != 0; }

// Linux XP2 RVA 0x2b61670
void PlayerReligion::SetTreatAllyCapitalAsHolyCity(bool value) { ally_capital_as_holy_city = value; }

// Linux XP2 RVA 0x28c5330
bool PlayerReligion::TreatAllyCapitalAsHolyCity() const { return ally_capital_as_holy_city != 0; }

// Linux XP2 RVA 0x242c9f0
void PlayerReligion::ChangeSpreadTradeRoutePressureDestinationModifier(Id delta) {
    trade_destination = add(trade_destination, delta);
}

// Linux XP2 RVA 0x242ca10
void PlayerReligion::ChangeSpreadTradeRoutePressureOriginModifier(Id delta) {
    trade_origin = add(trade_origin, delta);
}

// Linux XP2 RVA 0x2c0d7e0
Id PlayerReligion::GetSpreadTradeRoutePressureDestinationModifier() const { return trade_destination; }

// Linux XP2 RVA 0x2c0d7c0
Id PlayerReligion::GetSpreadTradeRoutePressureOriginModifier() const { return trade_origin; }

// Linux XP2 RVA 0x2a16cc0
void GameReligion::AddBuilding(Id type, Id building) {
    if (auto* data = EditReligion(type)) data->enabled_buildings.push_back(building);
}

// Linux XP2 RVA 0x2a16d60
void GameReligion::AddUnit(Id type, Id unit) {
    if (auto* data = EditReligion(type)) data->enabled_units.push_back(unit);
}

// Linux XP2 RVA 0x2a17290
bool GameReligion::IsUnitEnabledByThisReligion(Id type, Id unit) const {
    for (const auto& row : GetReligions()) {
        if (row.type == type && std::ranges::find(row.enabled_units, unit) != row.enabled_units.end())
            return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a16d90
const ReligionData* GameReligion::GetReligion(Id type) const {
    for (const auto& row : GetReligions()) if (row.type == type) return &row;
    return nullptr;
}

// Linux XP2 RVA 0x2a171f0
bool GameReligion::IsEnabledByThisReligion(Id type, Id building) const {
    for (const auto& row : GetReligions()) {
        if (row.type == type &&
            std::ranges::find(row.enabled_buildings, building) != row.enabled_buildings.end()) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a16e00
const ReligionData* GameReligion::GetReligionCreatedByPlayer(Id player) const {
    for (const auto& row : GetReligions()) if (row.founder == player) return &row;
    return nullptr;
}

// Linux XP2 RVA 0x2b61020
bool PlayerReligion::IsReligionCreatedBy(Id type, Id founder, const GameReligion& game) const {
    const auto* row = game.GetReligionCreatedByPlayer(id);
    return row && row->type == type && row->founder == founder;
}

// Linux XP2 RVA 0x217a440
bool PlayerReligion::GainsFounderBeliefOfMajorityReligion() const { return majority_founder_belief; }

// Linux XP2 RVA 0x2421290
void PlayerReligion::SetFounderBeliefOfMajorityReligion(bool value) { majority_founder_belief = value; }

// Linux XP2 RVA 0x2b61600
bool PlayerReligion::GainsAllFollowerBeliefs() const { return all_follower_beliefs; }

// Linux XP2 RVA 0x2b61610
void PlayerReligion::SetGainsAllFollowerBeliefs(bool value) { all_follower_beliefs = value; }

// Linux XP2 RVA 0x28c52b0
bool PlayerReligion::AdoptsAllyFoundedReligions() const { return adopts_ally_religions; }

// Linux XP2 RVA 0x2b61650
void PlayerReligion::SetAdoptsAllyFoundedReligions(bool value) { adopts_ally_religions = value; }

// Linux XP2 RVA 0x2b616f0
void PlayerReligion::SetSpreadModifier(Id amount, Id technology, Id extra) {
    spread_modifier = amount;
    spread_tech = technology;
    tech_modifier = extra;
}

// Linux XP2 RVA 0x24222a0
void PlayerReligion::ChangeSpreadDistance(Id delta) { spread_distance = add(spread_distance, delta); }

// Linux XP2 RVA 0x2b625d0
Id PlayerReligion::GetSpreadDistance() const { return spread_distance; }

// Linux XP2 RVA 0x2428e70
void ReligionData::SetAwardsEnvoyReligiousPressure(Id delta) {
    envoy_pressure = add(envoy_pressure, delta);
}

// Linux XP2 RVA 0x2b25b20
Id ReligionData::GetAwardsEnvoyReligiousPressure() const { return envoy_pressure; }

// Linux XP2 RVA 0x2422200
void ReligionData::SetAwardsEnvoy(bool value) { awards_envoy = value; }

// Linux XP2 RVA 0x28c5460
bool ReligionData::IsAwardsEnvoy() const { return awards_envoy; }

// Linux XP2 RVA 0x2422250
void ReligionData::SetAutoSpreadsToNewCities(bool value) { auto_spreads = value; }

// Linux XP2 RVA 0x2d9e7b0
bool ReligionData::IsAutoSpreadsToNewCities() const { return auto_spreads; }

// Linux XP2 RVA 0x2b61290
bool PlayerReligion::HasLaunchedInquisition() const {
    return launched_inquisition != 0;
}

// Linux XP2 RVA 0x2b612a0
void PlayerReligion::SetLaunchedInquisition(bool value) {
    launched_inquisition = value;
}

// Linux XP2 RVA 0x2da03f0
Id PlayerReligion::GetStartInquisitionCharges() const {
    return start_inquisition_charges;
}

// Linux XP2 RVA 0x24289b0
void PlayerReligion::SetStartInquisitionCharges(Id value) {
    start_inquisition_charges = value;
}

// Linux XP2 RVA 0x2b60fc0
bool PlayerReligion::HasCreatedReligion(const GameReligion& game) const {
    const auto* row = game.GetReligionCreatedByPlayer(id);
    return row && row->type > 0;
}

// Linux XP2 RVA 0x2b5ee20
Id PlayerReligion::GetReligionTypeCreated(const GameReligion& game) const {
    const auto* row = game.GetReligionCreatedByPlayer(id);
    return row ? row->type : none;
}

// Linux XP2 RVA 0x2956d30
Id BeliefDefinitions::GetTypeIndex(std::uint32_t index_or_hash) const {
    if (index_or_hash < hashes.size()) return Id(index_or_hash);
    if (index_or_hash <= 0x7ff) return none;
    const auto found = std::ranges::find(hashes, index_or_hash);
    return found == hashes.end() ? none : Id(found - hashes.begin());
}

// Linux XP2 RVA 0x2952330
Id BeliefDefinitions::GetIndex(std::uint32_t index_or_hash) const {
    return GetTypeIndex(index_or_hash);
}

// Linux XP2 RVA 0x2a15d60
GameReligion GameReligion::Construct(const Map& map, Effects& effects, world::Religion& selector) {
    selector.pantheon_player = none;
    return {.map = map, .effects = effects, .minimum_faith_next_pantheon = std::numeric_limits<Id>::max(),
            .world = &selector, .archive_id = NotificationTarget{-1, 9, 0}.GetBits()};
}

// Linux XP2 RVA 0x2a15c30
const GameReligion* GameReligion::Get(const components::Game& registry) {
    const auto* slot = dynamic_cast<const GameReligionComponent*>(registry.GetComponentByIndex(registry.religion_index));
    return slot ? &slot->game : nullptr;
}

// Linux XP2 RVA 0x2a15fa0
void GameReligion::Initialize(world::Religion& selector) {
    world = &selector;
    Reset();
    // The remaining calls register and enable the religion CSV log.
}

// Linux XP2 RVA 0x2a15ff0
void GameReligion::Reset() {
    if (!world) throw std::logic_error("unbound world religion");
    religions = {};
    minimum_faith_next_pantheon = AdjustWholeForGameSpeed(
        Economic{rules.speed_percent}, rules.pantheon_min_faith);
    world->pantheon_player = none;
}

// Linux XP2 RVA 0x2a16060
void GameReligion::Uninitialize() {
    if (!world) throw std::logic_error("unbound world religion");
    religions = {};
    world->pantheon_player = none;
    minimum_faith_next_pantheon = std::numeric_limits<Id>::max();
}

// Linux XP2 RVA 0x2a16480
bool GameReligion::IsInSomePantheon(Id belief, const world::Religion& world) const {
    for (const auto player : ever_alive_players) {
        const auto current = world.players.at(player).GetPantheon();
        if (current == belief && current != none) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2a164f0
void GameReligion::UpdatePlayerCities(Id player) const {
    for (const auto* city : ever_alive_cities) {
        if (city->parent->owner.id == player) effects.ReportReligion(*city, 0);
    }
}

// Linux XP2 RVA 0x2a16230
void GameReligion::FoundPantheon(PlayerReligion& player, std::uint32_t index_or_hash,
                                world::Religion& world, PantheonEffects& handlers) const {
    const auto belief = beliefs.GetIndex(index_or_hash);
    const auto id = player.id;
    if (id == none || belief == none || IsInSomePantheon(belief, world) ||
        world.players.at(id).GetPantheon() != none) return;

    player.SetPantheon(belief, world);
    handlers.BeliefAdded(id, 0, belief);
    player.ChangeFaithBalance(whole(subtract(0, GetMinimumFaithNextPantheon())), world, handlers);
    for (auto* city : ever_alive_cities) {
        if (city->parent->owner.id == id) handlers.CityPantheonChanged(*city, none, belief);
    }
    handlers.ReportPantheon(id, belief);
    pantheon_founded.Emit(id, belief);
    handlers.PantheonFounded(id, belief);
    UpdatePlayerCities(id);
}

// Linux XP2 RVA 0x2767400
I32 GameReligion::GetMinimumFaithNextPantheon() const {
    return minimum_faith_next_pantheon;
}

// Linux XP2 RVA 0x2a17330
void GameReligion::UpdateNextReligionForCities() const {
    for (auto* city : alive_cities) city->RecomputeNextReligion(*this);
}

// Linux XP2 RVA 0x28c3420
Id CityReligion::GetActivePantheon(const world::Religion& world) const {
    return world.players.at(GetPlayer().id).GetPantheon();
}

// Linux XP2 RVA 0x2b61000
void PlayerReligion::SetPantheon(Id belief, world::Religion& world) {
    world.players.at(id).pantheon = belief;
}

// Linux XP2 RVA 0x2b5fb20
bool PlayerReligion::CanCreatePantheon(bool check_faith, const GameReligion& game,
                                      const world::Religion& world) const {
    if (!game.rules.found_pantheons || world.players.at(id).HasCreatedPantheon() ||
        HasCreatedReligion(game) || !world.CanFoundPantheonThisTurn(id)) return false;
    return !check_faith || world.players.at(id).GetFaithBalance() >=
                           whole(game.GetMinimumFaithNextPantheon());
}

// Linux XP2 RVA 0x2b624c0
void ReligiousAI::ChoosePantheon() {
    pantheon_pending = true;
}

// Linux XP2 RVA 0x2b60d80
void PlayerReligion::SetFaithBalance(Q8 balance, world::Religion& world, FaithEffects& effects) {
    auto& state = world.players.at(id);
    if (state.GetFaithBalance() == balance) return;
    state.faith_q8 = balance;
    effects.BalanceSignal(id, balance);
    effects.Report(id, FaithReport::balance);
}

// Linux XP2 RVA 0x2b5fad0
void PlayerReligion::ChangeFaithBalance(Q8 delta, world::Religion& world, FaithEffects& effects) {
    SetFaithBalance(add_clamped(world.players.at(id).GetFaithBalance(), delta), world, effects);
}

// Linux XP2 RVA 0x2b3d450
Q8 PlayerReligion::GetFaithRateChange() const {
    return faith_rate_change;
}

// Linux XP2 RVA 0x2b60d20
void PlayerReligion::SetFaithRateChange(Q8 rate, FaithEffects& effects) {
    if (faith_rate_change == rate) return;
    faith_rate_change = rate;
    effects.Report(id, FaithReport::rate);
}

// Linux XP2 RVA 0x2b35630
void PlayerReligion::ChangeFaithRateChange(Q8 delta, FaithEffects& effects) {
    SetFaithRateChange(add(GetFaithRateChange(), delta), effects);
}

// Linux XP2 RVA 0x2b5ee50
Id PlayerReligion::GetReligionInMajorityOfCities(const GameReligion& game) const {
    // Only positive definition IDs compete. Every owned city counts in the denominator.
    std::map<Id, I32> counts;
    I32 total = 0;
    for (const auto* city : game.ever_alive_cities) {
        if (city->parent->owner.id != id) continue;
        ++total;
        const auto type = city->GetMajorityReligion();
        if (type > 0) ++counts[type];
    }
    for (const auto& [type, count] : counts) if (count > total / 2) return type;
    return none;
}

// Linux XP2 RVA 0x2b82780
I32 ReligionStats::GetNumCitiesFollowingReligion(bool founded_only) const {
    const auto type = religion_for_stats(*this, founded_only);
    if (type == none) return 0;
    I32 count = 0;
    for (const auto* city : game.ever_alive_cities) {
        if (city->GetMajorityReligion() == type) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b829a0
I32 ReligionStats::GetNumFollowers(bool founded_only, bool include_minorities) const {
    const auto type = religion_for_stats(*this, founded_only);
    if (type == none) return 0;
    I32 count = 0;
    for (const auto* city : game.ever_alive_cities) {
        if (city->GetMajorityReligion() == type || include_minorities) {
            count = add(count, city->GetNumFollowers(type));
        }
    }
    return count;
}

// Linux XP2 RVA 0x2b82b40
I32 ReligionStats::GetNumForeignCitiesFollowingReligion(bool founded_only) const {
    const auto type = religion_for_stats(*this, founded_only);
    if (type == none) return 0;
    I32 count = 0;
    for (const auto* city : game.ever_alive_cities) {
        if (city->parent->owner.id != owner.id && city->GetMajorityReligion() == type) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b82cd0
I32 ReligionStats::GetNumForeignFollowers(bool founded_only) const {
    const auto type = religion_for_stats(*this, founded_only);
    if (type == none) return 0;
    I32 count = 0;
    for (const auto* city : game.ever_alive_cities) {
        if (city->parent->owner.id != owner.id) count = add(count, city->GetNumFollowers(type));
    }
    return count;
}

// Linux XP2 RVA 0x2b82e90
I32 ReligionStats::GetNumDistrictsFollowingReligion(Id district, bool founded_only) const {
    const auto type = religion_for_stats(*this, founded_only);
    if (type == none) return 0;
    I32 count = 0;
    for (const auto* city : game.ever_alive_cities) {
        if (city->GetMajorityReligion() != type) continue;
        const auto counts = city->parent->district_counts;
        if (district >= 0 && district < std::ssize(counts)) count = add(count, counts[district]);
    }
    return count;
}

// Linux XP2 RVA 0x2b82ff0
I32 ReligionStats::GetNumCitiesFollowingReligionWithWonder(bool founded_only) const {
    const auto type = religion_for_stats(*this, founded_only);
    if (type == none) return 0;
    I32 count = 0;
    for (const auto* city : game.ever_alive_cities) {
        if (city->GetMajorityReligion() == type && city->parent->has_wonder) ++count;
    }
    return count;
}

// Linux XP2 RVA 0x2b83140
I32 GetNumHolySitesFollowingReligion(const ReligionStats& stats, bool founded_only,
                                     std::span<const PlayerReligion* const> ever_alive) {
    const auto type = religion_for_stats(stats, founded_only);
    if (type == none) return 0;
    I32 count = 0;
    for (const auto* player : ever_alive) {
        const auto* holy = player->GetHolyCity(stats.game);
        if (holy && holy->GetMajorityReligion() == type) count = add(count, 1);
    }
    return count;
}

// Linux XP2 RVA 0x2b605b0
void PlayerReligion::AddBeliefYield(BeliefYieldType kind, Id yield, I32 amount,
                                    I32 divisor, Id district) {
    belief_yields.push_back({kind, yield, amount, divisor, district});
}

// Linux XP2 RVA 0x2b602c0
Q8 PlayerReligion::GetYieldFromBeliefs(Id yield, const GameReligion& game) const {
    const ReligionStats stats{*this, game};
    Q8 total = 0;
    for (const auto& row : belief_yields) {
        if (row.yield != yield) continue;
        I32 count = 0;
        switch (row.kind) {
        case BeliefYieldType::cities:
            count = stats.GetNumCitiesFollowingReligion(false);
            break;
        case BeliefYieldType::followers:
            count = stats.GetNumFollowers(false, true);
            break;
        case BeliefYieldType::foreign_cities:
            count = stats.GetNumForeignCitiesFollowingReligion(false);
            break;
        case BeliefYieldType::foreign_followers:
            count = stats.GetNumForeignFollowers(false);
            break;
        case BeliefYieldType::districts:
            count = stats.GetNumDistrictsFollowingReligion(row.district, false);
            break;
        case BeliefYieldType::cities_with_wonders:
            count = stats.GetNumCitiesFollowingReligionWithWonder(false);
            break;
        default:
            break;
        }
        const auto amount = whole(I32(I64{count} * row.amount));
        if (row.divisor > 0) total = add(total, divide(amount, whole(row.divisor)));
    }
    return total;
}

// Linux XP2 RVA 0x24210c0
void PlayerReligion::ChangeFaithPerPeacefulReligionFounder(I32 delta) {
    faith_per_peaceful_founder = add(faith_per_peaceful_founder, delta);
}

// Linux XP2 RVA 0x2b604b0
I32 PlayerReligion::GetFaithFromPeacefulReligionFounders(
    const GameReligion& game, std::span<const MajorDiplomacy> alive_majors) const {
    const auto rate = faith_per_peaceful_founder;
    if (rate <= 0) return rate;
    I32 count = 0;
    for (const auto& other : alive_majors) {
        if (other.player != id && !other.met) continue;
        const auto* founded = game.GetReligionCreatedByPlayer(other.player);
        if (founded && founded->type > 0 && !other.at_war_with_any_major) ++count;
    }
    return I32(I64{rate} * count);
}

// Linux XP2 RVA 0x2b5fe00
FaithYield PlayerReligion::CalculateFaithYield(const GameReligion& game, const FaithInputs& in) const {
    if (in.in_anarchy) return {};
    Q8 base = 0;
    for (const auto& city : in.cities) {
        const auto* rates = city.rates;
        base = add(base, rates ? rates->GetYield(rates->rules.defs.types.faith) : city.yield);
    }
    base = add(base, GetYieldFromBeliefs(game.rules.faith_yield, game));
    base = add(base, in.tokens);
    base = add(base, in.tributaries);
    base = add(base, whole(in.delegations));
    base = add(base, whole(in.embassies));
    base = add(base, whole(GetFaithFromPeacefulReligionFounders(game, in.alive_majors)));
    base = add(base, GetFaithRateChange());
    base = add(base, in.alliances);
    base = add(base, in.unused_great_people_points);
    return {base, add(in.tributaries_percent, in.great_people_percent)};
}

// Linux XP2 RVA 0x2b5f500
Q8 PlayerReligion::GetFaithYield(const GameReligion& game, const FaithInputs& in) const {
    const auto yield = CalculateFaithYield(game, in);
    return add(yield.base, Q8(I64{yield.base} * yield.modifier_percent / whole(100)));
}

// Linux XP2 RVA 0x2b60e30
bool PlayerReligion::CanAffordUnit(std::uint32_t city, Id unit, Id formation,
                                   const FaithInputs& in, FaithEffects& effects) const {
    return affordable(id, city, FaithItem::unit, unit, formation, in, effects);
}

// Linux XP2 RVA 0x2b60eb0
bool PlayerReligion::CanAffordBuilding(std::uint32_t city, Id building,
                                       const FaithInputs& in, FaithEffects& effects) const {
    return affordable(id, city, FaithItem::building, building, 0, in, effects);
}

// Linux XP2 RVA 0x2b60f30
bool PlayerReligion::CanAffordDistrict(std::uint32_t city, Id district,
                                       const FaithInputs& in, FaithEffects& effects) const {
    return affordable(id, city, FaithItem::district, district, 0, in, effects);
}

// Linux XP2 RVA 0x2b60fb0
bool PlayerReligion::CanAffordPlot(std::uint32_t, PlotCoord&) const {
    return false;
}

// Linux XP2 RVA 0x2b5f550
void PlayerReligion::CheckNewPurchases(Q8 delta, const FaithInputs& in, FaithEffects& effects) const {
    if (!in.accepts_notifications) return;
    const auto& state = in.world.players.at(id);
    const auto projected = add_clamped(state.GetFaithBalance(), delta);
    const auto check_item = [&](FaithItem kind, Id type) {
        for (const auto& city : in.cities) {
            const bool eligible = kind == FaithItem::unit ? effects.CanTrain(city.id, type)
                                                          : effects.CanConstruct(city.id, type);
            if (!eligible) continue;
            const auto cost = effects.PurchaseCost(city.id, kind, type, 0);
            if (cost <= (projected >> 8) && cost > (state.GetFaithBalance() >> 8)) {
                effects.NotifyPurchase(id, kind, type);
                break;
            }
        }
    };
    for (Id type = 0; type < std::ssize(in.units); ++type) {
        const auto& unit = in.units[type];
        if (unit.religious_strength > 0 || unit.enabled_by_religion) check_item(FaithItem::unit, type);
    }
    for (Id type = 0; type < std::ssize(in.buildings_enabled_by_religion); ++type) {
        if (in.buildings_enabled_by_religion[type]) check_item(FaithItem::building, type);
    }
    effects.PurchaseSignal(id, projected, state.GetFaithBalance());
}

// Linux XP2 RVA 0x2b5fcd0
void PlayerReligion::CheckNotifications(const GameReligion& game, FaithEffects& effects) const {
    if (game.rules.found_pantheons) effects.Notify(id, FaithNotice::choose_pantheon);
    if (game.rules.found_religions) {
        effects.Notify(id, FaithNotice::choose_religion);
        effects.Notify(id, FaithNotice::choose_belief);
    }
}

// Linux XP2 RVA 0x2b60740
void PlayerReligion::SpreadReligionFromOneCity(Id type, const CityReligion* source,
                                                const GameReligion& game) const {
    if (!source) return;
    for (auto* target : game.ever_alive_cities) {
        if (source->parent->location == target->parent->location) continue;
        const auto pressure = GetAdjacentCityReligiousPressure(type, *source, *target, game);
        if (pressure <= 0) continue;
        target->AddReligiousPressure(type, pressure, none, game);
        target->SetNextReligionDirty();
    }
}

// Linux XP2 RVA 0x2b5fbd0
void PlayerReligion::SpreadMyReligion(const GameReligion& game) const {
    const auto type = GetReligionTypeCreated(game);
    if (type == none) return;
    for (const auto* city : game.ever_alive_cities) {
        if (city->GetMajorityReligion() == type) SpreadReligionFromOneCity(type, city, game);
    }
}

// Linux XP2 RVA 0x2b5f430
void PlayerReligion::DoReligion(const GameReligion& game, const FaithInputs& in, FaithEffects& effects) {
    const auto delta = GetFaithYield(game, in);
    CheckNewPurchases(delta, in, effects);
    ChangeFaithBalance(delta, in.world, effects);
    if (!in.world.players.at(id).HasCreatedPantheon() &&
        CanCreatePantheon(true, game, in.world) && !in.is_human) {
        ai.ChoosePantheon();
    }
    SpreadMyReligion(game);
    game.UpdateNextReligionForCities();
    CheckNotifications(game, effects);
}

// Linux XP2 RVA 0x28c2bf0
CityReligion CityReligion::Default() { return {}; }

// Linux XP2 RVA 0x28bce40
CityReligion CityReligion::Copy(const CityReligion& source) { return source; }

// Linux XP2 RVA 0x28c2d00
initialization::Player& CityReligion::EditPlayer(initialization::Initializer& game) {
    return *game.ManagerEditPlayer(GetCity().owner.id);
}

// Linux XP2 RVA 0x2939160
Id CityReligion::GetLastRealReligion() const { return previous_majority; }

// Linux XP2 RVA 0x28c2c70
void CityReligion::Initialize(const CityView& city) {
    parent = &city;
    entries.clear();
}

// Linux XP2 RVA 0x28c2cb0
void CityReligion::Uninitialize() {}

// Linux XP2 RVA 0x28c52a0
const CityView& CityReligion::GetCity() const { return *parent; }

// Linux XP2 RVA 0x28c2cc0
const PlayerReligion& CityReligion::GetPlayer() const { return GetCity().owner; }

// Linux XP2 RVA 0x2420440
void CityReligion::ChangeNumExtraPromotions(Id delta) {
    extra_promotions = add(extra_promotions, delta);
}

// Linux XP2 RVA 0x28bcd40
Id CityReligion::GetNumExtraPromotions() const { return extra_promotions; }

// Linux XP2 RVA 0x28c2d50
void CityReligion::DoConquest(Id previous, Id responsible, const CityView& city,
                             const GameReligion& game) {
    parent = &city;
    RecomputeFollowers(previous, responsible, game);
}

// Linux XP2 RVA 0x2002a80
Id CityReligion::GetMajorityReligion() const {
    return majority;
}

// Linux XP2 RVA 0x28c4e10
void CityReligion::SetMajorityReligion(Id type) {
    if (majority != none) previous_majority = majority;
    majority = type;
}

// Linux XP2 RVA 0x28c3530
I32 CityReligion::GetNumFollowers(Id type) const {
    for (const auto& row : entries) if (row.type == type) return row.followers;
    return 0;
}

// Linux XP2 RVA 0x28c5170
bool CityReligion::MatchesInitiationQuery(Id type, const ReligionInCity& row) {
    return row.type == type;
}

// Linux XP2 RVA 0x28c5180
bool CityReligion::MatchesInitiationUpdate(Id type, const ReligionInCity& row) {
    return row.type == type;
}

// Linux XP2 RVA 0x28c4200
bool CityReligion::HasBeenInitiated(Id type) const {
    const auto it = std::ranges::find_if(entries, [type](const auto& row) {
        return MatchesInitiationQuery(type, row);
    });
    return it != entries.end() && it->initiated;
}

// Linux XP2 RVA 0x28c42b0
void CityReligion::SetInitiated(Id type, bool initiated) {
    const auto it = std::ranges::find_if(entries, [type](const auto& row) {
        return MatchesInitiationUpdate(type, row);
    });
    if (it != entries.end()) it->initiated = initiated;
}

// Linux XP2 RVA 0x28c4360
bool CityReligion::CanConvert(const GameReligion& game) const {
    return !adopted_religion(GetPlayer(), game);
}

// Linux XP2 RVA 0x28c32f0
Id CityReligion::ComputeReligiousMajority(const GameReligion& game, const List* list) const {
    if (const auto* adopted = adopted_religion(GetPlayer(), game)) return adopted->type;
    I32 total = 0;
    I32 followers = -1;
    Q8 pressure = 0;
    Id result = none;
    for (const auto& row : list ? *list : entries) {
        if (row.followers >= followers && row.pressure >= pressure) {
            followers = row.followers;
            pressure = row.pressure;
            result = row.type;
        }
        total = add(total, row.followers);
    }
    return add(followers, followers) >= total ? result : none;
}

// Linux XP2 RVA 0x28c2da0
void CityReligion::RecomputeFollowers(Id previous, Id responsible, const GameReligion& game) {
    const auto old_count = GetNumFollowers(previous);
    const auto population = parent->city.population;
    if (population <= 0) return;

    auto total = total_pressure(entries);
    if (total <= 0) {
        total = whole(game.rules.atheism_per_pop);
        entries.assign(1, ReligionInCity{none, 1, total});
    }
    allocate(entries, population, total);

    const auto current = ComputeReligiousMajority(game);
    SetMajorityReligion(current);
    const auto count = GetNumFollowers(current);
    if (previous == current && old_count == count) return;

    const auto& owner = parent->owner;
    const bool initiated = HasBeenInitiated(current);
    if (!initiated && owner.level == minor_level) {
        const auto* data = game.GetReligion(current);
        if (data && data->IsAwardsEnvoy()) game.effects.GiveFreeTokenToPlayer(data->founder, owner.id);
    }
    game.city_changed_religion.Emit(this, previous, current);
    game.effects.CityChangedReligion(*this, previous, current);
    if (!initiated) SetInitiated(current, true);
    game.effects.ReportReligion(*this, current);
    game.effects.PlayerSignal(responsible, parent->owner.id, current);
    if (responsible != none && responsible != parent->owner.id &&
        owner.HasCreatedReligion(game) && owner.GetReligionTypeCreated(game) != current) {
        game.effects.SetHasCityConvertedBy(owner.id, responsible, *this);
    }
    game.MarkNearbyCitiesDirty(parent->location);
    game.effects.ReportFollowers(*this);
}

// Linux XP2 RVA 0x28c3590
void CityReligion::DoPopulationChange(I32 delta, const GameReligion& game) {
    const auto current = GetMajorityReligion();
    if (delta > 0) {
        const auto pressure = whole(I32(I64{delta} * game.rules.atheism_per_pop));
        AddReligiousPressure(current, pressure, none, game);
    } else if (delta < 0) {
        RecomputeFollowers(current, none, game);
    }
}

// Linux XP2 RVA 0x28c4d70
void CityReligion::OnPlayerGaveInfluenceToken(const GameReligion& game) {
    if (!parent->owner.is_major && parent->owner.AdoptsAllyFoundedReligions()) {
        RecomputeFollowers(majority, none, game);
    }
}

// Linux XP2 RVA 0x28c46d0
void CityReligion::AddReligiousPressureToList(Id type, Q8 amount, List& list) {
    for (auto& row : list) {
        if (row.type == type) {
            row.pressure = add(row.pressure, amount);
            return;
        }
    }
    list.push_back({type, 0, amount});
}

// Linux XP2 RVA 0x28c3620
void CityReligion::AddReligiousPressure(Id type, Q8 amount, Id responsible, const GameReligion& game) {
    // Reason 8 also gates a localized floating text report, outside simulation.
    const auto previous = GetMajorityReligion();
    AddReligiousPressureToList(type, amount, entries);
    RecomputeFollowers(previous, responsible, game);
}

// Linux XP2 RVA 0x28c4770
void CityReligion::RemoveOtherReligionsFromList(Id keep, I32 percent, List& list) {
    auto old = list;
    list.clear();
    for (auto& row : old) {
        const auto retained = row.type == keep || row.type == none ? 100 : subtract(100, percent);
        if (retained <= 0) continue;
        row.pressure = divide(multiply(row.pressure, whole(retained)), whole(100));
        list.push_back(row);
    }
}

// Linux XP2 RVA 0x28c38a0
void CityReligion::RemoveOtherReligions(Id keep, I32 percent) {
    RemoveOtherReligionsFromList(keep, percent, entries);
}

// Linux XP2 RVA 0x28c48a0
void CityReligion::RemovePressureOneReligion(Id type, Q8 amount, Id responsible,
                                            const GameReligion& game) {
    const auto previous = GetMajorityReligion();
    for (auto& row : entries) {
        if (row.type == type) row.pressure = subtract(row.pressure, amount);
    }
    std::erase_if(entries, [](const auto& row) { return row.pressure <= 0; });
    RecomputeFollowers(previous, responsible, game);
}

// Linux XP2 RVA 0x28c38d0
Q8 CityReligion::PressureNeededForMajority(Id type) const {
    const auto population = parent->city.population;
    if (population <= 0) return 0;
    Q8 own = 0;
    for (const auto& row : entries) if (row.type == type) own = row.pressure;
    const auto rounded = whole((add(population, 1) / 2) * 2);
    const auto scaled = divide(multiply(total_pressure(entries), rounded), whole(population));
    return subtract(add(scaled, whole(1)), own);
}

// Linux XP2 RVA 0x28c37f0
void CityReligion::DoReligionFounded(Id type, const GameReligion& game) {
    RemoveOtherReligions(type, 100);
    const auto pressure = whole(I32(I64{game.rules.holy_city_per_pop} * parent->city.population));
    AddReligiousPressure(type, std::max(pressure, PressureNeededForMajority(type)), none, game);
}

// Linux XP2 RVA 0x28c43e0
void CityReligion::AddOneFollower(Id type, const GameReligion& game) {
    const auto previous = GetMajorityReligion();
    const auto population = parent->city.population;
    if (population <= 0) return;
    const auto total = total_pressure(entries);
    Q8 others = 0;
    for (const auto& row : entries) if (row.type != type) others = add(others, row.pressure);
    if (others <= 0) return;
    if (!total) {
        AddReligiousPressure(previous, whole(game.rules.atheism_per_pop), none, game);
        return;
    }
    const auto quota = divide(total, whole(population));
    for (auto& row : entries) {
        if (row.type == type) {
            row.pressure = add(row.pressure, quota);
        } else {
            const auto reduction = multiply(divide(row.pressure, quota), divide(total, others));
            row.pressure = subtract(row.pressure, reduction);
        }
    }
    RecomputeFollowers(previous, none, game);
}

// Linux XP2 RVA 0x28c4620
void CityReligion::SetAllCityToReligion(Id type, const GameReligion& game) {
    const auto previous = GetMajorityReligion();
    const auto amount = whole(I32(I64{game.rules.atheism_per_pop} * parent->city.population));
    entries.assign(1, ReligionInCity{type, 0, amount});
    RecomputeFollowers(previous, none, game);
}

// Linux XP2 RVA 0x28c4b20
void CityReligion::RecomputeFollowersForList(List& list) const {
    const auto population = parent->city.population;
    if (population <= 0) return;
    const auto total = total_pressure(list);
    if (total > 0) allocate(list, population, total);
}

// Linux XP2 RVA 0x28c4a20
void CityReligion::SimulateSpreadReligion(Id type, I32 remove_percent, Q8 amount,
                                         Id& projected_majority, I32& followers,
                                         const GameReligion& game) const {
    auto list = entries;
    RemoveOtherReligionsFromList(type, remove_percent, list);
    AddReligiousPressureToList(type, amount, list);
    RecomputeFollowersForList(list);
    projected_majority = ComputeReligiousMajority(game, &list);
    const auto it = std::ranges::find(list, type, &ReligionInCity::type);
    if (it != list.end()) followers = it->followers;
}

// Linux XP2 RVA 0x2428660
void CityReligion::ChangePressureModifier(I32 delta) {
    pressure_modifier = add(pressure_modifier, delta);
}

// Linux XP2 RVA 0x2428640
void CityReligion::SetReligionIgnorePressure(bool value) {
    ignore_pressure = value;
}

// Linux XP2 RVA 0x2b625c0
bool CityReligion::IsReligionIgnorePressure() const {
    return ignore_pressure;
}

// Linux XP2 RVA 0x28c3440
bool CityReligion::HasHolySite() const {
    for (const auto& site : parent->districts) if (site.allows_holy_city && site.present) return true;
    for (const auto& site : parent->buildings) if (site.allows_holy_city && site.present) return true;
    return false;
}

// Linux XP2 RVA 0x2b61690
I32 PlayerReligion::GetSpreadModifier() const {
    return spread_tech != none && has_spread_tech ? add(spread_modifier, tech_modifier) : spread_modifier;
}

// Linux XP2 RVA 0x2be3af0
Q8 Rules::AdjustForGameSpeedInverted(Q8 amount) const {
    const auto divisor = whole(speed_percent);
    if (speed_percent <= 0 || !divisor) return amount;
    const auto scaled = (I64{amount} * whole(100)) / divisor;
    return Q8(std::clamp<I64>(scaled, std::numeric_limits<Q8>::min(), std::numeric_limits<Q8>::max()));
}

// Linux XP2 RVA 0x28c3a40
Q8 CityReligion::GetPressureFromCity(const GameReligion& game) const {
    const auto type = GetMajorityReligion();
    if (type == none) return 0;
    const auto* data = game.GetReligion(type);
    if (!data) return 0;
    const auto& owner = parent->owner;
    const auto& rules = game.rules;
    auto pressure = whole(rules.adjacent_per_turn);
    bool holy = parent->location == data->holy_city;
    if (!holy) {
        if (owner.suzerain != none && owner.TreatAllyCapitalAsHolyCity()) {
            const auto* founded = game.GetReligionCreatedByPlayer(owner.suzerain);
            holy = founded && founded->type == type;
        }
        if (owner.TreatHolySitesAsHolyCities() && HasHolySite()) holy = true;
    }
    if (holy) pressure = multiply(pressure, whole(rules.holy_city_multiplier));
    else if (HasHolySite()) pressure = multiply(pressure, whole(rules.holy_site_multiplier));

    auto modifier = add(owner.GetSpreadModifier(), pressure_modifier);
    modifier = add(modifier, parent->project_modifier);
    pressure = divide(multiply(pressure, whole(add(100, modifier))), whole(100));
    return rules.AdjustForGameSpeedInverted(pressure);
}

// Linux XP2 RVA 0x2b60910
Q8 PlayerReligion::GetAdjacentCityReligiousPressure(Id type, const CityReligion& source,
    const CityReligion& target, const GameReligion& game) const {
    const auto* from = game.GetReligion(source.GetMajorityReligion());
    const auto* to = game.GetReligion(target.GetMajorityReligion());
    if (from && to && from != to && game.effects.ReligiousAlliance(from->founder, to->founder)) {
        return 0;
    }
    if (target.IsReligionIgnorePressure()) {
        const auto* founded = game.GetReligionCreatedByPlayer(target.parent->owner.id);
        if (founded && founded->type != type) return 0;
    }
    const auto distance = game.map.GetPlotDistance(game.map.GetPlotIndex(source.parent->location),
                                                   game.map.GetPlotIndex(target.parent->location));
    if (source.GetMajorityReligion() != type) return 0;
    Q8 pressure = distance <= GetSpreadDistance() ? source.GetPressureFromCity(game) : 0;
    pressure = add(pressure, game.effects.TradePressure(source, target, type, false));
    return add(pressure, game.effects.TradePressure(source, target, type, true));
}

// Linux XP2 RVA 0x28c3d20
Q8 CityReligion::GetTotalPressureOnCity(Id type, const GameReligion& game) const {
    Q8 total = 0;
    for (const auto* source : game.ever_alive_cities) {
        if (source->parent->location == parent->location) continue;
        const auto pressure = source->parent->owner.GetAdjacentCityReligiousPressure(
            type, *source, *this, game);
        if (pressure > 0) total = add(total, pressure);
    }
    return total;
}

// Linux XP2 RVA 0x28c4e30
void CityReligion::SetNextReligionDirty() {
    next = none;
    turns = -1;
}

// Linux XP2 RVA 0x2a173f0
void GameReligion::MarkNearbyCitiesDirty(PlotCoord location) const {
    const auto distance = add(rules.adjacent_distance, rules.adjacent_distance);
    for (auto* city : alive_cities) {
        if (map.GetPlotDistance(map.GetPlotIndex(location),
                                map.GetPlotIndex(city->parent->location)) < distance) {
            city->SetNextReligionDirty();
        }
    }
}

// Linux XP2 RVA 0x28c4e40
void CityReligion::RecomputeNextReligion(const GameReligion& game) {
    if (next != none || turns != -1) return;
    turns = 0;
    Id strongest = none;
    Q8 best = 0;
    Q8 incoming = 0;
    for (const auto& religion : game.GetReligions()) {
        const auto pressure = GetTotalPressureOnCity(religion.type, game);
        if (pressure > best) {
            best = pressure;
            strongest = religion.type;
        }
        incoming = add(incoming, pressure);
    }
    if (strongest == none || strongest == majority) return;
    const auto gain = subtract(best, divide(incoming, whole(2)));
    if (gain <= 0) return;

    // The native temporary array indexes each religion by type + 1.
    // Only the final value for the strongest incoming religion is read.
    Q8 current = 0;
    for (const auto& row : entries) if (row.type == strongest) current = row.pressure;
    const auto deficit = subtract(divide(total_pressure(entries), whole(2)), current);
    next = strongest;
    turns = add(divide(deficit, gain) >> 8, 1);
}

} // namespace c6::religion

#if 0 // XP2 scaffold
// GameCore::AI::Religious
// XP2 pending 0x2172470
c6::religion::ReligiousAI::ReligiousAI() {
    throw "TODO: reconstruct 0x2172470";
}
// XP2 pending 0x2172b00
c6::religion::ReligiousAI::~ReligiousAI() {
    throw "TODO: reconstruct 0x2172b00";
}
// XP2 pending 0x2172c20
c6::religion::ReligiousAI::~ReligiousAI() {
    throw "TODO: reconstruct 0x2172c20";
}
// XP2 pending 0x2171d60
bool c6::religion::ReligiousAI::Initialize(GameCore::Player::Instance * player) {
    throw "TODO: reconstruct 0x2171d60";
}
// XP2 pending 0x2173190
void c6::religion::ReligiousAI::InitializePostLoad() {
    throw "TODO: reconstruct 0x2173190";
}
// XP2 pending 0x2171ea0
void c6::religion::ReligiousAI::InitializeBeliefAnalyzers() {
    throw "TODO: reconstruct 0x2171ea0";
}
// XP2 pending 0x21731e0
void c6::religion::ReligiousAI::Uninitialize() {
    throw "TODO: reconstruct 0x21731e0";
}
// XP2 pending 0x21733a0
GameCore::BeliefTypes c6::religion::ReligiousAI::ChoosePantheonBelief() const {
    throw "TODO: reconstruct 0x21733a0";
}
// XP2 pending 0x21734a0
bool c6::religion::ReligiousAI::TryPurchaseUnit(GameCore::City::Instance * city, GameCore::UnitTypes unit, GameCore::MilitaryFormationTypes eMilitaryFormation) {
    throw "TODO: reconstruct 0x21734a0";
}
// XP2 pending 0x2173700
bool c6::religion::ReligiousAI::TryPurchaseBuilding(GameCore::City::Instance * city, GameCore::BuildingTypes building) {
    throw "TODO: reconstruct 0x2173700";
}
// XP2 pending 0x21738a0
GameCore::PlayerTypes c6::religion::ReligiousAI::GetOwner() const {
    throw "TODO: reconstruct 0x21738a0";
}
// XP2 pending 0x2173990
void c6::religion::ReligiousAI::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    throw "TODO: reconstruct 0x2173990";
}
// XP2 pending 0x2173ee0
bool c6::religion::ReligiousAI::DoTurn(GameCore::AI::Control::ControlPriority priority) {
    throw "TODO: reconstruct 0x2173ee0";
}
// XP2 pending 0x21d6410
bool c6::religion::ReligiousAI::IsReligionComplete() const {
    throw "TODO: reconstruct 0x21d6410";
}
// XP2 pending 0x20ddec0
GameCore::ReligionTypes c6::religion::ReligiousAI::GetFavoredReligion() const {
    throw "TODO: reconstruct 0x20ddec0";
}
// XP2 pending 0x2127fa0
GameCore::FixedPoint c6::religion::ReligiousAI::YieldBonus(GameCore::YieldTypes yield) const {
    throw "TODO: reconstruct 0x2127fa0";
}
// XP2 pending 0x2ca03e0
void c6::religion::ReligiousAI::SetFavoredReligion(GameCore::ReligionTypes rel) {
    throw "TODO: reconstruct 0x2ca03e0";
}
// XP2 pending 0x21738b0
GameCore::PlotCoord c6::religion::ReligiousAI::GetBestCityForMissionary(const GameCore::Unit::Instance * missionary) const {
    throw "TODO: reconstruct 0x21738b0";
}
// XP2 pending 0x2183460
FAutoArchive & c6::religion::ReligiousAI::GetAutoArchive() {
    throw "TODO: reconstruct 0x2183460";
}
// XP2 pending 0x21761c0
void c6::religion::ReligiousAI::PostAutoArchiveCreate(GameCore::Player::Instance * owner) {
    throw "TODO: reconstruct 0x21761c0";
}
// XP2 pending 0x2172c40
void c6::religion::ReligiousAI::InitializeArchive() {
    throw "TODO: reconstruct 0x2172c40";
}
// XP2 pending 0x2172cb0
void c6::religion::ReligiousAI::InitializeSignals() {
    throw "TODO: reconstruct 0x2172cb0";
}
// XP2 pending 0x2174cc0
GameCore::AI::OffTurnProcessingStatus c6::religion::ReligiousAI::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    throw "TODO: reconstruct 0x2174cc0";
}
// XP2 pending 0x21758a0
void c6::religion::ReligiousAI::CalculateMissionaryMoves() {
    throw "TODO: reconstruct 0x21758a0";
}
// XP2 pending 0x2174670
void c6::religion::ReligiousAI::OnReligionCreated() {
    throw "TODO: reconstruct 0x2174670";
}
// XP2 pending 0x2174a00
void c6::religion::ReligiousAI::OnReligiousBeliefAdded() {
    throw "TODO: reconstruct 0x2174a00";
}
// XP2 pending 0x2174c80
void c6::religion::ReligiousAI::OnReligionFounded(GameCore::PlayerTypes founder, GameCore::ReligionTypes religion) {
    throw "TODO: reconstruct 0x2174c80";
}
// XP2 pending 0x2174bb0
bool c6::religion::ReligiousAI::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    throw "TODO: reconstruct 0x2174bb0";
}
// XP2 pending 0x2174c30
bool c6::religion::ReligiousAI::ClaimedHeroes(GameCore::UnitTypes unit) {
    throw "TODO: reconstruct 0x2174c30";
}
// XP2 pending 0x21760c0
void c6::religion::ReligiousAI::LogBeliefAnalyzers() {
    throw "TODO: reconstruct 0x21760c0";
}
// XP2 pending 0x2175d90
void c6::religion::ReligiousAI::PurchaseGreatPeople() {
    throw "TODO: reconstruct 0x2175d90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Religion
// XP2 pending 0x28af250
GameCore::City::Religion & c6::religion::CityReligion::operator=(const GameCore::City::Religion &) {
    throw "TODO: reconstruct 0x28af250";
}
// XP2 pending 0x28c2c50
c6::religion::CityReligion::~CityReligion() {
    throw "TODO: reconstruct 0x28c2c50";
}
// XP2 pending 0x28c2d40
void c6::religion::CityReligion::DoFoundCity() {
    throw "TODO: reconstruct 0x28c2d40";
}
// XP2 pending 0x271fac0
GameCore::ReligionTypes c6::religion::CityReligion::GetNextReligion() const {
    throw "TODO: reconstruct 0x271fac0";
}
// XP2 pending 0x271fad0
int c6::religion::CityReligion::GetTurnsToNextReligion() const {
    throw "TODO: reconstruct 0x271fad0";
}
// XP2 pending 0x28c3ef0
GameCore::FixedPoint c6::religion::CityReligion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const {
    throw "TODO: reconstruct 0x28c3ef0";
}
// XP2 pending 0x28c3fe0
void c6::religion::CityReligion::GetReligiousPressureBreakdown(GameCore::City::CityReligiousPressureList & vBreakdown) const {
    throw "TODO: reconstruct 0x28c3fe0";
}
// XP2 pending 0x28c4dc0
AutoVariableString c6::religion::CityReligion::toString() const {
    throw "TODO: reconstruct 0x28c4dc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Religion
// XP2 pending 0x2a15cf0
GameCore::Game::Religion * c6::religion::GameReligion::CreateComponent() {
    throw "TODO: reconstruct 0x2a15cf0";
}
// XP2 pending 0x2a15f30
c6::religion::GameReligion::~GameReligion() {
    throw "TODO: reconstruct 0x2a15f30";
}
// XP2 pending 0x2a15f80
c6::religion::GameReligion::~GameReligion() {
    throw "TODO: reconstruct 0x2a15f80";
}
// XP2 pending 0x2a16e70
bool c6::religion::GameReligion::HasBeenFounded(GameCore::ReligionTypes eReligion) const {
    throw "TODO: reconstruct 0x2a16e70";
}
// XP2 pending 0x2a170a0
bool c6::religion::GameReligion::IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    throw "TODO: reconstruct 0x2a170a0";
}
// XP2 pending 0x2a17120
int c6::religion::GameReligion::GetNumBeliefsOfClass(unsigned int uiClassHash, GameCore::ReligionTypes eReligion) const {
    throw "TODO: reconstruct 0x2a17120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::ReligionData
// XP2 pending 0x28c56a0
c6::religion::ReligionData::~ReligionData() {
    throw "TODO: reconstruct 0x28c56a0";
}
// XP2 pending 0x2a19de0
GameCore::Game::ReligionData & c6::religion::ReligionData::operator=(GameCore::Game::ReligionData &&) {
    throw "TODO: reconstruct 0x2a19de0";
}
// XP2 pending 0x2a1b070
GameCore::Game::ReligionData & c6::religion::ReligionData::operator=(const GameCore::Game::ReligionData &) {
    throw "TODO: reconstruct 0x2a1b070";
}
// XP2 pending 0x2a159f0
String::Basic c6::religion::ReligionData::GetName() const {
    throw "TODO: reconstruct 0x2a159f0";
}
// XP2 pending 0x2a15b00
AutoVariableString c6::religion::ReligionData::toString() const {
    throw "TODO: reconstruct 0x2a15b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Religion
// XP2 pending 0x2b5e670
c6::religion::PlayerReligion::~PlayerReligion() {
    throw "TODO: reconstruct 0x2b5e670";
}
#endif // XP2 scaffold
