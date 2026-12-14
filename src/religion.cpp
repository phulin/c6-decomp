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
    /* XP2 assembly
    0x2172470: push   rbp
    0x2172471: push   r15
    0x2172473: push   r14
    0x2172475: push   r13
    0x2172477: push   r12
    0x2172479: push   rbx
    0x217247a: sub    rsp,0xb8
    0x2172481: mov    rbx,rdi
    0x2172484: call   1eb79b0 <GameCore::AI::IReligious::IReligious()@plt>
    0x2172489: mov    rax,QWORD PTR [rip+0x1995ca8]        # 3b08138 <vtable for GameCore::AI::Religious+0xe9220>
    0x2172490: add    rax,0x10
    0x2172494: mov    QWORD PTR [rbx],rax
    0x2172497: lea    rsi,[rip+0xcbaf9f]        # 2e2d43d <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0xed>
    0x217249e: lea    rdi,[rsp+0x10]
    0x21724a3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21724a8: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x21724ad: lea    r14,[rbx+0x8]
    0x21724b1: lea    rdx,[rsp+0x10]
    0x21724b6: mov    rdi,r14
    0x21724b9: mov    rsi,rbx
    0x21724bc: mov    rcx,rax
    0x21724bf: call   1e10470 <FAutoArchiveClassContainer<GameCore::AI::Religious>::FAutoArchiveClassContainer(GameCore::AI::Religious&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x21724c4: lea    rdi,[rsp+0x10]
    0x21724c9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21724ce: mov    QWORD PTR [rbx+0xa0],0x0
    0x21724d9: lea    rsi,[rip+0xcbaf6b]        # 2e2d44b <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0xfb>
    0x21724e0: lea    rdi,[rsp+0x10]
    0x21724e5: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21724ea: lea    r15,[rbx+0xa8]
    0x21724f1: mov    BYTE PTR [rsp+0xc],0x0
    0x21724f6: lea    rsi,[rsp+0x10]
    0x21724fb: lea    rcx,[rsp+0xc]
    0x2172500: xor    r8d,r8d
    0x2172503: mov    rdi,r15
    0x2172506: mov    rdx,r14
    0x2172509: call   1f30500 <FAutoVariable<bool, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x217250e: lea    rdi,[rsp+0x10]
    0x2172513: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172518: lea    rsi,[rip+0xc8a39d]        # 2dfc8bc <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xec>
    0x217251f: lea    rdi,[rsp+0x10]
    0x2172524: mov    QWORD PTR [rsp+0xb0],r15
    0x217252c: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2172531: lea    rbp,[rbx+0xc0]
    0x2172538: mov    DWORD PTR [rsp+0xc],0x2
    0x2172540: lea    rsi,[rsp+0x10]
    0x2172545: lea    rcx,[rsp+0xc]
    0x217254a: xor    r8d,r8d
    0x217254d: mov    rdi,rbp
    0x2172550: mov    rdx,r14
    0x2172553: call   1f60dc0 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::AI::Control::ControlPriority&&, bool)@plt>
    0x2172558: lea    rdi,[rsp+0x10]
    0x217255d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172562: lea    rsi,[rip+0xcbaef2]        # 2e2d45b <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x10b>
    0x2172569: lea    rdi,[rsp+0x10]
    0x217256e: mov    QWORD PTR [rsp+0xa8],rbp
    0x2172576: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x217257b: lea    r12,[rbx+0xd8]
    0x2172582: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x217258a: lea    rsi,[rsp+0x10]
    0x217258f: lea    rcx,[rsp+0xc]
    0x2172594: xor    r8d,r8d
    0x2172597: mov    rdi,r12
    0x217259a: mov    rdx,r14
    0x217259d: call   1f07f50 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&, GameCore::ReligionTypes&&, bool)@plt>
    0x21725a2: lea    rdi,[rsp+0x10]
    0x21725a7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21725ac: lea    rsi,[rip+0xcbaeba]        # 2e2d46d <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x11d>
    0x21725b3: lea    rdi,[rsp+0x10]
    0x21725b8: mov    QWORD PTR [rsp+0xa0],r12
    0x21725c0: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21725c5: lea    r13,[rbx+0xf0]
    0x21725cc: mov    BYTE PTR [rsp+0xc],0x0
    0x21725d1: lea    rsi,[rsp+0x10]
    0x21725d6: lea    rcx,[rsp+0xc]
    0x21725db: xor    r8d,r8d
    0x21725de: mov    rdi,r13
    0x21725e1: mov    rdx,r14
    0x21725e4: call   1f30500 <FAutoVariable<bool, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x21725e9: lea    rdi,[rsp+0x10]
    0x21725ee: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21725f3: lea    rsi,[rip+0xcbae87]        # 2e2d481 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x131>
    0x21725fa: lea    rdi,[rsp+0x10]
    0x21725ff: mov    QWORD PTR [rsp+0x98],r13
    0x2172607: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x217260c: lea    r15,[rbx+0x108]
    0x2172613: mov    BYTE PTR [rsp+0xc],0x0
    0x2172618: lea    rsi,[rsp+0x10]
    0x217261d: lea    rcx,[rsp+0xc]
    0x2172622: xor    r8d,r8d
    0x2172625: mov    rdi,r15
    0x2172628: mov    rdx,r14
    0x217262b: call   1f30500 <FAutoVariable<bool, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x2172630: lea    rdi,[rsp+0x10]
    0x2172635: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x217263a: lea    rsi,[rip+0xcbae55]        # 2e2d496 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x146>
    0x2172641: lea    rdi,[rsp+0x10]
    0x2172646: mov    QWORD PTR [rsp+0x90],r15
    0x217264e: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2172653: lea    rdi,[rbx+0x120]
    0x217265a: mov    BYTE PTR [rsp+0xc],0x0
    0x217265f: lea    rsi,[rsp+0x10]
    0x2172664: lea    rcx,[rsp+0xc]
    0x2172669: xor    r8d,r8d
    0x217266c: mov    QWORD PTR [rsp+0x88],rdi
    0x2172674: mov    rdx,r14
    0x2172677: call   1f30500 <FAutoVariable<bool, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&, bool&&, bool)@plt>
    0x217267c: lea    rdi,[rsp+0x10]
    0x2172681: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172686: lea    rsi,[rip+0xc96762]        # 2e08def <typeinfo name for GameCore::Message::Slot<GameCore::AI::CongressSupport, bool, GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&>(GameCore::AI::CongressSupport*, bool (GameCore::AI::CongressSupport::*)(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&))::{lambda(GameCore::Player::Instance const&, int, GameCore::AI::GameModifierAnalysis&)#1}+0x15f>
    0x217268d: lea    rdi,[rsp+0x10]
    0x2172692: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2172697: lea    rdi,[rbx+0x138]
    0x217269e: lea    rsi,[rsp+0x10]
    0x21726a3: mov    QWORD PTR [rsp+0x80],rdi
    0x21726ab: mov    rdx,r14
    0x21726ae: call   1f8c080 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x21726b3: lea    rdi,[rsp+0x10]
    0x21726b8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21726bd: lea    rsi,[rip+0xcbade9]        # 2e2d4ad <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x15d>
    0x21726c4: lea    rdi,[rsp+0x10]
    0x21726c9: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x21726ce: lea    rdi,[rbx+0x160]
    0x21726d5: lea    rsi,[rsp+0x10]
    0x21726da: mov    QWORD PTR [rsp+0x78],rdi
    0x21726df: mov    rdx,r14
    0x21726e2: call   1f718e0 <FAutoVariable<Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x21726e7: lea    rdi,[rsp+0x10]
    0x21726ec: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21726f1: lea    rsi,[rip+0xc8a1b1]        # 2dfc8a9 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0xd9>
    0x21726f8: lea    rdi,[rsp+0x10]
    0x21726fd: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2172702: lea    rdi,[rbx+0x188]
    0x2172709: lea    rsi,[rsp+0x10]
    0x217270e: mov    QWORD PTR [rsp+0x70],rdi
    0x2172713: mov    rdx,r14
    0x2172716: call   1ec5df0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x217271b: lea    rdi,[rsp+0x10]
    0x2172720: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172725: lea    rsi,[rip+0xcbad93]        # 2e2d4bf <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x16f>
    0x217272c: lea    rdi,[rsp+0x10]
    0x2172731: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2172736: lea    rdi,[rbx+0x1b0]
    0x217273d: lea    rsi,[rsp+0x10]
    0x2172742: mov    QWORD PTR [rsp+0x68],rdi
    0x2172747: mov    rdx,r14
    0x217274a: call   1ed96e0 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x217274f: lea    rdi,[rsp+0x10]
    0x2172754: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172759: lea    rsi,[rip+0xcbad77]        # 2e2d4d7 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x187>
    0x2172760: lea    rdi,[rsp+0x10]
    0x2172765: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x217276a: lea    rdi,[rbx+0x1d0]
    0x2172771: lea    rsi,[rsp+0x10]
    0x2172776: mov    QWORD PTR [rsp+0x60],rdi
    0x217277b: mov    rdx,r14
    0x217277e: call   1e02d20 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2172783: lea    rdi,[rsp+0x10]
    0x2172788: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x217278d: lea    rdi,[rbx+0x1f8]
    0x2172794: mov    QWORD PTR [rsp+0x58],rdi
    0x2172799: call   1f97630 <GameCore::AI::BeliefAnalysisJob::BeliefAnalysisJob()@plt>
    0x217279e: lea    rdi,[rbx+0x230]
    0x21727a5: mov    QWORD PTR [rsp+0x50],rdi
    0x21727aa: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21727af: lea    rdi,[rbx+0x240]
    0x21727b6: mov    QWORD PTR [rsp+0x48],rdi
    0x21727bb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21727c0: lea    rdi,[rbx+0x250]
    0x21727c7: mov    QWORD PTR [rsp+0x40],rdi
    0x21727cc: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21727d1: lea    rdi,[rbx+0x260]
    0x21727d8: mov    QWORD PTR [rsp+0x38],rdi
    0x21727dd: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21727e2: lea    rbp,[rbx+0x270]
    0x21727e9: mov    rdi,rbp
    0x21727ec: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x21727f1: mov    QWORD PTR [rsp+0x30],rbp
    0x21727f6: lea    r12,[rbx+0x280]
    0x21727fd: mov    rdi,r12
    0x2172800: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2172805: lea    r13,[rbx+0x290]
    0x217280c: mov    rdi,r13
    0x217280f: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2172814: lea    rbp,[rbx+0x2a0]
    0x217281b: mov    rdi,rbp
    0x217281e: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2172823: lea    r15,[rbx+0x2b0]
    0x217282a: mov    rdi,r15
    0x217282d: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2172832: mov    BYTE PTR [rbx+0x2c0],0x0
    0x2172839: mov    esi,0x1
    0x217283e: mov    rdi,r14
    0x2172841: call   1f61e10 <FAutoArchive::SetDebugFullPayloadDeltaUnion(bool)@plt>
    0x2172846: add    rsp,0xb8
    0x217284d: pop    rbx
    0x217284e: pop    r12
    0x2172850: pop    r13
    0x2172852: pop    r14
    0x2172854: pop    r15
    0x2172856: pop    rbp
    0x2172857: ret
    0x2172858: mov    QWORD PTR [rsp],rax
    0x217285c: mov    rdi,r15
    0x217285f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172864: jmp    217286a
    0x2172866: mov    QWORD PTR [rsp],rax
    0x217286a: mov    rdi,rbp
    0x217286d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172872: jmp    2172878
    0x2172874: mov    QWORD PTR [rsp],rax
    0x2172878: mov    rdi,r13
    0x217287b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172880: jmp    2172886
    0x2172882: mov    QWORD PTR [rsp],rax
    0x2172886: mov    rdi,r12
    0x2172889: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x217288e: jmp    2172894
    0x2172890: mov    QWORD PTR [rsp],rax
    0x2172894: mov    rdi,QWORD PTR [rsp+0x30]
    0x2172899: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x217289e: mov    rdi,QWORD PTR [rsp+0x38]
    0x21728a3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21728a8: mov    rdi,QWORD PTR [rsp+0x40]
    0x21728ad: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21728b2: mov    rdi,QWORD PTR [rsp+0x48]
    0x21728b7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21728bc: mov    rdi,QWORD PTR [rsp+0x50]
    0x21728c1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21728c6: mov    rdi,QWORD PTR [rsp+0x58]
    0x21728cb: call   1e147b0 <Platform::Job::~Job()@plt>
    0x21728d0: mov    rdi,QWORD PTR [rsp+0x60]
    0x21728d5: call   1e49e00 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x21728da: mov    rdi,QWORD PTR [rsp+0x68]
    0x21728df: call   1e1b360 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x21728e4: mov    rdi,QWORD PTR [rsp+0x70]
    0x21728e9: call   1ee37a0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x21728ee: mov    rdi,QWORD PTR [rsp+0x78]
    0x21728f3: call   1eb4b00 <FAutoVariable<Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x21728f8: mov    rdi,QWORD PTR [rsp+0x80]
    0x2172900: call   1ef41d0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172905: mov    rdi,QWORD PTR [rsp+0x88]
    0x217290d: call   1fb2c00 <FAutoVariable<bool, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172912: mov    rdi,QWORD PTR [rsp+0x90]
    0x217291a: call   1fb2c00 <FAutoVariable<bool, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x217291f: mov    rdi,QWORD PTR [rsp+0x98]
    0x2172927: call   1fb2c00 <FAutoVariable<bool, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x217292c: mov    rdi,QWORD PTR [rsp+0xa0]
    0x2172934: call   1f44e80 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172939: mov    rdi,QWORD PTR [rsp+0xa8]
    0x2172941: call   1eceb90 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172946: mov    rdi,QWORD PTR [rsp+0xb0]
    0x217294e: call   1fb2c00 <FAutoVariable<bool, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172953: mov    rdi,r14
    0x2172956: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x217295b: mov    rdi,rbx
    0x217295e: call   1e50f50 <GameCore::AI::IReligious::~IReligious()@plt>
    0x2172963: mov    rdi,QWORD PTR [rsp]
    0x2172967: call   1f76d40 <_Unwind_Resume@plt>
    0x217296c: mov    QWORD PTR [rsp],rax
    0x2172970: jmp    217289e
    0x2172975: mov    QWORD PTR [rsp],rax
    0x2172979: jmp    21728a8
    0x217297e: mov    QWORD PTR [rsp],rax
    0x2172982: jmp    21728b2
    0x2172987: mov    QWORD PTR [rsp],rax
    0x217298b: jmp    21728bc
    0x2172990: mov    QWORD PTR [rsp],rax
    0x2172994: jmp    21728c6
    0x2172999: mov    QWORD PTR [rsp],rax
    0x217299d: jmp    21728d0
    0x21729a2: mov    QWORD PTR [rsp],rax
    0x21729a6: lea    rdi,[rsp+0x10]
    0x21729ab: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21729b0: jmp    21728da
    0x21729b5: mov    QWORD PTR [rsp],rax
    0x21729b9: jmp    21728da
    0x21729be: mov    QWORD PTR [rsp],rax
    0x21729c2: lea    rdi,[rsp+0x10]
    0x21729c7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21729cc: jmp    21728e4
    0x21729d1: mov    QWORD PTR [rsp],rax
    0x21729d5: jmp    21728e4
    0x21729da: mov    QWORD PTR [rsp],rax
    0x21729de: lea    rdi,[rsp+0x10]
    0x21729e3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x21729e8: jmp    21728ee
    0x21729ed: mov    QWORD PTR [rsp],rax
    0x21729f1: jmp    21728ee
    0x21729f6: mov    QWORD PTR [rsp],rax
    0x21729fa: lea    rdi,[rsp+0x10]
    0x21729ff: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172a04: jmp    21728f8
    0x2172a09: mov    QWORD PTR [rsp],rax
    0x2172a0d: jmp    21728f8
    0x2172a12: mov    QWORD PTR [rsp],rax
    0x2172a16: lea    rdi,[rsp+0x10]
    0x2172a1b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172a20: jmp    2172905
    0x2172a25: mov    QWORD PTR [rsp],rax
    0x2172a29: jmp    2172905
    0x2172a2e: mov    QWORD PTR [rsp],rax
    0x2172a32: lea    rdi,[rsp+0x10]
    0x2172a37: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172a3c: jmp    2172912
    0x2172a41: mov    QWORD PTR [rsp],rax
    0x2172a45: jmp    2172912
    0x2172a4a: mov    QWORD PTR [rsp],rax
    0x2172a4e: lea    rdi,[rsp+0x10]
    0x2172a53: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172a58: jmp    217291f
    0x2172a5d: mov    QWORD PTR [rsp],rax
    0x2172a61: jmp    217291f
    0x2172a66: mov    QWORD PTR [rsp],rax
    0x2172a6a: lea    rdi,[rsp+0x10]
    0x2172a6f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172a74: jmp    217292c
    0x2172a79: mov    QWORD PTR [rsp],rax
    0x2172a7d: jmp    217292c
    0x2172a82: mov    QWORD PTR [rsp],rax
    0x2172a86: lea    rdi,[rsp+0x10]
    0x2172a8b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172a90: jmp    2172939
    0x2172a95: mov    QWORD PTR [rsp],rax
    0x2172a99: jmp    2172939
    0x2172a9e: mov    QWORD PTR [rsp],rax
    0x2172aa2: lea    rdi,[rsp+0x10]
    0x2172aa7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172aac: jmp    2172946
    0x2172ab1: mov    QWORD PTR [rsp],rax
    0x2172ab5: jmp    2172946
    0x2172aba: mov    QWORD PTR [rsp],rax
    0x2172abe: lea    rdi,[rsp+0x10]
    0x2172ac3: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172ac8: jmp    2172953
    0x2172acd: mov    QWORD PTR [rsp],rax
    0x2172ad1: jmp    2172953
    0x2172ad6: mov    QWORD PTR [rsp],rax
    0x2172ada: jmp    217295b
    0x2172adf: mov    QWORD PTR [rsp],rax
    0x2172ae3: lea    rdi,[rsp+0x10]
    0x2172ae8: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2172aed: jmp    217295b
    */
    throw "TODO: reconstruct 0x2172470";
}
// XP2 pending 0x2172b00
c6::religion::ReligiousAI::~ReligiousAI() {
    /* XP2 assembly
    0x2172b00: push   rbx
    0x2172b01: mov    rbx,rdi
    0x2172b04: mov    rax,QWORD PTR [rip+0x199562d]        # 3b08138 <vtable for GameCore::AI::Religious+0xe9220>
    0x2172b0b: add    rax,0x10
    0x2172b0f: mov    QWORD PTR [rbx],rax
    0x2172b12: lea    rdi,[rbx+0x2b0]
    0x2172b19: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b1e: lea    rdi,[rbx+0x2a0]
    0x2172b25: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b2a: lea    rdi,[rbx+0x290]
    0x2172b31: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b36: lea    rdi,[rbx+0x280]
    0x2172b3d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b42: lea    rdi,[rbx+0x270]
    0x2172b49: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b4e: lea    rdi,[rbx+0x260]
    0x2172b55: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b5a: lea    rdi,[rbx+0x250]
    0x2172b61: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b66: lea    rdi,[rbx+0x240]
    0x2172b6d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b72: lea    rdi,[rbx+0x230]
    0x2172b79: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172b7e: lea    rdi,[rbx+0x1f8]
    0x2172b85: call   1e147b0 <Platform::Job::~Job()@plt>
    0x2172b8a: lea    rdi,[rbx+0x1d0]
    0x2172b91: call   1e49e00 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172b96: lea    rdi,[rbx+0x1b0]
    0x2172b9d: call   1e1b360 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172ba2: lea    rdi,[rbx+0x188]
    0x2172ba9: call   1ee37a0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172bae: lea    rdi,[rbx+0x160]
    0x2172bb5: call   1eb4b00 <FAutoVariable<Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172bba: lea    rdi,[rbx+0x138]
    0x2172bc1: call   1ef41d0 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172bc6: lea    rdi,[rbx+0x120]
    0x2172bcd: call   1fb2c00 <FAutoVariable<bool, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172bd2: lea    rdi,[rbx+0x108]
    0x2172bd9: call   1fb2c00 <FAutoVariable<bool, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172bde: lea    rdi,[rbx+0xf0]
    0x2172be5: call   1fb2c00 <FAutoVariable<bool, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172bea: lea    rdi,[rbx+0xd8]
    0x2172bf1: call   1f44e80 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172bf6: lea    rdi,[rbx+0xc0]
    0x2172bfd: call   1eceb90 <FAutoVariable<GameCore::AI::Control::ControlPriority, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172c02: lea    rdi,[rbx+0xa8]
    0x2172c09: call   1fb2c00 <FAutoVariable<bool, GameCore::AI::Religious>::~FAutoVariable()@plt>
    0x2172c0e: lea    rdi,[rbx+0x8]
    0x2172c12: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2172c17: mov    rdi,rbx
    0x2172c1a: pop    rbx
    0x2172c1b: jmp    1e50f50 <GameCore::AI::IReligious::~IReligious()@plt>
    */
    throw "TODO: reconstruct 0x2172b00";
}
// XP2 pending 0x2172c20
c6::religion::ReligiousAI::~ReligiousAI() {
    /* XP2 assembly
    0x2172c20: push   rbx
    0x2172c21: mov    rbx,rdi
    0x2172c24: call   1f90120 <GameCore::AI::Religious::~Religious()@plt>
    0x2172c29: mov    rdi,rbx
    0x2172c2c: pop    rbx
    0x2172c2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2172c20";
}
// XP2 pending 0x2171d60
bool c6::religion::ReligiousAI::Initialize(GameCore::Player::Instance * player) {
    /* XP2 assembly
    0x2171d60: push   rbp
    0x2171d61: push   r15
    0x2171d63: push   r14
    0x2171d65: push   rbx
    0x2171d66: sub    rsp,0x18
    0x2171d6a: mov    r14,rsi
    0x2171d6d: mov    rbx,rdi
    0x2171d70: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2171d75: mov    rbp,QWORD PTR [rax]
    0x2171d78: lea    rdx,[rip+0xcbb7b1]        # 2e2d530 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x1e0>
    0x2171d7f: lea    r8,[rip+0xcbb762]        # 2e2d4e8 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x198>
    0x2171d86: mov    esi,0x239efebd
    0x2171d8b: xor    ecx,ecx
    0x2171d8d: mov    rdi,rax
    0x2171d90: call   QWORD PTR [rbp+0x40]
    0x2171d93: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2171d98: mov    r15,rax
    0x2171d9b: mov    rax,QWORD PTR [r15]
    0x2171d9e: mov    rbp,QWORD PTR [rax+0x28]
    0x2171da2: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2171da7: mov    rcx,QWORD PTR [rax]
    0x2171daa: mov    esi,0x10b39140
    0x2171daf: mov    rdi,rax
    0x2171db2: call   QWORD PTR [rcx+0x20]
    0x2171db5: movzx  edx,al
    0x2171db8: mov    esi,0x239efebd
    0x2171dbd: mov    rdi,r15
    0x2171dc0: call   rbp
    0x2171dc2: mov    QWORD PTR [rbx+0xa0],r14
    0x2171dc9: mov    rdi,rbx
    0x2171dcc: call   1f326b0 <GameCore::AI::Religious::InitializeArchive()@plt>
    0x2171dd1: mov    rdi,rbx
    0x2171dd4: call   1e40df0 <GameCore::AI::Religious::InitializeSignals()@plt>
    0x2171dd9: mov    rdi,rbx
    0x2171ddc: call   1e73e80 <GameCore::AI::Religious::InitializeBeliefAnalyzers()@plt>
    0x2171de1: mov    DWORD PTR [rsp+0xc],0xffffffff
    0x2171de9: lea    rdi,[rbx+0xd8]
    0x2171df0: lea    rsi,[rsp+0xc]
    0x2171df5: call   1e379e0 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator=(GameCore::ReligionTypes&&)@plt>
    0x2171dfa: mov    BYTE PTR [rsp+0xb],0x0
    0x2171dff: lea    rdi,[rbx+0xf0]
    0x2171e06: lea    rsi,[rsp+0xb]
    0x2171e0b: call   1f513b0 <FAutoVariable<bool, GameCore::AI::Religious>::operator=(bool&&)@plt>
    0x2171e10: mov    BYTE PTR [rsp+0xa],0x0
    0x2171e15: lea    rdi,[rbx+0x108]
    0x2171e1c: lea    rsi,[rsp+0xa]
    0x2171e21: call   1f513b0 <FAutoVariable<bool, GameCore::AI::Religious>::operator=(bool&&)@plt>
    0x2171e26: mov    BYTE PTR [rsp+0x9],0x0
    0x2171e2b: lea    rdi,[rbx+0x120]
    0x2171e32: lea    rsi,[rsp+0x9]
    0x2171e37: call   1f513b0 <FAutoVariable<bool, GameCore::AI::Religious>::operator=(bool&&)@plt>
    0x2171e3c: lea    rdi,[rbx+0x138]
    0x2171e43: call   1f04a70 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2171e48: mov    r14,rax
    0x2171e4b: call   1f5ee30 <GameCore::Definitions::GetYieldDefinitions()@plt>
    0x2171e50: mov    rdi,rax
    0x2171e53: call   1f28460 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Yield>::GetCount() const@plt>
    0x2171e58: mov    ebp,eax
    0x2171e5a: lea    r15,[rsp+0x10]
    0x2171e5f: xor    esi,esi
    0x2171e61: mov    rdi,r15
    0x2171e64: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2171e69: mov    rdi,r14
    0x2171e6c: mov    esi,ebp
    0x2171e6e: mov    rdx,r15
    0x2171e71: call   1f32130 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::assign(unsigned int, FixedPointT<8u> const&)@plt>
    0x2171e76: mov    BYTE PTR [rsp+0x8],0x1
    0x2171e7b: lea    rdi,[rbx+0xa8]
    0x2171e82: lea    rsi,[rsp+0x8]
    0x2171e87: call   1f513b0 <FAutoVariable<bool, GameCore::AI::Religious>::operator=(bool&&)@plt>
    0x2171e8c: mov    al,BYTE PTR [rbx+0xb8]
    0x2171e92: add    rsp,0x18
    0x2171e96: pop    rbx
    0x2171e97: pop    r14
    0x2171e99: pop    r15
    0x2171e9b: pop    rbp
    0x2171e9c: ret
    */
    throw "TODO: reconstruct 0x2171d60";
}
// XP2 pending 0x2173190
void c6::religion::ReligiousAI::InitializePostLoad() {
    /* XP2 assembly
    0x2173190: push   r14
    0x2173192: push   rbx
    0x2173193: push   rax
    0x2173194: add    rdi,0x188
    0x217319b: call   1f93fe0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x21731a0: mov    r14,rax
    0x21731a3: mov    rdi,r14
    0x21731a6: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x21731ab: mov    rbx,rax
    0x21731ae: mov    rdi,r14
    0x21731b1: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x21731b6: mov    r14,rax
    0x21731b9: cmp    rbx,r14
    0x21731bc: je     21731d1
    0x21731be: xchg   ax,ax
    0x21731c0: mov    rdi,rbx
    0x21731c3: call   1e08150 <GameCore::AI::Control::Handle::InitializePostLoad()@plt>
    0x21731c8: add    rbx,0x10
    0x21731cc: cmp    r14,rbx
    0x21731cf: jne    21731c0
    0x21731d1: add    rsp,0x8
    0x21731d5: pop    rbx
    0x21731d6: pop    r14
    0x21731d8: ret
    */
    throw "TODO: reconstruct 0x2173190";
}
// XP2 pending 0x2171ea0
void c6::religion::ReligiousAI::InitializeBeliefAnalyzers() {
    /* XP2 assembly
    0x2171ea0: push   r15
    0x2171ea2: push   r14
    0x2171ea4: push   r12
    0x2171ea6: push   rbx
    0x2171ea7: push   rax
    0x2171ea8: mov    r14,rdi
    0x2171eab: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2171eb0: mov    rdi,rax
    0x2171eb3: call   1f3dfb0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::GetCount() const@plt>
    0x2171eb8: mov    ebx,eax
    0x2171eba: lea    r15,[r14+0x160]
    0x2171ec1: mov    rdi,r15
    0x2171ec4: call   1e15cd0 <FAutoVariable<Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2171ec9: mov    r12d,ebx
    0x2171ecc: mov    rdi,rax
    0x2171ecf: mov    rsi,r12
    0x2171ed2: call   1eca560 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2171ed7: test   ebx,ebx
    0x2171ed9: je     2171f0d
    0x2171edb: xor    ebx,ebx
    0x2171edd: nop    DWORD PTR [rax]
    0x2171ee0: mov    rdi,r15
    0x2171ee3: call   1e15cd0 <FAutoVariable<Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2171ee8: mov    rdi,rax
    0x2171eeb: mov    rsi,rbx
    0x2171eee: call   1e03730 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2171ef3: mov    rdx,QWORD PTR [r14+0xa0]
    0x2171efa: mov    rdi,rax
    0x2171efd: mov    esi,ebx
    0x2171eff: call   1f31600 <GameCore::AI::BeliefAnalysis::Initialize(GameCore::BeliefTypes, GameCore::Player::Instance const*)@plt>
    0x2171f04: add    rbx,0x1
    0x2171f08: cmp    r12,rbx
    0x2171f0b: jne    2171ee0
    0x2171f0d: add    rsp,0x8
    0x2171f11: pop    rbx
    0x2171f12: pop    r12
    0x2171f14: pop    r14
    0x2171f16: pop    r15
    0x2171f18: ret
    */
    throw "TODO: reconstruct 0x2171ea0";
}
// XP2 pending 0x21731e0
void c6::religion::ReligiousAI::Uninitialize() {
    /* XP2 assembly
    0x21731e0: push   r14
    0x21731e2: push   rbx
    0x21731e3: push   rax
    0x21731e4: mov    rbx,rdi
    0x21731e7: lea    rdi,[rbx+0x160]
    0x21731ee: call   1e15cd0 <FAutoVariable<Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x21731f3: mov    rdi,rax
    0x21731f6: call   1e7d120 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x21731fb: lea    rdi,[rbx+0x188]
    0x2173202: call   1f93fe0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2173207: mov    rdi,rax
    0x217320a: call   1f6e790 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x217320f: lea    rdi,[rbx+0x1b0]
    0x2173216: call   1e8ce10 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::Religious>::edit()@plt>
    0x217321b: mov    rdi,rax
    0x217321e: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x2173223: lea    rdi,[rbx+0x138]
    0x217322a: call   1f04a70 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x217322f: mov    rdi,rax
    0x2173232: call   1f5e730 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2173237: lea    r14,[rbx+0xa8]
    0x217323e: cmp    BYTE PTR [rbx+0xb8],0x0
    0x2173245: je     2173346
    0x217324b: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2173252: test   rdi,rdi
    0x2173255: je     2173346
    0x217325b: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2173260: lea    rdi,[rax+0x1e0]
    0x2173267: lea    rsi,[rbx+0x230]
    0x217326e: call   1e51620 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2173273: mov    rdi,QWORD PTR [rbx+0xa0]
    0x217327a: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x217327f: lea    rdi,[rax+0x258]
    0x2173286: lea    rsi,[rbx+0x260]
    0x217328d: call   1f5abb0 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2173292: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2173299: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x217329e: lea    rdi,[rax+0x1f8]
    0x21732a5: lea    rsi,[rbx+0x240]
    0x21732ac: call   1e2fe60 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21732b1: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21732b8: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21732bd: lea    rdi,[rax+0x210]
    0x21732c4: lea    rsi,[rbx+0x250]
    0x21732cb: call   1f26440 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21732d0: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21732d7: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21732dc: lea    rdi,[rax+0x270]
    0x21732e3: lea    rsi,[rbx+0x2a0]
    0x21732ea: call   1e5c5c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x21732ef: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21732f6: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x21732fb: lea    rdi,[rax+0x30]
    0x21732ff: lea    rsi,[rbx+0x270]
    0x2173306: call   1f1f240 <GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x217330b: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2173312: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2173317: lea    rdi,[rax+0x48]
    0x217331b: lea    rsi,[rbx+0x280]
    0x2173322: call   1f1f240 <GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2173327: mov    rdi,QWORD PTR [rbx+0xa0]
    0x217332e: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2173333: lea    rdi,[rax+0x168]
    0x217333a: lea    rsi,[rbx+0x2b0]
    0x2173341: call   1e8e080 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2173346: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x217334b: mov    rdi,rax
    0x217334e: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2173353: lea    rdi,[rax+0x1758]
    0x217335a: lea    rsi,[rbx+0x290]
    0x2173361: call   1e67750 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Unsubscribe(GameCore::Message::Handle&)@plt>
    0x2173366: lea    rdi,[rbx+0x1d0]
    0x217336d: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2173372: mov    rdi,rax
    0x2173375: call   1ec2090 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x217337a: mov    QWORD PTR [rbx+0xa0],0x0
    0x2173385: mov    BYTE PTR [rsp+0x7],0x0
    0x217338a: lea    rsi,[rsp+0x7]
    0x217338f: mov    rdi,r14
    0x2173392: call   1f513b0 <FAutoVariable<bool, GameCore::AI::Religious>::operator=(bool&&)@plt>
    0x2173397: add    rsp,0x8
    0x217339b: pop    rbx
    0x217339c: pop    r14
    0x217339e: ret
    */
    throw "TODO: reconstruct 0x21731e0";
}
// XP2 pending 0x21733a0
GameCore::BeliefTypes c6::religion::ReligiousAI::ChoosePantheonBelief() const {
    /* XP2 assembly
    0x21733a0: push   rbp
    0x21733a1: push   r15
    0x21733a3: push   r14
    0x21733a5: push   r13
    0x21733a7: push   r12
    0x21733a9: push   rbx
    0x21733aa: sub    rsp,0x18
    0x21733ae: mov    rbp,rdi
    0x21733b1: mov    rdi,rsp
    0x21733b4: xor    esi,esi
    0x21733b6: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21733bb: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x21733c0: mov    r14,rax
    0x21733c3: add    rbp,0x170
    0x21733ca: mov    rdi,rbp
    0x21733cd: call   1f51350 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21733d2: mov    rbx,rax
    0x21733d5: mov    rdi,rbp
    0x21733d8: call   1ed54f0 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21733dd: mov    r15,rax
    0x21733e0: mov    ebp,0xffffffff
    0x21733e5: cmp    rbx,r15
    0x21733e8: je     217348d
    0x21733ee: lea    r12,[rsp+0x10]
    0x21733f3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2173400: mov    rdi,rbx
    0x2173403: call   1e530c0 <GameCore::AI::BeliefAnalysis::GetBelief() const@plt>
    0x2173408: mov    rdi,r14
    0x217340b: mov    esi,eax
    0x217340d: call   1e1f5e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::At(unsigned int) const@plt>
    0x2173412: mov    rdi,rax
    0x2173415: call   1f16030 <GameCore::Definition::Belief::GetBeliefClassTypeReference() const@plt>
    0x217341a: mov    rdi,rax
    0x217341d: call   1e347d0 <GameCore::Definition::BeliefClass::GetCollectionIndex() const@plt>
    0x2173422: test   eax,eax
    0x2173424: jne    2173480
    0x2173426: mov    rdi,rbx
    0x2173429: call   1e02c80 <GameCore::AI::BeliefAnalysis::IsTaken() const@plt>
    0x217342e: test   al,al
    0x2173430: jne    2173480
    0x2173432: mov    rdi,r12
    0x2173435: mov    rsi,rbx
    0x2173438: call   1e72950 <GameCore::AI::BeliefAnalysis::GetBonus() const@plt>
    0x217343d: mov    rdi,r12
    0x2173440: mov    rsi,rsp
    0x2173443: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2173448: cmp    ebp,0xffffffff
    0x217344b: je     2173451
    0x217344d: test   al,al
    0x217344f: je     2173480
    0x2173451: mov    rdi,rbx
    0x2173454: call   1e530c0 <GameCore::AI::BeliefAnalysis::GetBelief() const@plt>
    0x2173459: mov    ebp,eax
    0x217345b: lea    r13,[rsp+0x8]
    0x2173460: mov    rdi,r13
    0x2173463: mov    rsi,rbx
    0x2173466: call   1e72950 <GameCore::AI::BeliefAnalysis::GetBonus() const@plt>
    0x217346b: mov    rdi,rsp
    0x217346e: mov    rsi,r13
    0x2173471: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2173476: cs nop WORD PTR [rax+rax*1+0x0]
    0x2173480: add    rbx,0x30
    0x2173484: cmp    r15,rbx
    0x2173487: jne    2173400
    0x217348d: mov    eax,ebp
    0x217348f: add    rsp,0x18
    0x2173493: pop    rbx
    0x2173494: pop    r12
    0x2173496: pop    r13
    0x2173498: pop    r14
    0x217349a: pop    r15
    0x217349c: pop    rbp
    0x217349d: ret
    */
    throw "TODO: reconstruct 0x21733a0";
}
// XP2 pending 0x21734a0
bool c6::religion::ReligiousAI::TryPurchaseUnit(GameCore::City::Instance * city, GameCore::UnitTypes unit, GameCore::MilitaryFormationTypes eMilitaryFormation) {
    /* XP2 assembly
    0x21734a0: push   rbp
    0x21734a1: push   r15
    0x21734a3: push   r14
    0x21734a5: push   r13
    0x21734a7: push   r12
    0x21734a9: push   rbx
    0x21734aa: sub    rsp,0x48
    0x21734ae: mov    ebp,edx
    0x21734b0: mov    r13,rsi
    0x21734b3: mov    rbx,rdi
    0x21734b6: mov    rdi,QWORD PTR [rbx+0xa0]
    0x21734bd: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x21734c2: mov    r12,rax
    0x21734c5: mov    rdi,r12
    0x21734c8: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x21734cd: mov    QWORD PTR [rsp+0x8],rax
    0x21734d2: mov    rdi,r12
    0x21734d5: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x21734da: mov    QWORD PTR [rsp+0x28],rax
    0x21734df: lea    rdi,[rsp+0x8]
    0x21734e4: lea    rsi,[rsp+0x28]
    0x21734e9: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x21734ee: test   al,al
    0x21734f0: je     217369c
    0x21734f6: mov    QWORD PTR [rsp+0x10],rbx
    0x21734fb: lea    rax,[rbx+0xd8]
    0x2173502: mov    QWORD PTR [rsp+0x18],rax
    0x2173507: lea    r15,[rsp+0x8]
    0x217350c: lea    rbx,[rsp+0x28]
    0x2173511: mov    QWORD PTR [rsp+0x20],r13
    0x2173516: jmp    2173570
    0x2173518: mov    DWORD PTR [rsp+0x28],0xffffffff
    0x2173520: mov    rdi,QWORD PTR [rsp+0x18]
    0x2173525: mov    rsi,rbx
    0x2173528: call   1e83f40 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator==(GameCore::ReligionTypes const&) const@plt>
    0x217352d: test   al,al
    0x217352f: jne    2173674
    0x2173535: mov    rdi,r15
    0x2173538: call   1fa9010 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x217353d: mov    rdi,rax
    0x2173540: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x2173545: mov    rdi,rax
    0x2173548: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x217354d: mov    rcx,QWORD PTR [rsp+0x10]
    0x2173552: cmp    eax,DWORD PTR [rcx+0xe8]
    0x2173558: je     21735fe
    0x217355e: jmp    2173674
    0x2173563: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2173570: test   r13,r13
    0x2173573: je     2173586
    0x2173575: mov    rdi,r15
    0x2173578: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x217357d: cmp    rax,r13
    0x2173580: jne    2173674
    0x2173586: mov    rdi,r15
    0x2173589: call   1fa9010 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x217358e: mov    rdi,rax
    0x2173591: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x2173596: mov    rdi,rax
    0x2173599: call   1e066f0 <GameCore::AI::CityBuild::IsUnderThreat() const@plt>
    0x217359e: test   al,al
    0x21735a0: je     21735c1
    0x21735a2: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21735a7: mov    rdi,rax
    0x21735aa: mov    esi,ebp
    0x21735ac: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21735b1: mov    rdi,rax
    0x21735b4: call   1f5b350 <GameCore::Definition::Unit::GetCombat() const@plt>
    0x21735b9: test   eax,eax
    0x21735bb: je     2173674
    0x21735c1: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x21735c6: mov    rdi,rax
    0x21735c9: mov    esi,ebp
    0x21735cb: call   1f905f0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::At(unsigned int) const@plt>
    0x21735d0: mov    rdi,rax
    0x21735d3: call   1f8a120 <GameCore::Definition::Unit::GetReligiousStrength() const@plt>
    0x21735d8: test   eax,eax
    0x21735da: je     21735fe
    0x21735dc: mov    rdi,r15
    0x21735df: call   1fa9010 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x21735e4: mov    rdi,rax
    0x21735e7: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x21735ec: mov    rdi,rax
    0x21735ef: mov    esi,ebp
    0x21735f1: call   1e18dc0 <GameCore::City::Gold::IsUnitFaithPurchaseEnabled(GameCore::UnitTypes) const@plt>
    0x21735f6: test   al,al
    0x21735f8: je     2173518
    0x21735fe: mov    rdi,rbx
    0x2173601: call   1eeea20 <GameCore::City::Commands::Request::Request()@plt>
    0x2173606: mov    rdi,r15
    0x2173609: call   1fa9010 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x217360e: mov    rdi,rax
    0x2173611: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2173616: mov    rcx,QWORD PTR [rip+0x199c45b]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x217361d: mov    ecx,DWORD PTR [rcx]
    0x217361f: xor    esi,esi
    0x2173621: mov    edi,ebp
    0x2173623: mov    rdx,rax
    0x2173626: mov    r8,rbx
    0x2173629: call   1e0c760 <GameCore::City::Commands::Purchase::MakeRequest(GameCore::UnitTypes, GameCore::MilitaryFormationTypes, GameCore::PlotCoord const&, GameCore::YieldTypes, GameCore::City::Commands::Request*)@plt>
    0x217362e: test   al,al
    0x2173630: je     217366c
    0x2173632: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x2173637: mov    r14,rax
    0x217363a: mov    rax,QWORD PTR [r14]
    0x217363d: mov    r13,r12
    0x2173640: mov    r12,QWORD PTR [rax+0x50]
    0x2173644: mov    rdi,r15
    0x2173647: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x217364c: xor    edx,edx
    0x217364e: xor    r8d,r8d
    0x2173651: xor    r9d,r9d
    0x2173654: mov    rdi,r14
    0x2173657: mov    rsi,rax
    0x217365a: mov    rcx,rbx
    0x217365d: call   r12
    0x2173660: mov    r12,r13
    0x2173663: mov    r13,QWORD PTR [rsp+0x20]
    0x2173668: test   al,al
    0x217366a: jne    21736ad
    0x217366c: mov    rdi,rbx
    0x217366f: call   1e6e6c0 <GameCore::City::Commands::Command::~Command()@plt>
    0x2173674: mov    rdi,r15
    0x2173677: call   1fa5a50 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x217367c: mov    rdi,r12
    0x217367f: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2173684: mov    QWORD PTR [rsp+0x28],rax
    0x2173689: mov    rdi,r15
    0x217368c: mov    rsi,rbx
    0x217368f: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2173694: test   al,al
    0x2173696: jne    2173570
    0x217369c: xor    eax,eax
    0x217369e: add    rsp,0x48
    0x21736a2: pop    rbx
    0x21736a3: pop    r12
    0x21736a5: pop    r13
    0x21736a7: pop    r14
    0x21736a9: pop    r15
    0x21736ab: pop    rbp
    0x21736ac: ret
    0x21736ad: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x21736b2: mov    rbx,rax
    0x21736b5: mov    rax,QWORD PTR [rbx]
    0x21736b8: mov    rbp,QWORD PTR [rax+0x58]
    0x21736bc: lea    rdi,[rsp+0x8]
    0x21736c1: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x21736c6: lea    rcx,[rsp+0x28]
    0x21736cb: xor    edx,edx
    0x21736cd: mov    rdi,rbx
    0x21736d0: mov    rsi,rax
    0x21736d3: call   rbp
    0x21736d5: lea    rdi,[rsp+0x28]
    0x21736da: call   1e6e6c0 <GameCore::City::Commands::Command::~Command()@plt>
    0x21736df: mov    al,0x1
    0x21736e1: jmp    217369e
    0x21736e3: jmp    21736e5
    0x21736e5: mov    rbx,rax
    0x21736e8: lea    rdi,[rsp+0x28]
    0x21736ed: call   1e6e6c0 <GameCore::City::Commands::Command::~Command()@plt>
    0x21736f2: mov    rdi,rbx
    0x21736f5: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21734a0";
}
// XP2 pending 0x2173700
bool c6::religion::ReligiousAI::TryPurchaseBuilding(GameCore::City::Instance * city, GameCore::BuildingTypes building) {
    /* XP2 assembly
    0x2173700: push   rbp
    0x2173701: push   r15
    0x2173703: push   r14
    0x2173705: push   r13
    0x2173707: push   r12
    0x2173709: push   rbx
    0x217370a: sub    rsp,0x38
    0x217370e: mov    r14d,edx
    0x2173711: mov    r13,rsi
    0x2173714: mov    rdi,QWORD PTR [rdi+0xa0]
    0x217371b: call   1f4d190 <GameCore::Player::Instance::EditCities()@plt>
    0x2173720: mov    r12,rax
    0x2173723: mov    rdi,r12
    0x2173726: call   1fa1310 <GameCore::Player::Cities::Begin()@plt>
    0x217372b: mov    QWORD PTR [rsp+0x8],rax
    0x2173730: mov    rdi,r12
    0x2173733: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2173738: mov    QWORD PTR [rsp+0x18],rax
    0x217373d: lea    rdi,[rsp+0x8]
    0x2173742: lea    rsi,[rsp+0x18]
    0x2173747: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x217374c: test   al,al
    0x217374e: je     2173840
    0x2173754: lea    r15,[rsp+0x8]
    0x2173759: lea    rbp,[rsp+0x18]
    0x217375e: mov    QWORD PTR [rsp+0x10],r12
    0x2173763: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2173770: test   r13,r13
    0x2173773: je     2173786
    0x2173775: mov    rdi,r15
    0x2173778: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x217377d: cmp    rax,r13
    0x2173780: jne    2173818
    0x2173786: mov    rdi,r15
    0x2173789: call   1fa9010 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x217378e: mov    rdi,rax
    0x2173791: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x2173796: mov    rdi,rax
    0x2173799: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x217379e: cmp    eax,0xffffffff
    0x21737a1: je     2173818
    0x21737a3: mov    rdi,rbp
    0x21737a6: call   1eeea20 <GameCore::City::Commands::Request::Request()@plt>
    0x21737ab: mov    rdi,r15
    0x21737ae: call   1fa9010 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator->()@plt>
    0x21737b3: mov    rdi,rax
    0x21737b6: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x21737bb: mov    rcx,QWORD PTR [rip+0x199c2b6]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x21737c2: mov    edx,DWORD PTR [rcx]
    0x21737c4: mov    edi,r14d
    0x21737c7: mov    rsi,rax
    0x21737ca: mov    rcx,rbp
    0x21737cd: call   1e9d8a0 <GameCore::City::Commands::Purchase::MakeRequest(GameCore::BuildingTypes, GameCore::PlotCoord const&, GameCore::YieldTypes, GameCore::City::Commands::Request*)@plt>
    0x21737d2: test   al,al
    0x21737d4: je     2173810
    0x21737d6: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x21737db: mov    rbx,rax
    0x21737de: mov    rax,QWORD PTR [rbx]
    0x21737e1: mov    r12d,r14d
    0x21737e4: mov    r14,QWORD PTR [rax+0x50]
    0x21737e8: mov    rdi,r15
    0x21737eb: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x21737f0: xor    edx,edx
    0x21737f2: xor    r8d,r8d
    0x21737f5: xor    r9d,r9d
    0x21737f8: mov    rdi,rbx
    0x21737fb: mov    rsi,rax
    0x21737fe: mov    rcx,rbp
    0x2173801: call   r14
    0x2173804: mov    r14d,r12d
    0x2173807: mov    r12,QWORD PTR [rsp+0x10]
    0x217380c: test   al,al
    0x217380e: jne    2173851
    0x2173810: mov    rdi,rbp
    0x2173813: call   1e6e6c0 <GameCore::City::Commands::Command::~Command()@plt>
    0x2173818: mov    rdi,r15
    0x217381b: call   1fa5a50 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2173820: mov    rdi,r12
    0x2173823: call   1ed11e0 <GameCore::Player::Cities::End()@plt>
    0x2173828: mov    QWORD PTR [rsp+0x18],rax
    0x217382d: mov    rdi,r15
    0x2173830: mov    rsi,rbp
    0x2173833: call   1ef14b0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator const&)@plt>
    0x2173838: test   al,al
    0x217383a: jne    2173770
    0x2173840: xor    eax,eax
    0x2173842: add    rsp,0x38
    0x2173846: pop    rbx
    0x2173847: pop    r12
    0x2173849: pop    r13
    0x217384b: pop    r14
    0x217384d: pop    r15
    0x217384f: pop    rbp
    0x2173850: ret
    0x2173851: call   1e3ccb0 <GameCore::City::Commands::Manager::Edit()@plt>
    0x2173856: mov    rbx,rax
    0x2173859: mov    rax,QWORD PTR [rbx]
    0x217385c: mov    rbp,QWORD PTR [rax+0x58]
    0x2173860: lea    rdi,[rsp+0x8]
    0x2173865: call   1eaff20 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x217386a: lea    rcx,[rsp+0x18]
    0x217386f: xor    edx,edx
    0x2173871: mov    rdi,rbx
    0x2173874: mov    rsi,rax
    0x2173877: call   rbp
    0x2173879: lea    rdi,[rsp+0x18]
    0x217387e: call   1e6e6c0 <GameCore::City::Commands::Command::~Command()@plt>
    0x2173883: mov    al,0x1
    0x2173885: jmp    2173842
    0x2173887: jmp    2173889
    0x2173889: mov    rbx,rax
    0x217388c: lea    rdi,[rsp+0x18]
    0x2173891: call   1e6e6c0 <GameCore::City::Commands::Command::~Command()@plt>
    0x2173896: mov    rdi,rbx
    0x2173899: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2173700";
}
// XP2 pending 0x21738a0
GameCore::PlayerTypes c6::religion::ReligiousAI::GetOwner() const {
    /* XP2 assembly
    0x21738a0: mov    rdi,QWORD PTR [rdi+0xa0]
    0x21738a7: jmp    1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    */
    throw "TODO: reconstruct 0x21738a0";
}
// XP2 pending 0x2173990
void c6::religion::ReligiousAI::DoTurnActivate(GameCore::AI::Control::ControlPriority priority, bool firstActivation) {
    /* XP2 assembly
    0x2173990: push   rbp
    0x2173991: push   r15
    0x2173993: push   r14
    0x2173995: push   r13
    0x2173997: push   r12
    0x2173999: push   rbx
    0x217399a: sub    rsp,0x38
    0x217399e: mov    r15,rdi
    0x21739a1: cmp    DWORD PTR [r15+0xd0],esi
    0x21739a8: jne    2173d75
    0x21739ae: test   dl,dl
    0x21739b0: je     2173d75
    0x21739b6: call   1ecc600 <GameCore::Game::Religion::Edit()@plt>
    0x21739bb: mov    rbx,rax
    0x21739be: cmp    BYTE PTR [r15+0x100],0x0
    0x21739c6: je     2173a03
    0x21739c8: lea    r14,[r15+0xf0]
    0x21739cf: mov    rdi,QWORD PTR [r15+0xa0]
    0x21739d6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21739db: mov    ebp,eax
    0x21739dd: mov    rdi,r15
    0x21739e0: call   1ea9440 <GameCore::AI::Religious::ChoosePantheonBelief() const@plt>
    0x21739e5: mov    rdi,rbx
    0x21739e8: mov    esi,ebp
    0x21739ea: mov    edx,eax
    0x21739ec: call   1fb8bd8 <GameCore::Game::Religion::FoundPantheon(GameCore::PlayerTypes, GameCore::BeliefTypes)@plt>
    0x21739f1: mov    BYTE PTR [rsp+0x10],0x0
    0x21739f6: lea    rsi,[rsp+0x10]
    0x21739fb: mov    rdi,r14
    0x21739fe: call   1f513b0 <FAutoVariable<bool, GameCore::AI::Religious>::operator=(bool&&)@plt>
    0x2173a03: mov    QWORD PTR [rsp+0x8],rbx
    0x2173a08: cmp    BYTE PTR [r15+0x118],0x0
    0x2173a10: je     2173b09
    0x2173a16: lea    r13,[r15+0x188]
    0x2173a1d: mov    rdi,r13
    0x2173a20: call   1f93fe0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2173a25: mov    rbx,rax
    0x2173a28: mov    rdi,r13
    0x2173a2b: call   1f93fe0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2173a30: mov    rdi,rax
    0x2173a33: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2173a38: mov    rbp,rax
    0x2173a3b: mov    rdi,r13
    0x2173a3e: call   1f93fe0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2173a43: mov    rdi,rax
    0x2173a46: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2173a4b: mov    rdi,rbp
    0x2173a4e: mov    rsi,rax
    0x2173a51: mov    rdx,r15
    0x2173a54: call   2175d00 <GameCore::AI::Control::Handle* std::__1::remove_if<GameCore::AI::Control::Handle*, GameCore::AI::Religious::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_7>(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*, GameCore::AI::Religious::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_7)>
    0x2173a59: mov    rbp,rax
    0x2173a5c: mov    rdi,r13
    0x2173a5f: call   1f93fe0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2173a64: mov    rdi,rax
    0x2173a67: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2173a6c: mov    rdi,rbx
    0x2173a6f: mov    rsi,rbp
    0x2173a72: mov    rdx,rax
    0x2173a75: call   1f02870 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::erase(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*)@plt>
    0x2173a7a: mov    rdi,r13
    0x2173a7d: call   1f93fe0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2173a82: mov    rdi,rax
    0x2173a85: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2173a8a: mov    rbx,rax
    0x2173a8d: mov    rdi,r13
    0x2173a90: call   1f93fe0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2173a95: mov    rdi,rax
    0x2173a98: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2173a9d: mov    rbp,rax
    0x2173aa0: mov    QWORD PTR [rsp+0x10],r15
    0x2173aa5: cmp    rbx,rbp
    0x2173aa8: je     2173ac4
    0x2173aaa: lea    r14,[rsp+0x10]
    0x2173aaf: nop
    0x2173ab0: mov    rdi,r14
    0x2173ab3: mov    rsi,rbx
    0x2173ab6: call   2178430 <GameCore::AI::Religious::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_8::operator()(GameCore::AI::Control::Handle&) const>
    0x2173abb: add    rbx,0x10
    0x2173abf: cmp    rbp,rbx
    0x2173ac2: jne    2173ab0
    0x2173ac4: mov    rdi,r13
    0x2173ac7: call   1f93fe0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2173acc: mov    rdi,rax
    0x2173acf: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2173ad4: mov    r12,rax
    0x2173ad7: mov    rdi,r13
    0x2173ada: call   1f93fe0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2173adf: mov    rdi,rax
    0x2173ae2: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2173ae7: mov    rbp,rax
    0x2173aea: sub    rax,r12
    0x2173aed: mov    r14,rax
    0x2173af0: sar    r14,0x4
    0x2173af4: test   rax,rax
    0x2173af7: jle    2173b6e
    0x2173af9: mov    rdi,r14
    0x2173afc: call   1ee4920 <std::__1::pair<GameCore::AI::Control::Handle*, long> std::__1::get_temporary_buffer<GameCore::AI::Control::Handle>(long)@plt>
    0x2173b01: mov    rbx,rax
    0x2173b04: mov    r9,rdx
    0x2173b07: jmp    2173b73
    0x2173b09: lea    r14,[r15+0x108]
    0x2173b10: mov    BYTE PTR [rsp+0x10],0x1
    0x2173b15: lea    rsi,[rsp+0x10]
    0x2173b1a: mov    rdi,r14
    0x2173b1d: call   1f513b0 <FAutoVariable<bool, GameCore::AI::Religious>::operator=(bool&&)@plt>
    0x2173b22: lea    rbx,[r15+0x170]
    0x2173b29: mov    rdi,rbx
    0x2173b2c: call   1f51350 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2173b31: mov    rbp,rax
    0x2173b34: mov    rdi,rbx
    0x2173b37: call   1ed54f0 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2173b3c: mov    rbx,rax
    0x2173b3f: cmp    rbp,rbx
    0x2173b42: je     2173a16
    0x2173b48: nop    DWORD PTR [rax+rax*1+0x0]
    0x2173b50: mov    rdi,rbp
    0x2173b53: call   1e02c80 <GameCore::AI::BeliefAnalysis::IsTaken() const@plt>
    0x2173b58: test   al,al
    0x2173b5a: je     2173ddd
    0x2173b60: add    rbp,0x30
    0x2173b64: cmp    rbx,rbp
    0x2173b67: jne    2173b50
    0x2173b69: jmp    2173a16
    0x2173b6e: xor    ebx,ebx
    0x2173b70: xor    r9d,r9d
    0x2173b73: lea    rdx,[rsp+0x10]
    0x2173b78: mov    rdi,r12
    0x2173b7b: mov    rsi,rbp
    0x2173b7e: mov    rcx,r14
    0x2173b81: mov    r8,rbx
    0x2173b84: call   2178470 <void std::__1::__stable_sort<GameCore::AI::Religious::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_9&, GameCore::AI::Control::Handle*>(GameCore::AI::Control::Handle*, GameCore::AI::Control::Handle*, GameCore::AI::Religious::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)::$_9&, std::__1::iterator_traits<GameCore::AI::Control::Handle*>::difference_type, std::__1::iterator_traits<GameCore::AI::Control::Handle*>::value_type*, long)>
    0x2173b89: test   rbx,rbx
    0x2173b8c: mov    r14,QWORD PTR [rsp+0x8]
    0x2173b91: je     2173b9b
    0x2173b93: mov    rdi,rbx
    0x2173b96: call   1e79f60 <operator delete(void*)@plt>
    0x2173b9b: mov    rdi,QWORD PTR [r15+0xa0]
    0x2173ba2: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2173ba7: test   al,al
    0x2173ba9: jne    2173bfd
    0x2173bab: mov    rdi,r13
    0x2173bae: call   1f93fe0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2173bb3: mov    rbp,rax
    0x2173bb6: mov    rdi,rbp
    0x2173bb9: call   1efcff0 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::begin()@plt>
    0x2173bbe: mov    rbx,rax
    0x2173bc1: mov    rdi,rbp
    0x2173bc4: call   1efa240 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::end()@plt>
    0x2173bc9: mov    rbp,rax
    0x2173bcc: cmp    rbx,rbp
    0x2173bcf: je     2173bfd
    0x2173bd1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2173be0: mov    rdi,rbx
    0x2173be3: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2173be8: mov    rcx,QWORD PTR [rax]
    0x2173beb: mov    rdi,rax
    0x2173bee: mov    rsi,r15
    0x2173bf1: call   QWORD PTR [rcx+0x38]
    0x2173bf4: add    rbx,0x10
    0x2173bf8: cmp    rbp,rbx
    0x2173bfb: jne    2173be0
    0x2173bfd: mov    rdi,QWORD PTR [r15+0xa0]
    0x2173c04: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2173c09: mov    rdi,r14
    0x2173c0c: mov    esi,eax
    0x2173c0e: call   1e69810 <GameCore::Game::Religion::GetReligionCreatedByPlayer(GameCore::PlayerTypes)@plt>
    0x2173c13: mov    rdi,QWORD PTR [r15+0xa0]
    0x2173c1a: test   rax,rax
    0x2173c1d: je     2173d84
    0x2173c23: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2173c28: mov    rdi,r14
    0x2173c2b: mov    esi,eax
    0x2173c2d: call   1e69810 <GameCore::Game::Religion::GetReligionCreatedByPlayer(GameCore::PlayerTypes)@plt>
    0x2173c32: lea    rdi,[r15+0xd8]
    0x2173c39: mov    rsi,rax
    0x2173c3c: call   1f3e3d0 <void CopyAssignment<GameCore::ReligionTypes, FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious> >(FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>&, GameCore::ReligionTypes const&)@plt>
    0x2173c41: mov    rdi,QWORD PTR [r15+0xa0]
    0x2173c48: call   1f6ea20 <GameCore::Player::Instance::IsBarbarian() const@plt>
    0x2173c4d: test   al,al
    0x2173c4f: jne    2173d5d
    0x2173c55: mov    rdi,QWORD PTR [r15+0xa0]
    0x2173c5c: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2173c61: test   al,al
    0x2173c63: jne    2173d5d
    0x2173c69: mov    rdi,QWORD PTR [r15+0xa0]
    0x2173c70: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2173c75: mov    rbx,rax
    0x2173c78: mov    rdi,rbx
    0x2173c7b: call   1f21ba0 <GameCore::Player::Units::begin()@plt>
    0x2173c80: mov    QWORD PTR [rsp],rax
    0x2173c84: mov    rdi,rbx
    0x2173c87: call   1fb4c90 <GameCore::Player::Units::end()@plt>
    0x2173c8c: mov    QWORD PTR [rsp+0x30],rax
    0x2173c91: mov    rdi,rsp
    0x2173c94: lea    rsi,[rsp+0x30]
    0x2173c99: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2173c9e: test   al,al
    0x2173ca0: je     2173d5d
    0x2173ca6: mov    r13,rsp
    0x2173ca9: lea    r14,[rsp+0x10]
    0x2173cae: lea    r12,[rsp+0x30]
    0x2173cb3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2173cc0: mov    rdi,r13
    0x2173cc3: call   1e522b0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator*()@plt>
    0x2173cc8: mov    rbx,rax
    0x2173ccb: mov    rdi,rbx
    0x2173cce: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x2173cd3: mov    rdi,rax
    0x2173cd6: call   1fb89d8 <GameCore::Unit::Religion::GetReligiousStrength() const@plt>
    0x2173cdb: test   eax,eax
    0x2173cdd: jle    2173d42
    0x2173cdf: mov    rdi,rbx
    0x2173ce2: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x2173ce7: mov    rdi,rax
    0x2173cea: call   1fb8c28 <GameCore::Unit::Religion::GetReligionType() const@plt>
    0x2173cef: cmp    eax,DWORD PTR [r15+0xe8]
    0x2173cf6: je     2173d42
    0x2173cf8: mov    rdi,r14
    0x2173cfb: call   1f840e0 <GameCore::Unit::Commands::Request::Request()@plt>
    0x2173d00: call   1ecaff0 <GameCore::Unit::Commands::Delete::GetCommandType()@plt>
    0x2173d05: mov    DWORD PTR [rsp+0x10],eax
    0x2173d09: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2173d0e: mov    rbp,QWORD PTR [rax]
    0x2173d11: xor    ecx,ecx
    0x2173d13: xor    r8d,r8d
    0x2173d16: mov    rdi,rax
    0x2173d19: mov    rsi,rbx
    0x2173d1c: mov    rdx,r14
    0x2173d1f: call   QWORD PTR [rbp+0x50]
    0x2173d22: test   al,al
    0x2173d24: je     2173d3a
    0x2173d26: call   1efba00 <GameCore::Unit::Commands::Manager::Edit()@plt>
    0x2173d2b: mov    rcx,QWORD PTR [rax]
    0x2173d2e: mov    rdi,rax
    0x2173d31: mov    rsi,rbx
    0x2173d34: mov    rdx,r14
    0x2173d37: call   QWORD PTR [rcx+0x60]
    0x2173d3a: mov    rdi,r14
    0x2173d3d: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2173d42: mov    rdi,r13
    0x2173d45: call   1e055c0 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator++()@plt>
    0x2173d4a: mov    rdi,r13
    0x2173d4d: mov    rsi,r12
    0x2173d50: call   1ecf280 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::iterator const&)@plt>
    0x2173d55: test   al,al
    0x2173d57: jne    2173cc0
    0x2173d5d: mov    rdi,r15
    0x2173d60: call   1e8d550 <GameCore::AI::Religious::CalculateMissionaryMoves()@plt>
    0x2173d65: mov    rdi,r15
    0x2173d68: call   1eea450 <GameCore::AI::Religious::PurchaseGreatPeople()@plt>
    0x2173d6d: mov    rdi,r15
    0x2173d70: call   1ec22b0 <GameCore::AI::Religious::LogBeliefAnalyzers()@plt>
    0x2173d75: add    rsp,0x38
    0x2173d79: pop    rbx
    0x2173d7a: pop    r12
    0x2173d7c: pop    r13
    0x2173d7e: pop    r14
    0x2173d80: pop    r15
    0x2173d82: pop    rbp
    0x2173d83: ret
    0x2173d84: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2173d89: mov    rdi,rax
    0x2173d8c: call   1f58d60 <GameCore::Player::Religion::GainsFounderBeliefOfMajorityReligion() const@plt>
    0x2173d91: test   al,al
    0x2173d93: je     2173c41
    0x2173d99: mov    BYTE PTR [rsp+0x10],0x1
    0x2173d9e: lea    rdi,[r15+0x120]
    0x2173da5: lea    rsi,[rsp+0x10]
    0x2173daa: call   1f513b0 <FAutoVariable<bool, GameCore::AI::Religious>::operator=(bool&&)@plt>
    0x2173daf: mov    rdi,QWORD PTR [r15+0xa0]
    0x2173db6: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2173dbb: mov    rdi,rax
    0x2173dbe: call   1fb9168 <GameCore::Player::Religion::GetReligionInMajorityOfCities() const@plt>
    0x2173dc3: mov    DWORD PTR [rsp+0x10],eax
    0x2173dc7: cmp    eax,0xffffffff
    0x2173dca: je     2173df4
    0x2173dcc: lea    rdi,[r15+0xd8]
    0x2173dd3: lea    rsi,[rsp+0x10]
    0x2173dd8: jmp    2173c3c
    0x2173ddd: mov    BYTE PTR [rsp+0x10],0x0
    0x2173de2: lea    rsi,[rsp+0x10]
    0x2173de7: mov    rdi,r14
    0x2173dea: call   1f513b0 <FAutoVariable<bool, GameCore::AI::Religious>::operator=(bool&&)@plt>
    0x2173def: jmp    2173a16
    0x2173df4: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2173df9: mov    rbx,rax
    0x2173dfc: mov    DWORD PTR [rsp],0xffffffff
    0x2173e03: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2173e08: mov    rdi,rax
    0x2173e0b: call   1fb95c0 <GameCore::Player::Manager::GetWasEverAliveMajorsCount() const@plt>
    0x2173e10: cvtsi2ss xmm0,eax
    0x2173e14: addss  xmm0,xmm0
    0x2173e18: divss  xmm0,DWORD PTR [rip+0xcb73f4]        # 2e2b214 <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x54>
    0x2173e20: call   1e1c460 <ceilf@plt>
    0x2173e25: movss  DWORD PTR [rsp+0x8],xmm0
    0x2173e2b: mov    rdi,rbx
    0x2173e2e: call   1f3d1f0 <GameCore::Game::Religion::GetReligions() const@plt>
    0x2173e33: mov    rbp,rax
    0x2173e36: mov    rdi,rbp
    0x2173e39: call   1f267e0 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::begin() const@plt>
    0x2173e3e: mov    rbx,rax
    0x2173e41: mov    rdi,rbp
    0x2173e44: call   1ebba80 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::end() const@plt>
    0x2173e49: mov    r14,rax
    0x2173e4c: cmp    rbx,r14
    0x2173e4f: je     2173e99
    0x2173e51: cvttss2si r12d,DWORD PTR [rsp+0x8]
    0x2173e58: xor    ebp,ebp
    0x2173e5a: nop    WORD PTR [rax+rax*1+0x0]
    0x2173e60: mov    edi,DWORD PTR [rbx+0x4]
    0x2173e63: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2173e68: mov    rdi,rax
    0x2173e6b: call   1f08f10 <GameCore::Player::Instance::GetStats() const@plt>
    0x2173e70: mov    esi,0x1
    0x2173e75: mov    rdi,rax
    0x2173e78: call   1fa3f50 <GameCore::Player::Stats::GetNumCitiesFollowingReligion(bool) const@plt>
    0x2173e7d: cmp    eax,r12d
    0x2173e80: jl     2173e8d
    0x2173e82: cmp    eax,ebp
    0x2173e84: jle    2173e8d
    0x2173e86: mov    ecx,DWORD PTR [rbx]
    0x2173e88: mov    DWORD PTR [rsp],ecx
    0x2173e8b: mov    ebp,eax
    0x2173e8d: add    rbx,0x90
    0x2173e94: cmp    r14,rbx
    0x2173e97: jne    2173e60
    0x2173e99: cmp    DWORD PTR [rsp],0xffffffff
    0x2173e9d: je     2173c41
    0x2173ea3: lea    rdi,[r15+0xd8]
    0x2173eaa: mov    rsi,rsp
    0x2173ead: jmp    2173c3c
    0x2173eb2: mov    rbp,rax
    0x2173eb5: test   rbx,rbx
    0x2173eb8: je     2173ed7
    0x2173eba: mov    rdi,rbx
    0x2173ebd: call   1e79f60 <operator delete(void*)@plt>
    0x2173ec2: mov    rdi,rbp
    0x2173ec5: call   1f76d40 <_Unwind_Resume@plt>
    0x2173eca: mov    rbp,rax
    0x2173ecd: lea    rdi,[rsp+0x10]
    0x2173ed2: call   1f27520 <GameCore::Unit::Commands::Command::~Command()@plt>
    0x2173ed7: mov    rdi,rbp
    0x2173eda: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2173990";
}
// XP2 pending 0x2173ee0
bool c6::religion::ReligiousAI::DoTurn(GameCore::AI::Control::ControlPriority priority) {
    /* XP2 assembly
    0x2173ee0: push   rbp
    0x2173ee1: push   r15
    0x2173ee3: push   r14
    0x2173ee5: push   r13
    0x2173ee7: push   r12
    0x2173ee9: push   rbx
    0x2173eea: sub    rsp,0xa8
    0x2173ef1: mov    r13,rdi
    0x2173ef4: cmp    DWORD PTR [r13+0xd0],esi
    0x2173efb: jne    217463f
    0x2173f01: lea    rbx,[r13+0x138]
    0x2173f08: mov    rdi,rbx
    0x2173f0b: call   1f04a70 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2173f10: mov    esi,0x5
    0x2173f15: mov    rdi,rax
    0x2173f18: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2173f1d: xor    esi,esi
    0x2173f1f: mov    rdi,rax
    0x2173f22: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2173f27: mov    rdi,QWORD PTR [r13+0xa0]
    0x2173f2e: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2173f33: test   al,al
    0x2173f35: jne    217463f
    0x2173f3b: mov    rdi,QWORD PTR [r13+0xa0]
    0x2173f42: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2173f47: test   al,al
    0x2173f49: je     217463f
    0x2173f4f: mov    QWORD PTR [rsp+0x58],rbx
    0x2173f54: lea    rbx,[r13+0x1b0]
    0x2173f5b: mov    rdi,rbx
    0x2173f5e: call   1e8ce10 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::Religious>::edit()@plt>
    0x2173f63: mov    rdi,rax
    0x2173f66: call   1ee2d60 <GameCore::AI::Control::Handle::get()@plt>
    0x2173f6b: test   rax,rax
    0x2173f6e: je     2173f98
    0x2173f70: mov    rdi,rbx
    0x2173f73: call   1e8ce10 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::Religious>::edit()@plt>
    0x2173f78: mov    rdi,rax
    0x2173f7b: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2173f80: mov    rdi,rax
    0x2173f83: call   1e3f170 <GameCore::AI::Control::Contract::CancelContract()@plt>
    0x2173f88: mov    rdi,rbx
    0x2173f8b: call   1e8ce10 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::Religious>::edit()@plt>
    0x2173f90: mov    rdi,rax
    0x2173f93: call   1ef7d80 <GameCore::AI::Control::Handle::Release()@plt>
    0x2173f98: lea    rdi,[rsp+0x8]
    0x2173f9d: xor    esi,esi
    0x2173f9f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2173fa4: call   1eb1b40 <GameCore::Game::HeroesManager::Get()@plt>
    0x2173fa9: mov    QWORD PTR [rsp+0x48],rax
    0x2173fae: call   1e12df0 <GameCore::Definitions::GetUnitDefinitions()@plt>
    0x2173fb3: mov    r14,rax
    0x2173fb6: mov    rdi,r14
    0x2173fb9: call   1f2fb40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::begin() const@plt>
    0x2173fbe: mov    rbp,rax
    0x2173fc1: mov    rdi,r14
    0x2173fc4: call   1fb51e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Unit>::end() const@plt>
    0x2173fc9: mov    QWORD PTR [rsp+0x70],rax
    0x2173fce: cmp    rbp,rax
    0x2173fd1: je     217463f
    0x2173fd7: mov    QWORD PTR [rsp+0x60],rbx
    0x2173fdc: lea    rax,[r13+0xd8]
    0x2173fe3: mov    QWORD PTR [rsp+0x68],rax
    0x2173fe8: mov    r12d,0xffffffff
    0x2173fee: xor    eax,eax
    0x2173ff0: mov    QWORD PTR [rsp+0x38],rax
    0x2173ff5: lea    rbx,[rsp+0x10]
    0x2173ffa: lea    r14,[rsp+0xa0]
    0x2174002: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2174010: mov    rdi,QWORD PTR [rbp+0x0]
    0x2174014: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x2174019: mov    r15d,eax
    0x217401c: mov    rdi,QWORD PTR [rbp+0x0]
    0x2174020: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x2174025: test   rax,rax
    0x2174028: mov    DWORD PTR [rsp+0xc],r15d
    0x217402d: mov    QWORD PTR [rsp+0x40],rbp
    0x2174032: je     2174280
    0x2174038: mov    rdi,QWORD PTR [rbp+0x0]
    0x217403c: call   1f31340 <GameCore::Definition::Unit::GetPseudoYieldReference() const@plt>
    0x2174041: mov    rdi,rax
    0x2174044: call   1f413b0 <GameCore::Definition::PseudoYield::GetCollectionIndex() const@plt>
    0x2174049: mov    rcx,QWORD PTR [rip+0x19a5ec0]        # 3b19f10 <GameCore::PSEUDOYIELD_UNIT_RELIGIOUS-0xe6814>
    0x2174050: cmp    eax,DWORD PTR [rcx]
    0x2174052: jne    2174280
    0x2174058: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x2174060: mov    rdi,QWORD PTR [rsp+0x68]
    0x2174065: mov    rsi,rbx
    0x2174068: call   1ec4580 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator!=(GameCore::ReligionTypes const&) const@plt>
    0x217406d: test   al,al
    0x217406f: je     2174280
    0x2174075: mov    rdi,QWORD PTR [r13+0xa0]
    0x217407c: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2174081: mov    rdi,rax
    0x2174084: mov    esi,r15d
    0x2174087: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x217408c: mov    r15d,eax
    0x217408f: lea    rbp,[rsp+0x98]
    0x2174097: mov    rdi,rbp
    0x217409a: mov    esi,r15d
    0x217409d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21740a2: mov    rax,QWORD PTR [rip+0x199b9cf]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x21740a9: mov    edx,DWORD PTR [rax]
    0x21740ab: xor    ecx,ecx
    0x21740ad: mov    rdi,r14
    0x21740b0: mov    rsi,rbp
    0x21740b3: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x21740b8: mov    rdi,QWORD PTR [r13+0xa0]
    0x21740bf: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x21740c4: lea    rdi,[rsp+0x30]
    0x21740c9: mov    rsi,rax
    0x21740cc: call   1fb9728 <GameCore::Player::Religion::GetFaithBalance() const@plt>
    0x21740d1: mov    rdi,QWORD PTR [r13+0xa0]
    0x21740d8: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x21740dd: mov    rdi,rax
    0x21740e0: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x21740e5: mov    rbp,rax
    0x21740e8: mov    rdi,rbp
    0x21740eb: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x21740f0: mov    QWORD PTR [rsp+0x10],rax
    0x21740f5: mov    rdi,rbp
    0x21740f8: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x21740fd: mov    QWORD PTR [rsp+0x28],rax
    0x2174102: mov    rdi,rbx
    0x2174105: lea    rsi,[rsp+0x28]
    0x217410a: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x217410f: test   al,al
    0x2174111: je     2174275
    0x2174117: add    r15d,r15d
    0x217411a: mov    DWORD PTR [rsp+0x54],r15d
    0x217411f: jmp    2174160
    0x2174121: test   bpl,bpl
    0x2174124: lea    rbx,[rsp+0x10]
    0x2174129: test   BYTE PTR [rsp+0x38],0x1
    0x217412e: jne    2174258
    0x2174134: mov    rax,QWORD PTR [rsp+0x40]
    0x2174139: mov    rdi,QWORD PTR [rax]
    0x217413c: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x2174141: mov    r12d,eax
    0x2174144: lea    rdi,[rsp+0x8]
    0x2174149: lea    rsi,[rsp+0x20]
    0x217414e: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2174153: jmp    2174258
    0x2174158: nop    DWORD PTR [rax+rax*1+0x0]
    0x2174160: mov    rdi,rbx
    0x2174163: mov    ebp,r12d
    0x2174166: mov    rbx,r13
    0x2174169: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x217416e: mov    r12,rax
    0x2174171: mov    rdi,r12
    0x2174174: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x2174179: mov    r13,rax
    0x217417c: mov    rax,QWORD PTR [rsp+0x40]
    0x2174181: mov    rdi,QWORD PTR [rax]
    0x2174184: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x2174189: lea    r15,[rsp+0x20]
    0x217418e: mov    rdi,r15
    0x2174191: mov    rsi,r13
    0x2174194: mov    edx,eax
    0x2174196: call   1fa7fb0 <GameCore::AI::CityBuild::PresentValueOf(GameCore::UnitTypes) const@plt>
    0x217419b: mov    rdi,r12
    0x217419e: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x21741a3: sub    rsp,0x8
    0x21741a7: mov    edx,0x1
    0x21741ac: mov    ecx,0x0
    0x21741b1: xor    r8d,r8d
    0x21741b4: xor    r9d,r9d
    0x21741b7: mov    rdi,rax
    0x21741ba: mov    esi,DWORD PTR [rsp+0x14]
    0x21741be: push   0x0
    0x21741c0: call   1e3b2a0 <GameCore::City::BuildQueue::CanTrain(GameCore::UnitTypes, bool, Data::TypedVariantMap*, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x21741c5: add    rsp,0x10
    0x21741c9: test   al,al
    0x21741cb: je     21741f0
    0x21741cd: mov    rdi,r15
    0x21741d0: mov    rsi,r14
    0x21741d3: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x21741d8: test   al,al
    0x21741da: mov    r12d,ebp
    0x21741dd: je     2174200
    0x21741df: xor    ebp,ebp
    0x21741e1: mov    r13,rbx
    0x21741e4: jmp    217422f
    0x21741e6: cs nop WORD PTR [rax+rax*1+0x0]
    0x21741f0: mov    r13,rbx
    0x21741f3: mov    r12d,ebp
    0x21741f6: jmp    2174253
    0x21741f8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2174200: lea    rbp,[rsp+0x90]
    0x2174208: mov    rdi,rbp
    0x217420b: mov    r15d,DWORD PTR [rsp+0x54]
    0x2174210: mov    esi,r15d
    0x2174213: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2174218: lea    rdi,[rsp+0x30]
    0x217421d: mov    rsi,rbp
    0x2174220: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x2174225: mov    bpl,0x1
    0x2174228: test   al,al
    0x217422a: mov    r13,rbx
    0x217422d: je     2174253
    0x217422f: lea    rdi,[rsp+0x20]
    0x2174234: lea    rsi,[rsp+0x8]
    0x2174239: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x217423e: cmp    r12d,0xffffffff
    0x2174242: je     2174121
    0x2174248: test   al,al
    0x217424a: jne    2174121
    0x2174250: test   bpl,bpl
    0x2174253: lea    rbx,[rsp+0x10]
    0x2174258: mov    rdi,rbx
    0x217425b: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2174260: mov    rdi,rbx
    0x2174263: lea    rsi,[rsp+0x28]
    0x2174268: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x217426d: test   al,al
    0x217426f: jne    2174160
    0x2174275: mov    r15d,DWORD PTR [rsp+0xc]
    0x217427a: nop    WORD PTR [rax+rax*1+0x0]
    0x2174280: mov    edi,r15d
    0x2174283: call   1e253f0 <GameCore::Game::HeroesManager::GetUnitHeroClassType(GameCore::UnitTypes)@plt>
    0x2174288: cmp    eax,0xffffffff
    0x217428b: je     2174410
    0x2174291: mov    rdi,QWORD PTR [r13+0xa0]
    0x2174298: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x217429d: mov    rdi,rax
    0x21742a0: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x21742a5: mov    rbp,rax
    0x21742a8: mov    rdi,rbp
    0x21742ab: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x21742b0: mov    QWORD PTR [rsp+0x10],rax
    0x21742b5: mov    rdi,rbp
    0x21742b8: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x21742bd: mov    QWORD PTR [rsp+0x28],rax
    0x21742c2: jmp    21742d8
    0x21742c4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21742d0: mov    rdi,rbx
    0x21742d3: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21742d8: mov    rdi,rbx
    0x21742db: lea    rsi,[rsp+0x28]
    0x21742e0: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21742e5: test   al,al
    0x21742e7: je     2174410
    0x21742ed: mov    rdi,rbx
    0x21742f0: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21742f5: xor    ecx,ecx
    0x21742f7: xor    r8d,r8d
    0x21742fa: mov    rdi,QWORD PTR [rsp+0x48]
    0x21742ff: mov    rsi,rax
    0x2174302: mov    edx,r15d
    0x2174305: call   1edb4e0 <GameCore::Game::HeroesManager::CanTrain(GameCore::City::Instance const&, GameCore::UnitTypes, bool, Data::TypedVariantMap*) const@plt>
    0x217430a: test   al,al
    0x217430c: je     21742d0
    0x217430e: mov    rdi,QWORD PTR [r13+0xa0]
    0x2174315: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x217431a: mov    rdi,rax
    0x217431d: mov    esi,r15d
    0x2174320: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x2174325: mov    ebp,eax
    0x2174327: lea    rbx,[rsp+0x88]
    0x217432f: mov    rdi,rbx
    0x2174332: mov    esi,ebp
    0x2174334: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2174339: mov    rax,QWORD PTR [rip+0x199b738]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x2174340: mov    edx,DWORD PTR [rax]
    0x2174342: xor    ecx,ecx
    0x2174344: mov    rdi,r14
    0x2174347: mov    rsi,rbx
    0x217434a: call   1e09920 <GameCore::AI::ValueManager::NormalizeYields(FixedPointT<8u>, GameCore::YieldTypes, GameCore::Player::Instance const*)@plt>
    0x217434f: mov    rdi,QWORD PTR [r13+0xa0]
    0x2174356: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x217435b: lea    r15,[rsp+0x30]
    0x2174360: mov    rdi,r15
    0x2174363: mov    rsi,rax
    0x2174366: call   1fb9728 <GameCore::Player::Religion::GetFaithBalance() const@plt>
    0x217436b: lea    rbx,[rsp+0x20]
    0x2174370: mov    rdi,rbx
    0x2174373: mov    esi,ebp
    0x2174375: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x217437a: mov    rdi,r15
    0x217437d: mov    rsi,rbx
    0x2174380: call   1f46d50 <FixedPointT<8u>::operator>=(FixedPointT<8u> const&) const@plt>
    0x2174385: test   al,al
    0x2174387: je     21743c0
    0x2174389: mov    rdi,r14
    0x217438c: lea    rsi,[rsp+0x8]
    0x2174391: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2174396: cmp    r12d,0xffffffff
    0x217439a: je     21743cf
    0x217439c: test   al,al
    0x217439e: jne    21743cf
    0x21743a0: test   BYTE PTR [rsp+0x38],0x1
    0x21743a5: lea    rbx,[rsp+0x10]
    0x21743aa: mov    r15d,DWORD PTR [rsp+0xc]
    0x21743af: jne    21742d0
    0x21743b5: jmp    21743d9
    0x21743b7: nop    WORD PTR [rax+rax*1+0x0]
    0x21743c0: lea    rbx,[rsp+0x10]
    0x21743c5: mov    r15d,DWORD PTR [rsp+0xc]
    0x21743ca: jmp    21742d0
    0x21743cf: lea    rbx,[rsp+0x10]
    0x21743d4: mov    r15d,DWORD PTR [rsp+0xc]
    0x21743d9: mov    rax,QWORD PTR [rsp+0x40]
    0x21743de: mov    rdi,QWORD PTR [rax]
    0x21743e1: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x21743e6: mov    r12d,eax
    0x21743e9: lea    rdi,[rsp+0x8]
    0x21743ee: mov    rsi,r14
    0x21743f1: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x21743f6: mov    al,0x1
    0x21743f8: mov    QWORD PTR [rsp+0x38],rax
    0x21743fd: jmp    21742d0
    0x2174402: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2174410: mov    rbp,QWORD PTR [rsp+0x40]
    0x2174415: add    rbp,0x8
    0x2174419: cmp    rbp,QWORD PTR [rsp+0x70]
    0x217441e: jne    2174010
    0x2174424: cmp    r12d,0xffffffff
    0x2174428: mov    rbp,QWORD PTR [rsp+0x60]
    0x217442d: je     217463f
    0x2174433: mov    DWORD PTR [rsp+0x48],r12d
    0x2174438: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x217443d: mov    rdi,rax
    0x2174440: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2174445: mov    rdi,rax
    0x2174448: call   1ea3c40 <GameCore::AI::GlobalAi::GetControlFactory()@plt>
    0x217444d: lea    rbx,[rsp+0x10]
    0x2174452: xor    edx,edx
    0x2174454: mov    rdi,rbx
    0x2174457: mov    rsi,rax
    0x217445a: call   1f5f720 <GameCore::AI::Control::Factory::CreateContract(GameCore::AI::Control::ContractType)@plt>
    0x217445f: mov    rdi,rbp
    0x2174462: mov    rsi,rbx
    0x2174465: call   1e2de20 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::Religious>::operator=(GameCore::AI::Control::Handle&&)@plt>
    0x217446a: lea    rdi,[rsp+0x10]
    0x217446f: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x2174474: mov    rdi,rbp
    0x2174477: call   1e8ce10 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::Religious>::edit()@plt>
    0x217447c: mov    rdi,rax
    0x217447f: call   1f4d2c0 <GameCore::AI::Control::UnitRequestContract* GameCore::AI::Control::Handle::As<GameCore::AI::Control::UnitRequestContract>()@plt>
    0x2174484: mov    r14,rax
    0x2174487: mov    rdi,QWORD PTR [r13+0xa0]
    0x217448e: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2174493: mov    r15d,eax
    0x2174496: mov    rdi,QWORD PTR [r13+0xa0]
    0x217449d: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21744a2: mov    ebx,eax
    0x21744a4: mov    r12d,DWORD PTR [r13+0xd0]
    0x21744ab: lea    rdi,[rsp+0x8]
    0x21744b0: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21744b5: sub    rsp,0x8
    0x21744b9: lea    rdi,[rsp+0x18]
    0x21744be: mov    rsi,r14
    0x21744c1: mov    r14d,DWORD PTR [rsp+0x50]
    0x21744c6: mov    edx,r14d
    0x21744c9: mov    ecx,r15d
    0x21744cc: mov    rbp,QWORD PTR [rsp+0x68]
    0x21744d1: mov    r8d,ebx
    0x21744d4: mov    r9d,r12d
    0x21744d7: push   0x0
    0x21744d9: push   0xffffffffffffffff
    0x21744db: push   rax
    0x21744dc: call   1e7f0e0 <GameCore::AI::Control::UnitRequestContract::Initialize(GameCore::UnitTypes, GameCore::PlayerTypes, unsigned int, GameCore::AI::Control::ControlPriority, int, unsigned int, bool)@plt>
    0x21744e1: add    rsp,0x20
    0x21744e5: mov    rdi,rbp
    0x21744e8: lea    rsi,[rsp+0x10]
    0x21744ed: call   1e2de20 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::Religious>::operator=(GameCore::AI::Control::Handle&&)@plt>
    0x21744f2: lea    rdi,[rsp+0x10]
    0x21744f7: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x21744fc: mov    rdi,QWORD PTR [r13+0xa0]
    0x2174503: call   1f0aff0 <GameCore::Player::Instance::GetAiControlManager()@plt>
    0x2174508: mov    rbx,rax
    0x217450b: mov    rdi,rbp
    0x217450e: call   1e8ce10 <FAutoVariable<GameCore::AI::Control::Handle, GameCore::AI::Religious>::edit()@plt>
    0x2174513: mov    rdi,rbx
    0x2174516: mov    rsi,rax
    0x2174519: call   1e4d8a0 <GameCore::AI::Control::Manager::SubmitContract(GameCore::AI::Control::Handle&)@plt>
    0x217451e: mov    rdi,QWORD PTR [r13+0xa0]
    0x2174525: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x217452a: mov    rdi,rax
    0x217452d: mov    esi,r14d
    0x2174530: call   1e30680 <GameCore::Player::Units::GetCost(GameCore::UnitTypes) const@plt>
    0x2174535: mov    r14d,eax
    0x2174538: mov    r15,QWORD PTR [rip+0x199b539]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x217453f: cmp    DWORD PTR [r15],0x0
    0x2174543: js     217463f
    0x2174549: mov    rdi,QWORD PTR [r13+0xa0]
    0x2174550: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2174555: lea    rbp,[rsp+0x80]
    0x217455d: mov    rdi,rbp
    0x2174560: mov    rsi,rax
    0x2174563: call   1fb9728 <GameCore::Player::Religion::GetFaithBalance() const@plt>
    0x2174568: lea    rbx,[rsp+0x10]
    0x217456d: mov    rdi,rbx
    0x2174570: mov    esi,r14d
    0x2174573: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2174578: mov    rdi,rbp
    0x217457b: mov    rsi,rbx
    0x217457e: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2174583: test   al,al
    0x2174585: je     21745bc
    0x2174587: lea    rbx,[rsp+0x10]
    0x217458c: movss  xmm0,DWORD PTR [rip+0xc866d0]        # 2dfac64 <_fini+0xc90>
    0x2174594: mov    rdi,rbx
    0x2174597: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x217459c: mov    rdi,QWORD PTR [rsp+0x58]
    0x21745a1: call   1f04a70 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x21745a6: movsxd rsi,DWORD PTR [r15]
    0x21745a9: mov    rdi,rax
    0x21745ac: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x21745b1: mov    rdi,rax
    0x21745b4: mov    rsi,rbx
    0x21745b7: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x21745bc: cmp    DWORD PTR [r15],0x0
    0x21745c0: js     217463f
    0x21745c2: mov    rdi,QWORD PTR [r13+0xa0]
    0x21745c9: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x21745ce: lea    rbx,[rsp+0x78]
    0x21745d3: mov    rdi,rbx
    0x21745d6: mov    rsi,rax
    0x21745d9: call   1fb9630 <GameCore::Player::Religion::GetFaithYield() const@plt>
    0x21745de: xorps  xmm0,xmm0
    0x21745e1: cvtsi2ss xmm0,r14d
    0x21745e6: mulss  xmm0,DWORD PTR [rip+0xc87d66]        # 2dfc354 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0xa4>
    0x21745ee: lea    rbp,[rsp+0x10]
    0x21745f3: mov    rdi,rbp
    0x21745f6: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21745fb: mov    rdi,rbx
    0x21745fe: mov    rsi,rbp
    0x2174601: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2174606: test   al,al
    0x2174608: je     217463f
    0x217460a: lea    rbx,[rsp+0x10]
    0x217460f: movss  xmm0,DWORD PTR [rip+0xc8664d]        # 2dfac64 <_fini+0xc90>
    0x2174617: mov    rdi,rbx
    0x217461a: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x217461f: mov    rdi,QWORD PTR [rsp+0x58]
    0x2174624: call   1f04a70 <FAutoVariable<Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2174629: movsxd rsi,DWORD PTR [r15]
    0x217462c: mov    rdi,rax
    0x217462f: call   1e591e0 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2174634: mov    rdi,rax
    0x2174637: mov    rsi,rbx
    0x217463a: call   1f51510 <FixedPointT<8u>::operator-=(FixedPointT<8u> const&)@plt>
    0x217463f: mov    al,0x1
    0x2174641: add    rsp,0xa8
    0x2174648: pop    rbx
    0x2174649: pop    r12
    0x217464b: pop    r13
    0x217464d: pop    r14
    0x217464f: pop    r15
    0x2174651: pop    rbp
    0x2174652: ret
    0x2174653: mov    rbx,rax
    0x2174656: jmp    217465b
    0x2174658: mov    rbx,rax
    0x217465b: lea    rdi,[rsp+0x10]
    0x2174660: call   1f32890 <GameCore::AI::Control::Handle::~Handle()@plt>
    0x2174665: mov    rdi,rbx
    0x2174668: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2173ee0";
}
// XP2 pending 0x21d6410
bool c6::religion::ReligiousAI::IsReligionComplete() const {
    /* XP2 assembly
    0x21d6410: mov    al,BYTE PTR [rdi+0x118]
    0x21d6416: ret
    */
    throw "TODO: reconstruct 0x21d6410";
}
// XP2 pending 0x20ddec0
GameCore::ReligionTypes c6::religion::ReligiousAI::GetFavoredReligion() const {
    /* XP2 assembly
    0x20ddec0: mov    eax,DWORD PTR [rdi+0xe8]
    0x20ddec6: ret
    */
    throw "TODO: reconstruct 0x20ddec0";
}
// XP2 pending 0x2127fa0
GameCore::FixedPoint c6::religion::ReligiousAI::YieldBonus(GameCore::YieldTypes yield) const {
    /* XP2 assembly
    0x2127fa0: push   rbx
    0x2127fa1: mov    rbx,rdi
    0x2127fa4: lea    rdi,[rsi+0x148]
    0x2127fab: movsxd rsi,edx
    0x2127fae: call   1f70790 <Types::Vector<FixedPointT<8u>, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long) const@plt>
    0x2127fb3: mov    rdi,rbx
    0x2127fb6: mov    rsi,rax
    0x2127fb9: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2127fbe: mov    rax,rbx
    0x2127fc1: pop    rbx
    0x2127fc2: ret
    */
    throw "TODO: reconstruct 0x2127fa0";
}
// XP2 pending 0x2ca03e0
void c6::religion::ReligiousAI::SetFavoredReligion(GameCore::ReligionTypes rel) {
    /* XP2 assembly
    0x2ca03e0: push   rax
    0x2ca03e1: mov    DWORD PTR [rsp+0x4],esi
    0x2ca03e5: add    rdi,0xd8
    0x2ca03ec: lea    rsi,[rsp+0x4]
    0x2ca03f1: call   1f3e3d0 <void CopyAssignment<GameCore::ReligionTypes, FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious> >(FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>&, GameCore::ReligionTypes const&)@plt>
    0x2ca03f6: pop    rax
    0x2ca03f7: ret
    */
    throw "TODO: reconstruct 0x2ca03e0";
}
// XP2 pending 0x21738b0
GameCore::PlotCoord c6::religion::ReligiousAI::GetBestCityForMissionary(const GameCore::Unit::Instance * missionary) const {
    /* XP2 assembly
    0x21738b0: push   rbp
    0x21738b1: push   r15
    0x21738b3: push   r14
    0x21738b5: push   r13
    0x21738b7: push   r12
    0x21738b9: push   rbx
    0x21738ba: push   rax
    0x21738bb: mov    rbx,rsi
    0x21738be: mov    r14,rdi
    0x21738c1: mov    rdi,rdx
    0x21738c4: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x21738c9: mov    ebp,eax
    0x21738cb: add    rbx,0x1e0
    0x21738d2: mov    rdi,rbx
    0x21738d5: call   1f8bfe0 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x21738da: mov    r13,rax
    0x21738dd: mov    rdi,rbx
    0x21738e0: call   1e90cb0 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x21738e5: mov    r15,rax
    0x21738e8: cmp    r13,r15
    0x21738eb: jne    21738f9
    0x21738ed: jmp    217394b
    0x21738ef: nop
    0x21738f0: add    r13,0x40
    0x21738f4: cmp    r13,r15
    0x21738f7: je     217394b
    0x21738f9: lea    r12,[r13+0x28]
    0x21738fd: mov    rdi,r12
    0x2173900: call   1e683b0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2173905: mov    rbx,rax
    0x2173908: mov    rdi,r12
    0x217390b: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2173910: cmp    rbx,rax
    0x2173913: je     217392d
    0x2173915: data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2173920: cmp    DWORD PTR [rbx],ebp
    0x2173922: je     217392d
    0x2173924: add    rbx,0x4
    0x2173928: cmp    rax,rbx
    0x217392b: jne    2173920
    0x217392d: mov    rdi,r12
    0x2173930: call   1e07690 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2173935: cmp    rbx,rax
    0x2173938: je     21738f0
    0x217393a: add    r13,0x10
    0x217393e: mov    rdi,r14
    0x2173941: mov    rsi,r13
    0x2173944: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2173949: jmp    2173953
    0x217394b: mov    rdi,r14
    0x217394e: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x2173953: mov    rax,r14
    0x2173956: add    rsp,0x8
    0x217395a: pop    rbx
    0x217395b: pop    r12
    0x217395d: pop    r13
    0x217395f: pop    r14
    0x2173961: pop    r15
    0x2173963: pop    rbp
    0x2173964: ret
    */
    throw "TODO: reconstruct 0x21738b0";
}
// XP2 pending 0x2183460
FAutoArchive & c6::religion::ReligiousAI::GetAutoArchive() {
    /* XP2 assembly
    0x2183460: lea    rax,[rdi+0x8]
    0x2183464: ret
    */
    throw "TODO: reconstruct 0x2183460";
}
// XP2 pending 0x21761c0
void c6::religion::ReligiousAI::PostAutoArchiveCreate(GameCore::Player::Instance * owner) {
    /* XP2 assembly
    0x21761c0: push   r14
    0x21761c2: push   rbx
    0x21761c3: push   rax
    0x21761c4: mov    r14,rsi
    0x21761c7: mov    rbx,rdi
    0x21761ca: call   1f326b0 <GameCore::AI::Religious::InitializeArchive()@plt>
    0x21761cf: mov    QWORD PTR [rbx+0xa0],r14
    0x21761d6: add    rsp,0x8
    0x21761da: pop    rbx
    0x21761db: pop    r14
    0x21761dd: ret
    */
    throw "TODO: reconstruct 0x21761c0";
}
// XP2 pending 0x2172c40
void c6::religion::ReligiousAI::InitializeArchive() {
    /* XP2 assembly
    0x2172c40: push   r14
    0x2172c42: push   rbx
    0x2172c43: push   rax
    0x2172c44: mov    rbx,rdi
    0x2172c47: lea    r14,[rbx+0x8]
    0x2172c4b: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172c52: call   1f76070 <GameCore::Player::Instance::IsParticipant() const@plt>
    0x2172c57: test   al,al
    0x2172c59: je     2172c96
    0x2172c5b: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172c62: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2172c67: mov    rbx,rsp
    0x2172c6a: xor    edx,edx
    0x2172c6c: mov    ecx,0x39
    0x2172c71: mov    rdi,rbx
    0x2172c74: mov    esi,eax
    0x2172c76: call   1ed06e0 <GameCore::Player::ComponentID::ComponentID(GameCore::PlayerTypes, unsigned int, GameCore::Player::ComponentID::Type)@plt>
    0x2172c7b: mov    rdi,rbx
    0x2172c7e: call   1ef35d0 <GameCore::Player::ComponentID::GetBits() const@plt>
    0x2172c83: mov    rdi,r14
    0x2172c86: mov    rsi,rax
    0x2172c89: call   1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    0x2172c8e: add    rsp,0x8
    0x2172c92: pop    rbx
    0x2172c93: pop    r14
    0x2172c95: ret
    0x2172c96: mov    esi,0xffffffff
    0x2172c9b: mov    rdi,r14
    0x2172c9e: add    rsp,0x8
    0x2172ca2: pop    rbx
    0x2172ca3: pop    r14
    0x2172ca5: jmp    1ece0b0 <FAutoArchive::SetID(unsigned long)@plt>
    */
    throw "TODO: reconstruct 0x2172c40";
}
// XP2 pending 0x2172cb0
void c6::religion::ReligiousAI::InitializeSignals() {
    /* XP2 assembly
    0x2172cb0: push   r15
    0x2172cb2: push   r14
    0x2172cb4: push   rbx
    0x2172cb5: sub    rsp,0x1c0
    0x2172cbc: mov    rbx,rdi
    0x2172cbf: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172cc6: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2172ccb: lea    r14,[rax+0x1e0]
    0x2172cd2: lea    r15,[rsp+0x190]
    0x2172cda: mov    rdi,r15
    0x2172cdd: mov    rsi,rbx
    0x2172ce0: call   2173970 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::function<GameCore::AI::Religious::InitializeSignals()::$_0, void>(GameCore::AI::Religious::InitializeSignals()::$_0)>
    0x2172ce5: mov    rdi,rsp
    0x2172ce8: mov    rsi,r14
    0x2172ceb: mov    rdx,r15
    0x2172cee: call   1e488c0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2172cf3: lea    rdi,[rbx+0x230]
    0x2172cfa: mov    rsi,rsp
    0x2172cfd: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2172d02: mov    rdi,rsp
    0x2172d05: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172d0a: lea    rdi,[rsp+0x190]
    0x2172d12: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2172d17: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172d1e: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2172d23: lea    r14,[rax+0x1f8]
    0x2172d2a: mov    rdx,QWORD PTR [rip+0x19a238f]        # 3b150c0 <GameCore::AI::Religious::DoTurnActivate(GameCore::AI::Control::ControlPriority, bool)+0x19a1730>
    0x2172d31: lea    r15,[rsp+0x160]
    0x2172d39: xor    ecx,ecx
    0x2172d3b: mov    rdi,r15
    0x2172d3e: mov    rsi,rbx
    0x2172d41: call   1eb7e90 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)> GameCore::Message::Slot<GameCore::AI::Religious, void, GameCore::AI::Control::ControlPriority, bool>(GameCore::AI::Religious*, void (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority, bool))@plt>
    0x2172d46: mov    rdi,rsp
    0x2172d49: mov    rsi,r14
    0x2172d4c: mov    rdx,r15
    0x2172d4f: call   1e24950 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::AI::Control::ControlPriority, bool), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>)@plt>
    0x2172d54: lea    rdi,[rbx+0x240]
    0x2172d5b: mov    rsi,rsp
    0x2172d5e: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2172d63: mov    rdi,rsp
    0x2172d66: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172d6b: lea    rdi,[rsp+0x160]
    0x2172d73: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x2172d78: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172d7f: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2172d84: lea    r14,[rax+0x210]
    0x2172d8b: mov    rdx,QWORD PTR [rip+0x19965ce]        # 3b09360 <GameCore::AI::Religious::DoTurn(GameCore::AI::Control::ControlPriority)+0x1995480>
    0x2172d92: lea    r15,[rsp+0x130]
    0x2172d9a: xor    ecx,ecx
    0x2172d9c: mov    rdi,r15
    0x2172d9f: mov    rsi,rbx
    0x2172da2: call   1e9f1e0 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)> GameCore::Message::Slot<GameCore::AI::Religious, bool, GameCore::AI::Control::ControlPriority>(GameCore::AI::Religious*, bool (GameCore::AI::Religious::*)(GameCore::AI::Control::ControlPriority))@plt>
    0x2172da7: mov    rdi,rsp
    0x2172daa: mov    rsi,r14
    0x2172dad: mov    rdx,r15
    0x2172db0: call   1e335a0 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::ControlPriority), GameCore::Message::CollectorAnd<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::ControlPriority)>)@plt>
    0x2172db5: lea    rdi,[rbx+0x250]
    0x2172dbc: mov    rsi,rsp
    0x2172dbf: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2172dc4: mov    rdi,rsp
    0x2172dc7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172dcc: lea    rdi,[rsp+0x130]
    0x2172dd4: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2172dd9: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172de0: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2172de5: lea    r14,[rax+0x30]
    0x2172de9: mov    rdx,QWORD PTR [rip+0x19a0ee0]        # 3b13cd0 <GameCore::AI::Religious::OnReligionCreated()+0x199f660>
    0x2172df0: lea    r15,[rsp+0x100]
    0x2172df8: xor    ecx,ecx
    0x2172dfa: mov    rdi,r15
    0x2172dfd: mov    rsi,rbx
    0x2172e00: call   1f3bff0 <std::__1::function<void ()> GameCore::Message::Slot<GameCore::AI::Religious, void>(GameCore::AI::Religious*, void (GameCore::AI::Religious::*)())@plt>
    0x2172e05: mov    rdi,rsp
    0x2172e08: mov    rsi,r14
    0x2172e0b: mov    rdx,r15
    0x2172e0e: call   1e95040 <GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void ()>)@plt>
    0x2172e13: lea    rdi,[rbx+0x270]
    0x2172e1a: mov    rsi,rsp
    0x2172e1d: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2172e22: mov    rdi,rsp
    0x2172e25: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172e2a: lea    rdi,[rsp+0x100]
    0x2172e32: call   1f17ae0 <std::__1::function<void ()>::~function()@plt>
    0x2172e37: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172e3e: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2172e43: lea    r14,[rax+0x48]
    0x2172e47: mov    rdx,QWORD PTR [rip+0x19a9432]        # 3b1c280 <GameCore::AI::Religious::OnReligiousBeliefAdded()+0x19a7880>
    0x2172e4e: lea    r15,[rsp+0xd0]
    0x2172e56: xor    ecx,ecx
    0x2172e58: mov    rdi,r15
    0x2172e5b: mov    rsi,rbx
    0x2172e5e: call   1f3bff0 <std::__1::function<void ()> GameCore::Message::Slot<GameCore::AI::Religious, void>(GameCore::AI::Religious*, void (GameCore::AI::Religious::*)())@plt>
    0x2172e63: mov    rdi,rsp
    0x2172e66: mov    rsi,r14
    0x2172e69: mov    rdx,r15
    0x2172e6c: call   1e95040 <GameCore::Message::SignalBase::ProtoSignal<void (), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void ()>)@plt>
    0x2172e71: lea    rdi,[rbx+0x280]
    0x2172e78: mov    rsi,rsp
    0x2172e7b: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2172e80: mov    rdi,rsp
    0x2172e83: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172e88: lea    rdi,[rsp+0xd0]
    0x2172e90: call   1f17ae0 <std::__1::function<void ()>::~function()@plt>
    0x2172e95: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172e9c: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2172ea1: lea    r14,[rax+0x270]
    0x2172ea8: mov    rdx,QWORD PTR [rip+0x19986c9]        # 3b0b578 <GameCore::AI::Religious::ReceiveContract(GameCore::AI::Control::Handle&)+0x19969c8>
    0x2172eaf: lea    r15,[rsp+0xa0]
    0x2172eb7: xor    ecx,ecx
    0x2172eb9: mov    rdi,r15
    0x2172ebc: mov    rsi,rbx
    0x2172ebf: call   1e4df00 <std::__1::function<bool (GameCore::AI::Control::Handle&)> GameCore::Message::Slot<GameCore::AI::Religious, bool, GameCore::AI::Control::Handle&>(GameCore::AI::Religious*, bool (GameCore::AI::Religious::*)(GameCore::AI::Control::Handle&))@plt>
    0x2172ec4: mov    rdi,rsp
    0x2172ec7: mov    rsi,r14
    0x2172eca: mov    rdx,r15
    0x2172ecd: call   1e33b80 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::AI::Control::Handle&), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::AI::Control::Handle&)>)@plt>
    0x2172ed2: lea    rdi,[rbx+0x2a0]
    0x2172ed9: mov    rsi,rsp
    0x2172edc: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2172ee1: mov    rdi,rsp
    0x2172ee4: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172ee9: lea    rdi,[rsp+0xa0]
    0x2172ef1: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x2172ef6: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172efd: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2172f02: lea    r14,[rax+0x168]
    0x2172f09: mov    rdx,QWORD PTR [rip+0x199a7e8]        # 3b0d6f8 <GameCore::AI::Religious::ClaimedHeroes(GameCore::UnitTypes)+0x1998ac8>
    0x2172f10: lea    r15,[rsp+0x70]
    0x2172f15: xor    ecx,ecx
    0x2172f17: mov    rdi,r15
    0x2172f1a: mov    rsi,rbx
    0x2172f1d: call   1ea29a0 <std::__1::function<bool (GameCore::UnitTypes)> GameCore::Message::Slot<GameCore::AI::Religious, bool, GameCore::UnitTypes>(GameCore::AI::Religious*, bool (GameCore::AI::Religious::*)(GameCore::UnitTypes))@plt>
    0x2172f22: mov    rdi,rsp
    0x2172f25: mov    rsi,r14
    0x2172f28: mov    rdx,r15
    0x2172f2b: call   1f6c970 <GameCore::Message::SignalBase::ProtoSignal<bool (GameCore::UnitTypes), GameCore::Message::CollectorOr<bool> >::Subscribe(std::__1::function<bool (GameCore::UnitTypes)>)@plt>
    0x2172f30: lea    rdi,[rbx+0x2b0]
    0x2172f37: mov    rsi,rsp
    0x2172f3a: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2172f3f: mov    rdi,rsp
    0x2172f42: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172f47: lea    rdi,[rsp+0x70]
    0x2172f4c: call   1f29330 <std::__1::function<bool (GameCore::UnitTypes)>::~function()@plt>
    0x2172f51: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2172f56: mov    rdi,rax
    0x2172f59: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2172f5e: lea    r14,[rax+0x1758]
    0x2172f65: mov    rdx,QWORD PTR [rip+0x1995f0c]        # 3b08e78 <GameCore::AI::Religious::OnReligionFounded(GameCore::PlayerTypes, GameCore::ReligionTypes)+0x19941f8>
    0x2172f6c: lea    r15,[rsp+0x40]
    0x2172f71: xor    ecx,ecx
    0x2172f73: mov    rdi,r15
    0x2172f76: mov    rsi,rbx
    0x2172f79: call   1e7dbe0 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)> GameCore::Message::Slot<GameCore::AI::Religious, void, GameCore::PlayerTypes, GameCore::ReligionTypes>(GameCore::AI::Religious*, void (GameCore::AI::Religious::*)(GameCore::PlayerTypes, GameCore::ReligionTypes))@plt>
    0x2172f7e: mov    rdi,rsp
    0x2172f81: mov    rsi,r14
    0x2172f84: mov    rdx,r15
    0x2172f87: call   1f481e0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::PlayerTypes, GameCore::ReligionTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Subscribe(std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>)@plt>
    0x2172f8c: lea    rdi,[rbx+0x290]
    0x2172f93: mov    rsi,rsp
    0x2172f96: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2172f9b: mov    rdi,rsp
    0x2172f9e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2172fa3: lea    rdi,[rsp+0x40]
    0x2172fa8: call   1e43490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x2172fad: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172fb4: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x2172fb9: test   al,al
    0x2172fbb: je     2173018
    0x2172fbd: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2172fc4: call   1f5d3b0 <GameCore::Player::Instance::GetSignals()@plt>
    0x2172fc9: lea    r14,[rax+0x258]
    0x2172fd0: mov    rdx,QWORD PTR [rip+0x19a6b31]        # 3b19b08 <GameCore::AI::Religious::DoOffTurn(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)+0x19a4e48>
    0x2172fd7: lea    r15,[rsp+0x10]
    0x2172fdc: xor    ecx,ecx
    0x2172fde: mov    rdi,r15
    0x2172fe1: mov    rsi,rbx
    0x2172fe4: call   1f46f20 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)> GameCore::Message::Slot<GameCore::AI::Religious, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::Religious*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::Religious::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))@plt>
    0x2172fe9: mov    rdi,rsp
    0x2172fec: mov    rsi,r14
    0x2172fef: mov    rdx,r15
    0x2172ff2: call   1e1e000 <GameCore::Message::SignalBase::ProtoSignal<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>), GameCore::Player::Signals::CollectorOne>::Subscribe(std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>)@plt>
    0x2172ff7: lea    rdi,[rbx+0x260]
    0x2172ffe: mov    rsi,rsp
    0x2173001: call   1e713d0 <GameCore::Message::Handle::operator=(GameCore::Message::Handle&&)@plt>
    0x2173006: mov    rdi,rsp
    0x2173009: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x217300e: lea    rdi,[rsp+0x10]
    0x2173013: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x2173018: lea    r14,[rbx+0x1f8]
    0x217301f: add    rbx,0x160
    0x2173026: mov    rdi,rbx
    0x2173029: call   1e15cd0 <FAutoVariable<Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x217302e: mov    rdi,r14
    0x2173031: mov    rsi,rax
    0x2173034: call   1f52c30 <GameCore::AI::BeliefAnalysisJob::Initialize(Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2173039: add    rsp,0x1c0
    0x2173040: pop    rbx
    0x2173041: pop    r14
    0x2173043: pop    r15
    0x2173045: ret
    0x2173046: mov    rbx,rax
    0x2173049: mov    rdi,rsp
    0x217304c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2173051: jmp    2173056
    0x2173053: mov    rbx,rax
    0x2173056: lea    rdi,[rsp+0x10]
    0x217305b: call   1e862c0 <std::__1::function<GameCore::AI::OffTurnProcessingStatus (std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)>::~function()@plt>
    0x2173060: mov    rdi,rbx
    0x2173063: call   1f76d40 <_Unwind_Resume@plt>
    0x2173068: mov    rbx,rax
    0x217306b: mov    rdi,rsp
    0x217306e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2173073: jmp    2173078
    0x2173075: mov    rbx,rax
    0x2173078: lea    rdi,[rsp+0x40]
    0x217307d: call   1e43490 <std::__1::function<void (GameCore::PlayerTypes, GameCore::ReligionTypes)>::~function()@plt>
    0x2173082: mov    rdi,rbx
    0x2173085: call   1f76d40 <_Unwind_Resume@plt>
    0x217308a: mov    rbx,rax
    0x217308d: mov    rdi,rsp
    0x2173090: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2173095: jmp    217309a
    0x2173097: mov    rbx,rax
    0x217309a: lea    rdi,[rsp+0x70]
    0x217309f: call   1f29330 <std::__1::function<bool (GameCore::UnitTypes)>::~function()@plt>
    0x21730a4: mov    rdi,rbx
    0x21730a7: call   1f76d40 <_Unwind_Resume@plt>
    0x21730ac: mov    rbx,rax
    0x21730af: mov    rdi,rsp
    0x21730b2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21730b7: jmp    21730bc
    0x21730b9: mov    rbx,rax
    0x21730bc: lea    rdi,[rsp+0xa0]
    0x21730c4: call   1f332e0 <std::__1::function<bool (GameCore::AI::Control::Handle&)>::~function()@plt>
    0x21730c9: mov    rdi,rbx
    0x21730cc: call   1f76d40 <_Unwind_Resume@plt>
    0x21730d1: mov    rbx,rax
    0x21730d4: mov    rdi,rsp
    0x21730d7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x21730dc: jmp    21730e1
    0x21730de: mov    rbx,rax
    0x21730e1: lea    rdi,[rsp+0xd0]
    0x21730e9: call   1f17ae0 <std::__1::function<void ()>::~function()@plt>
    0x21730ee: mov    rdi,rbx
    0x21730f1: call   1f76d40 <_Unwind_Resume@plt>
    0x21730f6: mov    rbx,rax
    0x21730f9: mov    rdi,rsp
    0x21730fc: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2173101: jmp    2173106
    0x2173103: mov    rbx,rax
    0x2173106: lea    rdi,[rsp+0x100]
    0x217310e: call   1f17ae0 <std::__1::function<void ()>::~function()@plt>
    0x2173113: mov    rdi,rbx
    0x2173116: call   1f76d40 <_Unwind_Resume@plt>
    0x217311b: mov    rbx,rax
    0x217311e: mov    rdi,rsp
    0x2173121: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2173126: jmp    217312b
    0x2173128: mov    rbx,rax
    0x217312b: lea    rdi,[rsp+0x130]
    0x2173133: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2173138: mov    rdi,rbx
    0x217313b: call   1f76d40 <_Unwind_Resume@plt>
    0x2173140: mov    rbx,rax
    0x2173143: mov    rdi,rsp
    0x2173146: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x217314b: jmp    2173150
    0x217314d: mov    rbx,rax
    0x2173150: lea    rdi,[rsp+0x160]
    0x2173158: call   1ea0ea0 <std::__1::function<void (GameCore::AI::Control::ControlPriority, bool)>::~function()@plt>
    0x217315d: mov    rdi,rbx
    0x2173160: call   1f76d40 <_Unwind_Resume@plt>
    0x2173165: mov    rbx,rax
    0x2173168: mov    rdi,rsp
    0x217316b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2173170: jmp    2173175
    0x2173172: mov    rbx,rax
    0x2173175: lea    rdi,[rsp+0x190]
    0x217317d: call   1fb6860 <std::__1::function<bool (GameCore::AI::Control::ControlPriority)>::~function()@plt>
    0x2173182: mov    rdi,rbx
    0x2173185: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2172cb0";
}
// XP2 pending 0x2174cc0
GameCore::AI::OffTurnProcessingStatus c6::religion::ReligiousAI::DoOffTurn(GameCore::AI::ShouldContinueFunction shouldContinue) {
    /* XP2 assembly
    0x2174cc0: push   rbp
    0x2174cc1: push   r15
    0x2174cc3: push   r14
    0x2174cc5: push   r13
    0x2174cc7: push   r12
    0x2174cc9: push   rbx
    0x2174cca: sub    rsp,0xa8
    0x2174cd1: mov    r14,rsi
    0x2174cd4: mov    r12,rdi
    0x2174cd7: xor    ebp,ebp
    0x2174cd9: cmp    BYTE PTR [r12+0x2c0],0x0
    0x2174ce2: jne    217583c
    0x2174ce8: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174cf0: call   1f267a0 <GameCore::Player::Instance::GetGrandStrategicAI()@plt>
    0x2174cf5: mov    rdi,rax
    0x2174cf8: call   1ee9f70 <GameCore::AI::GrandStrategic::GetUnitProduction()@plt>
    0x2174cfd: mov    rdi,rax
    0x2174d00: call   1e12130 <GameCore::AI::UnitProduction::IsReady() const@plt>
    0x2174d05: test   al,al
    0x2174d07: je     217583c
    0x2174d0d: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174d15: call   1ed0390 <GameCore::Player::Instance::GetResearchAI()@plt>
    0x2174d1a: mov    rdi,rax
    0x2174d1d: call   1f032c0 <GameCore::AI::Research::HasAnalyzedTechTree() const@plt>
    0x2174d22: mov    ebp,0x1
    0x2174d27: test   al,al
    0x2174d29: je     217583c
    0x2174d2f: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174d37: call   1f0a220 <GameCore::Player::Instance::GetCultureAI()@plt>
    0x2174d3c: mov    rdi,rax
    0x2174d3f: call   1eee130 <GameCore::AI::CultureAi::HasAnalyzedCivicTree() const@plt>
    0x2174d44: test   al,al
    0x2174d46: je     217583c
    0x2174d4c: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174d54: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2174d59: mov    rdi,rax
    0x2174d5c: call   1e17130 <GameCore::Player::Cities::GetList() const@plt>
    0x2174d61: mov    rbx,rax
    0x2174d64: mov    rdi,rbx
    0x2174d67: call   1f56590 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::begin() const@plt>
    0x2174d6c: mov    QWORD PTR [rsp+0x50],rax
    0x2174d71: mov    rdi,rbx
    0x2174d74: call   1f3a150 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::end() const@plt>
    0x2174d79: mov    QWORD PTR [rsp+0x28],rax
    0x2174d7e: lea    rdi,[rsp+0x50]
    0x2174d83: lea    rsi,[rsp+0x28]
    0x2174d88: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2174d8d: test   al,al
    0x2174d8f: je     2174dd7
    0x2174d91: lea    rbx,[rsp+0x50]
    0x2174d96: lea    r15,[rsp+0x28]
    0x2174d9b: nop    DWORD PTR [rax+rax*1+0x0]
    0x2174da0: mov    rdi,rbx
    0x2174da3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2174da8: mov    rdi,rax
    0x2174dab: call   1fb6920 <GameCore::City::Instance::GetCityBuildAI() const@plt>
    0x2174db0: mov    rdi,rax
    0x2174db3: call   1f72ab0 <GameCore::AI::CityBuild::HasAnalyzedSurroundings() const@plt>
    0x2174db8: test   al,al
    0x2174dba: je     217583c
    0x2174dc0: mov    rdi,rbx
    0x2174dc3: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2174dc8: mov    rdi,rbx
    0x2174dcb: mov    rsi,r15
    0x2174dce: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2174dd3: test   al,al
    0x2174dd5: jne    2174da0
    0x2174dd7: mov    BYTE PTR [r12+0x2c0],0x1
    0x2174de0: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2174de5: mov    rdi,rax
    0x2174de8: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x2174ded: mov    rbx,rax
    0x2174df0: lea    rsi,[r12+0x1f8]
    0x2174df8: lea    rdx,[rip+0xcb870a]        # 2e2d509 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x1b9>
    0x2174dff: mov    rdi,rbx
    0x2174e02: call   1f5f3f0 <GameCore::AI::GlobalAi::SubmitJob(Platform::Job&, char const*)@plt>
    0x2174e07: mov    rdi,rbx
    0x2174e0a: call   1f564d0 <GameCore::AI::GlobalAi::RunJobs()@plt>
    0x2174e0f: lea    rbp,[r12+0x1d0]
    0x2174e17: mov    rdi,rbp
    0x2174e1a: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2174e1f: mov    rdi,rax
    0x2174e22: call   1ec2090 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2174e27: lea    rdi,[r12+0xd8]
    0x2174e2f: mov    DWORD PTR [rsp+0x50],0xffffffff
    0x2174e37: lea    rsi,[rsp+0x50]
    0x2174e3c: call   1ec4580 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator!=(GameCore::ReligionTypes const&) const@plt>
    0x2174e41: test   al,al
    0x2174e43: mov    QWORD PTR [rsp+0x30],rbp
    0x2174e48: je     2174ea4
    0x2174e4a: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x2174e4f: mov    QWORD PTR [rsp+0x98],rax
    0x2174e57: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174e5f: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2174e64: mov    rdi,rax
    0x2174e67: call   1e2ee80 <GameCore::Player::Religion::GetHolyCity() const@plt>
    0x2174e6c: test   rax,rax
    0x2174e6f: je     2175121
    0x2174e75: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174e7d: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2174e82: mov    rdi,rax
    0x2174e85: call   1e2ee80 <GameCore::Player::Religion::GetHolyCity() const@plt>
    0x2174e8a: mov    rdi,rax
    0x2174e8d: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2174e92: lea    rdi,[rsp+0x28]
    0x2174e97: mov    rsi,rax
    0x2174e9a: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2174e9f: jmp    217512b
    0x2174ea4: mov    QWORD PTR [rsp+0x8],r14
    0x2174ea9: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174eb1: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2174eb6: mov    rdi,rax
    0x2174eb9: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2174ebe: mov    rdi,rax
    0x2174ec1: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x2174ec6: mov    rbx,rax
    0x2174ec9: mov    rdi,rbp
    0x2174ecc: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2174ed1: mov    rbp,rax
    0x2174ed4: mov    rdi,rbx
    0x2174ed7: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2174edc: mov    esi,eax
    0x2174ede: mov    rdi,rbp
    0x2174ee1: call   1e366f0 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2174ee6: lea    rdi,[rsp+0x50]
    0x2174eeb: call   1eff990 <GameCore::AI::CityReligionAnalysis::CityReligionAnalysis()@plt>
    0x2174ef0: mov    rdi,rbx
    0x2174ef3: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2174ef8: mov    rbp,rax
    0x2174efb: mov    rdi,rbx
    0x2174efe: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2174f03: mov    r14,rax
    0x2174f06: cmp    rbp,r14
    0x2174f09: je     21750e7
    0x2174f0f: mov    rdi,rbp
    0x2174f12: call   1e57ff0 <GameCore::AI::CityKnowledge::TimeSinceSeen() const@plt>
    0x2174f17: cmp    eax,0x1
    0x2174f1a: jg     21750d7
    0x2174f20: lea    rbx,[rsp+0x28]
    0x2174f25: mov    rdi,rbx
    0x2174f28: mov    rsi,rbp
    0x2174f2b: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x2174f30: mov    rdi,rbx
    0x2174f33: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2174f38: mov    r15,rax
    0x2174f3b: test   r15,r15
    0x2174f3e: je     21750d7
    0x2174f44: mov    r13,r14
    0x2174f47: mov    rdi,r15
    0x2174f4a: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2174f4f: mov    ebx,eax
    0x2174f51: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174f59: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2174f5e: cmp    ebx,eax
    0x2174f60: mov    r14,r13
    0x2174f63: je     21750d7
    0x2174f69: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174f71: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2174f76: mov    rbx,rax
    0x2174f79: mov    rdi,r15
    0x2174f7c: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2174f81: mov    rdi,rbx
    0x2174f84: mov    esi,eax
    0x2174f86: call   1e3acc0 <GameCore::Player::Diplomacy::HasPermanentAlliance(GameCore::PlayerTypes) const@plt>
    0x2174f8b: test   al,al
    0x2174f8d: mov    r14,r13
    0x2174f90: jne    21750d7
    0x2174f96: lea    rbx,[rsp+0x28]
    0x2174f9b: mov    rdi,rbx
    0x2174f9e: mov    rsi,rbp
    0x2174fa1: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x2174fa6: lea    rdi,[rsp+0x50]
    0x2174fab: mov    rsi,rbx
    0x2174fae: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2174fb3: mov    rdi,rbp
    0x2174fb6: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2174fbb: mov    rax,QWORD PTR [rax]
    0x2174fbe: mov    QWORD PTR [rsp+0x58],rax
    0x2174fc3: mov    rdi,rbp
    0x2174fc6: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2174fcb: mov    rax,QWORD PTR [rax]
    0x2174fce: mov    QWORD PTR [rsp+0x60],rax
    0x2174fd3: xor    esi,esi
    0x2174fd5: lea    rdi,[rsp+0x68]
    0x2174fda: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2174fdf: xor    esi,esi
    0x2174fe1: lea    rdi,[rsp+0x6c]
    0x2174fe6: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2174feb: xor    esi,esi
    0x2174fed: lea    rdi,[rsp+0x74]
    0x2174ff2: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2174ff7: lea    rdi,[rsp+0x78]
    0x2174ffc: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2175001: mov    rdi,QWORD PTR [rsp+0x30]
    0x2175006: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x217500b: mov    rdi,rax
    0x217500e: lea    rsi,[rsp+0x50]
    0x2175013: call   1f74cf0 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CityReligionAnalysis const&)@plt>
    0x2175018: mov    rdi,QWORD PTR [rsp+0x30]
    0x217501d: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2175022: lea    r14,[rsp+0x90]
    0x217502a: mov    rdi,rax
    0x217502d: call   1f48410 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x2175032: mov    rbx,rax
    0x2175035: mov    esi,0x64
    0x217503a: mov    rdi,r14
    0x217503d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2175042: mov    QWORD PTR [rsp+0x48],rbx
    0x2175047: mov    rdi,r15
    0x217504a: call   1f88fd0 <GameCore::City::Instance::GetCulturalIdentity() const@plt>
    0x217504f: lea    r14,[rsp+0x10]
    0x2175054: mov    rdi,r14
    0x2175057: mov    rsi,rax
    0x217505a: call   1ec7fe0 <GameCore::City::CulturalIdentity::GetLoyalty() const@plt>
    0x217505f: lea    rbx,[rsp+0x28]
    0x2175064: mov    rdi,rbx
    0x2175067: lea    rsi,[rsp+0x90]
    0x217506f: mov    rdx,r14
    0x2175072: call   1f0ac40 <FixedPointT<8u>::operator-(FixedPointT<8u> const&) const@plt>
    0x2175077: mov    rsi,rbx
    0x217507a: mov    rbx,QWORD PTR [rsp+0x48]
    0x217507f: add    rbx,0x18
    0x2175083: mov    rdi,rbx
    0x2175086: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x217508b: mov    rdi,QWORD PTR [r12+0xa0]
    0x2175093: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2175098: mov    r14,rax
    0x217509b: mov    rdi,r15
    0x217509e: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21750a3: mov    rdi,r14
    0x21750a6: mov    esi,eax
    0x21750a8: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x21750ad: mov    r15,rbx
    0x21750b0: test   al,al
    0x21750b2: mov    r14,r13
    0x21750b5: je     21750d7
    0x21750b7: lea    rbx,[rsp+0x28]
    0x21750bc: mov    rdi,rbx
    0x21750bf: movss  xmm0,DWORD PTR [rip+0xc87281]        # 2dfc348 <typeinfo name for GameCore::Message::Slot<GameCore::AI::CityManager, GameCore::AI::OffTurnProcessingStatus, std::__1::function<GameCore::AI::OffTurnProcessingStatus ()> >(GameCore::AI::CityManager*, GameCore::AI::OffTurnProcessingStatus (GameCore::AI::CityManager::*)(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>))::{lambda(std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>)#1}+0x98>
    0x21750c7: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x21750cc: mov    rdi,r15
    0x21750cf: mov    rsi,rbx
    0x21750d2: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21750d7: add    rbp,0xe0
    0x21750de: cmp    r14,rbp
    0x21750e1: jne    2174f0f
    0x21750e7: mov    rdi,QWORD PTR [rsp+0x30]
    0x21750ec: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x21750f1: mov    rbx,rax
    0x21750f4: add    r12,0x1e0
    0x21750fb: mov    rdi,r12
    0x21750fe: call   1e524e0 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2175103: mov    esi,eax
    0x2175105: mov    rdi,rbx
    0x2175108: call   1e20350 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x217510d: lea    rdi,[rsp+0x50]
    0x2175112: call   1f82640 <GameCore::AI::CityReligionAnalysis::~CityReligionAnalysis()@plt>
    0x2175117: mov    r14,QWORD PTR [rsp+0x8]
    0x217511c: jmp    2175832
    0x2175121: lea    rdi,[rsp+0x28]
    0x2175126: call   1f09a00 <GameCore::PlotCoord::PlotCoord()@plt>
    0x217512b: mov    rdi,QWORD PTR [r12+0xa0]
    0x2175133: call   1e1c4f0 <GameCore::Player::Instance::GetTargets() const@plt>
    0x2175138: mov    rdi,rax
    0x217513b: call   1ef03a0 <GameCore::AI::Targets::GetKnowledgeBase() const@plt>
    0x2175140: mov    rdi,rax
    0x2175143: call   1e99320 <GameCore::AI::CivKnowledge::GetKnownCities() const@plt>
    0x2175148: mov    r15,rax
    0x217514b: mov    rdi,rbp
    0x217514e: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2175153: mov    rbx,rax
    0x2175156: mov    rdi,r15
    0x2175159: call   1f93a60 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x217515e: mov    esi,eax
    0x2175160: mov    rdi,rbx
    0x2175163: call   1e366f0 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x2175168: mov    rdi,QWORD PTR [r12+0xa0]
    0x2175170: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x2175175: mov    rbx,rax
    0x2175178: mov    rdi,rbx
    0x217517b: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x2175180: mov    QWORD PTR [rsp+0x50],rax
    0x2175185: mov    rdi,rbx
    0x2175188: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x217518d: mov    QWORD PTR [rsp+0x10],rax
    0x2175192: lea    rdi,[rsp+0x50]
    0x2175197: lea    rsi,[rsp+0x10]
    0x217519c: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21751a1: test   al,al
    0x21751a3: je     21751ef
    0x21751a5: lea    rbx,[rsp+0x50]
    0x21751aa: lea    r13,[rsp+0x10]
    0x21751af: mov    rdi,rbx
    0x21751b2: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x21751b7: mov    rdi,rax
    0x21751ba: call   1ec88e0 <GameCore::Unit::Instance::GetCombatModifiers() const@plt>
    0x21751bf: mov    rdi,rax
    0x21751c2: call   1f9adf0 <GameCore::Unit::CombatModifiers::GetNumberHolyCitiesCombatModifier() const@plt>
    0x21751c7: mov    ebp,eax
    0x21751c9: test   ebp,ebp
    0x21751cb: jg     21751e4
    0x21751cd: mov    rdi,rbx
    0x21751d0: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x21751d5: mov    rdi,rbx
    0x21751d8: mov    rsi,r13
    0x21751db: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x21751e0: test   al,al
    0x21751e2: jne    21751af
    0x21751e4: test   ebp,ebp
    0x21751e6: setg   al
    0x21751e9: mov    DWORD PTR [rsp+0x48],eax
    0x21751ed: jmp    21751f7
    0x21751ef: mov    DWORD PTR [rsp+0x48],0x0
    0x21751f7: lea    rdi,[rsp+0x50]
    0x21751fc: call   1eff990 <GameCore::AI::CityReligionAnalysis::CityReligionAnalysis()@plt>
    0x2175201: mov    rdi,r15
    0x2175204: call   1f70f00 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2175209: mov    r13,rax
    0x217520c: mov    rdi,r15
    0x217520f: call   1e71510 <Types::Vector<GameCore::AI::CityKnowledge, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2175214: mov    rbx,rax
    0x2175217: cmp    r13,rbx
    0x217521a: je     2175802
    0x2175220: lea    rbp,[rsp+0x10]
    0x2175225: mov    rdi,r13
    0x2175228: call   1e57ff0 <GameCore::AI::CityKnowledge::TimeSinceSeen() const@plt>
    0x217522d: cmp    eax,0x1
    0x2175230: jg     21757de
    0x2175236: mov    rdi,rbp
    0x2175239: mov    rsi,r13
    0x217523c: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x2175241: mov    rdi,rbp
    0x2175244: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x2175249: test   rax,rax
    0x217524c: je     21757de
    0x2175252: mov    QWORD PTR [rsp+0x8],rax
    0x2175257: mov    rdi,rax
    0x217525a: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x217525f: mov    rdi,rax
    0x2175262: call   1f4e780 <GameCore::City::Religion::CanConvert() const@plt>
    0x2175267: test   al,al
    0x2175269: lea    rbp,[rsp+0x10]
    0x217526e: je     21757de
    0x2175274: mov    rdi,QWORD PTR [r12+0xa0]
    0x217527c: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2175281: mov    rbp,rax
    0x2175284: mov    rdi,r13
    0x2175287: call   1ecc860 <GameCore::AI::CityKnowledge::GetOwner() const@plt>
    0x217528c: mov    edx,0xef5ea8c1
    0x2175291: xor    ecx,ecx
    0x2175293: xor    r8d,r8d
    0x2175296: xor    r9d,r9d
    0x2175299: mov    rdi,rbp
    0x217529c: mov    esi,eax
    0x217529e: call   1eef7c0 <GameCore::Player::Diplomacy::IsPromiseMade(GameCore::PlayerTypes, GameCore::PromiseTypes, int*, bool*, bool*) const@plt>
    0x21752a3: test   al,al
    0x21752a5: lea    rbp,[rsp+0x10]
    0x21752aa: mov    r15,QWORD PTR [rsp+0x8]
    0x21752af: jne    21757de
    0x21752b5: mov    rdi,QWORD PTR [r12+0xa0]
    0x21752bd: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x21752c2: mov    rbp,rax
    0x21752c5: mov    rdi,r15
    0x21752c8: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21752cd: mov    rdi,rbp
    0x21752d0: mov    esi,eax
    0x21752d2: call   1e3acc0 <GameCore::Player::Diplomacy::HasPermanentAlliance(GameCore::PlayerTypes) const@plt>
    0x21752d7: test   al,al
    0x21752d9: lea    rbp,[rsp+0x10]
    0x21752de: mov    rdi,QWORD PTR [rsp+0x8]
    0x21752e3: je     2175307
    0x21752e5: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21752ea: mov    rdi,QWORD PTR [rsp+0x98]
    0x21752f2: mov    esi,eax
    0x21752f4: call   1f7d6e0 <GameCore::Game::Religion::GetReligionCreatedByPlayer(GameCore::PlayerTypes) const@plt>
    0x21752f9: test   rax,rax
    0x21752fc: lea    rbp,[rsp+0x10]
    0x2175301: jne    21757de
    0x2175307: mov    rdi,rbp
    0x217530a: mov    rsi,r13
    0x217530d: call   1e5a5d0 <GameCore::AI::CityKnowledge::GetId() const@plt>
    0x2175312: lea    rdi,[rsp+0x50]
    0x2175317: mov    rsi,rbp
    0x217531a: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x217531f: mov    rdi,r13
    0x2175322: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2175327: mov    rax,QWORD PTR [rax]
    0x217532a: mov    QWORD PTR [rsp+0x58],rax
    0x217532f: mov    rdi,r13
    0x2175332: call   1edc700 <GameCore::AI::CityKnowledge::GetLocation() const@plt>
    0x2175337: mov    rax,QWORD PTR [rax]
    0x217533a: mov    QWORD PTR [rsp+0x60],rax
    0x217533f: mov    rdi,QWORD PTR [r12+0xa0]
    0x2175347: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x217534c: mov    rbp,rax
    0x217534f: mov    rdi,QWORD PTR [rsp+0x8]
    0x2175354: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2175359: mov    rdi,rbp
    0x217535c: mov    esi,eax
    0x217535e: call   1fb8b98 <GameCore::Player::Diplomacy::IsAtWarWith(GameCore::PlayerTypes) const@plt>
    0x2175363: test   al,al
    0x2175365: je     2175371
    0x2175367: lea    rdi,[rsp+0x60]
    0x217536c: call   1e3dd70 <GameCore::PlotCoord::SetInvalid()@plt>
    0x2175371: xor    esi,esi
    0x2175373: lea    rdi,[rsp+0x68]
    0x2175378: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x217537d: xor    esi,esi
    0x217537f: lea    rdi,[rsp+0x6c]
    0x2175384: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2175389: xor    esi,esi
    0x217538b: lea    rdi,[rsp+0x74]
    0x2175390: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2175395: lea    rdi,[rsp+0x78]
    0x217539a: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x217539f: mov    rdi,QWORD PTR [rsp+0x8]
    0x21753a4: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x21753a9: mov    rbp,rax
    0x21753ac: mov    QWORD PTR [rsp+0x40],rbx
    0x21753b1: mov    rdi,rbp
    0x21753b4: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x21753b9: cmp    eax,DWORD PTR [r12+0xe8]
    0x21753c1: sete   BYTE PTR [rsp+0x70]
    0x21753c6: mov    QWORD PTR [rsp+0x38],rbp
    0x21753cb: mov    rdi,rbp
    0x21753ce: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x21753d3: xor    edx,edx
    0x21753d5: cmp    BYTE PTR [rsp+0x48],0x0
    0x21753da: je     217544f
    0x21753dc: cmp    eax,0xffffffff
    0x21753df: je     217544f
    0x21753e1: call   1ee65a0 <GameCore::Game::Religion::Get()@plt>
    0x21753e6: mov    rdi,rax
    0x21753e9: call   1f3d1f0 <GameCore::Game::Religion::GetReligions() const@plt>
    0x21753ee: mov    r15,rax
    0x21753f1: mov    rdi,r15
    0x21753f4: call   1f267e0 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::begin() const@plt>
    0x21753f9: mov    rbp,rax
    0x21753fc: mov    rdi,r15
    0x21753ff: call   1ebba80 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::end() const@plt>
    0x2175404: mov    r15,rax
    0x2175407: cmp    rbp,r15
    0x217540a: je     217544d
    0x217540c: sub    r15,rbp
    0x217540f: add    r15,0xffffffffffffff70
    0x2175416: add    rbp,0xc
    0x217541a: xor    ebx,ebx
    0x217541c: mov    rdi,rbp
    0x217541f: lea    rsi,[rsp+0x58]
    0x2175424: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2175429: lea    rcx,[r15-0x90]
    0x2175430: add    rbp,0x90
    0x2175437: mov    dl,0x1
    0x2175439: test   al,al
    0x217543b: jne    217543f
    0x217543d: mov    edx,ebx
    0x217543f: jne    217544f
    0x2175441: test   r15,r15
    0x2175444: mov    r15,rcx
    0x2175447: mov    ebx,edx
    0x2175449: jne    217541c
    0x217544b: jmp    217544f
    0x217544d: xor    edx,edx
    0x217544f: mov    r15d,edx
    0x2175452: mov    rdi,QWORD PTR [rsp+0x30]
    0x2175457: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x217545c: mov    rdi,rax
    0x217545f: lea    rsi,[rsp+0x50]
    0x2175464: call   1f74cf0 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::CityReligionAnalysis const&)@plt>
    0x2175469: mov    rdi,QWORD PTR [rsp+0x30]
    0x217546e: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2175473: mov    rdi,rax
    0x2175476: call   1f48410 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x217547b: add    rax,0x18
    0x217547f: cmp    BYTE PTR [rsp+0x70],0x0
    0x2175484: mov    QWORD PTR [rsp+0x18],rax
    0x2175489: je     217555c
    0x217548f: mov    rdi,QWORD PTR [rsp+0x8]
    0x2175494: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2175499: mov    ebp,eax
    0x217549b: mov    rdi,QWORD PTR [r12+0xa0]
    0x21754a3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21754a8: cmp    ebp,eax
    0x21754aa: mov    rbx,QWORD PTR [rsp+0x40]
    0x21754af: lea    rbp,[rsp+0x10]
    0x21754b4: mov    rdi,QWORD PTR [rsp+0x8]
    0x21754b9: jne    21757de
    0x21754bf: call   1fb9540 <GameCore::City::Instance::GetPopulation() const@plt>
    0x21754c4: mov    ebp,eax
    0x21754c6: mov    esi,DWORD PTR [r12+0xe8]
    0x21754ce: mov    rdi,QWORD PTR [rsp+0x38]
    0x21754d3: call   1e27550 <GameCore::City::Religion::GetNumFollowers(GameCore::ReligionTypes) const@plt>
    0x21754d8: mov    r15d,eax
    0x21754db: mov    esi,0xffffffff
    0x21754e0: mov    rdi,QWORD PTR [rsp+0x38]
    0x21754e5: call   1e27550 <GameCore::City::Religion::GetNumFollowers(GameCore::ReligionTypes) const@plt>
    0x21754ea: sub    ebp,r15d
    0x21754ed: cmp    ebp,eax
    0x21754ef: mov    rbx,QWORD PTR [rsp+0x40]
    0x21754f4: lea    rbp,[rsp+0x10]
    0x21754f9: mov    rax,QWORD PTR [rsp+0x8]
    0x21754fe: jle    21757de
    0x2175504: mov    esi,0x14
    0x2175509: mov    rdi,QWORD PTR [rsp+0x18]
    0x217550e: mov    rbx,rax
    0x2175511: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2175516: mov    rdi,rbx
    0x2175519: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x217551e: mov    rdi,rax
    0x2175521: lea    rsi,[rsp+0x28]
    0x2175526: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x217552b: test   al,al
    0x217552d: mov    rbx,QWORD PTR [rsp+0x40]
    0x2175532: lea    rbp,[rsp+0x10]
    0x2175537: je     21757de
    0x217553d: mov    esi,0xa
    0x2175542: mov    rdi,rbp
    0x2175545: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x217554a: mov    rdi,QWORD PTR [rsp+0x18]
    0x217554f: mov    rsi,rbp
    0x2175552: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x2175557: jmp    21757de
    0x217555c: mov    edx,DWORD PTR [r12+0xe8]
    0x2175564: lea    rdi,[rsp+0x10]
    0x2175569: mov    rsi,QWORD PTR [rsp+0x38]
    0x217556e: call   1f89a40 <GameCore::City::Religion::PressureNeededForMajority(GameCore::ReligionTypes) const@plt>
    0x2175573: mov    rbx,QWORD PTR [rsp+0x40]
    0x2175578: mov    rdi,QWORD PTR [rsp+0x30]
    0x217557d: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2175582: mov    rdi,rax
    0x2175585: call   1f48410 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::back()@plt>
    0x217558a: lea    rdi,[rax+0x1c]
    0x217558e: lea    rbp,[rsp+0x10]
    0x2175593: mov    rsi,rbp
    0x2175596: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x217559b: mov    rdi,rbp
    0x217559e: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x21755a3: mov    esi,0x12c
    0x21755a8: sub    esi,eax
    0x21755aa: cmp    esi,0x31
    0x21755ad: mov    eax,0x32
    0x21755b2: cmovle esi,eax
    0x21755b5: mov    rdi,QWORD PTR [rsp+0x18]
    0x21755ba: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x21755bf: mov    rdi,QWORD PTR [rsp+0x8]
    0x21755c4: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21755c9: mov    ebp,eax
    0x21755cb: mov    rdi,QWORD PTR [r12+0xa0]
    0x21755d3: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21755d8: cmp    ebp,eax
    0x21755da: jne    21755fd
    0x21755dc: mov    esi,0x5
    0x21755e1: lea    rbp,[rsp+0x20]
    0x21755e6: mov    rdi,rbp
    0x21755e9: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21755ee: mov    rdi,QWORD PTR [rsp+0x18]
    0x21755f3: mov    rsi,rbp
    0x21755f6: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21755fb: jmp    2175642
    0x21755fd: cmp    BYTE PTR [r12+0x130],0x0
    0x2175606: lea    rbp,[rsp+0x20]
    0x217560b: je     217561b
    0x217560d: xor    esi,esi
    0x217560f: mov    rdi,QWORD PTR [rsp+0x18]
    0x2175614: call   1f3afa0 <FixedPointT<8u>::operator=(int)@plt>
    0x2175619: jmp    2175642
    0x217561b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2175620: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x2175625: mov    rdi,QWORD PTR [rsp+0x98]
    0x217562d: mov    esi,eax
    0x217562f: call   1f7d6e0 <GameCore::Game::Religion::GetReligionCreatedByPlayer(GameCore::PlayerTypes) const@plt>
    0x2175634: test   rax,rax
    0x2175637: lea    rbp,[rsp+0x20]
    0x217563c: je     21757f0
    0x2175642: mov    rdi,QWORD PTR [rsp+0x38]
    0x2175647: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x217564c: cmp    eax,0xffffffff
    0x217564f: jne    217566b
    0x2175651: mov    esi,0x2
    0x2175656: mov    rdi,rbp
    0x2175659: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x217565e: mov    rdi,QWORD PTR [rsp+0x18]
    0x2175663: mov    rsi,rbp
    0x2175666: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x217566b: mov    rdi,QWORD PTR [rsp+0x8]
    0x2175670: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x2175675: mov    rdi,rax
    0x2175678: lea    rsi,[rsp+0x28]
    0x217567d: call   1f71b90 <GameCore::TPlotCoord2<int>::operator==(GameCore::TPlotCoord2<int> const&) const@plt>
    0x2175682: test   al,al
    0x2175684: lea    rbp,[rsp+0x20]
    0x2175689: je     21756a5
    0x217568b: mov    esi,0xa
    0x2175690: mov    rdi,rbp
    0x2175693: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2175698: mov    rdi,QWORD PTR [rsp+0x18]
    0x217569d: mov    rsi,rbp
    0x21756a0: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21756a5: test   r15b,0x1
    0x21756a9: je     21756c5
    0x21756ab: mov    esi,0x5
    0x21756b0: mov    rdi,rbp
    0x21756b3: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21756b8: mov    rdi,QWORD PTR [rsp+0x18]
    0x21756bd: mov    rsi,rbp
    0x21756c0: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21756c5: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21756ca: mov    rbp,rax
    0x21756cd: mov    rdi,QWORD PTR [rsp+0x8]
    0x21756d2: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21756d7: mov    rdi,rbp
    0x21756da: mov    esi,eax
    0x21756dc: call   1f01190 <GameCore::Player::Manager::IsMajor(GameCore::PlayerTypes) const@plt>
    0x21756e1: test   al,al
    0x21756e3: je     2175764
    0x21756e5: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x21756ea: mov    rbp,rax
    0x21756ed: mov    rdi,QWORD PTR [rsp+0x8]
    0x21756f2: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x21756f7: mov    rdi,rbp
    0x21756fa: mov    esi,eax
    0x21756fc: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2175701: mov    rdi,rax
    0x2175704: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2175709: mov    rdi,rax
    0x217570c: call   1fb9168 <GameCore::Player::Religion::GetReligionInMajorityOfCities() const@plt>
    0x2175711: cmp    eax,DWORD PTR [r12+0xe8]
    0x2175719: je     2175764
    0x217571b: lea    r15,[rsp+0xa0]
    0x2175723: mov    rdi,r15
    0x2175726: mov    rsi,QWORD PTR [rsp+0x18]
    0x217572b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2175730: lea    rbp,[rsp+0x20]
    0x2175735: mov    rax,QWORD PTR [rip+0x19a4914]        # 3b1a050 <GameCore::PSEUDOYIELD_RELIGIOUS_CONVERT_EMPIRE-0xe66b8>
    0x217573c: mov    edx,DWORD PTR [rax]
    0x217573e: mov    rcx,QWORD PTR [r12+0xa0]
    0x2175746: mov    r8d,0xffffffff
    0x217574c: mov    rdi,rbp
    0x217574f: mov    rsi,r15
    0x2175752: call   1edd2c0 <GameCore::AI::ValueManager::NormalizePseudoYields(FixedPointT<8u>, GameCore::PseudoYieldTypes, GameCore::Player::Instance const*, GameCore::PlayerTypes)@plt>
    0x2175757: mov    rdi,QWORD PTR [rsp+0x18]
    0x217575c: mov    rsi,rbp
    0x217575f: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2175764: mov    rdi,QWORD PTR [r12+0xa0]
    0x217576c: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x2175771: mov    rdi,rax
    0x2175774: call   1e069e0 <GameCore::Player::Influence::GetDuplicateTokensWhenSameReligion() const@plt>
    0x2175779: test   eax,eax
    0x217577b: jle    21757d9
    0x217577d: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2175782: mov    rbp,rax
    0x2175785: mov    rdi,QWORD PTR [rsp+0x8]
    0x217578a: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x217578f: mov    rdi,rbp
    0x2175792: mov    esi,eax
    0x2175794: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2175799: mov    rdi,rax
    0x217579c: call   1f68370 <GameCore::Player::Instance::IsMinor() const@plt>
    0x21757a1: test   al,al
    0x21757a3: je     21757d9
    0x21757a5: mov    rdi,QWORD PTR [r12+0xa0]
    0x21757ad: call   1e05e60 <GameCore::Player::Instance::GetInfluence() const@plt>
    0x21757b2: mov    rdi,rax
    0x21757b5: call   1e069e0 <GameCore::Player::Influence::GetDuplicateTokensWhenSameReligion() const@plt>
    0x21757ba: lea    rbp,[rsp+0x20]
    0x21757bf: add    eax,0x1
    0x21757c2: mov    rdi,rbp
    0x21757c5: mov    esi,eax
    0x21757c7: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21757cc: mov    rdi,QWORD PTR [rsp+0x18]
    0x21757d1: mov    rsi,rbp
    0x21757d4: call   1f43590 <FixedPointT<8u>::operator*=(FixedPointT<8u> const&)@plt>
    0x21757d9: lea    rbp,[rsp+0x10]
    0x21757de: add    r13,0xe0
    0x21757e5: cmp    r13,rbx
    0x21757e8: jne    2175225
    0x21757ee: jmp    2175802
    0x21757f0: mov    esi,0x3
    0x21757f5: mov    rdi,rbp
    0x21757f8: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x21757fd: jmp    21755ee
    0x2175802: mov    rdi,QWORD PTR [rsp+0x30]
    0x2175807: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x217580c: mov    rbx,rax
    0x217580f: add    r12,0x1e0
    0x2175816: mov    rdi,r12
    0x2175819: call   1e524e0 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x217581e: mov    esi,eax
    0x2175820: mov    rdi,rbx
    0x2175823: call   1e20350 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::resize(unsigned long)@plt>
    0x2175828: lea    rdi,[rsp+0x50]
    0x217582d: call   1f82640 <GameCore::AI::CityReligionAnalysis::~CityReligionAnalysis()@plt>
    0x2175832: mov    rdi,r14
    0x2175835: call   1ec3120 <std::__1::function<GameCore::AI::OffTurnProcessingStatus ()>::operator()() const@plt>
    0x217583a: mov    ebp,eax
    0x217583c: mov    eax,ebp
    0x217583e: add    rsp,0xa8
    0x2175845: pop    rbx
    0x2175846: pop    r12
    0x2175848: pop    r13
    0x217584a: pop    r14
    0x217584c: pop    r15
    0x217584e: pop    rbp
    0x217584f: ret
    0x2175850: jmp    2175886
    0x2175852: jmp    2175886
    0x2175854: jmp    2175886
    0x2175856: jmp    2175886
    0x2175858: jmp    2175886
    0x217585a: jmp    2175886
    0x217585c: jmp    2175886
    0x217585e: jmp    2175886
    0x2175860: jmp    2175886
    0x2175862: jmp    2175886
    0x2175864: jmp    2175886
    0x2175866: jmp    2175886
    0x2175868: jmp    2175886
    0x217586a: jmp    2175886
    0x217586c: jmp    2175886
    0x217586e: jmp    2175886
    0x2175870: jmp    2175886
    0x2175872: jmp    2175886
    0x2175874: jmp    2175886
    0x2175876: jmp    2175886
    0x2175878: jmp    2175886
    0x217587a: jmp    2175886
    0x217587c: jmp    2175886
    0x217587e: jmp    2175886
    0x2175880: jmp    2175886
    0x2175882: jmp    2175886
    0x2175884: jmp    2175886
    0x2175886: mov    rbx,rax
    0x2175889: lea    rdi,[rsp+0x50]
    0x217588e: call   1f82640 <GameCore::AI::CityReligionAnalysis::~CityReligionAnalysis()@plt>
    0x2175893: mov    rdi,rbx
    0x2175896: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2174cc0";
}
// XP2 pending 0x21758a0
void c6::religion::ReligiousAI::CalculateMissionaryMoves() {
    /* XP2 assembly
    0x21758a0: push   rbp
    0x21758a1: push   r15
    0x21758a3: push   r14
    0x21758a5: push   r13
    0x21758a7: push   r12
    0x21758a9: push   rbx
    0x21758aa: sub    rsp,0x198
    0x21758b1: mov    r15,rdi
    0x21758b4: lea    rdi,[rsp+0x10]
    0x21758b9: call   1f691f0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x21758be: mov    rdi,QWORD PTR [r15+0xa0]
    0x21758c5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21758ca: mov    rdi,rax
    0x21758cd: call   1f135f0 <GameCore::Player::Units::GetCount() const@plt>
    0x21758d2: mov    esi,eax
    0x21758d4: lea    rdi,[rsp+0x10]
    0x21758d9: call   1e1ce10 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::reserve(unsigned long)@plt>
    0x21758de: mov    rdi,QWORD PTR [r15+0xa0]
    0x21758e5: call   1f30ba0 <GameCore::Player::Instance::GetUnits() const@plt>
    0x21758ea: mov    rbx,rax
    0x21758ed: mov    rdi,rbx
    0x21758f0: call   1f61d00 <GameCore::Player::Units::begin() const@plt>
    0x21758f5: mov    QWORD PTR [rsp+0x28],rax
    0x21758fa: mov    rdi,rbx
    0x21758fd: call   1edecd0 <GameCore::Player::Units::end() const@plt>
    0x2175902: mov    QWORD PTR [rsp],rax
    0x2175906: lea    rdi,[rsp+0x28]
    0x217590b: mov    rsi,rsp
    0x217590e: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x2175913: test   al,al
    0x2175915: je     2175982
    0x2175917: lea    rbx,[rsp+0x28]
    0x217591c: lea    r12,[rsp+0x10]
    0x2175921: lea    r13,[rsp+0x48]
    0x2175926: mov    rbp,rsp
    0x2175929: nop    DWORD PTR [rax+0x0]
    0x2175930: mov    rdi,rbx
    0x2175933: call   1ee3800 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x2175938: mov    r14,rax
    0x217593b: mov    rdi,r14
    0x217593e: call   1f0a840 <GameCore::Unit::Instance::GetReligion() const@plt>
    0x2175943: mov    rdi,rax
    0x2175946: call   1fb89d8 <GameCore::Unit::Religion::GetReligiousStrength() const@plt>
    0x217594b: test   eax,eax
    0x217594d: jg     217595b
    0x217594f: mov    rdi,r14
    0x2175952: call   1f2d4d0 <GameCore::Unit::Instance::GetActionCharges() const@plt>
    0x2175957: test   eax,eax
    0x2175959: jle    217596b
    0x217595b: mov    QWORD PTR [rsp+0x48],r14
    0x2175960: mov    rdi,r12
    0x2175963: mov    rsi,r13
    0x2175966: call   1f25cc0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::Unit::Instance const*&&)@plt>
    0x217596b: mov    rdi,rbx
    0x217596e: call   1f4f740 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x2175973: mov    rdi,rbx
    0x2175976: mov    rsi,rbp
    0x2175979: call   1f5b630 <RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::Unit::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x217597e: test   al,al
    0x2175980: jne    2175930
    0x2175982: lea    rdi,[r15+0x1d0]
    0x2175989: call   1e3a9d0 <FAutoVariable<Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x217598e: mov    r12,rax
    0x2175991: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2175996: mov    r14,rax
    0x2175999: mov    rdi,QWORD PTR [r15+0xa0]
    0x21759a0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21759a5: mov    ebp,eax
    0x21759a7: lea    rbx,[rsp+0x10]
    0x21759ac: mov    rdi,rbx
    0x21759af: call   1e95680 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21759b4: mov    DWORD PTR [rsp+0xc],eax
    0x21759b8: mov    rdi,r12
    0x21759bb: call   1e524e0 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x21759c0: mov    DWORD PTR [rsp+0x8],eax
    0x21759c4: lea    rdi,[rsp+0xa0]
    0x21759cc: call   2175c30 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::function<GameCore::AI::Religious::CalculateMissionaryMoves()::$_1, void>(GameCore::AI::Religious::CalculateMissionaryMoves()::$_1)>
    0x21759d1: mov    QWORD PTR [rsp+0x50],rbx
    0x21759d6: mov    QWORD PTR [rsp+0x58],r12
    0x21759db: mov    DWORD PTR [rsp+0x60],ebp
    0x21759df: mov    QWORD PTR [rsp+0x68],r14
    0x21759e4: sub    rsp,0x20
    0x21759e8: movups xmm0,XMMWORD PTR [rsp+0x70]
    0x21759ed: movups xmm1,XMMWORD PTR [rsp+0x80]
    0x21759f5: movups XMMWORD PTR [rsp+0x10],xmm1
    0x21759fa: movups XMMWORD PTR [rsp],xmm0
    0x21759fe: lea    rdi,[rsp+0x90]
    0x2175a06: call   2175c40 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::function<GameCore::AI::Religious::CalculateMissionaryMoves()::$_2, void>(GameCore::AI::Religious::CalculateMissionaryMoves()::$_2)>
    0x2175a0b: add    rsp,0x20
    0x2175a0f: lea    r14,[rsp+0x160]
    0x2175a17: lea    rbx,[rsp+0x10]
    0x2175a1c: mov    rdi,r14
    0x2175a1f: mov    rsi,rbx
    0x2175a22: call   2175c80 <std::__1::function<unsigned int (unsigned int, unsigned int)>::function<GameCore::AI::Religious::CalculateMissionaryMoves()::$_3, void>(GameCore::AI::Religious::CalculateMissionaryMoves()::$_3)>
    0x2175a27: lea    rbp,[rsp+0x130]
    0x2175a2f: mov    rdi,rbp
    0x2175a32: mov    rsi,r12
    0x2175a35: call   2175ca0 <std::__1::function<unsigned int (unsigned int)>::function<GameCore::AI::Religious::CalculateMissionaryMoves()::$_4, void>(GameCore::AI::Religious::CalculateMissionaryMoves()::$_4)>
    0x2175a3a: lea    r15,[rsp+0x100]
    0x2175a42: mov    rdi,r15
    0x2175a45: mov    rsi,rbx
    0x2175a48: mov    rdx,r12
    0x2175a4b: call   2175cc0 <std::__1::function<int (unsigned int, int, int, int)>::function<GameCore::AI::Religious::CalculateMissionaryMoves()::$_5, void>(GameCore::AI::Religious::CalculateMissionaryMoves()::$_5)>
    0x2175a50: lea    r13,[rsp+0xd0]
    0x2175a58: mov    rdi,r13
    0x2175a5b: mov    rsi,rbx
    0x2175a5e: call   2175ce0 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::function<GameCore::AI::Religious::CalculateMissionaryMoves()::$_6, void>(GameCore::AI::Religious::CalculateMissionaryMoves()::$_6)>
    0x2175a63: lea    rdi,[rsp+0x28]
    0x2175a68: lea    rcx,[rsp+0xa0]
    0x2175a70: lea    r8,[rsp+0x70]
    0x2175a75: mov    esi,DWORD PTR [rsp+0xc]
    0x2175a79: mov    edx,DWORD PTR [rsp+0x8]
    0x2175a7d: mov    r9,r14
    0x2175a80: push   0x1
    0x2175a82: push   r13
    0x2175a84: push   r15
    0x2175a86: push   rbp
    0x2175a87: call   1e75030 <GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::generalized_assignment(unsigned int, unsigned int, std::__1::function<void (eastl::vector<int, eastl::allocator>&)>, std::__1::function<unsigned int (unsigned int, unsigned int, int)>, std::__1::function<unsigned int (unsigned int, unsigned int)>, std::__1::function<unsigned int (unsigned int)>, std::__1::function<int (unsigned int, int, int, int)>, std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>, unsigned int)@plt>
    0x2175a8c: add    rsp,0x20
    0x2175a90: lea    rdi,[rsp+0xd0]
    0x2175a98: call   1e26890 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::~function()@plt>
    0x2175a9d: lea    rdi,[rsp+0x100]
    0x2175aa5: call   1edd2d0 <std::__1::function<int (unsigned int, int, int, int)>::~function()@plt>
    0x2175aaa: lea    rdi,[rsp+0x130]
    0x2175ab2: call   1ebd1e0 <std::__1::function<unsigned int (unsigned int)>::~function()@plt>
    0x2175ab7: lea    rdi,[rsp+0x160]
    0x2175abf: call   1ea8130 <std::__1::function<unsigned int (unsigned int, unsigned int)>::~function()@plt>
    0x2175ac4: lea    rdi,[rsp+0x70]
    0x2175ac9: call   1eebaf0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::~function()@plt>
    0x2175ace: lea    rdi,[rsp+0xa0]
    0x2175ad6: call   1f9f950 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::~function()@plt>
    0x2175adb: lea    rdi,[rsp+0x28]
    0x2175ae0: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2175ae5: test   eax,eax
    0x2175ae7: je     2175b5f
    0x2175ae9: xor    ebx,ebx
    0x2175aeb: lea    r14,[rsp+0x28]
    0x2175af0: lea    r15,[rsp+0x10]
    0x2175af5: mov    r13,rsp
    0x2175af8: nop    DWORD PTR [rax+rax*1+0x0]
    0x2175b00: mov    rdi,r14
    0x2175b03: mov    esi,ebx
    0x2175b05: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2175b0a: cmp    DWORD PTR [rax],0x0
    0x2175b0d: js     2175b4c
    0x2175b0f: mov    rdi,r14
    0x2175b12: mov    esi,ebx
    0x2175b14: call   1eca4c0 <eastl::vector<int, eastl::allocator>::operator[](unsigned int)@plt>
    0x2175b19: movsxd rsi,DWORD PTR [rax]
    0x2175b1c: mov    rdi,r12
    0x2175b1f: call   1f0c350 <Types::Vector<GameCore::AI::CityReligionAnalysis, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2175b24: mov    rbp,rax
    0x2175b27: mov    rdi,r15
    0x2175b2a: mov    rsi,rbx
    0x2175b2d: call   1e45bf0 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::operator[](unsigned long)@plt>
    0x2175b32: mov    rdi,QWORD PTR [rax]
    0x2175b35: call   1e42f80 <GameCore::Unit::IInstance::GetID() const@plt>
    0x2175b3a: add    rbp,0x28
    0x2175b3e: mov    DWORD PTR [rsp],eax
    0x2175b41: mov    rdi,rbp
    0x2175b44: mov    rsi,r13
    0x2175b47: call   1e3cad0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::push_back(unsigned int&&)@plt>
    0x2175b4c: add    rbx,0x1
    0x2175b50: mov    rdi,r14
    0x2175b53: call   1ed8bc0 <eastl::vector<int, eastl::allocator>::size() const@plt>
    0x2175b58: mov    eax,eax
    0x2175b5a: cmp    rbx,rax
    0x2175b5d: jb     2175b00
    0x2175b5f: lea    rdi,[rsp+0x28]
    0x2175b64: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2175b69: lea    rdi,[rsp+0x10]
    0x2175b6e: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2175b73: add    rsp,0x198
    0x2175b7a: pop    rbx
    0x2175b7b: pop    r12
    0x2175b7d: pop    r13
    0x2175b7f: pop    r14
    0x2175b81: pop    r15
    0x2175b83: pop    rbp
    0x2175b84: ret
    0x2175b85: mov    rbx,rax
    0x2175b88: lea    rdi,[rsp+0xd0]
    0x2175b90: call   1e26890 <std::__1::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>::~function()@plt>
    0x2175b95: lea    rdi,[rsp+0x100]
    0x2175b9d: call   1edd2d0 <std::__1::function<int (unsigned int, int, int, int)>::~function()@plt>
    0x2175ba2: lea    rdi,[rsp+0x130]
    0x2175baa: call   1ebd1e0 <std::__1::function<unsigned int (unsigned int)>::~function()@plt>
    0x2175baf: lea    rdi,[rsp+0x160]
    0x2175bb7: call   1ea8130 <std::__1::function<unsigned int (unsigned int, unsigned int)>::~function()@plt>
    0x2175bbc: lea    rdi,[rsp+0x70]
    0x2175bc1: call   1eebaf0 <std::__1::function<unsigned int (unsigned int, unsigned int, int)>::~function()@plt>
    0x2175bc6: jmp    2175bcb
    0x2175bc8: mov    rbx,rax
    0x2175bcb: lea    rdi,[rsp+0xa0]
    0x2175bd3: call   1f9f950 <std::__1::function<void (eastl::vector<int, eastl::allocator>&)>::~function()@plt>
    0x2175bd8: jmp    2175c0f
    0x2175bda: mov    rbx,rax
    0x2175bdd: jmp    2175c0f
    0x2175bdf: mov    rbx,rax
    0x2175be2: jmp    2175c0f
    0x2175be4: mov    rbx,rax
    0x2175be7: jmp    2175c0f
    0x2175be9: mov    rbx,rax
    0x2175bec: jmp    2175c0f
    0x2175bee: mov    rbx,rax
    0x2175bf1: jmp    2175c0f
    0x2175bf3: mov    rbx,rax
    0x2175bf6: jmp    2175c0f
    0x2175bf8: mov    rbx,rax
    0x2175bfb: jmp    2175c0f
    0x2175bfd: mov    rbx,rax
    0x2175c00: jmp    2175c0f
    0x2175c02: mov    rbx,rax
    0x2175c05: lea    rdi,[rsp+0x28]
    0x2175c0a: call   1fb9710 <eastl::vector<int, eastl::allocator>::~vector()@plt>
    0x2175c0f: lea    rdi,[rsp+0x10]
    0x2175c14: call   1e76280 <Types::Vector<GameCore::Unit::Instance const*, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2175c19: mov    rdi,rbx
    0x2175c1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x21758a0";
}
// XP2 pending 0x2174670
void c6::religion::ReligiousAI::OnReligionCreated() {
    /* XP2 assembly
    0x2174670: push   rbp
    0x2174671: push   r15
    0x2174673: push   r14
    0x2174675: push   r13
    0x2174677: push   r12
    0x2174679: push   rbx
    0x217467a: sub    rsp,0x58
    0x217467e: mov    r12,rdi
    0x2174681: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2174686: mov    rdi,rax
    0x2174689: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x217468e: mov    rdi,rax
    0x2174691: call   1f4b450 <GameCore::AI::GlobalAi::WaitForJobs()@plt>
    0x2174696: mov    rdi,QWORD PTR [r12+0xa0]
    0x217469e: test   rdi,rdi
    0x21746a1: je     21749cd
    0x21746a7: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x21746ac: test   al,al
    0x21746ae: jne    21749cd
    0x21746b4: call   1ecc600 <GameCore::Game::Religion::Edit()@plt>
    0x21746b9: mov    r14,rax
    0x21746bc: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x21746c4: lea    r15,[r12+0xd8]
    0x21746cc: lea    rsi,[rsp+0x10]
    0x21746d1: mov    rdi,r15
    0x21746d4: call   1e379e0 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator=(GameCore::ReligionTypes&&)@plt>
    0x21746d9: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21746de: mov    rdi,rax
    0x21746e1: call   1ec67c0 <GameCore::Game::Instance::GetGlobalAi()@plt>
    0x21746e6: mov    rdi,QWORD PTR [r12+0xa0]
    0x21746ee: call   1f82820 <GameCore::AI::GlobalAi::GetLeaderType(GameCore::Player::Instance const*)@plt>
    0x21746f3: mov    ebx,eax
    0x21746f5: cmp    ebx,0xffffffff
    0x21746f8: je     217479d
    0x21746fe: call   1f50f90 <GameCore::Definitions::GetLeaderDefinitions()@plt>
    0x2174703: mov    rdi,rax
    0x2174706: mov    esi,ebx
    0x2174708: call   1f8e8b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Leader>::At(unsigned int) const@plt>
    0x217470d: mov    rdi,rax
    0x2174710: call   1fa1e00 <GameCore::Definition::Leader::GetReligionCollection() const@plt>
    0x2174715: mov    rbp,rax
    0x2174718: mov    rdi,rbp
    0x217471b: call   1f260b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::begin() const@plt>
    0x2174720: mov    rbx,rax
    0x2174723: mov    rdi,rbp
    0x2174726: call   1e69fa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::end() const@plt>
    0x217472b: mov    rbp,rax
    0x217472e: cmp    rbx,rbp
    0x2174731: je     217479d
    0x2174733: lea    r13,[rsp+0x10]
    0x2174738: nop    DWORD PTR [rax+rax*1+0x0]
    0x2174740: mov    rdi,QWORD PTR [rbx]
    0x2174743: test   rdi,rdi
    0x2174746: je     2174794
    0x2174748: call   1e96100 <GameCore::Definition::Religion::GetCollectionIndex() const@plt>
    0x217474d: mov    rdi,r14
    0x2174750: mov    esi,eax
    0x2174752: call   1ec5700 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes)@plt>
    0x2174757: test   rax,rax
    0x217475a: jne    2174794
    0x217475c: mov    rdi,QWORD PTR [rbx]
    0x217475f: call   1e96100 <GameCore::Definition::Religion::GetCollectionIndex() const@plt>
    0x2174764: mov    DWORD PTR [rsp+0x10],eax
    0x2174768: mov    rdi,r15
    0x217476b: mov    rsi,r13
    0x217476e: call   1e379e0 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator=(GameCore::ReligionTypes&&)@plt>
    0x2174773: mov    rdi,QWORD PTR [r12+0xa0]
    0x217477b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2174780: mov    edx,DWORD PTR [r12+0xe8]
    0x2174788: xor    ecx,ecx
    0x217478a: mov    rdi,r14
    0x217478d: mov    esi,eax
    0x217478f: call   1fb8ad8 <GameCore::Game::Religion::FoundReligion(GameCore::PlayerTypes, GameCore::ReligionTypes, char const*)@plt>
    0x2174794: add    rbx,0x8
    0x2174798: cmp    rbp,rbx
    0x217479b: jne    2174740
    0x217479d: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x21747a5: lea    rsi,[rsp+0x10]
    0x21747aa: mov    rdi,r15
    0x21747ad: call   1e83f40 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator==(GameCore::ReligionTypes const&) const@plt>
    0x21747b2: test   al,al
    0x21747b4: je     217486d
    0x21747ba: call   1ec8e20 <GameCore::Definitions::GetCivilizationDefinitions()@plt>
    0x21747bf: mov    rbx,rax
    0x21747c2: mov    rdi,QWORD PTR [r12+0xa0]
    0x21747ca: call   1f5a0e0 <GameCore::Player::Instance::GetCivilizationType() const@plt>
    0x21747cf: mov    rdi,rbx
    0x21747d2: mov    esi,eax
    0x21747d4: call   1fa2d70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Civilization>::Find(unsigned int) const@plt>
    0x21747d9: test   rax,rax
    0x21747dc: je     217486d
    0x21747e2: mov    rdi,rax
    0x21747e5: call   1f5a4c0 <GameCore::Definition::Civilization::GetReligionCollection() const@plt>
    0x21747ea: mov    rbp,rax
    0x21747ed: mov    rdi,rbp
    0x21747f0: call   1f260b0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::begin() const@plt>
    0x21747f5: mov    rbx,rax
    0x21747f8: mov    rdi,rbp
    0x21747fb: call   1e69fa0 <GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Religion>::end() const@plt>
    0x2174800: mov    rbp,rax
    0x2174803: cmp    rbx,rbp
    0x2174806: je     217486d
    0x2174808: lea    r13,[rsp+0x10]
    0x217480d: nop    DWORD PTR [rax]
    0x2174810: mov    rdi,QWORD PTR [rbx]
    0x2174813: test   rdi,rdi
    0x2174816: je     2174864
    0x2174818: call   1e96100 <GameCore::Definition::Religion::GetCollectionIndex() const@plt>
    0x217481d: mov    rdi,r14
    0x2174820: mov    esi,eax
    0x2174822: call   1ec5700 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes)@plt>
    0x2174827: test   rax,rax
    0x217482a: jne    2174864
    0x217482c: mov    rdi,QWORD PTR [rbx]
    0x217482f: call   1e96100 <GameCore::Definition::Religion::GetCollectionIndex() const@plt>
    0x2174834: mov    DWORD PTR [rsp+0x10],eax
    0x2174838: mov    rdi,r15
    0x217483b: mov    rsi,r13
    0x217483e: call   1e379e0 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator=(GameCore::ReligionTypes&&)@plt>
    0x2174843: mov    rdi,QWORD PTR [r12+0xa0]
    0x217484b: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2174850: mov    edx,DWORD PTR [r12+0xe8]
    0x2174858: xor    ecx,ecx
    0x217485a: mov    rdi,r14
    0x217485d: mov    esi,eax
    0x217485f: call   1fb8ad8 <GameCore::Game::Religion::FoundReligion(GameCore::PlayerTypes, GameCore::ReligionTypes, char const*)@plt>
    0x2174864: add    rbx,0x8
    0x2174868: cmp    rbp,rbx
    0x217486b: jne    2174810
    0x217486d: mov    DWORD PTR [rsp+0x10],0xffffffff
    0x2174875: lea    rsi,[rsp+0x10]
    0x217487a: mov    rdi,r15
    0x217487d: call   1e83f40 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator==(GameCore::ReligionTypes const&) const@plt>
    0x2174882: test   al,al
    0x2174884: je     2174994
    0x217488a: call   1f69a30 <GameCore::Definitions::GetReligionDefinitions()@plt>
    0x217488f: mov    rbp,rax
    0x2174892: lea    rdi,[rsp+0x10]
    0x2174897: call   1ee2190 <GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::WeightedVector()@plt>
    0x217489c: mov    rdi,rbp
    0x217489f: call   1ec78a0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::begin() const@plt>
    0x21748a4: mov    rbx,rax
    0x21748a7: mov    rdi,rbp
    0x21748aa: call   1eb53b0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::end() const@plt>
    0x21748af: mov    r13,rax
    0x21748b2: cmp    rbx,r13
    0x21748b5: je     2174919
    0x21748b7: lea    rbp,[rsp+0x40]
    0x21748bc: nop    DWORD PTR [rax+0x0]
    0x21748c0: mov    rdi,QWORD PTR [rbx]
    0x21748c3: call   1e96100 <GameCore::Definition::Religion::GetCollectionIndex() const@plt>
    0x21748c8: test   eax,eax
    0x21748ca: je     2174910
    0x21748cc: mov    rdi,QWORD PTR [rbx]
    0x21748cf: call   1e83a90 <GameCore::Definition::Religion::IsRequiresCustomName() const@plt>
    0x21748d4: test   al,al
    0x21748d6: jne    2174910
    0x21748d8: mov    rdi,QWORD PTR [rbx]
    0x21748db: call   1e96100 <GameCore::Definition::Religion::GetCollectionIndex() const@plt>
    0x21748e0: mov    rdi,r14
    0x21748e3: mov    esi,eax
    0x21748e5: call   1ec5700 <GameCore::Game::Religion::GetReligion(GameCore::ReligionTypes)@plt>
    0x21748ea: test   rax,rax
    0x21748ed: jne    2174910
    0x21748ef: mov    rdi,QWORD PTR [rbx]
    0x21748f2: call   1e96100 <GameCore::Definition::Religion::GetCollectionIndex() const@plt>
    0x21748f7: mov    DWORD PTR [rsp+0x40],eax
    0x21748fb: mov    edx,0x1
    0x2174900: lea    rdi,[rsp+0x10]
    0x2174905: mov    rsi,rbp
    0x2174908: call   1f78bb0 <GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::push_back(GameCore::ReligionTypes const&, int)@plt>
    0x217490d: nop    DWORD PTR [rax]
    0x2174910: add    rbx,0x8
    0x2174914: cmp    r13,rbx
    0x2174917: jne    21748c0
    0x2174919: lea    rdi,[rsp+0x10]
    0x217491e: call   1f6c8c0 <GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::size() const@plt>
    0x2174923: test   eax,eax
    0x2174925: jle    217498a
    0x2174927: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x217492c: mov    rdx,QWORD PTR [rip+0x19a7d15]        # 3b1c648 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)+0x1b37408>
    0x2174933: lea    rdi,[rsp+0x40]
    0x2174938: xor    ecx,ecx
    0x217493a: mov    rsi,rax
    0x217493d: call   1f03f80 <fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short> fastdelegate::MakeDelegate<GameCore::Game::Instance, GameCore::Game::Instance, unsigned short, char const*, unsigned short>(GameCore::Game::Instance*, unsigned short (GameCore::Game::Instance::*)(unsigned short, char const*))@plt>
    0x2174942: lea    rdx,[rip+0xcb8bd0]        # 2e2d519 <typeinfo name for GameCore::AI::Operation::OperationEvaluator::GetNextPotentialTarget(int&, GameCore::PlotCoord&, int&, FixedPointT<8u>&) const::$_0+0x1c9>
    0x2174949: lea    rdi,[rsp+0x10]
    0x217494e: lea    rsi,[rsp+0x40]
    0x2174953: call   1f9fa20 <GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::ChooseAtRandom(fastdelegate::FastDelegate2<unsigned short, char const*, unsigned short>*, char const*)@plt>
    0x2174958: mov    DWORD PTR [rsp+0xc],eax
    0x217495c: lea    rsi,[rsp+0xc]
    0x2174961: mov    rdi,r15
    0x2174964: call   1e379e0 <FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>::operator=(GameCore::ReligionTypes&&)@plt>
    0x2174969: mov    rdi,QWORD PTR [r12+0xa0]
    0x2174971: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2174976: mov    edx,DWORD PTR [r12+0xe8]
    0x217497e: xor    ecx,ecx
    0x2174980: mov    rdi,r14
    0x2174983: mov    esi,eax
    0x2174985: call   1fb8ad8 <GameCore::Game::Religion::FoundReligion(GameCore::PlayerTypes, GameCore::ReligionTypes, char const*)@plt>
    0x217498a: lea    rdi,[rsp+0x10]
    0x217498f: call   1e5fdc0 <GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::~WeightedVector()@plt>
    0x2174994: mov    rdi,QWORD PTR [r12+0xa0]
    0x217499c: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x21749a1: mov    rdi,rax
    0x21749a4: call   1e90ad0 <GameCore::Player::Religion::GetNumBeliefsEarned() const@plt>
    0x21749a9: mov    ebx,eax
    0x21749ab: cmp    ebx,0x2
    0x21749ae: jl     21749cd
    0x21749b0: add    ebx,0xffffffff
    0x21749b3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x21749c0: mov    rdi,r12
    0x21749c3: call   1fb9498 <GameCore::AI::Religious::OnReligiousBeliefAdded()@plt>
    0x21749c8: add    ebx,0xffffffff
    0x21749cb: jne    21749c0
    0x21749cd: add    rsp,0x58
    0x21749d1: pop    rbx
    0x21749d2: pop    r12
    0x21749d4: pop    r13
    0x21749d6: pop    r14
    0x21749d8: pop    r15
    0x21749da: pop    rbp
    0x21749db: ret
    0x21749dc: jmp    21749e4
    0x21749de: jmp    21749e4
    0x21749e0: jmp    21749e4
    0x21749e2: jmp    21749e4
    0x21749e4: mov    rbx,rax
    0x21749e7: lea    rdi,[rsp+0x10]
    0x21749ec: call   1e5fdc0 <GameCore::Utilities::WeightedVector<GameCore::ReligionTypes, 1>::~WeightedVector()@plt>
    0x21749f1: mov    rdi,rbx
    0x21749f4: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2174670";
}
// XP2 pending 0x2174a00
void c6::religion::ReligiousAI::OnReligiousBeliefAdded() {
    /* XP2 assembly
    0x2174a00: push   rbp
    0x2174a01: push   r15
    0x2174a03: push   r14
    0x2174a05: push   r13
    0x2174a07: push   r12
    0x2174a09: push   rbx
    0x2174a0a: sub    rsp,0x38
    0x2174a0e: mov    r14,rdi
    0x2174a11: mov    rdi,QWORD PTR [r14+0xa0]
    0x2174a18: test   rdi,rdi
    0x2174a1b: je     2174b93
    0x2174a21: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2174a26: test   al,al
    0x2174a28: jne    2174b93
    0x2174a2e: call   1ecc600 <GameCore::Game::Religion::Edit()@plt>
    0x2174a33: mov    QWORD PTR [rsp+0x18],rax
    0x2174a38: mov    rdi,QWORD PTR [r14+0xa0]
    0x2174a3f: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2174a44: mov    rdi,rax
    0x2174a47: call   1fb8ea0 <GameCore::Player::Religion::GetReligionTypeCreated() const@plt>
    0x2174a4c: mov    DWORD PTR [rsp+0x14],eax
    0x2174a50: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2174a55: lea    rdi,[rsp+0x10]
    0x2174a5a: xor    esi,esi
    0x2174a5c: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2174a61: lea    rbx,[r14+0x170]
    0x2174a68: mov    rdi,rbx
    0x2174a6b: call   1f51350 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2174a70: mov    rbp,rax
    0x2174a73: mov    rdi,rbx
    0x2174a76: call   1ed54f0 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x2174a7b: mov    rbx,rax
    0x2174a7e: cmp    rbp,rbx
    0x2174a81: je     2174b93
    0x2174a87: mov    QWORD PTR [rsp+0x20],r14
    0x2174a8c: mov    r13d,0xffffffff
    0x2174a92: mov    DWORD PTR [rsp+0xc],0x0
    0x2174a9a: nop    WORD PTR [rax+rax*1+0x0]
    0x2174aa0: mov    rdi,rbp
    0x2174aa3: call   1e481f0 <GameCore::AI::BeliefAnalysis::GetBeliefClass() const@plt>
    0x2174aa8: mov    r15d,eax
    0x2174aab: cmp    r15d,0x1
    0x2174aaf: sete   r14b
    0x2174ab3: mov    rdi,rbp
    0x2174ab6: call   1e02c80 <GameCore::AI::BeliefAnalysis::IsTaken() const@plt>
    0x2174abb: test   al,al
    0x2174abd: jne    2174b60
    0x2174ac3: mov    rdi,rbp
    0x2174ac6: call   1e481f0 <GameCore::AI::BeliefAnalysis::GetBeliefClass() const@plt>
    0x2174acb: test   eax,eax
    0x2174acd: je     2174b60
    0x2174ad3: lea    r12,[rsp+0x30]
    0x2174ad8: mov    rdi,r12
    0x2174adb: mov    rsi,rbp
    0x2174ade: call   1e72950 <GameCore::AI::BeliefAnalysis::GetBonus() const@plt>
    0x2174ae3: mov    rdi,r12
    0x2174ae6: lea    rsi,[rsp+0x10]
    0x2174aeb: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2174af0: cmp    r13d,0xffffffff
    0x2174af4: je     2174b07
    0x2174af6: test   al,al
    0x2174af8: jne    2174b07
    0x2174afa: test   BYTE PTR [rsp+0xc],0x1
    0x2174aff: jne    2174b60
    0x2174b01: cmp    r15d,0x1
    0x2174b05: jne    2174b60
    0x2174b07: mov    rdi,rbp
    0x2174b0a: call   1e530c0 <GameCore::AI::BeliefAnalysis::GetBelief() const@plt>
    0x2174b0f: mov    rdi,QWORD PTR [rsp+0x18]
    0x2174b14: mov    esi,eax
    0x2174b16: mov    edx,DWORD PTR [rsp+0x14]
    0x2174b1a: call   1fb94f0 <GameCore::Game::Religion::IsNewTypeForReligion(GameCore::BeliefTypes, GameCore::ReligionTypes) const@plt>
    0x2174b1f: test   al,al
    0x2174b21: je     2174b60
    0x2174b23: test   BYTE PTR [rsp+0xc],0x1
    0x2174b28: je     2174b30
    0x2174b2a: cmp    r15d,0x1
    0x2174b2e: jne    2174b60
    0x2174b30: mov    rdi,rbp
    0x2174b33: call   1e530c0 <GameCore::AI::BeliefAnalysis::GetBelief() const@plt>
    0x2174b38: mov    r13d,eax
    0x2174b3b: lea    r15,[rsp+0x28]
    0x2174b40: mov    rdi,r15
    0x2174b43: mov    rsi,rbp
    0x2174b46: call   1e72950 <GameCore::AI::BeliefAnalysis::GetBonus() const@plt>
    0x2174b4b: lea    rdi,[rsp+0x10]
    0x2174b50: mov    rsi,r15
    0x2174b53: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2174b58: mov    eax,r14d
    0x2174b5b: mov    DWORD PTR [rsp+0xc],eax
    0x2174b5f: nop
    0x2174b60: add    rbp,0x30
    0x2174b64: cmp    rbx,rbp
    0x2174b67: jne    2174aa0
    0x2174b6d: cmp    r13d,0xffffffff
    0x2174b71: mov    rax,QWORD PTR [rsp+0x20]
    0x2174b76: je     2174b93
    0x2174b78: mov    rdi,QWORD PTR [rax+0xa0]
    0x2174b7f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2174b84: mov    rdi,QWORD PTR [rsp+0x18]
    0x2174b89: mov    esi,eax
    0x2174b8b: mov    edx,r13d
    0x2174b8e: call   1fb8a78 <GameCore::Game::Religion::AddBelief(GameCore::PlayerTypes, GameCore::BeliefTypes)@plt>
    0x2174b93: add    rsp,0x38
    0x2174b97: pop    rbx
    0x2174b98: pop    r12
    0x2174b9a: pop    r13
    0x2174b9c: pop    r14
    0x2174b9e: pop    r15
    0x2174ba0: pop    rbp
    0x2174ba1: ret
    */
    throw "TODO: reconstruct 0x2174a00";
}
// XP2 pending 0x2174c80
void c6::religion::ReligiousAI::OnReligionFounded(GameCore::PlayerTypes founder, GameCore::ReligionTypes religion) {
    /* XP2 assembly
    0x2174c80: push   rbp
    0x2174c81: push   rbx
    0x2174c82: push   rax
    0x2174c83: mov    ebp,esi
    0x2174c85: mov    rbx,rdi
    0x2174c88: mov    DWORD PTR [rsp+0x4],edx
    0x2174c8c: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2174c93: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2174c98: cmp    eax,ebp
    0x2174c9a: jne    2174cb0
    0x2174c9c: add    rbx,0xd8
    0x2174ca3: lea    rsi,[rsp+0x4]
    0x2174ca8: mov    rdi,rbx
    0x2174cab: call   1f3e3d0 <void CopyAssignment<GameCore::ReligionTypes, FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious> >(FAutoVariable<GameCore::ReligionTypes, GameCore::AI::Religious>&, GameCore::ReligionTypes const&)@plt>
    0x2174cb0: add    rsp,0x8
    0x2174cb4: pop    rbx
    0x2174cb5: pop    rbp
    0x2174cb6: ret
    */
    throw "TODO: reconstruct 0x2174c80";
}
// XP2 pending 0x2174bb0
bool c6::religion::ReligiousAI::ReceiveContract(GameCore::AI::Control::Handle & contract) {
    /* XP2 assembly
    0x2174bb0: push   r14
    0x2174bb2: push   rbx
    0x2174bb3: push   rax
    0x2174bb4: mov    rbx,rsi
    0x2174bb7: mov    r14,rdi
    0x2174bba: mov    rdi,rbx
    0x2174bbd: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2174bc2: mov    rcx,QWORD PTR [rax]
    0x2174bc5: mov    rdi,rax
    0x2174bc8: mov    rsi,r14
    0x2174bcb: call   QWORD PTR [rcx+0x98]
    0x2174bd1: test   al,al
    0x2174bd3: je     2174c1c
    0x2174bd5: lea    rdi,[r14+0x188]
    0x2174bdc: call   1f93fe0 <FAutoVariable<Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >, GameCore::AI::Religious>::edit()@plt>
    0x2174be1: mov    rdi,rax
    0x2174be4: mov    rsi,rbx
    0x2174be7: call   1e06740 <Types::Vector<GameCore::AI::Control::Handle, Types::LinearAlloc::Default<1u, 0u> >::push_back(GameCore::AI::Control::Handle const&)@plt>
    0x2174bec: mov    rdi,rbx
    0x2174bef: call   1f3efe0 <GameCore::AI::Control::Handle::operator->()@plt>
    0x2174bf4: mov    rbx,rax
    0x2174bf7: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2174bfc: mov    rcx,QWORD PTR [rax]
    0x2174bff: mov    esi,0xcbf885ac
    0x2174c04: mov    rdi,rax
    0x2174c07: call   QWORD PTR [rcx+0x48]
    0x2174c0a: mov    rdi,rbx
    0x2174c0d: mov    rsi,rax
    0x2174c10: mov    rdx,r14
    0x2174c13: call   1f23140 <void GameCore::AI::Control::Contract::LogContract<GameCore::AI::Religious>(GameCore::Interfaces::ILogFile1*, GameCore::AI::Religious const&) const@plt>
    0x2174c18: mov    al,0x1
    0x2174c1a: jmp    2174c1e
    0x2174c1c: xor    eax,eax
    0x2174c1e: add    rsp,0x8
    0x2174c22: pop    rbx
    0x2174c23: pop    r14
    0x2174c25: ret
    */
    throw "TODO: reconstruct 0x2174bb0";
}
// XP2 pending 0x2174c30
bool c6::religion::ReligiousAI::ClaimedHeroes(GameCore::UnitTypes unit) {
    /* XP2 assembly
    0x2174c30: push   rbp
    0x2174c31: push   r14
    0x2174c33: push   rbx
    0x2174c34: mov    ebp,esi
    0x2174c36: mov    r14,rdi
    0x2174c39: call   1eb1b40 <GameCore::Game::HeroesManager::Get()@plt>
    0x2174c3e: mov    rbx,rax
    0x2174c41: mov    edi,ebp
    0x2174c43: call   1e253f0 <GameCore::Game::HeroesManager::GetUnitHeroClassType(GameCore::UnitTypes)@plt>
    0x2174c48: cmp    eax,0xffffffff
    0x2174c4b: je     2174c6d
    0x2174c4d: mov    rdi,rbx
    0x2174c50: mov    esi,eax
    0x2174c52: call   1e50fc0 <GameCore::Game::HeroesManager::GetHeroClaimPlayer(GameCore::HeroClassTypes) const@plt>
    0x2174c57: mov    ebx,eax
    0x2174c59: mov    rdi,QWORD PTR [r14+0xa0]
    0x2174c60: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2174c65: mov    ecx,eax
    0x2174c67: mov    al,0x1
    0x2174c69: cmp    ebx,ecx
    0x2174c6b: je     2174c6f
    0x2174c6d: xor    eax,eax
    0x2174c6f: pop    rbx
    0x2174c70: pop    r14
    0x2174c72: pop    rbp
    0x2174c73: ret
    */
    throw "TODO: reconstruct 0x2174c30";
}
// XP2 pending 0x21760c0
void c6::religion::ReligiousAI::LogBeliefAnalyzers() {
    /* XP2 assembly
    0x21760c0: push   rbp
    0x21760c1: push   r15
    0x21760c3: push   r14
    0x21760c5: push   r13
    0x21760c7: push   r12
    0x21760c9: push   rbx
    0x21760ca: sub    rsp,0x18
    0x21760ce: mov    r12,rdi
    0x21760d1: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x21760d6: mov    rdi,rax
    0x21760d9: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x21760de: mov    DWORD PTR [rsp+0xc],eax
    0x21760e2: mov    rdi,QWORD PTR [r12+0xa0]
    0x21760ea: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x21760ef: mov    DWORD PTR [rsp+0x8],eax
    0x21760f3: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x21760f8: mov    rcx,QWORD PTR [rax]
    0x21760fb: mov    esi,0x239efebd
    0x2176100: mov    rdi,rax
    0x2176103: call   QWORD PTR [rcx+0x48]
    0x2176106: mov    r15,rax
    0x2176109: test   r15,r15
    0x217610c: je     21761ab
    0x2176112: add    r12,0x170
    0x2176119: mov    rdi,r12
    0x217611c: call   1f51350 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::begin() const@plt>
    0x2176121: mov    rbp,rax
    0x2176124: mov    rdi,r12
    0x2176127: call   1ed54f0 <Types::Vector<GameCore::AI::BeliefAnalysis, Types::LinearAlloc::Default<1u, 0u> >::end() const@plt>
    0x217612c: mov    r12,rax
    0x217612f: cmp    rbp,r12
    0x2176132: je     21761ab
    0x2176134: lea    r13,[rsp+0x10]
    0x2176139: nop    DWORD PTR [rax+0x0]
    0x2176140: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2176145: mov    r14,rax
    0x2176148: mov    rdi,rbp
    0x217614b: call   1e530c0 <GameCore::AI::BeliefAnalysis::GetBelief() const@plt>
    0x2176150: mov    rdi,r14
    0x2176153: mov    esi,eax
    0x2176155: call   1e1f5e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::At(unsigned int) const@plt>
    0x217615a: test   rax,rax
    0x217615d: je     21761a2
    0x217615f: mov    rcx,QWORD PTR [r15]
    0x2176162: mov    r14,QWORD PTR [rcx+0x10]
    0x2176166: mov    rdi,rax
    0x2176169: call   1ea0e60 <GameCore::Definition::Belief::GetBeliefType() const@plt>
    0x217616e: mov    rbx,rax
    0x2176171: mov    rdi,r13
    0x2176174: mov    rsi,rbp
    0x2176177: call   1e72950 <GameCore::AI::BeliefAnalysis::GetBonus() const@plt>
    0x217617c: mov    rdi,r13
    0x217617f: call   1f44d60 <FixedPointT<8u>::AsFloat() const@plt>
    0x2176184: cvtss2sd xmm0,xmm0
    0x2176188: mov    al,0x1
    0x217618a: mov    rdi,r15
    0x217618d: lea    rsi,[rip+0xcb5366]        # 2e2b4fa <typeinfo name for GameCore::AI::InfluenceMap::UpdateInfluenceMap()::$_2+0x33a>
    0x2176194: mov    edx,DWORD PTR [rsp+0xc]
    0x2176198: mov    ecx,DWORD PTR [rsp+0x8]
    0x217619c: mov    r8,rbx
    0x217619f: call   r14
    0x21761a2: add    rbp,0x30
    0x21761a6: cmp    r12,rbp
    0x21761a9: jne    2176140
    0x21761ab: add    rsp,0x18
    0x21761af: pop    rbx
    0x21761b0: pop    r12
    0x21761b2: pop    r13
    0x21761b4: pop    r14
    0x21761b6: pop    r15
    0x21761b8: pop    rbp
    0x21761b9: ret
    */
    throw "TODO: reconstruct 0x21760c0";
}
// XP2 pending 0x2175d90
void c6::religion::ReligiousAI::PurchaseGreatPeople() {
    /* XP2 assembly
    0x2175d90: push   rbp
    0x2175d91: push   r15
    0x2175d93: push   r14
    0x2175d95: push   r13
    0x2175d97: push   r12
    0x2175d99: push   rbx
    0x2175d9a: sub    rsp,0x138
    0x2175da1: mov    rbx,rdi
    0x2175da4: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2175dab: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2175db0: test   al,al
    0x2175db2: jne    2176055
    0x2175db8: call   1f8abd0 <GameCore::Definitions::GetGreatPersonClassDefinitions()@plt>
    0x2175dbd: mov    rbp,rax
    0x2175dc0: call   1ee6b80 <GameCore::Game::GreatPeople::Get()@plt>
    0x2175dc5: mov    r13,rax
    0x2175dc8: mov    rdi,rsp
    0x2175dcb: mov    esi,0xffffffff
    0x2175dd0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2175dd5: mov    QWORD PTR [rsp+0x8],rbx
    0x2175dda: mov    rdi,QWORD PTR [rbx+0xa0]
    0x2175de1: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2175de6: lea    rdi,[rsp+0x10]
    0x2175deb: mov    rsi,rax
    0x2175dee: call   1fb9728 <GameCore::Player::Religion::GetFaithBalance() const@plt>
    0x2175df3: lea    rdi,[rsp+0x18]
    0x2175df8: call   1f9a5f0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::Vector()@plt>
    0x2175dfd: mov    rdi,rbp
    0x2175e00: call   1e21bd0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::begin() const@plt>
    0x2175e05: mov    rbx,rax
    0x2175e08: mov    rdi,rbp
    0x2175e0b: call   1e37620 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatPersonClass>::end() const@plt>
    0x2175e10: mov    r12,rax
    0x2175e13: cmp    rbx,r12
    0x2175e16: je     217604b
    0x2175e1c: mov    DWORD PTR [rsp+0x4],0xffffffff
    0x2175e24: lea    r15,[rsp+0x30]
    0x2175e29: mov    rbp,QWORD PTR [rsp+0x8]
    0x2175e2e: xchg   ax,ax
    0x2175e30: mov    rdi,QWORD PTR [rbx]
    0x2175e33: call   1e0b030 <GameCore::Definition::GreatPersonClass::GetCollectionIndex() const@plt>
    0x2175e38: mov    rdi,r13
    0x2175e3b: mov    esi,eax
    0x2175e3d: call   1ed34d0 <GameCore::Game::GreatPeople::GetAvailablePersonByClass(GameCore::GreatPersonClassTypes) const@plt>
    0x2175e42: mov    r14d,eax
    0x2175e45: cmp    r14d,0xffffffff
    0x2175e49: je     2175f50
    0x2175e4f: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2175e56: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2175e5b: mov    rcx,QWORD PTR [rip+0x1999c16]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x2175e62: mov    ecx,DWORD PTR [rcx]
    0x2175e64: mov    rdi,r13
    0x2175e67: mov    esi,eax
    0x2175e69: mov    edx,r14d
    0x2175e6c: call   1fb96a8 <GameCore::Game::GreatPeople::CanPatronizePerson(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const@plt>
    0x2175e71: test   al,al
    0x2175e73: je     2175f50
    0x2175e79: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2175e80: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2175e85: mov    rcx,QWORD PTR [rip+0x1999bec]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x2175e8c: mov    ecx,DWORD PTR [rcx]
    0x2175e8e: mov    rdi,r13
    0x2175e91: mov    esi,eax
    0x2175e93: mov    edx,r14d
    0x2175e96: call   1fb8ac0 <GameCore::Game::GreatPeople::GetPatronizeCost(GameCore::PlayerTypes, GameCore::GreatPersonIndividualTypes, GameCore::YieldTypes) const@plt>
    0x2175e9b: lea    rdi,[rsp+0xc8]
    0x2175ea3: mov    esi,eax
    0x2175ea5: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2175eaa: xor    esi,esi
    0x2175eac: mov    rbp,r15
    0x2175eaf: mov    rdi,rbp
    0x2175eb2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2175eb7: mov    rdi,rsp
    0x2175eba: mov    rsi,rbp
    0x2175ebd: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2175ec2: test   al,al
    0x2175ec4: jne    2175eda
    0x2175ec6: lea    rdi,[rsp+0xc8]
    0x2175ece: mov    rsi,rsp
    0x2175ed1: call   1e83b40 <FixedPointT<8u>::operator<(FixedPointT<8u> const&) const@plt>
    0x2175ed6: test   al,al
    0x2175ed8: je     2175f3f
    0x2175eda: lea    rdi,[rsp+0x10]
    0x2175edf: lea    rsi,[rsp+0xc8]
    0x2175ee7: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x2175eec: test   al,al
    0x2175eee: mov    rbp,QWORD PTR [rsp+0x8]
    0x2175ef3: je     2175f50
    0x2175ef5: lea    rdi,[rsp+0x18]
    0x2175efa: call   1f19490 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::clear()@plt>
    0x2175eff: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2175f06: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2175f0b: mov    edi,r14d
    0x2175f0e: mov    esi,eax
    0x2175f10: lea    rdx,[rsp+0x18]
    0x2175f15: call   1e5a7f0 <GameCore::Unit::GreatPerson::GetActivationPlots(GameCore::GreatPersonIndividualTypes, GameCore::PlayerTypes, Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >&)@plt>
    0x2175f1a: lea    rdi,[rsp+0x18]
    0x2175f1f: call   1f581d0 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::size() const@plt>
    0x2175f24: test   eax,eax
    0x2175f26: je     2175f50
    0x2175f28: mov    rdi,rsp
    0x2175f2b: lea    rsi,[rsp+0xc8]
    0x2175f33: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x2175f38: mov    DWORD PTR [rsp+0x4],r14d
    0x2175f3d: jmp    2175f50
    0x2175f3f: mov    rbp,QWORD PTR [rsp+0x8]
    0x2175f44: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2175f50: add    rbx,0x8
    0x2175f54: cmp    r12,rbx
    0x2175f57: jne    2175e30
    0x2175f5d: mov    ebx,DWORD PTR [rsp+0x4]
    0x2175f61: cmp    ebx,0xffffffff
    0x2175f64: je     217604b
    0x2175f6a: lea    rdi,[rsp+0x30]
    0x2175f6f: call   1fa2790 <GameCore::Player::Operations::Request::Request()@plt>
    0x2175f74: lea    rdi,[rsp+0x80]
    0x2175f7c: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x2175f81: mov    rbp,QWORD PTR [rsp+0x8]
    0x2175f86: lea    rdi,[rsp+0x80]
    0x2175f8e: mov    esi,0x385fc342
    0x2175f93: mov    edx,ebx
    0x2175f95: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x2175f9a: mov    rax,QWORD PTR [rip+0x1999ad7]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x2175fa1: mov    edx,DWORD PTR [rax]
    0x2175fa3: lea    rdi,[rsp+0x80]
    0x2175fab: mov    esi,0x2b8aba02
    0x2175fb0: call   1ed1320 <Data::TypedVariantVectorMap::SetVariant(unsigned int, int)@plt>
    0x2175fb5: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2175fbc: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2175fc1: lea    rdx,[rsp+0x80]
    0x2175fc9: lea    rcx,[rsp+0x30]
    0x2175fce: mov    esi,0xebdeb9f6
    0x2175fd3: mov    edi,eax
    0x2175fd5: call   1f8f820 <GameCore::Player::Operations::Manager::MakeRequest(GameCore::PlayerTypes, GameCore::Player::Operations::Types::TypeHash, Data::TypedVariantVectorMap const&, GameCore::Player::Operations::Request*)@plt>
    0x2175fda: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2175fe1: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2175fe6: lea    rsi,[rsp+0x30]
    0x2175feb: xor    edx,edx
    0x2175fed: xor    ecx,ecx
    0x2175fef: mov    edi,eax
    0x2175ff1: call   1ed2590 <GameCore::Player::Operations::Manager::CanStart(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&, bool, Data::TypedVariantMap*)@plt>
    0x2175ff6: test   al,al
    0x2175ff8: je     2176034
    0x2175ffa: mov    rdi,QWORD PTR [rbp+0xa0]
    0x2176001: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2176006: lea    rdi,[rsp+0xc8]
    0x217600e: lea    rdx,[rsp+0x30]
    0x2176013: mov    esi,eax
    0x2176015: call   1eb60f0 <GameCore::Messages::PlayerOperation::PlayerOperation(GameCore::PlayerTypes, GameCore::Player::Operations::Request const&)@plt>
    0x217601a: lea    rdi,[rsp+0xc8]
    0x2176022: call   1e56fe0 <GameCore::Messages::PlayerOperation::Execute() const@plt>
    0x2176027: lea    rdi,[rsp+0xc8]
    0x217602f: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x2176034: lea    rdi,[rsp+0x80]
    0x217603c: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2176041: lea    rdi,[rsp+0x30]
    0x2176046: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x217604b: lea    rdi,[rsp+0x18]
    0x2176050: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x2176055: add    rsp,0x138
    0x217605c: pop    rbx
    0x217605d: pop    r12
    0x217605f: pop    r13
    0x2176061: pop    r14
    0x2176063: pop    r15
    0x2176065: pop    rbp
    0x2176066: ret
    0x2176067: mov    rbx,rax
    0x217606a: lea    rdi,[rsp+0xc8]
    0x2176072: call   1ef1460 <GameCore::Messages::PlayerOperation::~PlayerOperation()@plt>
    0x2176077: jmp    2176085
    0x2176079: jmp    2176082
    0x217607b: mov    rbx,rax
    0x217607e: jmp    2176092
    0x2176080: jmp    21760a2
    0x2176082: mov    rbx,rax
    0x2176085: lea    rdi,[rsp+0x80]
    0x217608d: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2176092: lea    rdi,[rsp+0x30]
    0x2176097: call   1f561a0 <GameCore::Player::Operations::Request::~Request()@plt>
    0x217609c: jmp    21760a5
    0x217609e: jmp    21760a2
    0x21760a0: jmp    21760a2
    0x21760a2: mov    rbx,rax
    0x21760a5: lea    rdi,[rsp+0x18]
    0x21760aa: call   1fb87b8 <Types::Vector<unsigned int, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x21760af: mov    rdi,rbx
    0x21760b2: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2175d90";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::City::Religion
// XP2 pending 0x28af250
GameCore::City::Religion & c6::religion::CityReligion::operator=(const GameCore::City::Religion &) {
    /* XP2 assembly
    0x28af250: push   r14
    0x28af252: push   rbx
    0x28af253: push   rax
    0x28af254: mov    r14,rsi
    0x28af257: mov    rbx,rdi
    0x28af25a: call   1fb69a0 <GameCore::ParentPtr<GameCore::City::Instance>::operator=(GameCore::ParentPtr<GameCore::City::Instance> const&)@plt>
    0x28af25f: mov    eax,DWORD PTR [r14+0x8]
    0x28af263: mov    DWORD PTR [rbx+0x8],eax
    0x28af266: lea    rdi,[rbx+0x10]
    0x28af26a: lea    rsi,[r14+0x10]
    0x28af26e: call   1fb38c0 <Types::Vector<GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> >::operator=(Types::Vector<GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> > const&)@plt>
    0x28af273: movups xmm0,XMMWORD PTR [r14+0xc8]
    0x28af27b: movups xmm1,XMMWORD PTR [r14+0xd8]
    0x28af283: movups XMMWORD PTR [rbx+0xc8],xmm0
    0x28af28a: movups XMMWORD PTR [rbx+0xd8],xmm1
    0x28af291: mov    rax,rbx
    0x28af294: add    rsp,0x8
    0x28af298: pop    rbx
    0x28af299: pop    r14
    0x28af29b: ret
    */
    throw "TODO: reconstruct 0x28af250";
}
// XP2 pending 0x28c2c50
c6::religion::CityReligion::~CityReligion() {
    /* XP2 assembly
    0x28c2c50: push   rbx
    0x28c2c51: mov    rbx,rdi
    0x28c2c54: lea    rdi,[rbx+0x10]
    0x28c2c58: call   1f87bc0 <Types::Vector<GameCore::City::ReligionInCity, Types::LinearAlloc::DefaultInline<GameCore::City::ReligionInCity, 7u, 51u, 0u> >::~Vector()@plt>
    0x28c2c5d: mov    rdi,rbx
    0x28c2c60: pop    rbx
    0x28c2c61: jmp    1f07330 <GameCore::ParentPtr<GameCore::City::Instance>::~ParentPtr()@plt>
    */
    throw "TODO: reconstruct 0x28c2c50";
}
// XP2 pending 0x28c2d40
void c6::religion::CityReligion::DoFoundCity() {
    /* XP2 assembly
    0x28c2d40: ret
    */
    throw "TODO: reconstruct 0x28c2d40";
}
// XP2 pending 0x271fac0
GameCore::ReligionTypes c6::religion::CityReligion::GetNextReligion() const {
    /* XP2 assembly
    0x271fac0: mov    eax,DWORD PTR [rdi+0xcc]
    0x271fac6: ret
    */
    throw "TODO: reconstruct 0x271fac0";
}
// XP2 pending 0x271fad0
int c6::religion::CityReligion::GetTurnsToNextReligion() const {
    /* XP2 assembly
    0x271fad0: mov    eax,DWORD PTR [rdi+0xd0]
    0x271fad6: ret
    */
    throw "TODO: reconstruct 0x271fad0";
}
// XP2 pending 0x28c3ef0
GameCore::FixedPoint c6::religion::CityReligion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes eReligion, const GameCore::Player::ComponentID & kSourceCityID) const {
    /* XP2 assembly
    0x28c3ef0: push   rbp
    0x28c3ef1: push   r15
    0x28c3ef3: push   r14
    0x28c3ef5: push   r13
    0x28c3ef7: push   r12
    0x28c3ef9: push   rbx
    0x28c3efa: sub    rsp,0x28
    0x28c3efe: mov    rbp,rcx
    0x28c3f01: mov    r12d,edx
    0x28c3f04: mov    r15,rsi
    0x28c3f07: mov    r14,rdi
    0x28c3f0a: mov    rdi,rbp
    0x28c3f0d: call   1f37400 <GameCore::Player::ComponentID::GetOwner() const@plt>
    0x28c3f12: mov    ebx,eax
    0x28c3f14: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x28c3f19: mov    rdi,rax
    0x28c3f1c: mov    esi,ebx
    0x28c3f1e: call   1e97ac0 <GameCore::Player::Manager::GetPlayer(GameCore::PlayerTypes)@plt>
    0x28c3f23: mov    rbx,rax
    0x28c3f26: mov    rdi,rbp
    0x28c3f29: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x28c3f2e: mov    r13,rax
    0x28c3f31: mov    rdi,r15
    0x28c3f34: call   1f233c0 <GameCore::City::Religion::GetCity() const@plt>
    0x28c3f39: lea    rbp,[rsp+0x20]
    0x28c3f3e: mov    rdi,rbp
    0x28c3f41: mov    rsi,rax
    0x28c3f44: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x28c3f49: mov    rdi,rbp
    0x28c3f4c: call   1f11e70 <GameCore::City::CManager::GetCity(GameCore::Player::ComponentID const&)@plt>
    0x28c3f51: mov    rbp,rax
    0x28c3f54: mov    rdi,rbx
    0x28c3f57: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x28c3f5c: lea    r15,[rsp+0x18]
    0x28c3f61: mov    rdi,r15
    0x28c3f64: mov    rsi,rax
    0x28c3f67: mov    edx,r12d
    0x28c3f6a: mov    rcx,r13
    0x28c3f6d: mov    r8,rbp
    0x28c3f70: call   1e59390 <GameCore::Player::Religion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes, GameCore::City::Instance const*, GameCore::City::Instance const*) const@plt>
    0x28c3f75: lea    r12,[rsp+0x10]
    0x28c3f7a: mov    esi,0x1
    0x28c3f7f: mov    rdi,r12
    0x28c3f82: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28c3f87: mov    rdi,rbx
    0x28c3f8a: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x28c3f8f: mov    rbx,rax
    0x28c3f92: mov    rdi,rbp
    0x28c3f95: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x28c3f9a: lea    rbp,[rsp+0x8]
    0x28c3f9f: mov    rdi,rbp
    0x28c3fa2: mov    rsi,rbx
    0x28c3fa5: mov    rdx,rax
    0x28c3fa8: call   1f642f0 <GameCore::Player::Diplomacy::GetReligiousPressureIncreaseFromAlliances(GameCore::City::Religion const&) const@plt>
    0x28c3fad: lea    rbx,[rsp+0x20]
    0x28c3fb2: mov    rdi,rbx
    0x28c3fb5: mov    rsi,r12
    0x28c3fb8: mov    rdx,rbp
    0x28c3fbb: call   1e08610 <FixedPointT<8u>::operator+(FixedPointT<8u> const&) const@plt>
    0x28c3fc0: mov    rdi,r14
    0x28c3fc3: mov    rsi,r15
    0x28c3fc6: mov    rdx,rbx
    0x28c3fc9: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x28c3fce: mov    rax,r14
    0x28c3fd1: add    rsp,0x28
    0x28c3fd5: pop    rbx
    0x28c3fd6: pop    r12
    0x28c3fd8: pop    r13
    0x28c3fda: pop    r14
    0x28c3fdc: pop    r15
    0x28c3fde: pop    rbp
    0x28c3fdf: ret
    */
    throw "TODO: reconstruct 0x28c3ef0";
}
// XP2 pending 0x28c3fe0
void c6::religion::CityReligion::GetReligiousPressureBreakdown(GameCore::City::CityReligiousPressureList & vBreakdown) const {
    /* XP2 assembly
    0x28c3fe0: push   rbp
    0x28c3fe1: push   r15
    0x28c3fe3: push   r14
    0x28c3fe5: push   r13
    0x28c3fe7: push   r12
    0x28c3fe9: push   rbx
    0x28c3fea: sub    rsp,0x58
    0x28c3fee: mov    rbx,rdi
    0x28c3ff1: mov    QWORD PTR [rsp+0x20],rsi
    0x28c3ff6: mov    rdi,rsi
    0x28c3ff9: call   1f98c90 <eastl::vector<GameCore::City::CityReligiousPressure, eastl::allocator>::clear()@plt>
    0x28c3ffe: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x28c4003: mov    QWORD PTR [rsp+0x8],rbx
    0x28c4008: mov    rdi,rbx
    0x28c400b: call   1f233c0 <GameCore::City::Religion::GetCity() const@plt>
    0x28c4010: mov    rdi,rax
    0x28c4013: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x28c4018: lea    rdi,[rsp+0x50]
    0x28c401d: mov    rsi,rax
    0x28c4020: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x28c4025: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x28c402a: mov    rdi,rax
    0x28c402d: call   1ead430 <GameCore::Player::Manager::GetWasEverAlive() const@plt>
    0x28c4032: mov    r14,rax
    0x28c4035: mov    rdi,r14
    0x28c4038: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x28c403d: mov    rbp,rax
    0x28c4040: mov    rdi,r14
    0x28c4043: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x28c4048: mov    QWORD PTR [rsp+0x10],rax
    0x28c404d: cmp    rbp,rax
    0x28c4050: je     28c41e4
    0x28c4056: lea    r12,[rsp+0x40]
    0x28c405b: lea    r13,[rsp+0x28]
    0x28c4060: mov    QWORD PTR [rsp+0x18],rbp
    0x28c4065: mov    r15,QWORD PTR [rbp+0x0]
    0x28c4069: mov    rdi,r15
    0x28c406c: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x28c4071: mov    rdi,rax
    0x28c4074: call   1f08c80 <GameCore::Player::Cities::Begin() const@plt>
    0x28c4079: mov    QWORD PTR [rsp+0x40],rax
    0x28c407e: jmp    28c4088
    0x28c4080: mov    rdi,r12
    0x28c4083: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x28c4088: mov    rdi,r15
    0x28c408b: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x28c4090: mov    rdi,rax
    0x28c4093: call   1e216b0 <GameCore::Player::Cities::End() const@plt>
    0x28c4098: mov    QWORD PTR [rsp+0x28],rax
    0x28c409d: mov    rdi,r12
    0x28c40a0: mov    rsi,r13
    0x28c40a3: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x28c40a8: test   al,al
    0x28c40aa: je     28c41d0
    0x28c40b0: mov    rdi,r12
    0x28c40b3: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x28c40b8: mov    rdi,rax
    0x28c40bb: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x28c40c0: mov    r14,rax
    0x28c40c3: mov    rdi,QWORD PTR [rsp+0x8]
    0x28c40c8: call   1e89170 <GameCore::ParentPtr<GameCore::City::Instance>::operator->() const@plt>
    0x28c40cd: mov    rdi,rax
    0x28c40d0: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x28c40d5: mov    rdi,r14
    0x28c40d8: mov    rsi,rax
    0x28c40db: call   1fac980 <GameCore::TPlotCoord2<int>::operator!=(GameCore::TPlotCoord2<int> const&) const@plt>
    0x28c40e0: test   al,al
    0x28c40e2: je     28c4080
    0x28c40e4: mov    rdi,r12
    0x28c40e7: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x28c40ec: mov    rdi,rax
    0x28c40ef: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x28c40f4: mov    rdi,rax
    0x28c40f7: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x28c40fc: mov    ebp,eax
    0x28c40fe: mov    rdi,r12
    0x28c4101: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x28c4106: mov    rdi,r13
    0x28c4109: mov    rsi,rax
    0x28c410c: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x28c4111: mov    rbx,rsp
    0x28c4114: mov    rdi,rbx
    0x28c4117: mov    rsi,QWORD PTR [rsp+0x8]
    0x28c411c: mov    edx,ebp
    0x28c411e: mov    rcx,r13
    0x28c4121: call   1e28830 <GameCore::City::Religion::GetAdjacentCityReligiousPressure(GameCore::ReligionTypes, GameCore::Player::ComponentID const&) const@plt>
    0x28c4126: xor    esi,esi
    0x28c4128: mov    rdi,r13
    0x28c412b: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x28c4130: mov    rdi,rbx
    0x28c4133: mov    rsi,r13
    0x28c4136: call   1f2e9f0 <FixedPointT<8u>::operator!=(FixedPointT<8u> const&) const@plt>
    0x28c413b: test   al,al
    0x28c413d: je     28c4080
    0x28c4143: mov    rdi,r13
    0x28c4146: call   1e63f50 <GameCore::City::CityReligiousPressure::CityReligiousPressure()@plt>
    0x28c414b: mov    rdi,r12
    0x28c414e: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x28c4153: lea    rbx,[rsp+0x48]
    0x28c4158: mov    rdi,rbx
    0x28c415b: mov    rsi,rax
    0x28c415e: call   1fb23b0 <GameCore::City::IInstance::GetComponentID() const@plt>
    0x28c4163: mov    rdi,r13
    0x28c4166: mov    rsi,rbx
    0x28c4169: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x28c416e: mov    rdi,r12
    0x28c4171: call   1e402a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator->() const@plt>
    0x28c4176: mov    rdi,rax
    0x28c4179: call   1f105c0 <GameCore::City::Instance::GetReligion() const@plt>
    0x28c417e: mov    rdi,rax
    0x28c4181: call   1fb8f20 <GameCore::City::Religion::GetMajorityReligion() const@plt>
    0x28c4186: mov    DWORD PTR [rsp+0x30],eax
    0x28c418a: lea    rdi,[rsp+0x34]
    0x28c418f: mov    rsi,rsp
    0x28c4192: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28c4197: xorps  xmm0,xmm0
    0x28c419a: mov    rdi,rbx
    0x28c419d: call   1f2cc60 <FixedPointT<8u>::FixedPointT(float)@plt>
    0x28c41a2: lea    rdi,[rsp+0x38]
    0x28c41a7: mov    rsi,rbx
    0x28c41aa: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x28c41af: mov    rdi,QWORD PTR [rsp+0x20]
    0x28c41b4: mov    rsi,r13
    0x28c41b7: call   1eeeb20 <eastl::vector<GameCore::City::CityReligiousPressure, eastl::allocator>::push_back(GameCore::City::CityReligiousPressure const&)@plt>
    0x28c41bc: jmp    28c4080
    0x28c41c1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x28c41d0: mov    rbp,QWORD PTR [rsp+0x18]
    0x28c41d5: add    rbp,0x8
    0x28c41d9: cmp    rbp,QWORD PTR [rsp+0x10]
    0x28c41de: jne    28c4060
    0x28c41e4: add    rsp,0x58
    0x28c41e8: pop    rbx
    0x28c41e9: pop    r12
    0x28c41eb: pop    r13
    0x28c41ed: pop    r14
    0x28c41ef: pop    r15
    0x28c41f1: pop    rbp
    0x28c41f2: ret
    */
    throw "TODO: reconstruct 0x28c3fe0";
}
// XP2 pending 0x28c4dc0
AutoVariableString c6::religion::CityReligion::toString() const {
    /* XP2 assembly
    0x28c4dc0: push   r14
    0x28c4dc2: push   rbx
    0x28c4dc3: push   rax
    0x28c4dc4: mov    r14,rsi
    0x28c4dc7: mov    rbx,rdi
    0x28c4dca: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x28c4dcf: mov    esi,0x20
    0x28c4dd4: mov    rdi,rbx
    0x28c4dd7: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x28c4ddc: mov    edx,DWORD PTR [r14+0x8]
    0x28c4de0: lea    rsi,[rip+0x65fbc5]        # 2f249ac <Serialization::CurrentVersion+0x18>
    0x28c4de7: xor    eax,eax
    0x28c4de9: mov    rdi,rbx
    0x28c4dec: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x28c4df1: mov    rax,rbx
    0x28c4df4: add    rsp,0x8
    0x28c4df8: pop    rbx
    0x28c4df9: pop    r14
    0x28c4dfb: ret
    0x28c4dfc: mov    r14,rax
    0x28c4dff: mov    rdi,rbx
    0x28c4e02: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x28c4e07: mov    rdi,r14
    0x28c4e0a: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x28c4dc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::Religion
// XP2 pending 0x2a15cf0
GameCore::Game::Religion * c6::religion::GameReligion::CreateComponent() {
    /* XP2 assembly
    0x2a15cf0: push   rbp
    0x2a15cf1: push   r14
    0x2a15cf3: push   rbx
    0x2a15cf4: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2a15cf9: mov    ebp,eax
    0x2a15cfb: lea    rdx,[rip+0x53d0c2]        # 2f52dc4 <typeinfo name for GameCore::Game::Religion+0x114>
    0x2a15d02: mov    edi,0x110
    0x2a15d07: mov    ecx,0xfc
    0x2a15d0c: mov    r8d,0x33
    0x2a15d12: xor    r9d,r9d
    0x2a15d15: mov    esi,ebp
    0x2a15d17: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2a15d1c: mov    rbx,rax
    0x2a15d1f: mov    rdi,rbx
    0x2a15d22: call   1e02170 <GameCore::Game::Religion::Religion()@plt>
    0x2a15d27: mov    rax,rbx
    0x2a15d2a: pop    rbx
    0x2a15d2b: pop    r14
    0x2a15d2d: pop    rbp
    0x2a15d2e: ret
    0x2a15d2f: mov    r14,rax
    0x2a15d32: lea    rdx,[rip+0x53d08b]        # 2f52dc4 <typeinfo name for GameCore::Game::Religion+0x114>
    0x2a15d39: mov    ecx,0xfc
    0x2a15d3e: mov    r8d,0x33
    0x2a15d44: xor    r9d,r9d
    0x2a15d47: mov    rdi,rbx
    0x2a15d4a: mov    esi,ebp
    0x2a15d4c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2a15d51: mov    rdi,r14
    0x2a15d54: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a15cf0";
}
// XP2 pending 0x2a15f30
c6::religion::GameReligion::~GameReligion() {
    /* XP2 assembly
    0x2a15f30: push   rbx
    0x2a15f31: mov    rbx,rdi
    0x2a15f34: mov    rax,QWORD PTR [rip+0x10f366d]        # 3b095a8 <vtable for GameCore::Game::Religion+0x35ee8>
    0x2a15f3b: add    rax,0x10
    0x2a15f3f: mov    QWORD PTR [rbx],rax
    0x2a15f42: lea    rdi,[rbx+0xf8]
    0x2a15f49: call   1f9cea0 <FAutoVariable<int, GameCore::Game::Religion>::~FAutoVariable()@plt>
    0x2a15f4e: lea    rdi,[rbx+0xe0]
    0x2a15f55: call   1f9cea0 <FAutoVariable<int, GameCore::Game::Religion>::~FAutoVariable()@plt>
    0x2a15f5a: lea    rdi,[rbx+0xb0]
    0x2a15f61: call   1e44f40 <FAutoVariable<eastl::vector<GameCore::Game::ReligionData, eastl::allocator>, GameCore::Game::Religion>::~FAutoVariable()@plt>
    0x2a15f66: lea    rdi,[rbx+0x18]
    0x2a15f6a: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2a15f6f: mov    rdi,rbx
    0x2a15f72: pop    rbx
    0x2a15f73: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    throw "TODO: reconstruct 0x2a15f30";
}
// XP2 pending 0x2a15f80
c6::religion::GameReligion::~GameReligion() {
    /* XP2 assembly
    0x2a15f80: push   rbx
    0x2a15f81: mov    rbx,rdi
    0x2a15f84: call   1f58c10 <GameCore::Game::Religion::~Religion()@plt>
    0x2a15f89: mov    rdi,rbx
    0x2a15f8c: pop    rbx
    0x2a15f8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2a15f80";
}
// XP2 pending 0x2a16e70
bool c6::religion::GameReligion::HasBeenFounded(GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2a16e70: push   rbp
    0x2a16e71: push   r14
    0x2a16e73: push   rbx
    0x2a16e74: mov    r14d,esi
    0x2a16e77: mov    rbx,rdi
    0x2a16e7a: add    rbx,0xc0
    0x2a16e81: mov    rdi,rbx
    0x2a16e84: call   1f267e0 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::begin() const@plt>
    0x2a16e89: mov    rbp,rax
    0x2a16e8c: mov    rdi,rbx
    0x2a16e8f: call   1ebba80 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::end() const@plt>
    0x2a16e94: cmp    rbp,rax
    0x2a16e97: je     2a16eba
    0x2a16e99: nop    DWORD PTR [rax+0x0]
    0x2a16ea0: cmp    DWORD PTR [rbp+0x0],r14d
    0x2a16ea4: je     2a16ebe
    0x2a16ea6: add    rbp,0x90
    0x2a16ead: mov    rdi,rbx
    0x2a16eb0: call   1ebba80 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::end() const@plt>
    0x2a16eb5: cmp    rbp,rax
    0x2a16eb8: jne    2a16ea0
    0x2a16eba: xor    eax,eax
    0x2a16ebc: jmp    2a16ec0
    0x2a16ebe: mov    al,0x1
    0x2a16ec0: pop    rbx
    0x2a16ec1: pop    r14
    0x2a16ec3: pop    rbp
    0x2a16ec4: ret
    */
    throw "TODO: reconstruct 0x2a16e70";
}
// XP2 pending 0x2a170a0
bool c6::religion::GameReligion::IsTooManyForReligion(GameCore::BeliefTypes eBelief, GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2a170a0: push   rbp
    0x2a170a1: push   r15
    0x2a170a3: push   r14
    0x2a170a5: push   rbx
    0x2a170a6: push   rax
    0x2a170a7: mov    r15d,edx
    0x2a170aa: mov    ebp,esi
    0x2a170ac: mov    rbx,rdi
    0x2a170af: call   1ee9740 <GameCore::Definitions::GetBeliefClassDefinitions()@plt>
    0x2a170b4: mov    r14,rax
    0x2a170b7: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2a170bc: mov    rdi,rax
    0x2a170bf: mov    esi,ebp
    0x2a170c1: call   1e1f5e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::At(unsigned int) const@plt>
    0x2a170c6: mov    rbp,rax
    0x2a170c9: test   rbp,rbp
    0x2a170cc: je     2a1710e
    0x2a170ce: mov    rdi,rbp
    0x2a170d1: call   1f5fb40 <GameCore::Definition::Belief::GetBeliefClassTypeHash() const@plt>
    0x2a170d6: mov    rdi,rbx
    0x2a170d9: mov    esi,eax
    0x2a170db: mov    edx,r15d
    0x2a170de: call   1f85050 <GameCore::Game::Religion::GetNumBeliefsOfClass(unsigned int, GameCore::ReligionTypes) const@plt>
    0x2a170e3: mov    ebx,eax
    0x2a170e5: mov    rdi,rbp
    0x2a170e8: call   1f16030 <GameCore::Definition::Belief::GetBeliefClassTypeReference() const@plt>
    0x2a170ed: mov    rdi,rax
    0x2a170f0: call   1e347d0 <GameCore::Definition::BeliefClass::GetCollectionIndex() const@plt>
    0x2a170f5: mov    rdi,r14
    0x2a170f8: mov    esi,eax
    0x2a170fa: call   1efe260 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::BeliefClass>::At(unsigned int) const@plt>
    0x2a170ff: mov    rdi,rax
    0x2a17102: call   1f06c90 <GameCore::Definition::BeliefClass::GetMaxInReligion() const@plt>
    0x2a17107: cmp    ebx,eax
    0x2a17109: setge  al
    0x2a1710c: jmp    2a17110
    0x2a1710e: xor    eax,eax
    0x2a17110: add    rsp,0x8
    0x2a17114: pop    rbx
    0x2a17115: pop    r14
    0x2a17117: pop    r15
    0x2a17119: pop    rbp
    0x2a1711a: ret
    */
    throw "TODO: reconstruct 0x2a170a0";
}
// XP2 pending 0x2a17120
int c6::religion::GameReligion::GetNumBeliefsOfClass(unsigned int uiClassHash, GameCore::ReligionTypes eReligion) const {
    /* XP2 assembly
    0x2a17120: push   rbp
    0x2a17121: push   r15
    0x2a17123: push   r14
    0x2a17125: push   r13
    0x2a17127: push   r12
    0x2a17129: push   rbx
    0x2a1712a: sub    rsp,0x18
    0x2a1712e: mov    DWORD PTR [rsp+0xc],edx
    0x2a17132: mov    r12d,esi
    0x2a17135: mov    rbp,rdi
    0x2a17138: call   1ea46f0 <GameCore::Definitions::GetBeliefDefinitions()@plt>
    0x2a1713d: mov    rbx,rax
    0x2a17140: add    rbp,0xc0
    0x2a17147: mov    rdi,rbp
    0x2a1714a: call   1f267e0 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::begin() const@plt>
    0x2a1714f: mov    r13,rax
    0x2a17152: mov    QWORD PTR [rsp+0x10],rbp
    0x2a17157: mov    rdi,rbp
    0x2a1715a: call   1ebba80 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::end() const@plt>
    0x2a1715f: xor    ebp,ebp
    0x2a17161: cmp    r13,rax
    0x2a17164: jne    2a17186
    0x2a17166: jmp    2a171dd
    0x2a17168: nop    DWORD PTR [rax+rax*1+0x0]
    0x2a17170: add    r13,0x90
    0x2a17177: mov    rdi,QWORD PTR [rsp+0x10]
    0x2a1717c: call   1ebba80 <eastl::vector<GameCore::Game::ReligionData, eastl::allocator>::end() const@plt>
    0x2a17181: cmp    r13,rax
    0x2a17184: je     2a171dd
    0x2a17186: mov    eax,DWORD PTR [rsp+0xc]
    0x2a1718a: cmp    DWORD PTR [r13+0x0],eax
    0x2a1718e: jne    2a17170
    0x2a17190: lea    r15,[r13+0x20]
    0x2a17194: mov    rdi,r15
    0x2a17197: call   1fa3350 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::begin() const@plt>
    0x2a1719c: mov    r14,rax
    0x2a1719f: mov    rdi,r15
    0x2a171a2: call   1eafc00 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::end() const@plt>
    0x2a171a7: mov    r15,rax
    0x2a171aa: cmp    r14,r15
    0x2a171ad: je     2a17170
    0x2a171af: nop
    0x2a171b0: mov    esi,DWORD PTR [r14]
    0x2a171b3: mov    rdi,rbx
    0x2a171b6: call   1e1f5e0 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Belief>::At(unsigned int) const@plt>
    0x2a171bb: test   rax,rax
    0x2a171be: je     2a171d2
    0x2a171c0: mov    rdi,rax
    0x2a171c3: call   1f5fb40 <GameCore::Definition::Belief::GetBeliefClassTypeHash() const@plt>
    0x2a171c8: xor    ecx,ecx
    0x2a171ca: cmp    eax,r12d
    0x2a171cd: sete   cl
    0x2a171d0: add    ebp,ecx
    0x2a171d2: add    r14,0x4
    0x2a171d6: cmp    r15,r14
    0x2a171d9: jne    2a171b0
    0x2a171db: jmp    2a17170
    0x2a171dd: mov    eax,ebp
    0x2a171df: add    rsp,0x18
    0x2a171e3: pop    rbx
    0x2a171e4: pop    r12
    0x2a171e6: pop    r13
    0x2a171e8: pop    r14
    0x2a171ea: pop    r15
    0x2a171ec: pop    rbp
    0x2a171ed: ret
    */
    throw "TODO: reconstruct 0x2a17120";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::ReligionData
// XP2 pending 0x28c56a0
c6::religion::ReligionData::~ReligionData() {
    /* XP2 assembly
    0x28c56a0: push   rbx
    0x28c56a1: mov    rbx,rdi
    0x28c56a4: lea    rdi,[rbx+0x60]
    0x28c56a8: call   1ec90f0 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::~vector()@plt>
    0x28c56ad: lea    rdi,[rbx+0x40]
    0x28c56b1: call   1ee1000 <eastl::vector<GameCore::BuildingTypes, eastl::allocator>::~vector()@plt>
    0x28c56b6: lea    rdi,[rbx+0x20]
    0x28c56ba: call   1f364a0 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::~vector()@plt>
    0x28c56bf: add    rbx,0x18
    0x28c56c3: mov    rdi,rbx
    0x28c56c6: pop    rbx
    0x28c56c7: jmp    1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    */
    throw "TODO: reconstruct 0x28c56a0";
}
// XP2 pending 0x2a19de0
GameCore::Game::ReligionData & c6::religion::ReligionData::operator=(GameCore::Game::ReligionData &&) {
    /* XP2 assembly
    0x2a19de0: push   r14
    0x2a19de2: push   rbx
    0x2a19de3: push   rax
    0x2a19de4: mov    r14,rsi
    0x2a19de7: mov    rbx,rdi
    0x2a19dea: mov    eax,DWORD PTR [r14+0x8]
    0x2a19dee: mov    DWORD PTR [rbx+0x8],eax
    0x2a19df1: mov    rax,QWORD PTR [r14]
    0x2a19df4: mov    QWORD PTR [rbx],rax
    0x2a19df7: mov    rax,QWORD PTR [r14+0xc]
    0x2a19dfb: mov    QWORD PTR [rbx+0xc],rax
    0x2a19dff: lea    rdi,[rbx+0x18]
    0x2a19e03: lea    rsi,[r14+0x18]
    0x2a19e07: call   1f72b30 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>&&)@plt>
    0x2a19e0c: lea    rdi,[rbx+0x20]
    0x2a19e10: lea    rsi,[r14+0x20]
    0x2a19e14: call   1f40be0 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::operator=(eastl::vector<GameCore::BeliefTypes, eastl::allocator>&&)@plt>
    0x2a19e19: lea    rdi,[rbx+0x40]
    0x2a19e1d: lea    rsi,[r14+0x40]
    0x2a19e21: call   1e69d20 <eastl::vector<GameCore::BuildingTypes, eastl::allocator>::operator=(eastl::vector<GameCore::BuildingTypes, eastl::allocator>&&)@plt>
    0x2a19e26: lea    rdi,[rbx+0x60]
    0x2a19e2a: lea    rsi,[r14+0x60]
    0x2a19e2e: call   1f58700 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::operator=(eastl::vector<GameCore::UnitTypes, eastl::allocator>&&)@plt>
    0x2a19e33: mov    rax,QWORD PTR [r14+0x80]
    0x2a19e3a: mov    QWORD PTR [rbx+0x80],rax
    0x2a19e41: mov    eax,DWORD PTR [r14+0x88]
    0x2a19e48: mov    DWORD PTR [rbx+0x88],eax
    0x2a19e4e: mov    rax,rbx
    0x2a19e51: add    rsp,0x8
    0x2a19e55: pop    rbx
    0x2a19e56: pop    r14
    0x2a19e58: ret
    */
    throw "TODO: reconstruct 0x2a19de0";
}
// XP2 pending 0x2a1b070
GameCore::Game::ReligionData & c6::religion::ReligionData::operator=(const GameCore::Game::ReligionData &) {
    /* XP2 assembly
    0x2a1b070: push   r14
    0x2a1b072: push   rbx
    0x2a1b073: push   rax
    0x2a1b074: mov    r14,rsi
    0x2a1b077: mov    rbx,rdi
    0x2a1b07a: mov    eax,DWORD PTR [r14+0x10]
    0x2a1b07e: mov    DWORD PTR [rbx+0x10],eax
    0x2a1b081: movups xmm0,XMMWORD PTR [r14]
    0x2a1b085: movups XMMWORD PTR [rbx],xmm0
    0x2a1b088: lea    rdi,[rbx+0x18]
    0x2a1b08c: lea    rsi,[r14+0x18]
    0x2a1b090: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2a1b095: lea    rdi,[rbx+0x20]
    0x2a1b099: lea    rsi,[r14+0x20]
    0x2a1b09d: call   1e4a0a0 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::operator=(eastl::vector<GameCore::BeliefTypes, eastl::allocator> const&)@plt>
    0x2a1b0a2: lea    rdi,[rbx+0x40]
    0x2a1b0a6: lea    rsi,[r14+0x40]
    0x2a1b0aa: call   1ebd6a0 <eastl::vector<GameCore::BuildingTypes, eastl::allocator>::operator=(eastl::vector<GameCore::BuildingTypes, eastl::allocator> const&)@plt>
    0x2a1b0af: lea    rdi,[rbx+0x60]
    0x2a1b0b3: lea    rsi,[r14+0x60]
    0x2a1b0b7: call   1e7a540 <eastl::vector<GameCore::UnitTypes, eastl::allocator>::operator=(eastl::vector<GameCore::UnitTypes, eastl::allocator> const&)@plt>
    0x2a1b0bc: mov    rax,QWORD PTR [r14+0x80]
    0x2a1b0c3: mov    QWORD PTR [rbx+0x80],rax
    0x2a1b0ca: mov    eax,DWORD PTR [r14+0x88]
    0x2a1b0d1: mov    DWORD PTR [rbx+0x88],eax
    0x2a1b0d7: mov    rax,rbx
    0x2a1b0da: add    rsp,0x8
    0x2a1b0de: pop    rbx
    0x2a1b0df: pop    r14
    0x2a1b0e1: ret
    */
    throw "TODO: reconstruct 0x2a1b070";
}
// XP2 pending 0x2a159f0
String::Basic c6::religion::ReligionData::GetName() const {
    /* XP2 assembly
    0x2a159f0: push   rbp
    0x2a159f1: push   r15
    0x2a159f3: push   r14
    0x2a159f5: push   rbx
    0x2a159f6: push   rax
    0x2a159f7: mov    rbx,rsi
    0x2a159fa: mov    r14,rdi
    0x2a159fd: lea    rsi,[rip+0x53d2c6]        # 2f52cca <typeinfo name for GameCore::Game::Religion+0x1a>
    0x2a15a04: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2a15a09: mov    ebp,DWORD PTR [rbx]
    0x2a15a0b: cmp    ebp,0xffffffff
    0x2a15a0e: je     2a15a63
    0x2a15a10: call   1f69a30 <GameCore::Definitions::GetReligionDefinitions()@plt>
    0x2a15a15: mov    rdi,rax
    0x2a15a18: call   1ef8770 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::GetCount() const@plt>
    0x2a15a1d: cmp    ebp,eax
    0x2a15a1f: jge    2a15a63
    0x2a15a21: call   1f69a30 <GameCore::Definitions::GetReligionDefinitions()@plt>
    0x2a15a26: mov    esi,DWORD PTR [rbx]
    0x2a15a28: mov    rdi,rax
    0x2a15a2b: call   1e82290 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::Religion>::At(unsigned int) const@plt>
    0x2a15a30: mov    r15,rax
    0x2a15a33: mov    rdi,r15
    0x2a15a36: call   1e83a90 <GameCore::Definition::Religion::IsRequiresCustomName() const@plt>
    0x2a15a3b: test   al,al
    0x2a15a3d: je     2a15a50
    0x2a15a3f: add    rbx,0x18
    0x2a15a43: mov    rdi,r14
    0x2a15a46: mov    rsi,rbx
    0x2a15a49: call   1ec8340 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x2a15a4e: jmp    2a15a63
    0x2a15a50: mov    rdi,r15
    0x2a15a53: call   1eb21f0 <GameCore::Definition::Religion::GetName() const@plt>
    0x2a15a58: mov    rdi,r14
    0x2a15a5b: mov    rsi,rax
    0x2a15a5e: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2a15a63: mov    rax,r14
    0x2a15a66: add    rsp,0x8
    0x2a15a6a: pop    rbx
    0x2a15a6b: pop    r14
    0x2a15a6d: pop    r15
    0x2a15a6f: pop    rbp
    0x2a15a70: ret
    0x2a15a71: jmp    2a15a75
    0x2a15a73: jmp    2a15a75
    0x2a15a75: mov    rbx,rax
    0x2a15a78: mov    rdi,r14
    0x2a15a7b: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2a15a80: mov    rdi,rbx
    0x2a15a83: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a159f0";
}
// XP2 pending 0x2a15b00
AutoVariableString c6::religion::ReligionData::toString() const {
    /* XP2 assembly
    0x2a15b00: push   rbp
    0x2a15b01: push   r15
    0x2a15b03: push   r14
    0x2a15b05: push   r13
    0x2a15b07: push   r12
    0x2a15b09: push   rbx
    0x2a15b0a: push   rax
    0x2a15b0b: mov    r15,rsi
    0x2a15b0e: mov    r14,rdi
    0x2a15b11: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2a15b16: mov    esi,0x200
    0x2a15b1b: mov    rdi,r14
    0x2a15b1e: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2a15b23: mov    eax,DWORD PTR [r15]
    0x2a15b26: mov    DWORD PTR [rsp+0x4],eax
    0x2a15b2a: mov    eax,DWORD PTR [r15+0x4]
    0x2a15b2e: mov    DWORD PTR [rsp],eax
    0x2a15b31: mov    r12d,DWORD PTR [r15+0x8]
    0x2a15b35: lea    rdi,[r15+0x18]
    0x2a15b39: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2a15b3e: mov    r9,rax
    0x2a15b41: movzx  r10d,BYTE PTR [r15+0x84]
    0x2a15b49: movzx  ebx,BYTE PTR [r15+0x85]
    0x2a15b51: movzx  ebp,BYTE PTR [r15+0x86]
    0x2a15b59: mov    r11d,DWORD PTR [r15+0x80]
    0x2a15b60: mov    r13d,DWORD PTR [r15+0x88]
    0x2a15b67: sub    rsp,0x8
    0x2a15b6b: lea    rsi,[rip+0x53d164]        # 2f52cd6 <typeinfo name for GameCore::Game::Religion+0x26>
    0x2a15b72: mov    eax,0x0
    0x2a15b77: mov    rdi,r14
    0x2a15b7a: mov    edx,DWORD PTR [rsp+0xc]
    0x2a15b7e: mov    ecx,DWORD PTR [rsp+0x8]
    0x2a15b82: mov    r8d,r12d
    0x2a15b85: push   r13
    0x2a15b87: push   rbp
    0x2a15b88: push   rbx
    0x2a15b89: push   r10
    0x2a15b8b: push   r11
    0x2a15b8d: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2a15b92: add    rsp,0x30
    0x2a15b96: add    r15,0x20
    0x2a15b9a: mov    rdi,r15
    0x2a15b9d: call   1fa3350 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::begin() const@plt>
    0x2a15ba2: mov    rbx,rax
    0x2a15ba5: mov    rdi,r15
    0x2a15ba8: call   1eafc00 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::end() const@plt>
    0x2a15bad: cmp    rbx,rax
    0x2a15bb0: je     2a15bf8
    0x2a15bb2: lea    r12,[rip+0x4d72f5]        # 2eeceae <typeinfo name for GameCore::Barbarian::ClansManager::SubscribeToSignals()::$_3+0x64e>
    0x2a15bb9: lea    r13,[rip+0x416ba4]        # 2e2c764 <typeinfo name for GameCore::AI::Operation::OperationTeam::UpdateMovePoints()::$_14+0x304>
    0x2a15bc0: mov    rdi,r15
    0x2a15bc3: call   1fa3350 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::begin() const@plt>
    0x2a15bc8: cmp    rbx,rax
    0x2a15bcb: je     2a15bd8
    0x2a15bcd: mov    rdi,r14
    0x2a15bd0: mov    rsi,r13
    0x2a15bd3: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2a15bd8: mov    edx,DWORD PTR [rbx]
    0x2a15bda: xor    eax,eax
    0x2a15bdc: mov    rdi,r14
    0x2a15bdf: mov    rsi,r12
    0x2a15be2: call   1e7f530 <eastl::basic_string<char, eastl::allocator>::append_sprintf(char const*, ...)@plt>
    0x2a15be7: add    rbx,0x4
    0x2a15beb: mov    rdi,r15
    0x2a15bee: call   1eafc00 <eastl::vector<GameCore::BeliefTypes, eastl::allocator>::end() const@plt>
    0x2a15bf3: cmp    rbx,rax
    0x2a15bf6: jne    2a15bc0
    0x2a15bf8: lea    rsi,[rip+0x4801bb]        # 2e95dba <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x68a>
    0x2a15bff: mov    rdi,r14
    0x2a15c02: call   1e81790 <eastl::basic_string<char, eastl::allocator>::operator+=(char const*)@plt>
    0x2a15c07: mov    rax,r14
    0x2a15c0a: add    rsp,0x8
    0x2a15c0e: pop    rbx
    0x2a15c0f: pop    r12
    0x2a15c11: pop    r13
    0x2a15c13: pop    r14
    0x2a15c15: pop    r15
    0x2a15c17: pop    rbp
    0x2a15c18: ret
    0x2a15c19: jmp    2a15c1b
    0x2a15c1b: mov    rbx,rax
    0x2a15c1e: mov    rdi,r14
    0x2a15c21: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2a15c26: mov    rdi,rbx
    0x2a15c29: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2a15b00";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Religion
// XP2 pending 0x2b5e670
c6::religion::PlayerReligion::~PlayerReligion() {
    /* XP2 assembly
    0x2b5e670: push   rbx
    0x2b5e671: mov    rbx,rdi
    0x2b5e674: lea    rdi,[rbx+0x410]
    0x2b5e67b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2b5e680: lea    rdi,[rbx+0x3e8]
    0x2b5e687: call   1e2db90 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e68c: lea    rdi,[rbx+0x3d0]
    0x2b5e693: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e698: lea    rdi,[rbx+0x3b8]
    0x2b5e69f: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6a4: lea    rdi,[rbx+0x3a0]
    0x2b5e6ab: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6b0: lea    rdi,[rbx+0x388]
    0x2b5e6b7: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6bc: lea    rdi,[rbx+0x370]
    0x2b5e6c3: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6c8: lea    rdi,[rbx+0x358]
    0x2b5e6cf: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6d4: lea    rdi,[rbx+0x340]
    0x2b5e6db: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6e0: lea    rdi,[rbx+0x328]
    0x2b5e6e7: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6ec: lea    rdi,[rbx+0x310]
    0x2b5e6f3: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e6f8: lea    rdi,[rbx+0x2e8]
    0x2b5e6ff: call   1e2db90 <FAutoVariable<Types::Vector<int, Types::LinearAlloc::Default<1u, 0u> >, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e704: lea    rdi,[rbx+0x2d0]
    0x2b5e70b: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e710: lea    rdi,[rbx+0x2b8]
    0x2b5e717: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e71c: lea    rdi,[rbx+0x2a0]
    0x2b5e723: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e728: lea    rdi,[rbx+0x288]
    0x2b5e72f: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e734: lea    rdi,[rbx+0x270]
    0x2b5e73b: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e740: lea    rdi,[rbx+0x258]
    0x2b5e747: call   1f377d0 <FAutoVariable<GameCore::TechTypes, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e74c: lea    rdi,[rbx+0x240]
    0x2b5e753: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e758: lea    rdi,[rbx+0x228]
    0x2b5e75f: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e764: lea    rdi,[rbx+0x210]
    0x2b5e76b: call   1ec5500 <FAutoVariable<bool, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e770: lea    rdi,[rbx+0x1f8]
    0x2b5e777: call   1ec5500 <FAutoVariable<bool, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e77c: lea    rdi,[rbx+0x1e0]
    0x2b5e783: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e788: lea    rdi,[rbx+0x1c8]
    0x2b5e78f: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e794: lea    rdi,[rbx+0x1b0]
    0x2b5e79b: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7a0: lea    rdi,[rbx+0x198]
    0x2b5e7a7: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7ac: lea    rdi,[rbx+0x168]
    0x2b5e7b3: call   1fb2960 <FAutoVariable<eastl::vector<GameCore::Player::ReligionBuildingYieldModifier, eastl::allocator>, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7b8: lea    rdi,[rbx+0x138]
    0x2b5e7bf: call   1e0d390 <FAutoVariable<eastl::vector<GameCore::Player::BeliefYield, eastl::allocator>, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7c4: lea    rdi,[rbx+0x120]
    0x2b5e7cb: call   1f778c0 <FAutoVariable<GameCore::PlotCoord, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7d0: lea    rdi,[rbx+0x108]
    0x2b5e7d7: call   1ed8210 <FAutoVariable<GameCore::GreatPersonIndividualTypes, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7dc: lea    rdi,[rbx+0xf0]
    0x2b5e7e3: call   1ed9830 <FAutoVariable<int, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7e8: lea    rdi,[rbx+0xd8]
    0x2b5e7ef: call   1e23420 <FAutoVariable<GameCore::BeliefTypes, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e7f4: lea    rdi,[rbx+0xc0]
    0x2b5e7fb: call   1e23aa0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e800: lea    rdi,[rbx+0xa8]
    0x2b5e807: call   1e23aa0 <FAutoVariable<FixedPointT<8u>, GameCore::Player::Religion>::~FAutoVariable()@plt>
    0x2b5e80c: lea    rdi,[rbx+0x98]
    0x2b5e813: call   1fb8200 <GameCore::ParentPtr<GameCore::Player::Instance>::~ParentPtr()@plt>
    0x2b5e818: mov    rdi,rbx
    0x2b5e81b: pop    rbx
    0x2b5e81c: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    throw "TODO: reconstruct 0x2b5e670";
}
#endif // XP2 scaffold
