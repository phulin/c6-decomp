#include "c6/heroes.hpp"
#include "c6/project_definitions.hpp"
#include "c6/influence/envoy_orders.hpp"
#include "c6/components/archaeology.hpp"
#include "c6/city_transfer/city_transfer.hpp"
#include "c6/city_transfer/building_overrides.hpp"
#include "c6/eras/eras.hpp"
#include "c6/fortify/fortify.hpp"
#include "c6/player_effects/player_grants.hpp"
#include "c6/training.hpp"
#include "c6/initialization/player_events.hpp"
#include "c6/ranged_operations/ranged_operations.hpp"
#include "c6/turn.hpp"

#include <EASTL/vector.h>
#include <algorithm>
#include <stdexcept>

namespace c6 {

static std::int32_t add_strength(std::int32_t old, std::int32_t delta) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(old) + delta);
}

// Linux XP2 RVA 0x2422690
void TurnUnit::ChangeCombatStrengthModifier(std::int32_t amount) {
    health.combat_modifier = add_strength(health.combat_modifier, amount);
}

// Linux XP2 RVA 0x24226a0
void TurnUnit::ChangeRangedStrengthModifier(std::int32_t amount) {
    ranged_modifier = add_strength(ranged_modifier, amount);
}

namespace heroes {

// Linux XP2 RVA 0x2655200
bool Manager::IsActive() const {
    return enabled; // Capability 0x82ef2304.
}

// Linux XP2 RVA 0x26560b0
bool Manager::IsAllowedToUse(Int player) const {
    if (!IsActive()) return false;
    if (multiplayer ? !human.contains(player) : local == -1) return true;
    const auto it = allowances.find(player);
    if (it == allowances.end()) return false;
    return it->second == 1 || (multiplayer && it->second == 2);
}

// Linux XP2 RVA 0x2659b00
Int Manager::CalculateLoyaltyChangePerTurn(const identity::CulturalIdentity& city,
                                           TurnUnit* unit) const {
    const auto* map = context.map;
    if (!unit || !map || !IsAllowedToUse(unit->health.owner) || !unit->health.hero) return 0;
    const auto* def = Hero{unit, *this}.GetClassDefinition();
    if (!def || def->radius <= 0 || !def->loyalty) return 0;
    const Int distance = map->GetPlotDistance(map->GetPlotIndex(unit->location),
                                              map->GetPlotIndex(city.location));
    if (distance > def->radius) return 0;
    return static_cast<Int>(static_cast<std::uint32_t>(def->loyalty) << 8);
}

// Linux XP2 RVA 0x265afc0
Int Hero::GetClass() const {
    return unit->hero_class;
}

// Linux XP2 RVA 0x2c1bd10
const Definition* Hero::GetClassDefinition() const {
    const auto it = manager.classes.find(GetClass());
    return it == manager.classes.end() ? nullptr : &it->second;
}

// Linux XP2 RVA 0x2c1bdc0
void Hero::DoEndTurn() {
    if (!unit) return;
    const auto& ctx = manager.context;
    const auto maximum = static_cast<Int>(static_cast<std::uint32_t>(ctx.rules.maximum) << 8);
    for (const auto& player : ctx.alive) {
        const auto it = manager.cities.find(player.id);
        if (it == manager.cities.end()) continue;
        for (auto* city : it->second) {
            if (city->IsAlwaysFullyLoyal(ctx) || city->GetLoyalty() >= maximum) continue;
            const auto change = manager.CalculateLoyaltyChangePerTurn(*city, unit);
            if (!change) continue;
            city->ChangeLoyalty(ctx, change);
            if (manager.report) manager.report(*city, change >> 8);
        }
    }

    if (const auto delta = unit->hero_strength_per_turn) {
        unit->ChangeCombatStrengthModifier(delta);
        if (unit->movement.ranged_combat > 0) unit->ChangeRangedStrengthModifier(delta);
    }
    if (unit->hero_fortify) fortify::SetFortifyTurns(unit->operations, manager.fortify_max);
}

namespace {
constexpr std::uint32_t city_hero = 0x64a77ab9, lifespan = 0xb16c65f9;

Int property(const plot_yield::PropertyMap& map, std::uint32_t key, Int fallback = 0) {
    const auto pos = map.find(key);
    return pos == map.end() ? fallback : pos->second.AsInt();
}

Int whole(Int value) {
    return static_cast<Int>(static_cast<std::uint32_t>(value) << 8);
}

bool contains(const auto& rows, Int index) {
    return static_cast<std::size_t>(index) < rows.size();
}

auto& game(const Manager& manager) {
    return manager.world->cities.grants.game;
}

bool can_build(const CityRecord& city, Int domain) {
    const auto& queue = city.queue.effects;
    if (queue.units && queue.units->creation)
        return queue.units->creation->CanBuildUnitsOfDomain(queue.districts, domain,
                                                            queue.units->sea_domain_valid);
    return domain == 2 || (queue.districts && queue.districts->HasDistrictOfMilitaryDomain(domain)) ||
           (domain == 0 && queue.units && queue.units->sea_domain_valid);
}

bool attempt_discovery(const Player& player) {
    return player.CanDiscoverHeroes() &&
        (!player.manager.attempt || player.manager.attempt(player.id));
}

Int chance(const Player& player, Int percent) {
    return player.manager.world->cities.religions.rules.AdjustForGameSpeedInverted(
        whole(std::max(0, percent)));
}

Int discover_next(Player& player, Source source) {
    const auto hero = player.GetNextHeroClassDiscovery();
    if (hero != -1) player.SetHeroDiscovered(hero, true, source);
    return hero;
}
} // namespace

CityRecord* Manager::FindCity(Int owner, std::uint32_t city) const {
    return world && city != UINT32_MAX ? world->Find({owner, city}) : nullptr;
}

// Linux XP2 RVA 0x2655280
void Manager::Reset(Int threshold) {
    claimants.assign(classes.size(), -1);
    valid.assign(classes.size(), true);
    const auto& grants = world->cities.grants;
    threshold = std::max(0, threshold);
    low_lifespan_threshold = grants.duration_speed
        ? grants.duration_speed->AdjustForGameSpeed(threshold, 0x50b150fa)
        : eras::ScaleByPercentageClamped(threshold, grants.AdjustForGameSpeed(100));
}

// Linux XP2 RVA 0x269ba50
void Player::Reset() {
    hut_chance = 0;
    discovered.assign(manager.classes.size(), false);
    influence_chance.assign(64, 0);
    suzerain_count.assign(64, 0);
    order.clear();
    claims.clear();
}

// Linux XP2 RVA 0x269bb60
bool Player::IsAllowedToUse() const {
    return manager.IsAllowedToUse(id);
}

// Linux XP2 RVA 0x2655ee0
void Manager::RebuildValidHeroClasses() {
    const auto& state = game(*this);
    const float ratio = static_cast<float>(state.GetAliveMinorsCount()) / state.GetAliveMajorsCount();
    for (const auto& [hero, def] : classes)
        valid.at(hero) = !def.min_minor_ratio || !(*def.min_minor_ratio > ratio);
}

// Linux XP2 RVA 0x2655ed0
void Manager::InitializePostLoad() {
    RebuildValidHeroClasses();
    ValidatePlayerHeroDiscoveryOrders(false);
}

// Linux XP2 RVA 0x26567b0
void Manager::OnGameStarted() {
    RebuildValidHeroClasses();
}

// Linux XP2 RVA 0x269edc0
bool Manager::IsHeroClassValid(Int hero) const {
    return contains(valid, hero) && valid[hero];
}

// Linux XP2 RVA 0x2656770
Int Manager::GetHeroClaimPlayer(Int hero) const {
    return contains(claimants, hero) ? claimants[hero] : -1;
}

// Linux XP2 RVA 0x269c8d0
Int Player::GetCurrentEra() const {
    if (const auto* eras = manager.world->eras) {
        const Int current = eras->GetCurrentEra();
        return current == -1 || current == 0 ? eras->GetFirstEra() : current;
    }
    const auto current = manager.world->cities.game_era;
    if (current != -1 && current != 0) return current;
    const auto& eras = game(manager).config.eras;
    return eras.empty() ? -1 : static_cast<Int>(
        std::ranges::min_element(eras, {}, &initialization::Era::chronology) - eras.begin());
}

// Linux XP2 RVA 0x269d790
void Player::RegisterClaimData(Int hero) {
    const auto turn = game(manager).GetCurrentGameTurn();
    const auto era = GetCurrentEra();
    claims.push_back({hero, era, turn, era});
}

// Linux XP2 RVA 0x2658d70
void Manager::SetHeroClaimPlayer(Int hero, Int player) {
    if (!contains(claimants, hero)) return;
    claimants[hero] = player;
    players.at(player).RegisterClaimData(hero);
}

// Linux XP2 RVA 0x269d940
Int Player::GetHeroLastAppearanceEra(Int hero) const {
    const auto match = std::ranges::find(claims, hero, &Claim::hero);
    return match == claims.end() ? -1 : match->last_era;
}

// Linux XP2 RVA 0x269d8e0
void Player::SetHeroLastAppearanceEra(Int hero, Int era) {
    const auto match = std::ranges::find(claims, hero, &Claim::hero);
    if (match != claims.end()) match->last_era = era;
}

// Linux XP2 RVA 0x269be80
bool Player::IsHeroDiscovered(Int hero) const {
    return contains(discovered, hero) && discovered[hero];
}

// Linux XP2 RVA 0x2656140
void Manager::DoTurn(Int turn, std::span<const Int> alive_majors) const {
    std::vector<PlayerTotals> totals;
    std::vector<HeroTotals> heroes;
    for (Int id : alive_majors) totals.push_back({id});
    for (const auto& [hero, def] : classes) {
        auto& row = heroes.emplace_back(HeroTotals{hero});
        for (auto& player : totals) {
            const auto it = players.find(player.id);
            if (it == players.end() || !it->second.IsHeroDiscovered(hero)) continue;
            ++row.discoveries;
            ++player.discovered;
            if (GetHeroClaimPlayer(hero) != player.id) continue;
            row.claimant = player.id;
            row.appearances = it->second.stats.GetNumUnitsConstructed(def.unit);
            ++player.claimed;
            player.recalls = add_strength(player.recalls, add_strength(row.appearances, -1));
        }
    }
    if (track) track(turn, totals, heroes);
}

// Linux XP2 RVA 0x269c320
bool Player::CanDiscoverHeroes() const {
    return IsAllowedToUse() && !order.empty();
}

// Linux XP2 RVA 0x269c350
Int Player::GetNextHeroClassDiscovery() const {
    if (IsAllowedToUse())
        for (const auto& next : order)
            if (next.hero != -1) return next.hero;
    return -1;
}

// Linux XP2 RVA 0x269c290
void Player::RefreshHeroDiscoveryProject() {
    if (discovery_project == -1) return;
    if (!CanDiscoverHeroes()) grants.RemoveSpecialAllowedProject(discovery_project);
    else if (!grants.GetSpecialAllowedProject(discovery_project))
        grants.AddSpecialAllowedProject(discovery_project);
}

// Linux XP2 RVA 0x269beb0
void Player::SetHeroDiscovered(Int hero, bool value, Source source) {
    if (!contains(discovered, hero) || !game(manager).IsMajor(id)) return;
    const auto row = manager.classes.find(hero);
    if (row == manager.classes.end()) return;
    const auto entry = std::ranges::find(order, hero, &Weight::hero);
    if (entry != order.end()) order.erase(entry);
    const Int project = row->second.project;
    if (discovered[hero] == value || project == -1) return;
    discovered[hero] = value;
    if (!value) {
        grants.RemoveSpecialAllowedProject(project);
        return;
    }
    grants.AddSpecialAllowedProject(project);
    RefreshHeroDiscoveryProject();
    game(manager).GetSignals().player_discovered_hero.Emit(&grants.player, hero);
    if (manager.discovered_signal) manager.discovered_signal(id, hero);
    if (manager.discovered_report) manager.discovered_report(id, hero, source);
    if (manager.discovered_notice) manager.discovered_notice(id, hero, source);
}

// Linux XP2 RVA 0x269c900
bool Player::CouldClaimHeroNow(Int hero) const {
    if (!manager.IsHeroClassValid(hero) || manager.GetHeroClaimPlayer(hero) != -1) return false;
    const auto row = manager.classes.find(hero);
    if (row == manager.classes.end() || row->second.project == -1) return false;
    const auto& def = row->second;
    const auto& world = manager.world->cities;
    if (!contains(world.grants.types, def.unit)) return false;
    const Int domain = world.grants.types[def.unit].domain;
    bool train = domain == 2, district = def.district == -1;
    const auto player = world.players.find(id);
    if (player != world.players.end()) {
        for (const auto& [key, city] : player->second.cities) {
            if (train && district) break;
            const auto* districts = city.queue.effects.districts;
            if (def.district != -1 && districts && districts->HasPrereqDistrict(def.district))
                district = true;
            if (domain != 2 && can_build(city, domain)) train = true;
        }
    }
    return train && district;
}

// Linux XP2 RVA 0x269c6f0
void Player::RebuildHeroDiscoveryOrder() {
    order.clear();
    auto& state = game(manager);
    if (!state.IsMajor(id) || !IsAllowedToUse()) return;
    const auto era = GetCurrentEra();
    if (!contains(state.config.eras, era)) return;
    const auto chronology = state.config.eras[era].chronology;
    for (const auto& [hero, def] : manager.classes) {
        if (IsHeroDiscovered(hero)) continue;
        Int weight = 0;
        if (CouldClaimHeroNow(hero) && (!def.min_chronology || *def.min_chronology <= chronology))
            weight = 90 + state.gameplay.Get(20);
        order.push_back({hero, weight});
    }
    // The native insertion-sort range covers up to 28 entries, including stock classes.
    std::ranges::stable_sort(order, std::greater{}, &Weight::weight);
}

// Linux XP2 RVA 0x2655fc0
void Manager::ValidatePlayerHeroDiscoveryOrders(bool force) {
    for (Int id : game(*this).GetAliveMajorIDs()) {
        const auto it = players.find(id);
        if (it != players.end() && (force || it->second.order.empty()))
            it->second.RebuildHeroDiscoveryOrder();
    }
}

// Linux XP2 RVA 0x26572d0
void Manager::OnPlayerChangedEra(Int player) {
    const auto it = players.find(player);
    if (it != players.end()) it->second.RebuildHeroDiscoveryOrder();
}

// Linux XP2 RVA 0x2657300
void Manager::OnTechnologyResearched(Player* player) {
    if (player) player->RebuildHeroDiscoveryOrder();
}

// Linux XP2 RVA 0x2657320
void Manager::OnDistrictConstructed(Int owner) {
    const auto it = players.find(owner);
    if (it != players.end()) it->second.RebuildHeroDiscoveryOrder();
}

// Linux XP2 RVA 0x269cc40
void Player::DiscoverHeroOnEncounter(Int hero) {
    if (game(manager).IsMajor(id) && !IsHeroDiscovered(hero))
        SetHeroDiscovered(hero, true, {7});
}

// Linux XP2 RVA 0x269cd40
Int Player::GoodyHutAttemptDiscoverHero(bool force) {
    if (!attempt_discovery(*this)) return -1;
    if (!force) {
        hut_chance = add_strength(whole(hut_chance), chance(*this, manager.hut_percent)) >> 8;
        if (hut_chance < 100 && hut_chance < game(manager).gameplay.Get(100)) return -1;
    }
    const Int hero = discover_next(*this, {2});
    if (hero != -1 && !force) hut_chance = 0;
    return hero;
}

// Linux XP2 RVA 0x269d390
Int Player::NewContinentAttemptDiscoverHero(Int continent, bool force) {
    if (!attempt_discovery(*this) || game(manager).GetCurrentGameTurn() < 2) return -1;
    if (!force) {
        const Int roll = chance(*this, manager.continent_percent);
        if (roll < whole(100) && (roll >> 8) < game(manager).gameplay.Get(100)) return -1;
    }
    return discover_next(*this, {5, continent});
}

// Linux XP2 RVA 0x269d590
Int Player::NaturalWonderAttemptDiscoverHero(Int feature, bool force) {
    if (!attempt_discovery(*this)) return -1;
    if (!force) {
        const Int roll = chance(*this, manager.wonder_percent);
        if (roll < whole(100) && (roll >> 8) < game(manager).gameplay.Get(100)) return -1;
    }
    return discover_next(*this, {6, feature});
}

// Linux XP2 RVA 0x2657560
void Manager::OnFindWonder(Int player, Int feature) {
    if (player != -1 && feature != -1 && players.contains(player) && game(*this).IsMajor(player))
        players.at(player).NaturalWonderAttemptDiscoverHero(feature, false);
}

// Linux XP2 RVA 0x26575b0
void Manager::OnFindNewContinent(Int player, Int continent) {
    if (player != -1 && continent != -1 && players.contains(player) && game(*this).IsMajor(player))
        players.at(player).NewContinentAttemptDiscoverHero(continent, false);
}

// Linux XP2 RVA 0x2658540
Int Manager::GetUnitHeroClassType(Int unit) const {
    if (unit != -1)
        for (const auto& [id, def] : classes)
            if (def.unit == unit) return id;
    return -1;
}

// Linux XP2 RVA 0x2658620
Int Manager::GetHeroClassUnitType(Int hero) const {
    const auto it = classes.find(hero);
    return it == classes.end() ? -1 : it->second.unit;
}

// Linux XP2 RVA 0x2659bf0
Int Manager::GetHeroClassBaseCharges(Int hero) const {
    const auto unit = GetHeroClassUnitType(hero);
    const auto& types = world->cities.grants.types;
    return contains(types, unit) ? types[unit].action_charges : 0;
}

// Linux XP2 RVA 0x2c1bc30
void RosterHero::Reset() {
    unit->hero_class = -1;
    unit->hero_origin = {-1, 2, UINT32_MAX};
    unit->health.hero = false;
}

// Linux XP2 RVA 0x2c1bc60
void RosterHero::Initialize(Unit& parent) {
    unit = &parent;
    Reset();
}

// Linux XP2 RVA 0x265ae40
bool RosterHero::IsHero() const {
    return unit->hero_class != -1;
}

// Linux XP2 RVA 0x2c1bca0
void RosterHero::Set(Int hero, const Manager& manager) {
    if (!unit) return;
    unit->hero_class = hero;
    unit->health.hero = IsHero();
    if (hero == -1) return;
    const auto charges = manager.GetHeroClassBaseCharges(hero);
    if (charges > 0) unit->SetActionCharges(charges);
}

// Linux XP2 RVA 0x265af90
NotificationTarget RosterHero::GetOriginCityID() const {
    return unit->hero_origin;
}

// Linux XP2 RVA 0x2c1bd90
void RosterHero::SetOriginCityID(NotificationTarget city) {
    if (city.IsValid()) unit->hero_origin = city;
}

// Linux XP2 RVA 0x2656cf0
void Manager::OnUnitTriggerGoodyHut(const Unit* unit, Int hut, const plot_yield::Rules& tiles) {
    if (!unit || hut == -1 || !game(*this).IsMajor(unit->owner)) return;
    const auto* plot = tiles.map.GetPlot(unit->operations.location);
    if (!plot) return;
    const auto type = tiles.plots.at(plot->index).GetImprovementType();
    if (contains(tiles.defs.improvements, type) &&
        tiles.defs.improvements[type].hash == initialization::MakeHash("IMPROVEMENT_GOODY_HUT"))
        players.at(unit->owner).GoodyHutAttemptDiscoverHero(false);
}

// Linux XP2 RVA 0x2656f70
void Manager::OnEncounterUnit(Int player, Int unit) {
    const auto hero = GetUnitHeroClassType(unit);
    if (hero == -1 || !game(*this).IsMajor(player)) return;
    const auto it = players.find(player);
    if (it != players.end() && !it->second.IsHeroDiscovered(hero))
        it->second.DiscoverHeroOnEncounter(hero);
}

// Linux XP2 RVA 0x2659990
Int Manager::GetProjectHeroClass(Int project) const {
    if (project != -1)
        for (const auto& [id, def] : classes)
            if (def.project == project) return id;
    return -1;
}

// Linux XP2 RVA 0x2659980
bool Manager::IsHeroProject(Int project) const {
    return GetProjectHeroClass(project) != -1;
}

// Linux XP2 RVA 0x2659a30
bool Manager::CanAdvanceProject(const CityRecord& city, Int project) const {
    const auto hero = GetProjectHeroClass(project);
    if (hero == -1) return true;
    const auto owner = city.GetOwner();
    if (!IsAllowedToUse(owner) || city.properties.contains(city_hero)) return false;
    const auto unit = GetHeroClassUnitType(hero);
    const auto& types = world->cities.grants.types;
    if (!contains(types, unit) || !can_build(city, types[unit].domain)) return false;
    return !claim_allowed || claim_allowed(owner, hero);
}

// Linux XP2 RVA 0x2658c10
bool Manager::CanTrain(const CityRecord& city, Int unit, bool preview,
                       ProductionDiagnostics* diagnostics) const {
    const auto hero = GetUnitHeroClassType(unit);
    if (hero == -1) return true;
    const auto owner = GetHeroClaimPlayer(hero);
    if (owner == -1 || property(city.properties, city_hero, -1) != hero ||
        city.GetOwner() != owner || !city.gold.IsUnitFaithPurchaseEnabled(unit)) return false;
    const auto& player = players.at(owner);
    const auto era = player.GetCurrentEra();
    if (era == -1 || era != player.GetHeroLastAppearanceEra(hero)) return true;
    if (!preview && diagnostics)
        diagnostics->AddString(ProductionDiagnostics::failure, {"LOC_CAN_TRAIN_FAILURE_SAME_ERA"});
    return preview;
}

// Linux XP2 RVA 0x2658dd0
NotificationTarget Manager::GetHeroOriginCityID(Int hero) const {
    const auto owner = GetHeroClaimPlayer(hero);
    if (owner == -1 || !players.contains(owner)) return {};
    const auto roster = world->cities.players.find(owner);
    if (roster != world->cities.players.end())
        for (const auto& [id, city] : roster->second.cities)
            if (property(city.properties, city_hero, -1) == hero) return city.GetComponentID();
    return {};
}

// Linux XP2 RVA 0x269c620
Int Player::GetHeroTotalLifespanMod(Int hero) const {
    Int amount = property(grants.player.properties, 0x625f6199);
    const auto origin = manager.GetHeroOriginCityID(hero);
    if (origin.IsValid() && origin.owner == id)
        if (const auto* city = manager.FindCity(id, origin.id))
            amount = add_strength(amount, property(city->properties, 0xabe36d13));
    return amount;
}

// Linux XP2 RVA 0x269d990
bool Player::IsHeroUnitAlive(Int hero) const {
    const auto& roster = manager.world->cities.grants.players;
    if (hero == -1 || !roster.contains(id)) return false;
    for (const auto& [key, unit] : roster.at(id).units)
        if (unit.hero_class == hero) return true;
    return false;
}

// Linux XP2 RVA 0x2659d70
void Manager::OnCityBuildingOverrideAdded(CityRecord& city, Int old_type, Int new_type) const {
    std::string old_name;
    if (!city_transfer::GetBuildingNameOverride(city.buildings, old_type, old_name)) return;
    const Int hero = property(city.properties, city_hero, -1);
    if (hero != -1 && name_override) name_override(city, new_type, hero);
}

// Linux XP2 RVA 0x2657010
void Manager::OnCityConquered(CityRecord* city) {
    if (!city) return;
    RebuildValidHeroClasses();
    const auto hero = property(city->properties, city_hero, -1);
    const auto owner = city->GetOwner();
    if (hero == -1 || GetHeroClaimPlayer(hero) != owner || players.at(owner).IsHeroUnitAlive(hero)) return;
    const auto type = GetHeroClassUnitType(hero);
    if (!city->gold.IsUnitFaithPurchaseEnabled(type)) city->gold.SetUnitFaithPurchaseEnabled(type, true);
}

Unit* Manager::LoadTurnUnit(TurnUnit& view) const {
    if (!world || !view.health.hero) return nullptr;
    auto& roster = world->cities.grants.players;
    const auto owner = roster.find(view.health.owner);
    if (owner == roster.end()) return nullptr;
    auto* unit = owner->second.FindByID(view.health.id);
    if (!unit || &unit->health != &view.health) return nullptr;
    view.hero_class = unit->hero_class;
    view.ranged_modifier = unit->hero_ranged_modifier;
    view.lifespan = unit->lifespan;
    if (unit->properties.contains(lifespan)) view.lifespan = property(unit->properties, lifespan);
    view.hero_strength_per_turn = property(unit->properties, 0xa5429035);
    view.hero_fortify = property(unit->properties, 0xe222b493) != 0;
    return unit;
}

// Linux XP2 RVA 0x2657b50
void Manager::ApplyHeroClassProgression(Unit* unit, const Progression& row) const {
    if (!unit) return;
    auto& moving = world->cities.grants.players.at(unit->owner).movement.units.at(unit->id);
    TurnUnit view{moving, unit->health, unit->operations};
    if (row.melee)
        view.ChangeCombatStrengthModifier(static_cast<Int>(
            static_cast<std::uint32_t>(*row.melee) - unit->health.GetCombat(false)));
    if (row.ranged) {
        view.ranged_modifier = unit->hero_ranged_modifier;
        const stats::Unit stats{unit->health, unit->type, moving.domain,
                                moving.ranged_combat, moving.bombard_combat, view.ranged_modifier};
        view.ChangeRangedStrengthModifier(static_cast<Int>(
            static_cast<std::uint32_t>(*row.ranged) - stats.GetRangedCombat()));
        unit->hero_ranged_modifier = view.ranged_modifier;
    }
    if (row.charges) unit->SetActionCharges(*row.charges);
}

// Linux XP2 RVA 0x26567c0
void Manager::OnUnitInitialized(Unit* unit, CityRecord* city) {
    if (!unit || !RosterHero{unit}.IsHero() || !classes.contains(unit->hero_class)) return;
    const auto hero = unit->hero_class;
    if (!city || !game(*this).IsMajor(unit->owner) || unit->type == -1) return;
    RosterHero{unit}.SetOriginCityID(city->GetComponentID());
    if (city->gold.IsUnitFaithPurchaseEnabled(unit->type))
        city->gold.SetUnitFaithPurchaseEnabled(unit->type, false);

    auto& player = players.at(unit->owner);
    const auto era = player.GetCurrentEra();
    const auto& eras = game(*this).config.eras;
    if (contains(eras, era)) {
        for (const auto& row : progression) {
            if (row.hero != hero || !contains(eras, row.era) ||
                eras[row.era].chronology != eras[era].chronology) continue;
            ApplyHeroClassProgression(unit, row);
            break;
        }
    }
    const Int turns = property(unit->properties, lifespan);
    if (turns > 0) {
        const auto modifier = player.GetHeroTotalLifespanMod(hero);
        if (modifier > 0) {
            const auto scaled = static_cast<Int>(
                std::int64_t{whole(turns)} * whole(add_strength(100, modifier)) / whole(100));
            unit->lifespan = (scaled >> 8) + ((scaled >> 7) & 1);
            unit->EditDynamicProperties()[lifespan].Set(*unit->lifespan);
        }
    }
    if (player.stats.GetNumUnitsConstructed(unit->type) > 0) player.SetHeroLastAppearanceEra(hero, era);
    if (claimed_notice) claimed_notice(*unit, hero);
    game(*this).GetSignals().hero_created.Emit(unit, hero);
    if (initialized_signal) initialized_signal(*unit, hero);
    if (initialized_report) initialized_report(*unit, hero);
}

static bool place_work(Manager& manager, const Unit* unit, Int work, std::uint32_t home, std::uint32_t actor) {
    auto* world = manager.world;
    if (!world || !world->culture) return false;
    auto& culture = *world->culture;
    const auto roster = world->cities.players.find(unit->owner);
    if (roster == world->cities.players.end()) return false;
    CityRecord* best = nullptr;
    Int best_distance = INT32_MAX, best_slot = -1, building = -1;
    for (auto& [id, city] : roster->second.cities) {
        auto& slots = world->GreatWorks(city);
        if (!slots.CanAddGreatWork(work, culture, &building)) continue;
        const auto slot = slots.GetFreeSlotOfType(building, manager.hero_slot);
        if (slot < 0) continue;
        if (id == home) {
            best = &city;
            best_slot = slot;
            break;
        }
        const auto distance = game(manager).map->GetPlotDistance(city.GetLocation(), unit->operations.location);
        if (!best || distance < best_distance) {
            best = &city;
            best_slot = slot;
            best_distance = distance;
        }
    }
    if (!best) return false;
    // XP2 retains the best city and slot, but reuses the last building output.
    world->GreatWorks(*best).AddGreatWorkToSlot(work, building, best_slot, culture);
    if (culture.report) culture.report({unit->owner, actor, best->GetLocation(), building, work});
    return true;
}

// Linux XP2 RVA 0x26594f0
bool Manager::TryPlaceHeroEpic(const Unit* unit, Int work) {
    return unit && place_work(*this, unit, work, unit->hero_origin.id, UINT32_MAX);
}

// Linux XP2 RVA 0x2659750
bool Manager::TryAddHeroArtifactToBuilding(const Unit* unit) {
    if (!unit) return false;
    const auto& data = unit->GetArchaeology();
    return place_work(*this, unit, data.GetGreatWorkIndex(), data.GetHomeCityID(), unit->id);
}

// Linux XP2 RVA 0x2657f80
void Manager::CreateHeroEpicGreatWork(const Unit& unit) {
    const auto row = classes.find(unit.hero_class);
    if (row == classes.end() || row->second.epic == -1 || !world->culture) return;
    auto& culture = *world->culture;
    const auto work = culture.FindOrAddGreatWork(row->second.epic);
    culture.works.at(work).player = unit.owner;
    TryPlaceHeroEpic(&unit, work);
}

// Linux XP2 RVA 0x265a0a0
void Manager::ConsiderAntiquitySite(c6::world::EventChoices& choices, PlotCoord center,
                                    const Map::Plot& plot) const {
    const auto& rules = archaeology->harvest.build.yields;
    const auto& tile = rules.plots.at(plot.index);
    if (tile.impassable || stats::IsMountain(tile) || tile.IsWater(rules.defs) ||
        tile.IsCity(rules.defs) || tile.resource != -1) return;
    const auto distance = rules.map.GetPlotDistance(center, plot.location);
    choices.weights.push_back({plot.index, std::max(0, 10 - distance)});
}

// Linux XP2 RVA 0x2658020
void Manager::CreateHeroAntiquitySite(Int player, Int hero, PlotCoord center) {
    const auto row = classes.find(hero);
    if (row == classes.end() || !row->second.artifact_hash || !archaeology) return;
    const auto& map = archaeology->harvest.build.yields.map;
    auto location = center;
    c6::world::EventChoices choices;
    map.IterateNeighbors(center, 10, [&](const Map::Plot* plot) {
        ConsiderAntiquitySite(choices, center, *plot);
    });
    if (!choices.weights.empty()) {
        const auto selected = choices.ChooseByWeight(game(*this).gameplay);
        if (const auto* plot = map.GetPlot(selected)) location = plot->location;
    }
    if (archaeology->CreateCustomAntiquitySite(5, player, location))
        if (const auto* plot = map.GetPlot(location))
            archaeology->plot_override[plot->index] = *row->second.artifact_hash;
}

// Low-lifespan notices and logging are presentation only.
// Linux XP2 RVA 0x2656d80
void Manager::OnUnitPropertyChanged(Unit* unit, std::uint32_t key) const {
    if (!unit || !RosterHero{unit}.IsHero() || key != lifespan) return;
    const auto& properties = unit->GetDynamicProperties();
    const auto it = properties.find(lifespan);
    if (it != properties.end() && it->second.AsInt() == 0)
        game(*this).GetSignals().hero_expired.Emit(unit, unit->hero_class);
}

// If both units are heroes, XP2 considers only the attacker.
// Linux XP2 RVA 0x2657100
void Manager::OnCombatOcurred(const ranged_operations::Results& result) const {
    using ranged_operations::Slot;
    const auto* source = result.GetUnit(Slot::attacker);
    const auto* target = result.GetUnit(Slot::defender);
    if (!source || !target) return;
    auto* hero = &source->xp.state.unit;
    auto* other = &target->xp.state.unit;
    auto slot = Slot::defender;
    if (!RosterHero{hero}.IsHero()) {
        if (!RosterHero{other}.IsHero()) return;
        std::swap(hero, other);
        slot = Slot::attacker;
    }
    const Int final_damage = result.GetFinalDamageTo(slot);
    const Int damage = result.GetDamageTo(slot);
    if (!hero->health.IsDead() && other->health.IsDead()) {
        const auto& properties = hero->GetDynamicProperties();
        const auto ability = properties.find(0xf989c41b);
        if (ability == properties.end()) return;
        const auto& value = ability->second;
        if (!value) return;
        if (CanResurrectKill(hero, other))
            ResurrectKill(hero, other, result.GetLocation(), final_damage - damage);
    } else if (hero->health.IsDead()) {
        game(*this).GetSignals().hero_expired.Emit(hero, hero->hero_class);
    }
}

// Linux XP2 RVA 0x2656bb0
void Manager::OnUnitDestroyed(Unit* unit) {
    if (!unit || !RosterHero{unit}.IsHero() || unit->type == -1) return;
    const auto origin = RosterHero{unit}.GetOriginCityID();
    const auto hero = unit->hero_class, type = unit->type, owner = unit->owner;
    const auto location = unit->operations.location;
    if (players.at(owner).stats.GetNumUnitsConstructed(type) == 1) {
        CreateHeroEpicGreatWork(*unit);
        CreateHeroAntiquitySite(owner, hero, location);
    }
    if (!origin.IsValid()) return;
    auto* city = FindCity(origin.owner, origin.id);
    if (city && !city->gold.IsUnitFaithPurchaseEnabled(type))
        city->gold.SetUnitFaithPurchaseEnabled(type, true);
}

// Linux XP2 RVA 0x2658ed0
bool Manager::CreateHero(Int player, Int hero, PlotCoord location, Int building) {
    if (!IsAllowedToUse(player) || player == -1 || !world || !players.contains(player)) return false;
    const auto type = GetHeroClassUnitType(hero);
    if (!contains(world->cities.grants.types, type)) return false;
    auto& state = game(*this);
    const auto* plot = state.map ? state.map->GetPlot(location) : nullptr;
    if (!plot) return false;
    const auto key = world->cities.plots.at(plot->index).purchased;
    if (!key || key->owner == -1 || key->id == UINT32_MAX) return false;
    auto* city = world->Find(*key);
    SetHeroClaimPlayer(hero, player);
    // The claim and building changes survive a failed unit allocation.
    if (!city) return false;
    city->properties[city_hero].Set(hero);
    const auto& effects = city->queue.effects;
    if (const auto* buildings = effects.buildings) {
        const Int replacement = buildings->player ? buildings->player->GetBuildBuilding(building)
            : buildings->build_building ? buildings->build_building(building) : building;
        if (replacement != -1) {
            const auto* rules = buildings->slot_rules;
            if (!rules && world->culture) rules = &world->culture->rules;
            if (!rules) throw std::logic_error("hero building needs Great Work rules");
            world->GreatWorks(*city).ChangeExtraGreatWorkSlots(replacement, hero_slot, 2, *rules);
            if (contains(buildings->definitions, replacement) && name_override)
                name_override(*city, replacement, hero);
        }
    }
    if (!effects.units || !effects.units->creation ||
        !effects.units->creation->CreateUnit(effects.units, effects.districts, type, location, 0, false))
        return false;

    const auto project = classes.at(hero).project;
    for (const auto id : state.GetAliveMajorIDs()) {
        if (!players.contains(id)) continue;
        auto& owner = players.at(id);
        owner.RebuildHeroDiscoveryOrder();
        if (project == -1) continue;
        const ProductionItem item{ProductionKind::project, project};
        const auto roster = world->cities.players.find(id);
        if (roster != world->cities.players.end()) {
            for (auto& [city_id, record] : roster->second.cities) {
                auto& queue = record.queue;
                if (!queue.HasProductionProgress(item)) continue;
                const auto product = static_cast<Int>(
                    (std::int64_t{whole(queue.GetProgress(item))} * whole(lost_claim_percent)) >> 8);
                const auto salvage = static_cast<Int>(std::int64_t{product} * 256 / whole(100));
                owner.grants.RemoveProject(queue, project);
                if (id == player || salvage <= 0) continue;
                const auto active = state.turn_state(id).IsTurnActive();
                const auto rules = active && queue.Front() && queue.effects.rules_for
                    ? queue.effects.rules_for(*queue.Front()) : ProductionRules{};
                queue.AddSalvageProgress(rules, salvage, active ? ProductionOwnerTurn::active
                                                               : ProductionOwnerTurn::inactive);
                if (salvage_notice) salvage_notice(record, hero, salvage >> 8);
            }
        }
        owner.grants.RemoveSpecialAllowedProject(project);
    }
    return true;
}

} // namespace heroes
} // namespace c6

namespace c6::heroes {

// Linux XP2 RVA 0x2655220
void Manager::Initialize(city_transfer::World& parent) {
    auto& roster = parent.cities.grants;
    if (roster.hero_manager && roster.hero_manager != this)
        throw std::logic_error("another hero manager owns the roster");
    world = &parent;
    roster.hero_manager = this;
    archive_id = NotificationTarget{-1, 0x5a, 0}.GetBits();
    Reset(threshold);
    SubscribeToSignals();
}

// Linux XP2 RVA 0x2655da0
void Manager::Uninitialize() {
    archive_id = UINT32_MAX;
    claimants.clear();
    valid.clear();
    UnsubscribeFromSignals();
    if (world && world->cities.grants.hero_manager == this)
        world->cities.grants.hero_manager = nullptr;
}

// Linux XP2 RVA 0x2655360
void Manager::SubscribeToSignals() {
    if (!world || !IsActive()) return;
    auto& s = game(*this).GetSignals();
    UnsubscribeFromSignals();
    auto listen = [this](auto& signal, auto fn) { handles.emplace_back(signal.Subscribe(fn)); };
    listen(s.game_started, [this] { OnGameStarted(); });
    listen(s.unit_initialized, [this](Unit* unit, const CityRecord* city) {
        OnUnitInitialized(unit, city ? FindCity(city->GetOwner(), city->key.id) : nullptr);
    });
    listen(s.unit_destroyed, [this](const Unit* unit) {
        if (unit) OnUnitDestroyed(world->cities.grants.players.at(unit->owner).FindByID(unit->id));
    });
    listen(s.unit_trigger_goody_hut, [this](const Unit* unit, Int hut) {
        if (const auto* rules = world->cities.yield_rules) OnUnitTriggerGoodyHut(unit, hut, *rules);
    });
    listen(s.unit_property_changed, [this](Unit* unit, auto key) { OnUnitPropertyChanged(unit, key); });
    listen(s.encounter_unit, [this](Int player, Int type) { OnEncounterUnit(player, type); });
    listen(s.gave_influence_token, [this](Int from, Int to, Int count, Int, bool) {
        auto& state = game(*this);
        if (contains(state.players, from) && contains(state.players, to))
            OnPlayerGaveInfluenceToken(state.GetPlayer(from), state.GetPlayer(to), count);
    });
    listen(s.city_conquered, [this](Int, const CityRecord* city) {
        if (city) OnCityConquered(FindCity(city->GetOwner(), city->key.id));
    });
    listen(s.combat_occurred, [this](const auto& results) { OnCombatOcurred(results); });
    listen(s.player_era_changed, [this](Int id, Int, Int) { OnPlayerChangedEra(id); });
    listen(s.tech_researched, [this](Int id, Int) {
        if (players.contains(id)) OnTechnologyResearched(&players.at(id));
    });
    listen(s.district_constructed, [this](const DistrictWork* district, bool) {
        if (!district) return;
        if (district->state.owner) OnDistrictConstructed(*district->state.owner);
        else if (const auto* rules = world->cities.yield_rules) OnDistrictConstructed(district->GetOwner(*rules));
    });
    // Artifact extraction only logs. The faith-purchase listener only sends notices.
    listen(s.find_wonder, [this](Int id, Int feature, PlotCoord) { OnFindWonder(id, feature); });
    listen(s.find_new_continent, [this](Int id, Int continent) { OnFindNewContinent(id, continent); });
    listen(s.unit_find_wonder, [this](const Unit* unit, Int feature, PlotCoord p) { OnUnitFindWonder(unit, feature, p); });
    listen(s.unit_find_new_continent, [this](const Unit* unit, Int continent) { OnUnitFindNewContinent(unit, continent); });
}

// Linux XP2 RVA 0x2655df0
void Manager::UnsubscribeFromSignals() {
    for (auto& release : handles) release();
    handles.clear();
}

// Linux XP2 RVA 0x269b9a0
void Player::Initialize(initialization::Player& parent) {
    if (&parent != &grants.player || &game(manager).players.at(id) != &parent)
        throw std::invalid_argument("heroes require their owning player");
    archive_id = parent.IsParticipant()
        ? NotificationTarget{static_cast<std::int16_t>(id), 0x5b, 0}.GetBits() : UINT32_MAX;
    Reset();
    if (!IsAllowedToUse()) return;
    SubscribeToSignals();
    const Int index = ProjectDefinitions{manager.projects}.FindIndex("PROJECT_DISCOVER_NEXT_HERO");
    if (index != -1) discovery_project = index;
}

// Linux XP2 RVA 0x269bb90
void Player::SubscribeToSignals() {
    if (!manager.world || !IsAllowedToUse()) return;
    auto& s = game(manager).GetSignals();
    UnsubscribeFromSignals();
    handles.emplace_back(s.player_initialized.Subscribe([this](auto* player) { OnPlayerInitialized(player); }));
    handles.emplace_back(s.player_property_changed.Subscribe(
        [this](auto* player, auto key, Int delta) { OnPlayerPropertyChanged(player, key, delta); }));
    handles.emplace_back(s.city_property_changed.Subscribe(
        [this](auto* city, auto key, Int delta) { OnCityPropertyChanged(city, key, delta); }));
    handles.emplace_back(s.building_constructed.Subscribe(
        [this](auto* city, Int type, Int plot, bool original) { OnBuildingConstructed(city, type, plot, original); }));
}

// Linux XP2 RVA 0x269bdb0
void Player::Uninitialize() {
    archive_id = UINT32_MAX;
    discovered.clear();
    influence_chance.clear();
    suzerain_count.clear();
    order.clear();
    claims.clear();
    UnsubscribeFromSignals();
}

// Linux XP2 RVA 0x269be30
void Player::UnsubscribeFromSignals() {
    for (auto& release : handles) release();
    handles.clear();
}

// Linux XP2 RVA 0x269da30
void Player::OnPlayerInitialized(initialization::Player* player) {
    if (player == &grants.player && IsAllowedToUse() && order.empty()) RebuildHeroDiscoveryOrder();
}

// Linux XP2 RVA 0x269de80
void Player::OnBuildingConstructed(CityRecord* city, Int building, Int, bool) {
    if (!city || city->GetOwner() != id || building == -1 || discovery_project == -1) return;
    const auto* def = ProjectDefinitions::At(manager.projects, discovery_project);
    if (def && def->required_building == building) RefreshHeroDiscoveryProject();
}

static void change_lifespan(Player& player, Int delta, const CityRecord* city) {
    auto& manager = player.manager;
    auto& roster = manager.world->cities.grants;
    if (!roster.players.contains(player.id)) return;
    for (auto& [key, unit] : roster.players.at(player.id).units) {
        if (!RosterHero{&unit}.IsHero()) continue;
        if (city) {
            const auto hero = manager.GetUnitHeroClassType(unit.type);
            if (hero == -1 || manager.GetHeroOriginCityID(hero) != city->GetComponentID()) continue;
        }
        const auto base = whole(roster.GetUnitBaseLifespan(unit.type));
        const auto amount = static_cast<Int>(std::int64_t{base} * whole(delta) / whole(100));
        const auto turns = property(unit.properties, lifespan);
        if (!turns) continue;
        unit.lifespan = add_strength(turns, amount >> 8);
        unit.EditDynamicProperties()[lifespan].Set(*unit.lifespan);
        roster.game.GetSignals().unit_property_changed.Emit(&unit, lifespan);
    }
}

// Linux XP2 RVA 0x269da70
void Player::OnPlayerPropertyChanged(const initialization::Player* player, std::uint32_t key, Int delta) {
    if (player && player->GetID() == id && key == 0x625f6199) change_lifespan(*this, delta, nullptr);
}

// Linux XP2 RVA 0x269dc40
void Player::OnCityPropertyChanged(const CityRecord* city, std::uint32_t key, Int delta) {
    if (city && city->GetOwner() == id && key == 0xabe36d13) change_lifespan(*this, delta, city);
}

// Linux XP2 RVA 0x26585d0
void Manager::OnPlayerGaveInfluenceToken(const initialization::Player* from,
                                         const initialization::Player* to, Int count) {
    if (!from || !to || count <= 0 || !game(*this).IsMajor(from->GetID())) return;
    if (auto it = players.find(from->GetID()); it != players.end())
        it->second.InfluenceCityStateAttemptDiscoverHero(to, false);
}

// Linux XP2 RVA 0x269cf90
Int Player::InfluenceCityStateAttemptDiscoverHero(const initialization::Player* to, bool force) {
    if (!to || std::uint32_t(to->GetID()) >= 64 || !CanDiscoverHeroes()) return -1;
    auto& state = game(manager);
    if (grants.player.IsAI(state.config) && (!manager.attempt || !manager.attempt(id))) return -1;
    const auto target = to->GetID();
    const auto* orders = state.GetSignals().envoys;
    if (!orders) throw std::logic_error("hero discovery requires live influence");
    bool first = false;
    if (orders->GetSuzerain(target) == id && contains(suzerain_count, target)) {
        auto& count = suzerain_count[target];
        count = add_strength(count, 1);
        first = count == 1;
    }
    if (!force) {
        Int roll = chance(*this, first ? manager.suzerain_percent : manager.influence_percent);
        if (!first) {
            auto& progress = influence_chance.at(target);
            roll = add_strength(whole(progress), roll);
            progress = roll >> 8;
        }
        if (roll < whole(100) && (roll >> 8) < state.gameplay.Get(100)) return -1;
    }
    const auto hero = discover_next(*this, {first ? 4 : 3, target});
    if (hero != -1 && !first && !force) influence_chance.at(target) = 0;
    return hero;
}

static void discovery_gold(Manager& manager, const Unit* unit, std::uint32_t key) {
    if (!unit || unit->hero_class == -1) return;
    const auto amount = property(unit->GetDynamicProperties(), key);
    if (amount <= 0) return;
    auto& cities = manager.world->cities;
    const auto* rules = cities.yield_rules;
    if (!rules) throw std::logic_error("hero discovery requires yield definitions");
    const auto& types = rules->defs.types;
    cities.grants.GrantYield(unit->owner, types.gold, whole(amount), types);
}

// Linux XP2 RVA 0x2657600
void Manager::OnUnitFindWonder(const Unit* unit, Int, PlotCoord) {
    discovery_gold(*this, unit, 0x78610348);
}

// Linux XP2 RVA 0x2657720
void Manager::OnUnitFindNewContinent(const Unit* unit, Int) {
    discovery_gold(*this, unit, 0x3f3a5b90);
}

// Linux XP2 RVA 0x2658660
bool Manager::CanResurrectKill(const Unit* hero, const Unit* victim) const {
    if (!hero || !victim) return false;
    const auto& grants = world->cities.grants;
    if (grants.players.at(hero->owner).movement.units.at(hero->id).GetDomain() !=
        grants.players.at(victim->owner).movement.units.at(victim->id).GetDomain() ||
        victim->hero_class != -1 || victim->IsGreatPerson()) return false;
    const auto* def = victim->GetDefinition(grants);
    if (!def || def->promotion_class.empty()) return true;
    const auto hash = initialization::MakeHash(def->promotion_class.c_str());
    return hash != 0xf3d8b4e2 && hash != 0x0d3ca786;
}

// Linux XP2 RVA 0x26586f0
void Manager::ResurrectKill(const Unit* hero, const Unit* victim, PlotCoord location, Int damage) const {
    if (!hero || !victim || hero->hero_class == -1) return;
    const auto& props = hero->GetDynamicProperties();
    const auto found = props.find(0xf989c41b);
    if (found == props.end() || !found->second) return;
    const auto owner = hero->owner, type = victim->type;
    auto& grants = world->cities.grants;
    auto* unit = grants.InitUnit(owner, type, initialization::invalid);
    const auto zombie = grants.FindIndex("UNIT_MODE_ZOMBIE");
    if (!unit) return;
    grants.Set(*unit, location, 0, 0);
    if (type == zombie && damage >= 0) {
        auto* roster = grants.game.players.at(owner).roster;
        if (!roster || !roster->manager.unit_end) throw std::logic_error("zombie requires health effects");
        unit->health.SetDamage(damage, *roster->manager.unit_end);
    }
    auto& player = grants.players.at(owner);
    player.movement.RestoreUnitMovement(unit->id, grants.reports);
    const auto& moving = player.movement.units.at(unit->id);
    players.at(owner).stats.UnitConstructed({unit->health, type, moving.domain, moving.ranged_combat,
        moving.bombard_combat, unit->hero_ranged_modifier, 0, unit->levied, unit->military_formation == -1});
}

// XP2 pending 0x2654b60
const GameCore::Game::HeroesManager & Manager::Get() {
    /* XP2 assembly
    0x2654b60: push   rax
    0x2654b61: call   1dfea70 <GameCore::Game::GetInstance()@plt>
    0x2654b66: lea    rdi,[rax+0x8]
    0x2654b6a: mov    rax,QWORD PTR [rip+0x14c3bb7]        # 3b18728 <GameCore::Game::HeroesManager::ms_uiComponentIndex-0xe7588>
    0x2654b71: mov    esi,DWORD PTR [rax]
    0x2654b73: call   1f74b70 <CoreComponentContainer<GameCore::Game::Component::IInstance>::GetComponentByIndex(unsigned int) const@plt>
    0x2654b78: pop    rcx
    0x2654b79: ret
    */
    ::xp2::unimplemented(0x2654b60);
}

// XP2 pending 0x2654c20
GameCore::Game::HeroesManager * Manager::CreateComponent() {
    /* XP2 assembly
    0x2654c20: push   rbp
    0x2654c21: push   r14
    0x2654c23: push   rbx
    0x2654c24: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2654c29: mov    ebp,eax
    0x2654c2b: lea    rdx,[rip+0x89c65e]        # 2ef1290 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x70>
    0x2654c32: mov    edi,0x248
    0x2654c37: mov    ecx,0x65
    0x2654c3c: mov    r8d,0x33
    0x2654c42: xor    r9d,r9d
    0x2654c45: mov    esi,ebp
    0x2654c47: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2654c4c: mov    rbx,rax
    0x2654c4f: mov    rdi,rbx
    0x2654c52: call   1f23400 <GameCore::Game::HeroesManager::HeroesManager()@plt>
    0x2654c57: mov    rax,rbx
    0x2654c5a: pop    rbx
    0x2654c5b: pop    r14
    0x2654c5d: pop    rbp
    0x2654c5e: ret
    0x2654c5f: mov    r14,rax
    0x2654c62: lea    rdx,[rip+0x89c627]        # 2ef1290 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x70>
    0x2654c69: mov    ecx,0x65
    0x2654c6e: mov    r8d,0x33
    0x2654c74: xor    r9d,r9d
    0x2654c77: mov    rdi,rbx
    0x2654c7a: mov    esi,ebp
    0x2654c7c: call   1e29870 <operator delete(void*, int, char const*, int, int, int)@plt>
    0x2654c81: mov    rdi,r14
    0x2654c84: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2654c20);
}

// XP2 pending 0x2654c90
void Manager::Construct() {
    /* XP2 assembly
    0x2654c90: push   rbp
    0x2654c91: push   r15
    0x2654c93: push   r14
    0x2654c95: push   r13
    0x2654c97: push   r12
    0x2654c99: push   rbx
    0x2654c9a: sub    rsp,0xb8
    0x2654ca1: mov    rbx,rdi
    0x2654ca4: call   1f9d0c0 <GameCore::Game::Component::IInstance::IInstance()@plt>
    0x2654ca9: mov    rax,QWORD PTR [rip+0x14c3068]        # 3b17d18 <vtable for GameCore::Game::HeroesManager+0x6d438>
    0x2654cb0: add    rax,0x10
    0x2654cb4: mov    QWORD PTR [rbx],rax
    0x2654cb7: lea    rsi,[rip+0x89c621]        # 2ef12df <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0xbf>
    0x2654cbe: lea    rdi,[rsp+0x8]
    0x2654cc3: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2654cc8: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x2654ccd: lea    rbp,[rbx+0x18]
    0x2654cd1: lea    rdx,[rsp+0x8]
    0x2654cd6: mov    rdi,rbp
    0x2654cd9: mov    rsi,rbx
    0x2654cdc: mov    rcx,rax
    0x2654cdf: call   1f15d30 <FAutoArchiveClassContainer<GameCore::Game::HeroesManager>::FAutoArchiveClassContainer(GameCore::Game::HeroesManager&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x2654ce4: lea    rdi,[rsp+0x8]
    0x2654ce9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2654cee: lea    rsi,[rip+0x89c5fe]        # 2ef12f3 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0xd3>
    0x2654cf5: lea    rdi,[rsp+0x8]
    0x2654cfa: mov    QWORD PTR [rsp+0xb0],rbp
    0x2654d02: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2654d07: lea    r14,[rbx+0xb0]
    0x2654d0e: lea    rsi,[rsp+0x8]
    0x2654d13: mov    rdi,r14
    0x2654d16: mov    rdx,rbp
    0x2654d19: call   1e55df0 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::HeroesManager>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2654d1e: lea    rdi,[rsp+0x8]
    0x2654d23: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2654d28: lea    rsi,[rip+0x89c5d9]        # 2ef1308 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0xe8>
    0x2654d2f: lea    rdi,[rsp+0x8]
    0x2654d34: mov    QWORD PTR [rsp+0xa8],r14
    0x2654d3c: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x2654d41: lea    r15,[rbx+0xe0]
    0x2654d48: lea    rsi,[rsp+0x8]
    0x2654d4d: mov    rdi,r15
    0x2654d50: mov    rdx,rbp
    0x2654d53: call   1e854f0 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Game::HeroesManager>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x2654d58: lea    rdi,[rsp+0x8]
    0x2654d5d: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2654d62: lea    r12,[rbx+0x110]
    0x2654d69: mov    rdi,r12
    0x2654d6c: mov    QWORD PTR [rsp+0xa0],r15
    0x2654d74: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654d79: lea    r13,[rbx+0x120]
    0x2654d80: mov    rdi,r13
    0x2654d83: mov    QWORD PTR [rsp+0x98],r12
    0x2654d8b: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654d90: lea    rdi,[rbx+0x130]
    0x2654d97: mov    QWORD PTR [rsp+0x88],rdi
    0x2654d9f: mov    QWORD PTR [rsp+0x90],r13
    0x2654da7: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654dac: lea    rdi,[rbx+0x140]
    0x2654db3: mov    QWORD PTR [rsp+0x80],rdi
    0x2654dbb: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654dc0: lea    rdi,[rbx+0x150]
    0x2654dc7: mov    QWORD PTR [rsp+0x78],rdi
    0x2654dcc: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654dd1: lea    rdi,[rbx+0x160]
    0x2654dd8: mov    QWORD PTR [rsp+0x70],rdi
    0x2654ddd: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654de2: lea    rdi,[rbx+0x170]
    0x2654de9: mov    QWORD PTR [rsp+0x68],rdi
    0x2654dee: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654df3: lea    rdi,[rbx+0x180]
    0x2654dfa: mov    QWORD PTR [rsp+0x60],rdi
    0x2654dff: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e04: lea    rdi,[rbx+0x190]
    0x2654e0b: mov    QWORD PTR [rsp+0x58],rdi
    0x2654e10: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e15: lea    rdi,[rbx+0x1a0]
    0x2654e1c: mov    QWORD PTR [rsp+0x50],rdi
    0x2654e21: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e26: lea    rdi,[rbx+0x1b0]
    0x2654e2d: mov    QWORD PTR [rsp+0x48],rdi
    0x2654e32: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e37: lea    rdi,[rbx+0x1c0]
    0x2654e3e: mov    QWORD PTR [rsp+0x40],rdi
    0x2654e43: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e48: lea    rdi,[rbx+0x1d0]
    0x2654e4f: mov    QWORD PTR [rsp+0x38],rdi
    0x2654e54: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e59: lea    rdi,[rbx+0x1e0]
    0x2654e60: mov    QWORD PTR [rsp+0x30],rdi
    0x2654e65: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e6a: lea    rdi,[rbx+0x1f0]
    0x2654e71: mov    QWORD PTR [rsp+0x28],rdi
    0x2654e76: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e7b: lea    r15,[rbx+0x200]
    0x2654e82: mov    rdi,r15
    0x2654e85: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e8a: lea    r12,[rbx+0x210]
    0x2654e91: mov    rdi,r12
    0x2654e94: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654e99: lea    r14,[rbx+0x220]
    0x2654ea0: mov    rdi,r14
    0x2654ea3: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654ea8: lea    r13,[rbx+0x230]
    0x2654eaf: mov    rdi,r13
    0x2654eb2: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x2654eb7: mov    DWORD PTR [rbx+0x240],0xa
    0x2654ec1: lea    rdi,[rip+0x842ef5]        # 2e97dbd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x268d>
    0x2654ec8: call   1f837f0 <GameCore::Utilities::MakeHash(char const*)@plt>
    0x2654ecd: mov    DWORD PTR [rbx+0x244],eax
    0x2654ed3: add    rsp,0xb8
    0x2654eda: pop    rbx
    0x2654edb: pop    r12
    0x2654edd: pop    r13
    0x2654edf: pop    r14
    0x2654ee1: pop    r15
    0x2654ee3: pop    rbp
    0x2654ee4: ret
    0x2654ee5: mov    rbp,rax
    0x2654ee8: mov    rdi,r13
    0x2654eeb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654ef0: jmp    2654ef5
    0x2654ef2: mov    rbp,rax
    0x2654ef5: mov    rdi,r14
    0x2654ef8: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654efd: jmp    2654f02
    0x2654eff: mov    rbp,rax
    0x2654f02: mov    rdi,r12
    0x2654f05: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f0a: jmp    2654f0f
    0x2654f0c: mov    rbp,rax
    0x2654f0f: mov    rdi,r15
    0x2654f12: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f17: jmp    2654f1c
    0x2654f19: mov    rbp,rax
    0x2654f1c: mov    rdi,QWORD PTR [rsp+0x28]
    0x2654f21: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f26: mov    rdi,QWORD PTR [rsp+0x30]
    0x2654f2b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f30: mov    rdi,QWORD PTR [rsp+0x38]
    0x2654f35: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f3a: mov    rdi,QWORD PTR [rsp+0x40]
    0x2654f3f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f44: mov    rdi,QWORD PTR [rsp+0x48]
    0x2654f49: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f4e: mov    rdi,QWORD PTR [rsp+0x50]
    0x2654f53: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f58: mov    rdi,QWORD PTR [rsp+0x58]
    0x2654f5d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f62: mov    rdi,QWORD PTR [rsp+0x60]
    0x2654f67: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f6c: mov    rdi,QWORD PTR [rsp+0x68]
    0x2654f71: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f76: mov    rdi,QWORD PTR [rsp+0x70]
    0x2654f7b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f80: mov    rdi,QWORD PTR [rsp+0x78]
    0x2654f85: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f8a: mov    rdi,QWORD PTR [rsp+0x80]
    0x2654f92: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654f97: mov    rdi,QWORD PTR [rsp+0x88]
    0x2654f9f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654fa4: mov    rdi,QWORD PTR [rsp+0x90]
    0x2654fac: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654fb1: mov    rdi,QWORD PTR [rsp+0x98]
    0x2654fb9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2654fbe: mov    rdi,QWORD PTR [rsp+0xa0]
    0x2654fc6: call   1fa4c20 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Game::HeroesManager>::~FAutoVariable()@plt>
    0x2654fcb: mov    rdi,QWORD PTR [rsp+0xa8]
    0x2654fd3: call   1f462b0 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::HeroesManager>::~FAutoVariable()@plt>
    0x2654fd8: mov    rdi,QWORD PTR [rsp+0xb0]
    0x2654fe0: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x2654fe5: mov    rdi,rbx
    0x2654fe8: call   1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    0x2654fed: mov    rdi,rbp
    0x2654ff0: call   1f76d40 <_Unwind_Resume@plt>
    0x2654ff5: mov    rbp,rax
    0x2654ff8: jmp    2654f26
    0x2654ffd: mov    rbp,rax
    0x2655000: jmp    2654f30
    0x2655005: mov    rbp,rax
    0x2655008: jmp    2654f3a
    0x265500d: mov    rbp,rax
    0x2655010: jmp    2654f44
    0x2655015: mov    rbp,rax
    0x2655018: jmp    2654f4e
    0x265501d: mov    rbp,rax
    0x2655020: jmp    2654f58
    0x2655025: mov    rbp,rax
    0x2655028: jmp    2654f62
    0x265502d: mov    rbp,rax
    0x2655030: jmp    2654f6c
    0x2655035: mov    rbp,rax
    0x2655038: jmp    2654f76
    0x265503d: mov    rbp,rax
    0x2655040: jmp    2654f80
    0x2655045: mov    rbp,rax
    0x2655048: jmp    2654f8a
    0x265504d: mov    rbp,rax
    0x2655050: jmp    2654f97
    0x2655055: mov    rbp,rax
    0x2655058: jmp    2654fa4
    0x265505d: mov    rbp,rax
    0x2655060: jmp    2654fb1
    0x2655065: mov    rbp,rax
    0x2655068: jmp    2654fbe
    0x265506d: mov    rbp,rax
    0x2655070: lea    rdi,[rsp+0x8]
    0x2655075: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x265507a: jmp    2654fcb
    0x265507f: mov    rbp,rax
    0x2655082: jmp    2654fcb
    0x2655087: mov    rbp,rax
    0x265508a: lea    rdi,[rsp+0x8]
    0x265508f: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2655094: jmp    2654fd8
    0x2655099: mov    rbp,rax
    0x265509c: jmp    2654fd8
    0x26550a1: mov    rbp,rax
    0x26550a4: jmp    2654fe5
    0x26550a9: mov    rbp,rax
    0x26550ac: lea    rdi,[rsp+0x8]
    0x26550b1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x26550b6: jmp    2654fe5
    */
    ::xp2::unimplemented(0x2654c90);
}

// XP2 pending 0x26550c0
// XP2 pending 0x26551e0
void Manager::Destruct() {
    /* XP2 assembly
    0x26550c0: push   rbx
    0x26550c1: mov    rbx,rdi
    0x26550c4: mov    rax,QWORD PTR [rip+0x14c2c4d]        # 3b17d18 <vtable for GameCore::Game::HeroesManager+0x6d438>
    0x26550cb: add    rax,0x10
    0x26550cf: mov    QWORD PTR [rbx],rax
    0x26550d2: lea    rdi,[rbx+0x230]
    0x26550d9: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26550de: lea    rdi,[rbx+0x220]
    0x26550e5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26550ea: lea    rdi,[rbx+0x210]
    0x26550f1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26550f6: lea    rdi,[rbx+0x200]
    0x26550fd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655102: lea    rdi,[rbx+0x1f0]
    0x2655109: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x265510e: lea    rdi,[rbx+0x1e0]
    0x2655115: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x265511a: lea    rdi,[rbx+0x1d0]
    0x2655121: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655126: lea    rdi,[rbx+0x1c0]
    0x265512d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655132: lea    rdi,[rbx+0x1b0]
    0x2655139: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x265513e: lea    rdi,[rbx+0x1a0]
    0x2655145: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x265514a: lea    rdi,[rbx+0x190]
    0x2655151: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655156: lea    rdi,[rbx+0x180]
    0x265515d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655162: lea    rdi,[rbx+0x170]
    0x2655169: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x265516e: lea    rdi,[rbx+0x160]
    0x2655175: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x265517a: lea    rdi,[rbx+0x150]
    0x2655181: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655186: lea    rdi,[rbx+0x140]
    0x265518d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2655192: lea    rdi,[rbx+0x130]
    0x2655199: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x265519e: lea    rdi,[rbx+0x120]
    0x26551a5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26551aa: lea    rdi,[rbx+0x110]
    0x26551b1: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x26551b6: lea    rdi,[rbx+0xe0]
    0x26551bd: call   1fa4c20 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Game::HeroesManager>::~FAutoVariable()@plt>
    0x26551c2: lea    rdi,[rbx+0xb0]
    0x26551c9: call   1f462b0 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Game::HeroesManager>::~FAutoVariable()@plt>
    0x26551ce: lea    rdi,[rbx+0x18]
    0x26551d2: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x26551d7: mov    rdi,rbx
    0x26551da: pop    rbx
    0x26551db: jmp    1e73730 <GameCore::Game::Component::IInstance::~IInstance()@plt>
    */
    /* XP2 assembly
    0x26551e0: push   rbx
    0x26551e1: mov    rbx,rdi
    0x26551e4: call   1f6e030 <GameCore::Game::HeroesManager::~HeroesManager()@plt>
    0x26551e9: mov    rdi,rbx
    0x26551ec: pop    rbx
    0x26551ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    ::xp2::unimplemented(0x26550c0);
}

// XP2 pending 0x2655c50
void Manager::InitializeLogging() {
    /* XP2 assembly
    0x2655c50: push   r15
    0x2655c52: push   r14
    0x2655c54: push   rbx
    0x2655c55: sub    rsp,0x10
    0x2655c59: lea    rsi,[rip+0x89b6e7]        # 2ef1347 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x127>
    0x2655c60: mov    r14,rsp
    0x2655c63: mov    rdi,r14
    0x2655c66: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2655c6b: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2655c70: mov    rbx,rax
    0x2655c73: mov    rax,QWORD PTR [rbx]
    0x2655c76: mov    r15,QWORD PTR [rax+0x40]
    0x2655c7a: mov    rdi,r14
    0x2655c7d: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2655c82: lea    rdx,[rip+0x89bb43]        # 2ef17cc <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x5ac>
    0x2655c89: mov    esi,0x5ed607b8
    0x2655c8e: xor    ecx,ecx
    0x2655c90: mov    rdi,rbx
    0x2655c93: mov    r8,rax
    0x2655c96: call   r15
    0x2655c99: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2655c9e: mov    rcx,QWORD PTR [rax]
    0x2655ca1: mov    esi,0x5ed607b8
    0x2655ca6: mov    edx,0x1
    0x2655cab: mov    rdi,rax
    0x2655cae: call   QWORD PTR [rcx+0x28]
    0x2655cb1: lea    rsi,[rip+0x89b6eb]        # 2ef13a3 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x183>
    0x2655cb8: mov    rdi,rsp
    0x2655cbb: call   1e75a60 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator=(char const*)@plt>
    0x2655cc0: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2655cc5: mov    rbx,rax
    0x2655cc8: mov    rax,QWORD PTR [rbx]
    0x2655ccb: mov    r14,QWORD PTR [rax+0x40]
    0x2655ccf: mov    rdi,rsp
    0x2655cd2: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2655cd7: lea    rdx,[rip+0x89bb7a]        # 2ef1858 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x638>
    0x2655cde: mov    esi,0x3eb5a126
    0x2655ce3: xor    ecx,ecx
    0x2655ce5: mov    rdi,rbx
    0x2655ce8: mov    r8,rax
    0x2655ceb: call   r14
    0x2655cee: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2655cf3: mov    rcx,QWORD PTR [rax]
    0x2655cf6: mov    esi,0x3eb5a126
    0x2655cfb: mov    edx,0x1
    0x2655d00: mov    rdi,rax
    0x2655d03: call   QWORD PTR [rcx+0x28]
    0x2655d06: lea    rsi,[rip+0x89b6bb]        # 2ef13c8 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x1a8>
    0x2655d0d: lea    rdi,[rsp+0x8]
    0x2655d12: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2655d17: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2655d1c: mov    rbx,rax
    0x2655d1f: mov    rax,QWORD PTR [rbx]
    0x2655d22: mov    r14,QWORD PTR [rax+0x40]
    0x2655d26: lea    rdi,[rsp+0x8]
    0x2655d2b: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2655d30: lea    rdx,[rip+0x89bba5]        # 2ef18dc <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x6bc>
    0x2655d37: mov    esi,0x6f716dad
    0x2655d3c: xor    ecx,ecx
    0x2655d3e: mov    rdi,rbx
    0x2655d41: mov    r8,rax
    0x2655d44: call   r14
    0x2655d47: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2655d4c: mov    rcx,QWORD PTR [rax]
    0x2655d4f: mov    esi,0x6f716dad
    0x2655d54: mov    edx,0x1
    0x2655d59: mov    rdi,rax
    0x2655d5c: call   QWORD PTR [rcx+0x28]
    0x2655d5f: lea    rdi,[rsp+0x8]
    0x2655d64: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2655d69: mov    rdi,rsp
    0x2655d6c: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2655d71: add    rsp,0x10
    0x2655d75: pop    rbx
    0x2655d76: pop    r14
    0x2655d78: pop    r15
    0x2655d7a: ret
    0x2655d7b: jmp    2655d8c
    0x2655d7d: mov    rbx,rax
    0x2655d80: lea    rdi,[rsp+0x8]
    0x2655d85: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2655d8a: jmp    2655d8f
    0x2655d8c: mov    rbx,rax
    0x2655d8f: mov    rdi,rsp
    0x2655d92: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2655d97: mov    rdi,rbx
    0x2655d9a: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2655c50);
}

// XP2 pending 0x2656090
const GameCore::Game::Instance * Manager::GetParent() const {
    /* XP2 assembly
    0x2656090: mov    rax,QWORD PTR [rdi+0x8]
    0x2656094: ret
    */
    ::xp2::unimplemented(0x2656090);
}

// XP2 pending 0x26560a0
GameCore::Game::Instance * Manager::EditParent() {
    /* XP2 assembly
    0x26560a0: mov    rax,QWORD PTR [rdi+0x8]
    0x26560a4: ret
    */
    ::xp2::unimplemented(0x26560a0);
}

// XP2 pending 0x2657370
void Manager::OnArtifactExtracted(GameCore::Unit::Instance * pkUnit, GameCore::Map::Plot::Instance * pkPlot, GameCore::GreatWorkTypes eGreatWork) {
    /* XP2 assembly
    0x2657370: push   rbp
    0x2657371: push   r15
    0x2657373: push   r14
    0x2657375: push   r13
    0x2657377: push   r12
    0x2657379: push   rbx
    0x265737a: sub    rsp,0x98
    0x2657381: mov    ebx,ecx
    0x2657383: mov    r15,rsi
    0x2657386: mov    r14,rdi
    0x2657389: call   1f25880 <GameCore::Definitions::GetGreatWorkDefinitions()@plt>
    0x265738e: mov    rdi,rax
    0x2657391: mov    esi,ebx
    0x2657393: call   1edea40 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::GreatWork>::At(unsigned int) const@plt>
    0x2657398: mov    r13,rax
    0x265739b: test   r13,r13
    0x265739e: je     2657517
    0x26573a4: mov    rdi,r13
    0x26573a7: call   1f45150 <GameCore::Definition::GreatWork::GetGreatWorkObjectReference() const@plt>
    0x26573ac: mov    rdi,rax
    0x26573af: call   1e7abc0 <GameCore::Definition::GreatWorkObjectType::GetCollectionIndex() const@plt>
    0x26573b4: mov    rcx,QWORD PTR [rip+0x14aedd5]        # 3b06190 <GameCore::GREATWORKOBJECT_HERO-0xff360>
    0x26573bb: cmp    eax,DWORD PTR [rcx]
    0x26573bd: jne    2657517
    0x26573c3: call   1ec1aa0 <GameCore::Definitions::GetHeroClassDefinitions()@plt>
    0x26573c8: mov    rbp,rax
    0x26573cb: mov    rdi,rbp
    0x26573ce: call   1e39800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::begin() const@plt>
    0x26573d3: mov    rbx,rax
    0x26573d6: mov    rdi,rbp
    0x26573d9: call   1ebac70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::end() const@plt>
    0x26573de: mov    rbp,rax
    0x26573e1: mov    r12d,0xffffffff
    0x26573e7: cmp    rbx,rbp
    0x26573ea: je     2657447
    0x26573ec: mov    QWORD PTR [rsp+0x10],r15
    0x26573f1: mov    r12,r14
    0x26573f4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2657400: mov    r15,QWORD PTR [rbx]
    0x2657403: mov    rdi,r15
    0x2657406: call   1eada00 <GameCore::Definition::HeroClass::GetArtifactGreatWorkTypeHash() const@plt>
    0x265740b: mov    r14d,eax
    0x265740e: mov    rdi,r13
    0x2657411: call   1e7ebe0 <GameCore::Definition::GreatWork::GetTypeHash() const@plt>
    0x2657416: cmp    r14d,eax
    0x2657419: je     2657434
    0x265741b: add    rbx,0x8
    0x265741f: cmp    rbp,rbx
    0x2657422: jne    2657400
    0x2657424: mov    r14,r12
    0x2657427: mov    r15,QWORD PTR [rsp+0x10]
    0x265742c: mov    r12d,0xffffffff
    0x2657432: jmp    2657447
    0x2657434: mov    rdi,r15
    0x2657437: call   1f87570 <GameCore::Definition::HeroClass::GetCollectionIndex() const@plt>
    0x265743c: mov    r14,r12
    0x265743f: mov    r12d,eax
    0x2657442: mov    r15,QWORD PTR [rsp+0x10]
    0x2657447: lea    rsi,[rip+0x7a5904]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x265744e: mov    rdi,rsp
    0x2657451: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2657456: cmp    r12d,0xffffffff
    0x265745a: je     2657494
    0x265745c: mov    rdi,r13
    0x265745f: call   1e56e60 <GameCore::Definition::GreatWork::GetName() const@plt>
    0x2657464: lea    rdi,[rsp+0x18]
    0x2657469: mov    rsi,rax
    0x265746c: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2657471: lea    rdi,[rsp+0x18]
    0x2657476: call   1e68110 <Localization::String::toUTF8()@plt>
    0x265747b: mov    rcx,rax
    0x265747e: lea    rsi,[rip+0x899ffb]        # 2ef1480 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x260>
    0x2657485: mov    rdi,rsp
    0x2657488: xor    eax,eax
    0x265748a: mov    rdx,rcx
    0x265748d: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2657492: jmp    26574ca
    0x2657494: mov    rdi,r13
    0x2657497: call   1e56e60 <GameCore::Definition::GreatWork::GetName() const@plt>
    0x265749c: lea    rdi,[rsp+0x18]
    0x26574a1: mov    rsi,rax
    0x26574a4: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x26574a9: lea    rdi,[rsp+0x18]
    0x26574ae: call   1e68110 <Localization::String::toUTF8()@plt>
    0x26574b3: mov    rcx,rax
    0x26574b6: lea    rsi,[rip+0x899fda]        # 2ef1497 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x277>
    0x26574bd: mov    rdi,rsp
    0x26574c0: xor    eax,eax
    0x26574c2: mov    rdx,rcx
    0x26574c5: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x26574ca: lea    rdi,[rsp+0x18]
    0x26574cf: call   1e2f960 <Localization::String::~String()@plt>
    0x26574d4: mov    rdi,r15
    0x26574d7: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x26574dc: mov    ebx,eax
    0x26574de: mov    rdi,rsp
    0x26574e1: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x26574e6: lea    rdi,[rsp+0x8]
    0x26574eb: mov    rsi,rax
    0x26574ee: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x26574f3: lea    rcx,[rsp+0x8]
    0x26574f8: mov    rdi,r14
    0x26574fb: mov    esi,r12d
    0x26574fe: mov    edx,ebx
    0x2657500: call   1e5afc0 <GameCore::Game::HeroesManager::LogEvent(GameCore::HeroClassTypes, GameCore::PlayerTypes, String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>) const@plt>
    0x2657505: lea    rdi,[rsp+0x8]
    0x265750a: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x265750f: mov    rdi,rsp
    0x2657512: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2657517: add    rsp,0x98
    0x265751e: pop    rbx
    0x265751f: pop    r12
    0x2657521: pop    r13
    0x2657523: pop    r14
    0x2657525: pop    r15
    0x2657527: pop    rbp
    0x2657528: ret
    0x2657529: jmp    265753c
    0x265752b: jmp    265754d
    0x265752d: mov    rbx,rax
    0x2657530: lea    rdi,[rsp+0x8]
    0x2657535: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x265753a: jmp    2657550
    0x265753c: mov    rbx,rax
    0x265753f: lea    rdi,[rsp+0x18]
    0x2657544: call   1e2f960 <Localization::String::~String()@plt>
    0x2657549: jmp    2657550
    0x265754b: jmp    265754d
    0x265754d: mov    rbx,rax
    0x2657550: mov    rdi,rsp
    0x2657553: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2657558: mov    rdi,rbx
    0x265755b: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2657370);
}

// XP2 pending 0x2657840
void Manager::OnCheckNewFaithPurchases(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xNewFaithTotal, GameCore::FixedPoint xOldFaithTotal) {
    /* XP2 assembly
    0x2657840: push   rbp
    0x2657841: push   r15
    0x2657843: push   r14
    0x2657845: push   r13
    0x2657847: push   r12
    0x2657849: push   rbx
    0x265784a: sub    rsp,0x38
    0x265784e: mov    r14,rcx
    0x2657851: mov    rbp,rdx
    0x2657854: mov    ebx,esi
    0x2657856: cmp    ebx,0xffffffff
    0x2657859: je     26579eb
    0x265785f: mov    esi,ebx
    0x2657861: call   1e4e8c0 <GameCore::Game::HeroesManager::IsAllowedToUse(GameCore::PlayerTypes) const@plt>
    0x2657866: test   al,al
    0x2657868: je     26579eb
    0x265786e: mov    QWORD PTR [rsp+0x28],rbp
    0x2657873: mov    QWORD PTR [rsp+0x30],r14
    0x2657878: mov    edi,ebx
    0x265787a: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x265787f: mov    rbx,rax
    0x2657882: call   1ec1aa0 <GameCore::Definitions::GetHeroClassDefinitions()@plt>
    0x2657887: mov    r12,rax
    0x265788a: mov    rdi,rbx
    0x265788d: call   1f9d560 <GameCore::Player::Instance::GetCities() const@plt>
    0x2657892: mov    rbx,rax
    0x2657895: mov    rdi,rbx
    0x2657898: call   1f00c70 <GameCore::Player::Cities::begin() const@plt>
    0x265789d: mov    QWORD PTR [rsp+0x20],rax
    0x26578a2: mov    rdi,rbx
    0x26578a5: call   1f27f60 <GameCore::Player::Cities::end() const@plt>
    0x26578aa: mov    QWORD PTR [rsp+0x18],rax
    0x26578af: lea    rdi,[rsp+0x20]
    0x26578b4: lea    rsi,[rsp+0x18]
    0x26578b9: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26578be: test   al,al
    0x26578c0: je     26579eb
    0x26578c6: lea    rbx,[rsp+0x20]
    0x26578cb: lea    r13,[rsp+0x18]
    0x26578d0: mov    rdi,rbx
    0x26578d3: call   1e8c370 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator*() const@plt>
    0x26578d8: mov    rbp,rax
    0x26578db: mov    rdi,rbp
    0x26578de: call   1f4be80 <GameCore::City::IInstance::GetDynamicProperties() const@plt>
    0x26578e3: mov    rcx,QWORD PTR [rax]
    0x26578e6: mov    esi,0x64a77ab9
    0x26578eb: mov    rdi,rax
    0x26578ee: call   QWORD PTR [rcx+0x60]
    0x26578f1: test   rax,rax
    0x26578f4: je     26579d0
    0x26578fa: mov    rdi,rax
    0x26578fd: call   1f8f990 <Data::TypedVariant::operator int() const@plt>
    0x2657902: cmp    eax,0xffffffff
    0x2657905: je     26579d0
    0x265790b: mov    rdi,r12
    0x265790e: mov    esi,eax
    0x2657910: call   1f25f50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::At(unsigned int) const@plt>
    0x2657915: mov    r14,rax
    0x2657918: test   r14,r14
    0x265791b: je     26579d0
    0x2657921: mov    rdi,r14
    0x2657924: call   1e85ea0 <GameCore::Definition::HeroClass::GetUnitReference() const@plt>
    0x2657929: test   rax,rax
    0x265792c: je     26579d0
    0x2657932: mov    rdi,rax
    0x2657935: call   1f94000 <GameCore::Definition::Unit::GetCollectionIndex() const@plt>
    0x265793a: mov    r15d,eax
    0x265793d: mov    rdi,rbp
    0x2657940: call   1e894b0 <GameCore::City::Instance::GetBuildQueue() const@plt>
    0x2657945: mov    DWORD PTR [rsp],0x0
    0x265794c: xor    edx,edx
    0x265794e: xor    ecx,ecx
    0x2657950: xor    r8d,r8d
    0x2657953: xor    r9d,r9d
    0x2657956: mov    rdi,rax
    0x2657959: mov    esi,r15d
    0x265795c: call   1e3b2a0 <GameCore::City::BuildQueue::CanTrain(GameCore::UnitTypes, bool, Data::TypedVariantMap*, GameCore::MilitaryFormationTypes, bool, bool) const@plt>
    0x2657961: test   al,al
    0x2657963: je     26579d0
    0x2657965: mov    rdi,rbp
    0x2657968: call   1e8c9b0 <GameCore::City::Instance::GetGold() const@plt>
    0x265796d: mov    rcx,QWORD PTR [rip+0x14b8104]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x2657974: mov    esi,DWORD PTR [rcx]
    0x2657976: xor    ecx,ecx
    0x2657978: mov    rdi,rax
    0x265797b: mov    edx,r15d
    0x265797e: call   1ea3550 <GameCore::City::Gold::GetUnitPurchaseCost(GameCore::YieldTypes, GameCore::UnitTypes, GameCore::MilitaryFormationTypes) const@plt>
    0x2657983: lea    r15,[rsp+0x10]
    0x2657988: mov    rdi,r15
    0x265798b: mov    esi,eax
    0x265798d: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2657992: mov    rdi,r15
    0x2657995: mov    rsi,QWORD PTR [rsp+0x30]
    0x265799a: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x265799f: test   al,al
    0x26579a1: je     26579d0
    0x26579a3: lea    rdi,[rsp+0x10]
    0x26579a8: mov    rsi,QWORD PTR [rsp+0x28]
    0x26579ad: call   1f09140 <FixedPointT<8u>::operator<=(FixedPointT<8u> const&) const@plt>
    0x26579b2: test   al,al
    0x26579b4: je     26579d0
    0x26579b6: mov    rsi,rbp
    0x26579b9: mov    rdx,r14
    0x26579bc: call   1e1f630 <GameCore::Game::HeroesManager::SendCanFaithPurchaseHeroNotification(GameCore::City::Instance const&, GameCore::Definition::HeroClass const&) const@plt>
    0x26579c1: data16 data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26579d0: mov    rdi,rbx
    0x26579d3: call   1f360a0 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator++()@plt>
    0x26579d8: mov    rdi,rbx
    0x26579db: mov    rsi,r13
    0x26579de: call   1e9e500 <RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator::operator!=(RecycledIDContainer<GameCore::City::Instance, 8u, 16u>::const_iterator const&)@plt>
    0x26579e3: test   al,al
    0x26579e5: jne    26578d0
    0x26579eb: add    rsp,0x38
    0x26579ef: pop    rbx
    0x26579f0: pop    r12
    0x26579f2: pop    r13
    0x26579f4: pop    r14
    0x26579f6: pop    r15
    0x26579f8: pop    rbp
    0x26579f9: ret
    */
    ::xp2::unimplemented(0x2657840);
}

// XP2 pending 0x2657a00
void Manager::LogEvent(GameCore::HeroClassTypes eHeroClass, GameCore::PlayerTypes ePlayer, String::Basic sEvent) const {
    /* XP2 assembly
    0x2657a00: push   rbp
    0x2657a01: push   r15
    0x2657a03: push   r14
    0x2657a05: push   r13
    0x2657a07: push   r12
    0x2657a09: push   rbx
    0x2657a0a: sub    rsp,0x88
    0x2657a11: mov    r15,rcx
    0x2657a14: mov    r14d,edx
    0x2657a17: mov    ebp,esi
    0x2657a19: mov    r12,rdi
    0x2657a1c: call   1f2a370 <GameCore::Context::Globals::GetLogging()@plt>
    0x2657a21: mov    rcx,QWORD PTR [rax]
    0x2657a24: mov    esi,0x6f716dad
    0x2657a29: mov    rdi,rax
    0x2657a2c: call   QWORD PTR [rcx+0x48]
    0x2657a2f: mov    rbx,rax
    0x2657a32: test   rbx,rbx
    0x2657a35: je     2657b17
    0x2657a3b: mov    rax,QWORD PTR [rbx]
    0x2657a3e: mov    rdi,rbx
    0x2657a41: call   QWORD PTR [rax+0x38]
    0x2657a44: test   al,al
    0x2657a46: je     2657b17
    0x2657a4c: mov    rdi,r12
    0x2657a4f: call   1e2b3b0 <GameCore::Game::HeroesManager::GetParent() const@plt>
    0x2657a54: test   rax,rax
    0x2657a57: je     2657b17
    0x2657a5d: call   1ec1aa0 <GameCore::Definitions::GetHeroClassDefinitions()@plt>
    0x2657a62: mov    rdi,rax
    0x2657a65: mov    esi,ebp
    0x2657a67: call   1f25f50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::At(unsigned int) const@plt>
    0x2657a6c: test   rax,rax
    0x2657a6f: je     2657a7e
    0x2657a71: mov    rdi,rax
    0x2657a74: call   1f56550 <GameCore::Definition::HeroClass::GetName() const@plt>
    0x2657a79: mov    rbp,rax
    0x2657a7c: jmp    2657a85
    0x2657a7e: lea    rbp,[rip+0x928d77]        # 2f807fc <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x3c>
    0x2657a85: mov    rdi,r12
    0x2657a88: call   1e2b3b0 <GameCore::Game::HeroesManager::GetParent() const@plt>
    0x2657a8d: mov    rdi,rax
    0x2657a90: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x2657a95: mov    r12d,eax
    0x2657a98: lea    rsi,[rip+0x7a52b3]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x2657a9f: mov    rdi,rsp
    0x2657aa2: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x2657aa7: lea    rdi,[rsp+0x8]
    0x2657aac: mov    rsi,rbp
    0x2657aaf: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2657ab4: lea    rdi,[rsp+0x8]
    0x2657ab9: call   1e68110 <Localization::String::toUTF8()@plt>
    0x2657abe: mov    r13,rax
    0x2657ac1: mov    rdi,r15
    0x2657ac4: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2657ac9: mov    rbp,rax
    0x2657acc: lea    rsi,[rip+0x89990f]        # 2ef13e2 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x1c2>
    0x2657ad3: mov    rdi,rsp
    0x2657ad6: xor    eax,eax
    0x2657ad8: mov    edx,r12d
    0x2657adb: mov    ecx,r14d
    0x2657ade: mov    r8,r13
    0x2657ae1: mov    r9,rbp
    0x2657ae4: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x2657ae9: lea    rdi,[rsp+0x8]
    0x2657aee: call   1e2f960 <Localization::String::~String()@plt>
    0x2657af3: mov    rax,QWORD PTR [rbx]
    0x2657af6: mov    rbp,QWORD PTR [rax+0x20]
    0x2657afa: mov    rdi,rsp
    0x2657afd: call   1f94de0 <String::Base<(String::Encoding)0>::c_str() const@plt>
    0x2657b02: mov    rcx,rax
    0x2657b05: xor    eax,eax
    0x2657b07: mov    rdi,rbx
    0x2657b0a: mov    rsi,rcx
    0x2657b0d: call   rbp
    0x2657b0f: mov    rdi,rsp
    0x2657b12: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2657b17: add    rsp,0x88
    0x2657b1e: pop    rbx
    0x2657b1f: pop    r12
    0x2657b21: pop    r13
    0x2657b23: pop    r14
    0x2657b25: pop    r15
    0x2657b27: pop    rbp
    0x2657b28: ret
    0x2657b29: jmp    2657b2b
    0x2657b2b: mov    rbx,rax
    0x2657b2e: jmp    2657b3d
    0x2657b30: mov    rbx,rax
    0x2657b33: lea    rdi,[rsp+0x8]
    0x2657b38: call   1e2f960 <Localization::String::~String()@plt>
    0x2657b3d: mov    rdi,rsp
    0x2657b40: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x2657b45: mov    rdi,rbx
    0x2657b48: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2657a00);
}

// XP2 pending 0x2657c60
void Manager::SendHeroClaimedByPlayerNotifications(const GameCore::Player::Instance & kClaimingPlayer, const GameCore::Definition::HeroClass & kHeroInfo, const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x2657c60: push   rbp
    0x2657c61: push   r15
    0x2657c63: push   r14
    0x2657c65: push   r13
    0x2657c67: push   r12
    0x2657c69: push   rbx
    0x2657c6a: sub    rsp,0x1a8
    0x2657c71: mov    QWORD PTR [rsp+0x8],rcx
    0x2657c76: mov    r15,rdx
    0x2657c79: mov    r12,rsi
    0x2657c7c: lea    rdi,[rsp+0x128]
    0x2657c84: call   1eeb740 <Localization::String::String()@plt>
    0x2657c89: lea    rdi,[rsp+0xa8]
    0x2657c91: call   1eeb740 <Localization::String::String()@plt>
    0x2657c96: lea    rsi,[rip+0x89983e]        # 2ef14db <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x2bb>
    0x2657c9d: lea    rdi,[rsp+0x28]
    0x2657ca2: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2657ca7: lea    rdi,[rsp+0x128]
    0x2657caf: lea    rsi,[rsp+0x28]
    0x2657cb4: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2657cb9: lea    rdi,[rsp+0x28]
    0x2657cbe: call   1e2f960 <Localization::String::~String()@plt>
    0x2657cc3: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2657cc8: mov    rdi,rax
    0x2657ccb: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x2657cd0: mov    rbp,rax
    0x2657cd3: mov    rdi,rbp
    0x2657cd6: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2657cdb: mov    rbx,rax
    0x2657cde: mov    rdi,rbp
    0x2657ce1: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x2657ce6: mov    r13,rax
    0x2657ce9: cmp    rbx,r13
    0x2657cec: je     2657eed
    0x2657cf2: data16 data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x2657d00: mov    r14,QWORD PTR [rbx]
    0x2657d03: mov    rdi,r14
    0x2657d06: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x2657d0b: test   al,al
    0x2657d0d: je     2657ee0
    0x2657d13: mov    rdi,r14
    0x2657d16: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2657d1b: mov    ebp,eax
    0x2657d1d: mov    rdi,r12
    0x2657d20: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2657d25: cmp    ebp,eax
    0x2657d27: je     2657ee0
    0x2657d2d: mov    rdi,r15
    0x2657d30: call   1f87570 <GameCore::Definition::HeroClass::GetCollectionIndex() const@plt>
    0x2657d35: mov    ebp,eax
    0x2657d37: mov    rdi,r14
    0x2657d3a: call   1e6a2b0 <GameCore::Player::Instance::GetHeroes() const@plt>
    0x2657d3f: mov    rdi,rax
    0x2657d42: mov    esi,ebp
    0x2657d44: call   1f042f0 <GameCore::Player::Heroes::IsHeroDiscovered(GameCore::HeroClassTypes) const@plt>
    0x2657d49: test   al,al
    0x2657d4b: je     2657ee0
    0x2657d51: mov    rdi,r14
    0x2657d54: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2657d59: mov    rbp,rax
    0x2657d5c: mov    rdi,r12
    0x2657d5f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2657d64: mov    rdi,rbp
    0x2657d67: mov    esi,eax
    0x2657d69: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x2657d6e: test   al,al
    0x2657d70: je     2657dea
    0x2657d72: lea    rbp,[rsp+0x28]
    0x2657d77: mov    rdi,rbp
    0x2657d7a: lea    rsi,[rip+0x899786]        # 2ef1507 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x2e7>
    0x2657d81: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2657d86: lea    rdi,[rsp+0xa8]
    0x2657d8e: mov    rsi,rbp
    0x2657d91: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2657d96: mov    rdi,rbp
    0x2657d99: call   1e2f960 <Localization::String::~String()@plt>
    0x2657d9e: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2657da3: mov    rbp,rax
    0x2657da6: mov    rdi,r12
    0x2657da9: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2657dae: mov    rdi,rbp
    0x2657db1: mov    esi,eax
    0x2657db3: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2657db8: mov    rdi,rax
    0x2657dbb: call   1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    0x2657dc0: lea    rdi,[rsp+0xa8]
    0x2657dc8: mov    rsi,rax
    0x2657dcb: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2657dd0: mov    rdi,r15
    0x2657dd3: call   1f56550 <GameCore::Definition::HeroClass::GetName() const@plt>
    0x2657dd8: lea    rdi,[rsp+0xa8]
    0x2657de0: mov    rsi,rax
    0x2657de3: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2657de8: jmp    2657e2e
    0x2657dea: lea    rbp,[rsp+0x28]
    0x2657def: mov    rdi,rbp
    0x2657df2: lea    rsi,[rip+0x89973a]        # 2ef1533 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x313>
    0x2657df9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2657dfe: lea    rdi,[rsp+0xa8]
    0x2657e06: mov    rsi,rbp
    0x2657e09: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2657e0e: mov    rdi,rbp
    0x2657e11: call   1e2f960 <Localization::String::~String()@plt>
    0x2657e16: mov    rdi,r15
    0x2657e19: call   1f56550 <GameCore::Definition::HeroClass::GetName() const@plt>
    0x2657e1e: lea    rdi,[rsp+0xa8]
    0x2657e26: mov    rsi,rax
    0x2657e29: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2657e2e: mov    rdi,r14
    0x2657e31: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2657e36: mov    rdi,rax
    0x2657e39: mov    rsi,QWORD PTR [rsp+0x8]
    0x2657e3e: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2657e43: test   al,al
    0x2657e45: je     2657e88
    0x2657e47: mov    rdi,r14
    0x2657e4a: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2657e4f: mov    ebp,eax
    0x2657e51: mov    esi,0x7ac5d0d8
    0x2657e56: lea    rdi,[rsp+0x18]
    0x2657e5b: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2657e60: mov    rdx,QWORD PTR [rsp+0x18]
    0x2657e65: lea    rdi,[rsp+0x28]
    0x2657e6a: mov    esi,ebp
    0x2657e6c: mov    rcx,QWORD PTR [rsp+0x8]
    0x2657e71: lea    r8,[rsp+0x128]
    0x2657e79: lea    r9,[rsp+0xa8]
    0x2657e81: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2657e86: jmp    2657ee0
    0x2657e88: lea    rbp,[rsp+0x28]
    0x2657e8d: mov    rdi,rbp
    0x2657e90: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x2657e95: mov    rdi,r14
    0x2657e98: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2657e9d: mov    r14,rbp
    0x2657ea0: mov    ebp,eax
    0x2657ea2: mov    esi,0x7ac5d0d8
    0x2657ea7: lea    rdi,[rsp+0x10]
    0x2657eac: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2657eb1: mov    rdx,QWORD PTR [rsp+0x10]
    0x2657eb6: lea    rdi,[rsp+0x20]
    0x2657ebb: mov    esi,ebp
    0x2657ebd: lea    rcx,[rsp+0x128]
    0x2657ec5: lea    r8,[rsp+0xa8]
    0x2657ecd: mov    r9,r14
    0x2657ed0: call   1eea650 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, Data::TypedVariantVectorMap const&)@plt>
    0x2657ed5: mov    rdi,r14
    0x2657ed8: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2657edd: nop    DWORD PTR [rax]
    0x2657ee0: add    rbx,0x8
    0x2657ee4: cmp    r13,rbx
    0x2657ee7: jne    2657d00
    0x2657eed: lea    rdi,[rsp+0xa8]
    0x2657ef5: call   1e2f960 <Localization::String::~String()@plt>
    0x2657efa: lea    rdi,[rsp+0x128]
    0x2657f02: call   1e2f960 <Localization::String::~String()@plt>
    0x2657f07: add    rsp,0x1a8
    0x2657f0e: pop    rbx
    0x2657f0f: pop    r12
    0x2657f11: pop    r13
    0x2657f13: pop    r14
    0x2657f15: pop    r15
    0x2657f17: pop    rbp
    0x2657f18: ret
    0x2657f19: jmp    2657f4c
    0x2657f1b: jmp    2657f28
    0x2657f1d: jmp    2657f4c
    0x2657f1f: mov    rbx,rax
    0x2657f22: jmp    2657f5c
    0x2657f24: jmp    2657f4c
    0x2657f26: jmp    2657f28
    0x2657f28: mov    rbx,rax
    0x2657f2b: lea    rdi,[rsp+0x28]
    0x2657f30: call   1e2f960 <Localization::String::~String()@plt>
    0x2657f35: jmp    2657f4f
    0x2657f37: jmp    2657f4c
    0x2657f39: jmp    2657f4c
    0x2657f3b: mov    rbx,rax
    0x2657f3e: lea    rdi,[rsp+0x28]
    0x2657f43: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2657f48: jmp    2657f4f
    0x2657f4a: jmp    2657f4c
    0x2657f4c: mov    rbx,rax
    0x2657f4f: lea    rdi,[rsp+0xa8]
    0x2657f57: call   1e2f960 <Localization::String::~String()@plt>
    0x2657f5c: lea    rdi,[rsp+0x128]
    0x2657f64: call   1e2f960 <Localization::String::~String()@plt>
    0x2657f69: mov    rdi,rbx
    0x2657f6c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2657c60);
}

// XP2 pending 0x2658210
void Manager::SendHeroExpiredNotifications(const GameCore::Unit::Instance & pkHeroUnit, const GameCore::PlotCoord & kLocation, const bool bKilled) const {
    /* XP2 assembly
    0x2658210: push   rbp
    0x2658211: push   r15
    0x2658213: push   r14
    0x2658215: push   r13
    0x2658217: push   r12
    0x2658219: push   rbx
    0x265821a: sub    rsp,0x1b8
    0x2658221: mov    ebx,ecx
    0x2658223: mov    QWORD PTR [rsp+0x10],rdx
    0x2658228: mov    rbp,rsi
    0x265822b: lea    rdi,[rsp+0x138]
    0x2658233: call   1eeb740 <Localization::String::String()@plt>
    0x2658238: lea    rdi,[rsp+0xb8]
    0x2658240: call   1eeb740 <Localization::String::String()@plt>
    0x2658245: test   bl,bl
    0x2658247: je     26582ad
    0x2658249: lea    rsi,[rip+0x89936f]        # 2ef15bf <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x39f>
    0x2658250: lea    rdi,[rsp+0x30]
    0x2658255: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x265825a: lea    rdi,[rsp+0x138]
    0x2658262: lea    rsi,[rsp+0x30]
    0x2658267: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x265826c: lea    rdi,[rsp+0x30]
    0x2658271: call   1e2f960 <Localization::String::~String()@plt>
    0x2658276: lea    rsi,[rip+0x89936d]        # 2ef15ea <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x3ca>
    0x265827d: lea    rdi,[rsp+0x30]
    0x2658282: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2658287: lea    rdi,[rsp+0xb8]
    0x265828f: lea    rsi,[rsp+0x30]
    0x2658294: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2658299: lea    rdi,[rsp+0x30]
    0x265829e: call   1e2f960 <Localization::String::~String()@plt>
    0x26582a3: mov    DWORD PTR [rsp+0xc],0xccbd79ee
    0x26582ab: jmp    265830f
    0x26582ad: lea    rsi,[rip+0x899361]        # 2ef1615 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x3f5>
    0x26582b4: lea    rdi,[rsp+0x30]
    0x26582b9: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x26582be: lea    rdi,[rsp+0x138]
    0x26582c6: lea    rsi,[rsp+0x30]
    0x26582cb: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x26582d0: lea    rdi,[rsp+0x30]
    0x26582d5: call   1e2f960 <Localization::String::~String()@plt>
    0x26582da: lea    rsi,[rip+0x899360]        # 2ef1641 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x421>
    0x26582e1: lea    rdi,[rsp+0x30]
    0x26582e6: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x26582eb: lea    rdi,[rsp+0xb8]
    0x26582f3: lea    rsi,[rsp+0x30]
    0x26582f8: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x26582fd: lea    rdi,[rsp+0x30]
    0x2658302: call   1e2f960 <Localization::String::~String()@plt>
    0x2658307: mov    DWORD PTR [rsp+0xc],0x8f25ce4d
    0x265830f: mov    rdi,rbp
    0x2658312: call   1f09dc0 <GameCore::Unit::Instance::GetHero() const@plt>
    0x2658317: mov    rdi,rax
    0x265831a: call   1e361b0 <GameCore::Unit::Hero::GetClassDefinition() const@plt>
    0x265831f: mov    r13,rax
    0x2658322: test   r13,r13
    0x2658325: je     265849d
    0x265832b: mov    rdi,r13
    0x265832e: call   1f56550 <GameCore::Definition::HeroClass::GetName() const@plt>
    0x2658333: lea    rdi,[rsp+0xb8]
    0x265833b: mov    rsi,rax
    0x265833e: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2658343: mov    QWORD PTR [rsp+0x18],rbp
    0x2658348: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x265834d: mov    rdi,rax
    0x2658350: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x2658355: mov    rbp,rax
    0x2658358: mov    rdi,rbp
    0x265835b: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x2658360: mov    rbx,rax
    0x2658363: mov    rdi,rbp
    0x2658366: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x265836b: mov    r12,rax
    0x265836e: cmp    rbx,r12
    0x2658371: mov    rbp,QWORD PTR [rsp+0x18]
    0x2658376: je     265849d
    0x265837c: nop    DWORD PTR [rax+0x0]
    0x2658380: mov    r14,QWORD PTR [rbx]
    0x2658383: mov    rdi,r14
    0x2658386: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x265838b: test   al,al
    0x265838d: je     2658490
    0x2658393: mov    rdi,r14
    0x2658396: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x265839b: mov    r15d,eax
    0x265839e: mov    rdi,rbp
    0x26583a1: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x26583a6: cmp    r15d,eax
    0x26583a9: je     2658490
    0x26583af: mov    rdi,r13
    0x26583b2: call   1f87570 <GameCore::Definition::HeroClass::GetCollectionIndex() const@plt>
    0x26583b7: mov    ebp,eax
    0x26583b9: mov    rdi,r14
    0x26583bc: call   1e6a2b0 <GameCore::Player::Instance::GetHeroes() const@plt>
    0x26583c1: mov    rdi,rax
    0x26583c4: mov    esi,ebp
    0x26583c6: mov    rbp,QWORD PTR [rsp+0x18]
    0x26583cb: call   1f042f0 <GameCore::Player::Heroes::IsHeroDiscovered(GameCore::HeroClassTypes) const@plt>
    0x26583d0: test   al,al
    0x26583d2: je     2658490
    0x26583d8: mov    rdi,r14
    0x26583db: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x26583e0: mov    rdi,rax
    0x26583e3: mov    rsi,QWORD PTR [rsp+0x10]
    0x26583e8: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x26583ed: test   al,al
    0x26583ef: je     2658433
    0x26583f1: mov    rdi,r14
    0x26583f4: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26583f9: mov    r14d,eax
    0x26583fc: lea    rdi,[rsp+0x28]
    0x2658401: mov    esi,DWORD PTR [rsp+0xc]
    0x2658405: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x265840a: mov    rdx,QWORD PTR [rsp+0x28]
    0x265840f: lea    rdi,[rsp+0x30]
    0x2658414: mov    esi,r14d
    0x2658417: mov    rcx,QWORD PTR [rsp+0x10]
    0x265841c: lea    r8,[rsp+0x138]
    0x2658424: lea    r9,[rsp+0xb8]
    0x265842c: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2658431: jmp    2658490
    0x2658433: lea    r15,[rsp+0x30]
    0x2658438: mov    rdi,r15
    0x265843b: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x2658440: mov    rdi,r14
    0x2658443: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2658448: mov    r14d,eax
    0x265844b: lea    rdi,[rsp+0x20]
    0x2658450: mov    esi,DWORD PTR [rsp+0xc]
    0x2658454: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2658459: mov    rdx,QWORD PTR [rsp+0x20]
    0x265845e: lea    rdi,[rsp+0xb0]
    0x2658466: mov    esi,r14d
    0x2658469: lea    rcx,[rsp+0x138]
    0x2658471: lea    r8,[rsp+0xb8]
    0x2658479: mov    r9,r15
    0x265847c: call   1eea650 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, Data::TypedVariantVectorMap const&)@plt>
    0x2658481: mov    rdi,r15
    0x2658484: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2658489: nop    DWORD PTR [rax+0x0]
    0x2658490: add    rbx,0x8
    0x2658494: cmp    r12,rbx
    0x2658497: jne    2658380
    0x265849d: lea    rdi,[rsp+0xb8]
    0x26584a5: call   1e2f960 <Localization::String::~String()@plt>
    0x26584aa: lea    rdi,[rsp+0x138]
    0x26584b2: call   1e2f960 <Localization::String::~String()@plt>
    0x26584b7: add    rsp,0x1b8
    0x26584be: pop    rbx
    0x26584bf: pop    r12
    0x26584c1: pop    r13
    0x26584c3: pop    r14
    0x26584c5: pop    r15
    0x26584c7: pop    rbp
    0x26584c8: ret
    0x26584c9: jmp    26584d5
    0x26584cb: jmp    2658502
    0x26584cd: jmp    26584d5
    0x26584cf: jmp    2658502
    0x26584d1: jmp    26584d5
    0x26584d3: jmp    2658502
    0x26584d5: mov    rbx,rax
    0x26584d8: lea    rdi,[rsp+0x30]
    0x26584dd: call   1e2f960 <Localization::String::~String()@plt>
    0x26584e2: jmp    2658505
    0x26584e4: jmp    2658502
    0x26584e6: jmp    2658502
    0x26584e8: mov    rbx,rax
    0x26584eb: jmp    2658512
    0x26584ed: jmp    2658502
    0x26584ef: jmp    2658502
    0x26584f1: mov    rbx,rax
    0x26584f4: lea    rdi,[rsp+0x30]
    0x26584f9: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x26584fe: jmp    2658505
    0x2658500: jmp    2658502
    0x2658502: mov    rbx,rax
    0x2658505: lea    rdi,[rsp+0xb8]
    0x265850d: call   1e2f960 <Localization::String::~String()@plt>
    0x2658512: lea    rdi,[rsp+0x138]
    0x265851a: call   1e2f960 <Localization::String::~String()@plt>
    0x265851f: mov    rdi,rbx
    0x2658522: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2658210);
}

// XP2 pending 0x2658530
void Manager::OnMetPlayer(GameCore::Player::Instance * pkFirstPlayer, GameCore::Player::Instance * pkSecondPlayer) {
    /* XP2 assembly
    0x2658530: ret
    */
    ::xp2::unimplemented(0x2658530);
}

// XP2 pending 0x2658840
void Manager::SendCanFaithPurchaseHeroNotification(const GameCore::City::Instance & kCity, const GameCore::Definition::HeroClass & kHeroInfo) const {
    /* XP2 assembly
    0x2658840: push   rbp
    0x2658841: push   rbx
    0x2658842: sub    rsp,0x118
    0x2658849: mov    rbp,rdx
    0x265884c: mov    rbx,rsi
    0x265884f: lea    rsi,[rip+0x898e17]        # 2ef166d <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x44d>
    0x2658856: lea    rdi,[rsp+0x98]
    0x265885e: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2658863: lea    rsi,[rip+0x898e39]        # 2ef16a3 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x483>
    0x265886a: lea    rdi,[rsp+0x18]
    0x265886f: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2658874: mov    rdi,rbp
    0x2658877: call   1f56550 <GameCore::Definition::HeroClass::GetName() const@plt>
    0x265887c: lea    rdi,[rsp+0x18]
    0x2658881: mov    rsi,rax
    0x2658884: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2658889: mov    rax,QWORD PTR [rbx]
    0x265888c: mov    rdi,rbx
    0x265888f: call   QWORD PTR [rax+0x30]
    0x2658892: lea    rdi,[rsp+0x18]
    0x2658897: mov    rsi,rax
    0x265889a: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x265889f: mov    rdi,rbx
    0x26588a2: call   1ed4ef0 <GameCore::City::IInstance::GetOwner() const@plt>
    0x26588a7: mov    ebp,eax
    0x26588a9: lea    rdi,[rsp+0x8]
    0x26588ae: mov    esi,0xd705417a
    0x26588b3: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x26588b8: mov    rdi,rbx
    0x26588bb: call   1eb8090 <GameCore::City::IInstance::GetLocation() const@plt>
    0x26588c0: mov    rdx,QWORD PTR [rsp+0x8]
    0x26588c5: lea    rdi,[rsp+0x10]
    0x26588ca: lea    r8,[rsp+0x98]
    0x26588d2: lea    r9,[rsp+0x18]
    0x26588d7: mov    esi,ebp
    0x26588d9: mov    rcx,rax
    0x26588dc: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x26588e1: lea    rdi,[rsp+0x18]
    0x26588e6: call   1e2f960 <Localization::String::~String()@plt>
    0x26588eb: lea    rdi,[rsp+0x98]
    0x26588f3: call   1e2f960 <Localization::String::~String()@plt>
    0x26588f8: add    rsp,0x118
    0x26588ff: pop    rbx
    0x2658900: pop    rbp
    0x2658901: ret
    0x2658902: mov    rbx,rax
    0x2658905: jmp    2658914
    0x2658907: mov    rbx,rax
    0x265890a: lea    rdi,[rsp+0x18]
    0x265890f: call   1e2f960 <Localization::String::~String()@plt>
    0x2658914: lea    rdi,[rsp+0x98]
    0x265891c: call   1e2f960 <Localization::String::~String()@plt>
    0x2658921: mov    rdi,rbx
    0x2658924: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2658840);
}

// XP2 pending 0x2658930
void Manager::SendHeroRecalledByPlayerNotifications(const GameCore::Player::Instance & kClaimingPlayer, const GameCore::Definition::HeroClass & kHeroInfo, const GameCore::PlotCoord & kLocation) const {
    /* XP2 assembly
    0x2658930: push   rbp
    0x2658931: push   r15
    0x2658933: push   r14
    0x2658935: push   r13
    0x2658937: push   r12
    0x2658939: push   rbx
    0x265893a: sub    rsp,0x1a8
    0x2658941: mov    QWORD PTR [rsp],rcx
    0x2658945: mov    QWORD PTR [rsp+0x8],rdx
    0x265894a: mov    r12,rsi
    0x265894d: lea    rdi,[rsp+0x128]
    0x2658955: call   1eeb740 <Localization::String::String()@plt>
    0x265895a: lea    rdi,[rsp+0xa8]
    0x2658962: call   1eeb740 <Localization::String::String()@plt>
    0x2658967: lea    rsi,[rip+0x898bf7]        # 2ef1565 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x345>
    0x265896e: lea    rdi,[rsp+0x28]
    0x2658973: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2658978: lea    rdi,[rsp+0x128]
    0x2658980: lea    rsi,[rsp+0x28]
    0x2658985: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x265898a: lea    rdi,[rsp+0x28]
    0x265898f: call   1e2f960 <Localization::String::~String()@plt>
    0x2658994: call   1e81590 <GameCore::Player::Manager::GetInstance()@plt>
    0x2658999: mov    rdi,rax
    0x265899c: call   1f51520 <GameCore::Player::Manager::GetAlive() const@plt>
    0x26589a1: mov    rbp,rax
    0x26589a4: mov    rdi,rbp
    0x26589a7: call   1e21510 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::begin() const@plt>
    0x26589ac: mov    rbx,rax
    0x26589af: mov    rdi,rbp
    0x26589b2: call   1e08e80 <eastl::vector<GameCore::Player::Instance*, eastl::fixed_vector_allocator<8ul, 64ul, 8ul, 0ul, true, eastl::allocator> >::end() const@plt>
    0x26589b7: mov    r13,rax
    0x26589ba: cmp    rbx,r13
    0x26589bd: je     2658b7d
    0x26589c3: data16 data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x26589d0: mov    r15,QWORD PTR [rbx]
    0x26589d3: mov    rdi,r15
    0x26589d6: call   1e87800 <GameCore::Player::Instance::IsHuman() const@plt>
    0x26589db: test   al,al
    0x26589dd: je     2658b70
    0x26589e3: mov    rdi,r15
    0x26589e6: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26589eb: mov    ebp,eax
    0x26589ed: mov    rdi,r12
    0x26589f0: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x26589f5: cmp    ebp,eax
    0x26589f7: je     2658b70
    0x26589fd: mov    rdi,QWORD PTR [rsp+0x8]
    0x2658a02: call   1f87570 <GameCore::Definition::HeroClass::GetCollectionIndex() const@plt>
    0x2658a07: mov    ebp,eax
    0x2658a09: mov    rdi,r15
    0x2658a0c: call   1e6a2b0 <GameCore::Player::Instance::GetHeroes() const@plt>
    0x2658a11: mov    rdi,rax
    0x2658a14: mov    esi,ebp
    0x2658a16: call   1f042f0 <GameCore::Player::Heroes::IsHeroDiscovered(GameCore::HeroClassTypes) const@plt>
    0x2658a1b: test   al,al
    0x2658a1d: je     2658b70
    0x2658a23: mov    rdi,r15
    0x2658a26: call   1ec5310 <GameCore::Player::Instance::GetDiplomacy() const@plt>
    0x2658a2b: mov    r14,rax
    0x2658a2e: mov    rdi,r12
    0x2658a31: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2658a36: mov    rdi,r14
    0x2658a39: mov    esi,eax
    0x2658a3b: call   1fb9448 <GameCore::Player::Diplomacy::HasMet(GameCore::PlayerTypes) const@plt>
    0x2658a40: test   al,al
    0x2658a42: je     2658b70
    0x2658a48: lea    rbp,[rsp+0x28]
    0x2658a4d: mov    rdi,rbp
    0x2658a50: lea    rsi,[rip+0x898b3b]        # 2ef1592 <typeinfo name for GameCore::Game::HeroesManager::CreateHeroAntiquitySite(GameCore::PlayerTypes, GameCore::Unit::Hero const&, GameCore::PlotCoord const&)::$_1+0x372>
    0x2658a57: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2658a5c: lea    rdi,[rsp+0xa8]
    0x2658a64: mov    rsi,rbp
    0x2658a67: call   1fb7c20 <Localization::String::operator=(Localization::String const&)@plt>
    0x2658a6c: mov    rdi,rbp
    0x2658a6f: call   1e2f960 <Localization::String::~String()@plt>
    0x2658a74: call   1e37ab0 <GameCore::Context::Globals::GetConfiguration()@plt>
    0x2658a79: mov    r14,rax
    0x2658a7c: mov    rdi,r12
    0x2658a7f: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2658a84: mov    rdi,r14
    0x2658a87: mov    esi,eax
    0x2658a89: call   1f72ff0 <GameCore::Configuration::Game::Instance::GetPlayerConfiguration(unsigned int) const@plt>
    0x2658a8e: mov    rdi,rax
    0x2658a91: call   1fb9510 <GameCore::Configuration::Player::Instance::GetPlayerName() const@plt>
    0x2658a96: lea    rdi,[rsp+0xa8]
    0x2658a9e: mov    rsi,rax
    0x2658aa1: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2658aa6: mov    rdi,QWORD PTR [rsp+0x8]
    0x2658aab: call   1f56550 <GameCore::Definition::HeroClass::GetName() const@plt>
    0x2658ab0: lea    rdi,[rsp+0xa8]
    0x2658ab8: mov    rsi,rax
    0x2658abb: call   1f2b3e0 <Localization::String& operator<< <char const*>(Localization::String&, char const*)@plt>
    0x2658ac0: mov    rdi,r15
    0x2658ac3: call   1f22ca0 <GameCore::Player::Instance::GetVisibility() const@plt>
    0x2658ac8: mov    rdi,rax
    0x2658acb: mov    rsi,QWORD PTR [rsp]
    0x2658acf: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2658ad4: test   al,al
    0x2658ad6: je     2658b18
    0x2658ad8: mov    rdi,r15
    0x2658adb: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2658ae0: mov    ebp,eax
    0x2658ae2: mov    esi,0xbe951fe9
    0x2658ae7: lea    rdi,[rsp+0x18]
    0x2658aec: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2658af1: mov    rdx,QWORD PTR [rsp+0x18]
    0x2658af6: lea    rdi,[rsp+0x28]
    0x2658afb: mov    esi,ebp
    0x2658afd: mov    rcx,QWORD PTR [rsp]
    0x2658b01: lea    r8,[rsp+0x128]
    0x2658b09: lea    r9,[rsp+0xa8]
    0x2658b11: call   1f3f410 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, GameCore::PlotCoord const&, Localization::String&, Localization::String&)@plt>
    0x2658b16: jmp    2658b70
    0x2658b18: lea    rbp,[rsp+0x28]
    0x2658b1d: mov    rdi,rbp
    0x2658b20: call   1f600a0 <Data::TypedVariantVectorMap::TypedVariantVectorMap()@plt>
    0x2658b25: mov    rdi,r15
    0x2658b28: call   1fb0810 <GameCore::Player::Instance::GetID() const@plt>
    0x2658b2d: mov    r14,rbp
    0x2658b30: mov    ebp,eax
    0x2658b32: mov    esi,0xbe951fe9
    0x2658b37: lea    rdi,[rsp+0x10]
    0x2658b3c: call   1efc750 <GameCore::Reporting::Notification::Type::Type(unsigned int)@plt>
    0x2658b41: mov    rdx,QWORD PTR [rsp+0x10]
    0x2658b46: lea    rdi,[rsp+0x20]
    0x2658b4b: mov    esi,ebp
    0x2658b4d: lea    rcx,[rsp+0x128]
    0x2658b55: lea    r8,[rsp+0xa8]
    0x2658b5d: mov    r9,r14
    0x2658b60: call   1eea650 <GameCore::Reporting::Notification::Send(GameCore::PlayerTypes, GameCore::Reporting::Notification::Type, Localization::String&, Localization::String&, Data::TypedVariantVectorMap const&)@plt>
    0x2658b65: mov    rdi,r14
    0x2658b68: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2658b6d: nop    DWORD PTR [rax]
    0x2658b70: add    rbx,0x8
    0x2658b74: cmp    r13,rbx
    0x2658b77: jne    26589d0
    0x2658b7d: lea    rdi,[rsp+0xa8]
    0x2658b85: call   1e2f960 <Localization::String::~String()@plt>
    0x2658b8a: lea    rdi,[rsp+0x128]
    0x2658b92: call   1e2f960 <Localization::String::~String()@plt>
    0x2658b97: add    rsp,0x1a8
    0x2658b9e: pop    rbx
    0x2658b9f: pop    r12
    0x2658ba1: pop    r13
    0x2658ba3: pop    r14
    0x2658ba5: pop    r15
    0x2658ba7: pop    rbp
    0x2658ba8: ret
    0x2658ba9: jmp    2658bd8
    0x2658bab: jmp    2658bc5
    0x2658bad: jmp    2658bd8
    0x2658baf: mov    rbx,rax
    0x2658bb2: jmp    2658be8
    0x2658bb4: jmp    2658bd8
    0x2658bb6: mov    rbx,rax
    0x2658bb9: lea    rdi,[rsp+0x28]
    0x2658bbe: call   1fb89a0 <Data::TypedVariantVectorMap::~TypedVariantVectorMap()@plt>
    0x2658bc3: jmp    2658bdb
    0x2658bc5: mov    rbx,rax
    0x2658bc8: lea    rdi,[rsp+0x28]
    0x2658bcd: call   1e2f960 <Localization::String::~String()@plt>
    0x2658bd2: jmp    2658bdb
    0x2658bd4: jmp    2658bd8
    0x2658bd6: jmp    2658bd8
    0x2658bd8: mov    rbx,rax
    0x2658bdb: lea    rdi,[rsp+0xa8]
    0x2658be3: call   1e2f960 <Localization::String::~String()@plt>
    0x2658be8: lea    rdi,[rsp+0x128]
    0x2658bf0: call   1e2f960 <Localization::String::~String()@plt>
    0x2658bf5: mov    rdi,rbx
    0x2658bf8: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2658930);
}

// XP2 pending 0x2658c00
bool Manager::IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes eUnitType) const {
    /* XP2 assembly
    0x2658c00: xor    eax,eax
    0x2658c02: ret
    */
    ::xp2::unimplemented(0x2658c00);
}

// XP2 pending 0x2659c60
bool Manager::CanStartCommand(const uint32_t uiCommandHash, const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    /* XP2 assembly
    0x2659c60: push   rbp
    0x2659c61: push   r15
    0x2659c63: push   r14
    0x2659c65: push   r12
    0x2659c67: push   rbx
    0x2659c68: sub    rsp,0x10
    0x2659c6c: mov    rbx,rsi
    0x2659c6f: mov    r15d,edi
    0x2659c72: test   rbx,rbx
    0x2659c75: je     2659d17
    0x2659c7b: mov    rdi,rbx
    0x2659c7e: call   1ecadb0 <GameCore::Unit::CInstance::IsDelayedDeath() const@plt>
    0x2659c83: test   al,al
    0x2659c85: jne    2659d17
    0x2659c8b: mov    rdi,rbx
    0x2659c8e: call   1fa4020 <GameCore::Unit::IInstance::IsHuman() const@plt>
    0x2659c93: test   al,al
    0x2659c95: je     2659ca6
    0x2659c97: mov    rdi,rbx
    0x2659c9a: call   1ea3730 <GameCore::Unit::CInstance::GetActivityType() const@plt>
    0x2659c9f: cmp    eax,0x6b25012e
    0x2659ca4: jne    2659d17
    0x2659ca6: mov    rdi,rbx
    0x2659ca9: call   1f09dc0 <GameCore::Unit::Instance::GetHero() const@plt>
    0x2659cae: mov    rbx,rax
    0x2659cb1: mov    rdi,rbx
    0x2659cb4: call   1e947c0 <GameCore::Unit::Hero::IsHero() const@plt>
    0x2659cb9: test   al,al
    0x2659cbb: je     2659d17
    0x2659cbd: mov    rdi,rbx
    0x2659cc0: call   1e361b0 <GameCore::Unit::Hero::GetClassDefinition() const@plt>
    0x2659cc5: mov    r14,rax
    0x2659cc8: call   1ebc670 <GameCore::Definitions::GetHeroClassUnitCommandDefinitions()@plt>
    0x2659ccd: mov    rbx,rax
    0x2659cd0: mov    rdi,rbx
    0x2659cd3: call   1e48470 <GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::begin() const@plt>
    0x2659cd8: mov    rbp,rax
    0x2659cdb: mov    rdi,rbx
    0x2659cde: call   1f63970 <GameCore::Definition::DefinitionCollection<GameCore::Definition::HeroClassUnitCommand>::end() const@plt>
    0x2659ce3: mov    r12,rax
    0x2659ce6: cmp    rbp,r12
    0x2659ce9: je     2659d17
    0x2659ceb: nop    DWORD PTR [rax+rax*1+0x0]
    0x2659cf0: mov    rbx,QWORD PTR [rbp+0x0]
    0x2659cf4: mov    rdi,rbx
    0x2659cf7: call   1f1c790 <GameCore::Definition::HeroClassUnitCommand::GetUnitCommandTypeHash() const@plt>
    0x2659cfc: cmp    eax,r15d
    0x2659cff: jne    2659d0e
    0x2659d01: mov    rdi,rbx
    0x2659d04: call   1f65f30 <GameCore::Definition::HeroClassUnitCommand::GetHeroClassReference() const@plt>
    0x2659d09: cmp    rax,r14
    0x2659d0c: je     2659d26
    0x2659d0e: add    rbp,0x8
    0x2659d12: cmp    r12,rbp
    0x2659d15: jne    2659cf0
    0x2659d17: xor    eax,eax
    0x2659d19: add    rsp,0x10
    0x2659d1d: pop    rbx
    0x2659d1e: pop    r12
    0x2659d20: pop    r14
    0x2659d22: pop    r15
    0x2659d24: pop    rbp
    0x2659d25: ret
    0x2659d26: lea    rbp,[rsp+0x8]
    0x2659d2b: mov    rdi,rbp
    0x2659d2e: mov    rsi,rbx
    0x2659d31: call   1ed8cb0 <GameCore::Definition::HeroClassUnitCommand::IsPassive() const@plt>
    0x2659d36: mov    rdi,rbp
    0x2659d39: call   1e6fe30 <GameCore::Optional<bool>::IsValid() const@plt>
    0x2659d3e: mov    ecx,eax
    0x2659d40: mov    al,0x1
    0x2659d42: test   cl,cl
    0x2659d44: je     2659d19
    0x2659d46: mov    rbp,rsp
    0x2659d49: mov    rdi,rbp
    0x2659d4c: mov    rsi,rbx
    0x2659d4f: call   1ed8cb0 <GameCore::Definition::HeroClassUnitCommand::IsPassive() const@plt>
    0x2659d54: mov    rdi,rbp
    0x2659d57: call   1e752d0 <GameCore::Optional<bool>::Get()@plt>
    0x2659d5c: cmp    BYTE PTR [rax],0x0
    0x2659d5f: sete   al
    0x2659d62: jmp    2659d19
    */
    ::xp2::unimplemented(0x2659c60);
}

// XP2 pending 0x265a680
Manager::HeroTrackingData::HeroTrackingData() {
    /* XP2 assembly
    0x265a680: movaps xmm0,XMMWORD PTR [rip+0x8969b9]        # 2ef1040 <typeinfo name for GameCore::Message::Slot<GameCore::Game::Economic::Manager, void, GameCore::Player::Instance*, GameCore::ResourceTypes>(GameCore::Game::Economic::Manager*, void (GameCore::Game::Economic::Manager::*)(GameCore::Player::Instance*, GameCore::ResourceTypes))::{lambda(GameCore::Player::Instance*, GameCore::ResourceTypes)#1}+0xa0>
    0x265a687: movups XMMWORD PTR [rdi],xmm0
    0x265a68a: ret
    */
    ::xp2::unimplemented(0x265a680);
}

// XP2 pending 0x265a700
Manager::HeroTrackingData::~HeroTrackingData() {
    /* XP2 assembly
    0x265a700: ret
    */
    ::xp2::unimplemented(0x265a700);
}

// XP2 pending 0x265a630
Manager::PlayerHeroesTrackingData::PlayerHeroesTrackingData() {
    /* XP2 assembly
    0x265a630: mov    eax,0xffffffff
    0x265a635: movd   xmm0,eax
    0x265a639: movdqu XMMWORD PTR [rdi],xmm0
    0x265a63d: ret
    */
    ::xp2::unimplemented(0x265a630);
}

// XP2 pending 0x265a670
Manager::PlayerHeroesTrackingData::~PlayerHeroesTrackingData() {
    /* XP2 assembly
    0x265a670: ret
    */
    ::xp2::unimplemented(0x265a670);
}

} // namespace c6::heroes

namespace c6::heroes {

// XP2 pending 0x269df60
AutoVariableString Claim::toString() const {
    /* XP2 assembly
    0x269df60: push   r14
    0x269df62: push   rbx
    0x269df63: push   rax
    0x269df64: mov    rbx,rsi
    0x269df67: mov    r14,rdi
    0x269df6a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x269df6f: mov    esi,0x200
    0x269df74: mov    rdi,r14
    0x269df77: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x269df7c: mov    edx,DWORD PTR [rbx]
    0x269df7e: mov    ecx,DWORD PTR [rbx+0x4]
    0x269df81: mov    r8d,DWORD PTR [rbx+0x8]
    0x269df85: lea    rsi,[rip+0x86476c]        # 2f026f8 <Serialization::CurrentVersion+0x34c>
    0x269df8c: xor    eax,eax
    0x269df8e: mov    rdi,r14
    0x269df91: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x269df96: mov    rax,r14
    0x269df99: add    rsp,0x8
    0x269df9d: pop    rbx
    0x269df9e: pop    r14
    0x269dfa0: ret
    0x269dfa1: mov    rbx,rax
    0x269dfa4: mov    rdi,r14
    0x269dfa7: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269dfac: mov    rdi,rbx
    0x269dfaf: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x269df60);
}

} // namespace c6::heroes

namespace c6::heroes {

// XP2 pending 0x265b010
GameCore::Player::HeroDiscoveryWeightArray Player::GetDiscoveryOrder() const {
    /* XP2 assembly
    0x265b010: push   rbx
    0x265b011: mov    rbx,rdi
    0x265b014: add    rsi,0x158
    0x265b01b: call   1f3cd00 <eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>::vector(eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator> const&)@plt>
    0x265b020: mov    rax,rbx
    0x265b023: pop    rbx
    0x265b024: ret
    */
    ::xp2::unimplemented(0x265b010);
}

// XP2 pending 0x269b610
void Player::Construct(GameCore::Player::Instance * pkParent) {
    /* XP2 assembly
    0x269b610: push   rbp
    0x269b611: push   r15
    0x269b613: push   r14
    0x269b615: push   r13
    0x269b617: push   r12
    0x269b619: push   rbx
    0x269b61a: sub    rsp,0x58
    0x269b61e: mov    rbp,rsi
    0x269b621: mov    rbx,rdi
    0x269b624: lea    rsi,[rip+0x866f21]        # 2f0254c <Serialization::CurrentVersion+0x1a0>
    0x269b62b: lea    rdi,[rsp+0x8]
    0x269b630: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x269b635: call   1e06a60 <AutoVariable::GetSyncManager()@plt>
    0x269b63a: lea    rdx,[rsp+0x8]
    0x269b63f: mov    rdi,rbx
    0x269b642: mov    rsi,rbx
    0x269b645: mov    rcx,rax
    0x269b648: call   1f4d850 <FAutoArchiveClassContainer<GameCore::Player::Heroes>::FAutoArchiveClassContainer(GameCore::Player::Heroes&, AutoVariableString const&, FGameSyncInterface*)@plt>
    0x269b64d: lea    rdi,[rsp+0x8]
    0x269b652: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b657: mov    QWORD PTR [rbx+0x98],rbp
    0x269b65e: lea    rsi,[rip+0x866d4b]        # 2f023b0 <Serialization::CurrentVersion+0x4>
    0x269b665: lea    rdi,[rsp+0x8]
    0x269b66a: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x269b66f: lea    r14,[rbx+0xa0]
    0x269b676: mov    DWORD PTR [rsp+0x2c],0x0
    0x269b67e: lea    rsi,[rsp+0x8]
    0x269b683: lea    rcx,[rsp+0x2c]
    0x269b688: xor    r8d,r8d
    0x269b68b: mov    rdi,r14
    0x269b68e: mov    rdx,rbx
    0x269b691: call   1e93b80 <FAutoVariable<int, GameCore::Player::Heroes>::FAutoVariable(AutoVariableString const&, FAutoArchive&, int&&, bool)@plt>
    0x269b696: lea    rdi,[rsp+0x8]
    0x269b69b: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b6a0: lea    rsi,[rip+0x866d24]        # 2f023cb <Serialization::CurrentVersion+0x1f>
    0x269b6a7: lea    rdi,[rsp+0x8]
    0x269b6ac: mov    QWORD PTR [rsp+0x50],r14
    0x269b6b1: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x269b6b6: lea    r15,[rbx+0xb8]
    0x269b6bd: lea    rsi,[rsp+0x8]
    0x269b6c2: mov    rdi,r15
    0x269b6c5: mov    rdx,rbx
    0x269b6c8: call   1e9bcb0 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Heroes>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x269b6cd: lea    rdi,[rsp+0x8]
    0x269b6d2: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b6d7: lea    rsi,[rip+0x866d02]        # 2f023e0 <Serialization::CurrentVersion+0x34>
    0x269b6de: lea    rdi,[rsp+0x8]
    0x269b6e3: mov    QWORD PTR [rsp+0x48],r15
    0x269b6e8: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x269b6ed: lea    r12,[rbx+0xe8]
    0x269b6f4: lea    rsi,[rsp+0x8]
    0x269b6f9: mov    rdi,r12
    0x269b6fc: mov    rdx,rbx
    0x269b6ff: call   1f29b10 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x269b704: lea    rdi,[rsp+0x8]
    0x269b709: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b70e: lea    rsi,[rip+0x866ce6]        # 2f023fb <Serialization::CurrentVersion+0x4f>
    0x269b715: lea    rdi,[rsp+0x8]
    0x269b71a: mov    QWORD PTR [rsp+0x40],r12
    0x269b71f: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x269b724: lea    r13,[rbx+0x118]
    0x269b72b: lea    rsi,[rsp+0x8]
    0x269b730: mov    rdi,r13
    0x269b733: mov    rdx,rbx
    0x269b736: call   1f29b10 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x269b73b: lea    rdi,[rsp+0x8]
    0x269b740: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b745: lea    rsi,[rip+0x866cc7]        # 2f02413 <Serialization::CurrentVersion+0x67>
    0x269b74c: lea    rdi,[rsp+0x8]
    0x269b751: mov    QWORD PTR [rsp+0x38],r13
    0x269b756: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x269b75b: lea    rbp,[rbx+0x148]
    0x269b762: lea    rsi,[rsp+0x8]
    0x269b767: mov    rdi,rbp
    0x269b76a: mov    rdx,rbx
    0x269b76d: call   1f36910 <FAutoVariable<eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>, GameCore::Player::Heroes>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x269b772: lea    rdi,[rsp+0x8]
    0x269b777: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b77c: lea    rsi,[rip+0x866ca7]        # 2f0242a <Serialization::CurrentVersion+0x7e>
    0x269b783: lea    rdi,[rsp+0x8]
    0x269b788: mov    QWORD PTR [rsp+0x30],rbp
    0x269b78d: call   1e74150 <AutoVariableString::AutoVariableString(char const*)@plt>
    0x269b792: lea    r14,[rbx+0x178]
    0x269b799: lea    rsi,[rsp+0x8]
    0x269b79e: mov    rdi,r14
    0x269b7a1: mov    rdx,rbx
    0x269b7a4: call   1e9ba50 <FAutoVariable<eastl::vector<GameCore::Player::HeroClaimData, eastl::allocator>, GameCore::Player::Heroes>::FAutoVariable(AutoVariableString const&, FAutoArchive&)@plt>
    0x269b7a9: lea    rdi,[rsp+0x8]
    0x269b7ae: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b7b3: lea    r15,[rbx+0x1a8]
    0x269b7ba: mov    rdi,r15
    0x269b7bd: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x269b7c2: lea    r12,[rbx+0x1b8]
    0x269b7c9: mov    rdi,r12
    0x269b7cc: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x269b7d1: lea    r13,[rbx+0x1c8]
    0x269b7d8: mov    rdi,r13
    0x269b7db: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x269b7e0: lea    rdi,[rbx+0x1d8]
    0x269b7e7: call   1e7c580 <GameCore::Message::Handle::Handle()@plt>
    0x269b7ec: mov    DWORD PTR [rbx+0x1e8],0xffffffff
    0x269b7f6: add    rsp,0x58
    0x269b7fa: pop    rbx
    0x269b7fb: pop    r12
    0x269b7fd: pop    r13
    0x269b7ff: pop    r14
    0x269b801: pop    r15
    0x269b803: pop    rbp
    0x269b804: ret
    0x269b805: mov    rbp,rax
    0x269b808: mov    rdi,r13
    0x269b80b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269b810: jmp    269b815
    0x269b812: mov    rbp,rax
    0x269b815: mov    rdi,r12
    0x269b818: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269b81d: jmp    269b822
    0x269b81f: mov    rbp,rax
    0x269b822: mov    rdi,r15
    0x269b825: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269b82a: jmp    269b82f
    0x269b82c: mov    rbp,rax
    0x269b82f: mov    rdi,r14
    0x269b832: call   1e923f0 <FAutoVariable<eastl::vector<GameCore::Player::HeroClaimData, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b837: jmp    269b84b
    0x269b839: mov    rbp,rax
    0x269b83c: lea    rdi,[rsp+0x8]
    0x269b841: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b846: jmp    269b84b
    0x269b848: mov    rbp,rax
    0x269b84b: mov    rdi,QWORD PTR [rsp+0x30]
    0x269b850: call   1e1e9f0 <FAutoVariable<eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b855: mov    rdi,QWORD PTR [rsp+0x38]
    0x269b85a: call   1e87250 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b85f: mov    rdi,QWORD PTR [rsp+0x40]
    0x269b864: call   1e87250 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b869: mov    rdi,QWORD PTR [rsp+0x48]
    0x269b86e: call   1f93b60 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b873: mov    rdi,QWORD PTR [rsp+0x50]
    0x269b878: call   1fa28a0 <FAutoVariable<int, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b87d: mov    rdi,rbx
    0x269b880: call   1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    0x269b885: mov    rdi,rbp
    0x269b888: call   1f76d40 <_Unwind_Resume@plt>
    0x269b88d: mov    rbp,rax
    0x269b890: lea    rdi,[rsp+0x8]
    0x269b895: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b89a: jmp    269b855
    0x269b89c: mov    rbp,rax
    0x269b89f: jmp    269b855
    0x269b8a1: mov    rbp,rax
    0x269b8a4: lea    rdi,[rsp+0x8]
    0x269b8a9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b8ae: jmp    269b85f
    0x269b8b0: mov    rbp,rax
    0x269b8b3: jmp    269b85f
    0x269b8b5: mov    rbp,rax
    0x269b8b8: lea    rdi,[rsp+0x8]
    0x269b8bd: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b8c2: jmp    269b869
    0x269b8c4: mov    rbp,rax
    0x269b8c7: jmp    269b869
    0x269b8c9: mov    rbp,rax
    0x269b8cc: lea    rdi,[rsp+0x8]
    0x269b8d1: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b8d6: jmp    269b873
    0x269b8d8: mov    rbp,rax
    0x269b8db: jmp    269b873
    0x269b8dd: mov    rbp,rax
    0x269b8e0: lea    rdi,[rsp+0x8]
    0x269b8e5: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b8ea: jmp    269b87d
    0x269b8ec: mov    rbp,rax
    0x269b8ef: jmp    269b87d
    0x269b8f1: mov    rbp,rax
    0x269b8f4: lea    rdi,[rsp+0x8]
    0x269b8f9: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x269b8fe: mov    rdi,rbp
    0x269b901: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x269b610);
}

// XP2 pending 0x269b910
void Player::Destruct() {
    /* XP2 assembly
    0x269b910: push   rbx
    0x269b911: mov    rbx,rdi
    0x269b914: lea    rdi,[rbx+0x1d8]
    0x269b91b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269b920: lea    rdi,[rbx+0x1c8]
    0x269b927: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269b92c: lea    rdi,[rbx+0x1b8]
    0x269b933: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269b938: lea    rdi,[rbx+0x1a8]
    0x269b93f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x269b944: lea    rdi,[rbx+0x178]
    0x269b94b: call   1e923f0 <FAutoVariable<eastl::vector<GameCore::Player::HeroClaimData, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b950: lea    rdi,[rbx+0x148]
    0x269b957: call   1e1e9f0 <FAutoVariable<eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b95c: lea    rdi,[rbx+0x118]
    0x269b963: call   1e87250 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b968: lea    rdi,[rbx+0xe8]
    0x269b96f: call   1e87250 <FAutoVariable<eastl::vector<int, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b974: lea    rdi,[rbx+0xb8]
    0x269b97b: call   1f93b60 <FAutoVariable<eastl::vector<bool, eastl::allocator>, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b980: lea    rdi,[rbx+0xa0]
    0x269b987: call   1fa28a0 <FAutoVariable<int, GameCore::Player::Heroes>::~FAutoVariable()@plt>
    0x269b98c: mov    rdi,rbx
    0x269b98f: pop    rbx
    0x269b990: jmp    1eaae70 <FAutoArchive::~FAutoArchive()@plt>
    */
    ::xp2::unimplemented(0x269b910);
}

// XP2 pending 0x269c3c0
String::Basic Player::DiscoveryOrderToString() const {
    /* XP2 assembly
    0x269c3c0: push   rbp
    0x269c3c1: push   r15
    0x269c3c3: push   r14
    0x269c3c5: push   r13
    0x269c3c7: push   r12
    0x269c3c9: push   rbx
    0x269c3ca: sub    rsp,0xa8
    0x269c3d1: mov    rbx,rsi
    0x269c3d4: lea    rsi,[rip+0x8660cb]        # 2f024a6 <Serialization::CurrentVersion+0xfa>
    0x269c3db: mov    QWORD PTR [rsp+0x8],rdi
    0x269c3e0: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x269c3e5: call   1ec1aa0 <GameCore::Definitions::GetHeroClassDefinitions()@plt>
    0x269c3ea: mov    r13,rax
    0x269c3ed: mov    QWORD PTR [rsp+0x18],rbx
    0x269c3f2: lea    rbp,[rbx+0x158]
    0x269c3f9: mov    rdi,rbp
    0x269c3fc: call   1edb810 <eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>::begin() const@plt>
    0x269c401: mov    rbx,rax
    0x269c404: mov    QWORD PTR [rsp+0x20],rbp
    0x269c409: mov    rdi,rbp
    0x269c40c: call   1ecb3a0 <eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>::end() const@plt>
    0x269c411: mov    rbp,rax
    0x269c414: cmp    rbx,rbp
    0x269c417: je     269c4b0
    0x269c41d: lea    r14,[rsp+0x10]
    0x269c422: lea    r15,[rsp+0x28]
    0x269c427: nop    WORD PTR [rax+rax*1+0x0]
    0x269c430: mov    esi,DWORD PTR [rbx]
    0x269c432: mov    rdi,r13
    0x269c435: call   1f25f50 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::At(unsigned int) const@plt>
    0x269c43a: lea    r12,[rip+0x761b30]        # 2dfdf71 <typeinfo name for std::__1::__function::__base<GameCore::AI::OffTurnProcessingStatus ()>+0x441>
    0x269c441: test   rax,rax
    0x269c444: je     269c451
    0x269c446: mov    rdi,rax
    0x269c449: call   1f56550 <GameCore::Definition::HeroClass::GetName() const@plt>
    0x269c44e: mov    r12,rax
    0x269c451: mov    rdi,r14
    0x269c454: lea    rsi,[rip+0x7608f7]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x269c45b: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x269c460: mov    rdi,r15
    0x269c463: mov    rsi,r12
    0x269c466: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x269c46b: mov    rdi,r15
    0x269c46e: call   1e68110 <Localization::String::toUTF8()@plt>
    0x269c473: mov    rdx,rax
    0x269c476: mov    ecx,DWORD PTR [rbx+0x4]
    0x269c479: xor    eax,eax
    0x269c47b: mov    rdi,r14
    0x269c47e: lea    rsi,[rip+0x86603c]        # 2f024c1 <Serialization::CurrentVersion+0x115>
    0x269c485: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x269c48a: mov    rdi,r15
    0x269c48d: call   1e2f960 <Localization::String::~String()@plt>
    0x269c492: mov    rdi,QWORD PTR [rsp+0x8]
    0x269c497: mov    rsi,r14
    0x269c49a: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x269c49f: mov    rdi,r14
    0x269c4a2: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x269c4a7: add    rbx,0x8
    0x269c4ab: cmp    rbx,rbp
    0x269c4ae: jne    269c430
    0x269c4b0: mov    rdi,r13
    0x269c4b3: call   1e39800 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::begin() const@plt>
    0x269c4b8: mov    rbx,rax
    0x269c4bb: mov    rdi,r13
    0x269c4be: call   1ebac70 <GameCore::Definition::DefinitionCollectionWithTypeIndex<GameCore::Definition::HeroClass>::end() const@plt>
    0x269c4c3: mov    r13,rax
    0x269c4c6: cmp    rbx,r13
    0x269c4c9: je     269c5c5
    0x269c4cf: mov    r12,QWORD PTR [rsp+0x20]
    0x269c4d4: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x269c4e0: mov    r15,QWORD PTR [rbx]
    0x269c4e3: test   r15,r15
    0x269c4e6: je     269c5b8
    0x269c4ec: mov    rdi,r15
    0x269c4ef: call   1f87570 <GameCore::Definition::HeroClass::GetCollectionIndex() const@plt>
    0x269c4f4: mov    ebp,eax
    0x269c4f6: mov    rdi,r12
    0x269c4f9: call   1edb810 <eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>::begin() const@plt>
    0x269c4fe: mov    r14,rax
    0x269c501: mov    rdi,r12
    0x269c504: call   1ecb3a0 <eastl::vector<GameCore::Player::HeroDiscoveryWeightData, eastl::allocator>::end() const@plt>
    0x269c509: cmp    r14,rax
    0x269c50c: je     269c53f
    0x269c50e: add    r14,0x8
    0x269c512: xor    ecx,ecx
    0x269c514: data16 data16 cs nop WORD PTR [rax+rax*1+0x0]
    0x269c520: lea    rsi,[r14+0x8]
    0x269c524: cmp    DWORD PTR [r14-0x8],ebp
    0x269c528: mov    dl,0x1
    0x269c52a: je     269c52e
    0x269c52c: mov    edx,ecx
    0x269c52e: je     269c53a
    0x269c530: cmp    rax,r14
    0x269c533: mov    r14,rsi
    0x269c536: mov    ecx,edx
    0x269c538: jne    269c520
    0x269c53a: test   dl,0x1
    0x269c53d: jne    269c5b8
    0x269c53f: mov    rdi,QWORD PTR [rsp+0x18]
    0x269c544: mov    esi,ebp
    0x269c546: call   1f042f0 <GameCore::Player::Heroes::IsHeroDiscovered(GameCore::HeroClassTypes) const@plt>
    0x269c54b: mov    ebp,eax
    0x269c54d: lea    r14,[rsp+0x10]
    0x269c552: mov    rdi,r14
    0x269c555: lea    rsi,[rip+0x7607f6]        # 2dfcd52 <typeinfo name for GameCore::AI::CityBuild::CalculateYields()::$_8+0x582>
    0x269c55c: call   1f9cfb0 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::BasicT(char const*)@plt>
    0x269c561: mov    rdi,r15
    0x269c564: call   1f56550 <GameCore::Definition::HeroClass::GetName() const@plt>
    0x269c569: lea    r15,[rsp+0x28]
    0x269c56e: mov    rdi,r15
    0x269c571: mov    rsi,rax
    0x269c574: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x269c579: mov    rdi,r15
    0x269c57c: call   1e68110 <Localization::String::toUTF8()@plt>
    0x269c581: mov    rdx,rax
    0x269c584: movzx  ecx,bpl
    0x269c588: neg    ecx
    0x269c58a: xor    eax,eax
    0x269c58c: mov    rdi,r14
    0x269c58f: lea    rsi,[rip+0x865f2b]        # 2f024c1 <Serialization::CurrentVersion+0x115>
    0x269c596: call   1e7f590 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::Format(char const*, ...)@plt>
    0x269c59b: mov    rdi,r15
    0x269c59e: call   1e2f960 <Localization::String::~String()@plt>
    0x269c5a3: mov    rdi,QWORD PTR [rsp+0x8]
    0x269c5a8: mov    rsi,r14
    0x269c5ab: call   1eae310 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const& String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::operator+=<Platform::StaticHeapAllocator<5, 0> >(String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0> const&)@plt>
    0x269c5b0: mov    rdi,r14
    0x269c5b3: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x269c5b8: add    rbx,0x8
    0x269c5bc: cmp    rbx,r13
    0x269c5bf: jne    269c4e0
    0x269c5c5: mov    rax,QWORD PTR [rsp+0x8]
    0x269c5ca: add    rsp,0xa8
    0x269c5d1: pop    rbx
    0x269c5d2: pop    r12
    0x269c5d4: pop    r13
    0x269c5d6: pop    r14
    0x269c5d8: pop    r15
    0x269c5da: pop    rbp
    0x269c5db: ret
    0x269c5dc: jmp    269c5f1
    0x269c5de: jmp    269c5ec
    0x269c5e0: jmp    269c5f1
    0x269c5e2: jmp    269c5f1
    0x269c5e4: jmp    269c5f6
    0x269c5e6: jmp    269c5ec
    0x269c5e8: jmp    269c5f1
    0x269c5ea: jmp    269c5ec
    0x269c5ec: mov    rbx,rax
    0x269c5ef: jmp    269c603
    0x269c5f1: mov    rbx,rax
    0x269c5f4: jmp    269c60d
    0x269c5f6: mov    rbx,rax
    0x269c5f9: lea    rdi,[rsp+0x28]
    0x269c5fe: call   1e2f960 <Localization::String::~String()@plt>
    0x269c603: lea    rdi,[rsp+0x10]
    0x269c608: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x269c60d: mov    rdi,QWORD PTR [rsp+0x8]
    0x269c612: call   1fb9720 <String::BasicT<Platform::StaticHeapAllocator<5, 0>, (String::Encoding)0>::~BasicT()@plt>
    0x269c617: mov    rdi,rbx
    0x269c61a: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x269c3c0);
}

// XP2 pending 0x269cad0
bool Player::AIAttemptDiscoverHero() {
    /* XP2 assembly
    0x269cad0: push   rbp
    0x269cad1: push   r15
    0x269cad3: push   r14
    0x269cad5: push   r13
    0x269cad7: push   r12
    0x269cad9: push   rbx
    0x269cada: sub    rsp,0x28
    0x269cade: mov    rdi,QWORD PTR [rdi+0x98]
    0x269cae5: call   1e9f910 <GameCore::Player::Instance::IsMajor() const@plt>
    0x269caea: test   al,al
    0x269caec: je     269cc1a
    0x269caf2: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x269caf7: mov    r14,rax
    0x269cafa: xor    ebp,ebp
    0x269cafc: test   r14,r14
    0x269caff: je     269cc21
    0x269cb05: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x269cb0a: mov    rdi,rax
    0x269cb0d: call   1e6cc10 <GameCore::Game::GlobalParameters::HERO_AI_DISCOVERY_MIN_TURN_STANDARD() const@plt>
    0x269cb12: test   eax,eax
    0x269cb14: js     269cb25
    0x269cb16: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x269cb1b: mov    rdi,rax
    0x269cb1e: call   1e6cc10 <GameCore::Game::GlobalParameters::HERO_AI_DISCOVERY_MIN_TURN_STANDARD() const@plt>
    0x269cb23: mov    ebp,eax
    0x269cb25: lea    rbx,[rsp+0x10]
    0x269cb2a: mov    rdi,rbx
    0x269cb2d: mov    esi,ebp
    0x269cb2f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269cb34: lea    rbp,[rsp+0x8]
    0x269cb39: xor    r15d,r15d
    0x269cb3c: xor    esi,esi
    0x269cb3e: mov    rdi,rbp
    0x269cb41: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269cb46: mov    rdi,rbx
    0x269cb49: mov    rsi,rbp
    0x269cb4c: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x269cb51: test   al,al
    0x269cb53: je     269cba6
    0x269cb55: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x269cb5a: mov    rbx,rax
    0x269cb5d: lea    r13,[rsp+0x20]
    0x269cb62: lea    r12,[rsp+0x10]
    0x269cb67: mov    rdi,r13
    0x269cb6a: mov    rsi,r12
    0x269cb6d: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x269cb72: lea    rbp,[rsp+0x8]
    0x269cb77: mov    rdi,rbp
    0x269cb7a: mov    rsi,rbx
    0x269cb7d: mov    rdx,r13
    0x269cb80: call   1fafe60 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(FixedPointT<8u>)@plt>
    0x269cb85: mov    rdi,r12
    0x269cb88: mov    rsi,rbp
    0x269cb8b: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x269cb90: mov    rdi,r14
    0x269cb93: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x269cb98: mov    ebx,eax
    0x269cb9a: mov    rdi,r12
    0x269cb9d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x269cba2: cmp    ebx,eax
    0x269cba4: jl     269cc1a
    0x269cba6: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x269cbab: mov    rdi,rax
    0x269cbae: call   1f025f0 <GameCore::Game::GlobalParameters::HERO_AI_DISCOVERY_OVERALL_CHANCE_STANDARD() const@plt>
    0x269cbb3: test   eax,eax
    0x269cbb5: js     269cbc7
    0x269cbb7: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x269cbbc: mov    rdi,rax
    0x269cbbf: call   1f025f0 <GameCore::Game::GlobalParameters::HERO_AI_DISCOVERY_OVERALL_CHANCE_STANDARD() const@plt>
    0x269cbc4: mov    r15d,eax
    0x269cbc7: lea    rbx,[rsp+0x8]
    0x269cbcc: mov    rdi,rbx
    0x269cbcf: mov    esi,r15d
    0x269cbd2: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269cbd7: lea    rbp,[rsp+0x18]
    0x269cbdc: xor    esi,esi
    0x269cbde: mov    rdi,rbp
    0x269cbe1: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269cbe6: mov    rdi,rbx
    0x269cbe9: mov    rsi,rbp
    0x269cbec: call   1e6bce0 <FixedPointT<8u>::operator>(FixedPointT<8u> const&) const@plt>
    0x269cbf1: test   al,al
    0x269cbf3: je     269cc1e
    0x269cbf5: lea    rdx,[rip+0x865926]        # 2f02522 <Serialization::CurrentVersion+0x176>
    0x269cbfc: mov    esi,0x64
    0x269cc01: mov    rdi,r14
    0x269cc04: call   1fb94d0 <GameCore::Game::Instance::GetRandNum(unsigned short, char const*)@plt>
    0x269cc09: movzx  ebx,ax
    0x269cc0c: lea    rdi,[rsp+0x8]
    0x269cc11: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x269cc16: cmp    eax,ebx
    0x269cc18: jge    269cc1e
    0x269cc1a: xor    ebp,ebp
    0x269cc1c: jmp    269cc21
    0x269cc1e: mov    bpl,0x1
    0x269cc21: mov    eax,ebp
    0x269cc23: add    rsp,0x28
    0x269cc27: pop    rbx
    0x269cc28: pop    r12
    0x269cc2a: pop    r13
    0x269cc2c: pop    r14
    0x269cc2e: pop    r15
    0x269cc30: pop    rbp
    0x269cc31: ret
    */
    ::xp2::unimplemented(0x269cad0);
}

// XP2 pending 0x269d7f0
bool Player::CanAIClaimHeroNow(GameCore::HeroClassTypes eHeroClassType) const {
    /* XP2 assembly
    0x269d7f0: push   rbp
    0x269d7f1: push   r15
    0x269d7f3: push   r14
    0x269d7f5: push   r13
    0x269d7f7: push   r12
    0x269d7f9: push   rbx
    0x269d7fa: sub    rsp,0x18
    0x269d7fe: mov    rbx,rdi
    0x269d801: mov    rdi,QWORD PTR [rbx+0x98]
    0x269d808: call   1f5f8e0 <GameCore::Player::Instance::IsAI() const@plt>
    0x269d80d: mov    bpl,0x1
    0x269d810: test   al,al
    0x269d812: je     269d8cf
    0x269d818: add    rbx,0x188
    0x269d81f: mov    rdi,rbx
    0x269d822: call   1e95fa0 <eastl::vector<GameCore::Player::HeroClaimData, eastl::allocator>::size() const@plt>
    0x269d827: test   eax,eax
    0x269d829: je     269d8cf
    0x269d82f: mov    rdi,rbx
    0x269d832: call   1e92bf0 <eastl::vector<GameCore::Player::HeroClaimData, eastl::allocator>::back() const@plt>
    0x269d837: mov    r14,rax
    0x269d83a: call   1e3f090 <GameCore::Player::Heroes::GetCurrentEra() const@plt>
    0x269d83f: cmp    DWORD PTR [r14+0x4],eax
    0x269d843: je     269d8cd
    0x269d849: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x269d84e: mov    rdi,rax
    0x269d851: call   1e53f00 <GameCore::Game::GlobalParameters::HERO_AI_CLAIM_MIN_TURN_INTERVAL_STANDARD() const@plt>
    0x269d856: test   eax,eax
    0x269d858: js     269d86b
    0x269d85a: call   1ebacf0 <GameCore::Context::Globals::GetParameters()@plt>
    0x269d85f: mov    rdi,rax
    0x269d862: call   1e53f00 <GameCore::Game::GlobalParameters::HERO_AI_CLAIM_MIN_TURN_INTERVAL_STANDARD() const@plt>
    0x269d867: mov    esi,eax
    0x269d869: jmp    269d86d
    0x269d86b: xor    esi,esi
    0x269d86d: lea    r15,[rsp+0x10]
    0x269d872: mov    rdi,r15
    0x269d875: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x269d87a: call   1ebcf10 <GameCore::Rules::Economic::Get()@plt>
    0x269d87f: mov    rbx,rax
    0x269d882: mov    r12,rsp
    0x269d885: mov    rdi,r12
    0x269d888: mov    rsi,r15
    0x269d88b: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x269d890: lea    r13,[rsp+0x8]
    0x269d895: mov    rdi,r13
    0x269d898: mov    rsi,rbx
    0x269d89b: mov    rdx,r12
    0x269d89e: call   1fafe60 <GameCore::Rules::Economic::Instance::AdjustForGameSpeed(FixedPointT<8u>)@plt>
    0x269d8a3: mov    rdi,r15
    0x269d8a6: mov    rsi,r13
    0x269d8a9: call   1e2efc0 <FixedPointT<8u>::operator=(FixedPointT<8u> const&)@plt>
    0x269d8ae: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x269d8b3: mov    rdi,rax
    0x269d8b6: call   1fb9188 <GameCore::Game::Instance::GetCurrentGameTurn() const@plt>
    0x269d8bb: mov    ebx,eax
    0x269d8bd: sub    ebx,DWORD PTR [r14+0x8]
    0x269d8c1: mov    rdi,r15
    0x269d8c4: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x269d8c9: cmp    ebx,eax
    0x269d8cb: jge    269d8cf
    0x269d8cd: xor    ebp,ebp
    0x269d8cf: mov    eax,ebp
    0x269d8d1: add    rsp,0x18
    0x269d8d5: pop    rbx
    0x269d8d6: pop    r12
    0x269d8d8: pop    r13
    0x269d8da: pop    r14
    0x269d8dc: pop    r15
    0x269d8de: pop    rbp
    0x269d8df: ret
    */
    ::xp2::unimplemented(0x269d7f0);
}

} // namespace c6::heroes

namespace c6::heroes {

// XP2 pending 0x265af40
void RosterHero::Construct(const GameCore::Unit::Hero &) {
    /* XP2 assembly
    0x265af40: push   r14
    0x265af42: push   rbx
    0x265af43: push   rax
    0x265af44: mov    rbx,rsi
    0x265af47: mov    r14,rdi
    0x265af4a: call   1e63020 <GameCore::ParentPtr<GameCore::Unit::Instance>::ParentPtr(GameCore::ParentPtr<GameCore::Unit::Instance> const&)@plt>
    0x265af4f: mov    eax,DWORD PTR [rbx+0x8]
    0x265af52: mov    DWORD PTR [r14+0x8],eax
    0x265af56: lea    rdi,[r14+0x10]
    0x265af5a: add    rbx,0x10
    0x265af5e: mov    rsi,rbx
    0x265af61: call   1f4aba0 <GameCore::Player::CityID::CityID(GameCore::Player::CityID const&)@plt>
    0x265af66: add    rsp,0x8
    0x265af6a: pop    rbx
    0x265af6b: pop    r14
    0x265af6d: ret
    0x265af6e: mov    rbx,rax
    0x265af71: mov    rdi,r14
    0x265af74: call   1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    0x265af79: mov    rdi,rbx
    0x265af7c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x265af40);
}

// XP2 pending 0x265afb0
void RosterHero::Destruct() {
    /* XP2 assembly
    0x265afb0: jmp    1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    */
    ::xp2::unimplemented(0x265afb0);
}

// XP2 pending 0x265b2c0
const GameCore::Unit::Instance * RosterHero::GetUnit() const {
    /* XP2 assembly
    0x265b2c0: jmp    1e49db0 <GameCore::ParentPtr<GameCore::Unit::Instance>::get() const@plt>
    */
    ::xp2::unimplemented(0x265b2c0);
}

// XP2 pending 0x2c1bbe0
void RosterHero::Construct() {
    /* XP2 assembly
    0x2c1bbe0: push   r14
    0x2c1bbe2: push   rbx
    0x2c1bbe3: push   rax
    0x2c1bbe4: mov    rbx,rdi
    0x2c1bbe7: xor    esi,esi
    0x2c1bbe9: call   1f65840 <GameCore::ParentPtr<GameCore::Unit::Instance>::ParentPtr(GameCore::Unit::Instance*)@plt>
    0x2c1bbee: mov    DWORD PTR [rbx+0x8],0xffffffff
    0x2c1bbf5: lea    rdi,[rbx+0x10]
    0x2c1bbf9: call   1e63ec0 <GameCore::Player::CityID::CityID()@plt>
    0x2c1bbfe: mov    rdi,rbx
    0x2c1bc01: call   1faa820 <GameCore::Unit::Hero::Reset()@plt>
    0x2c1bc06: add    rsp,0x8
    0x2c1bc0a: pop    rbx
    0x2c1bc0b: pop    r14
    0x2c1bc0d: ret
    0x2c1bc0e: mov    r14,rax
    0x2c1bc11: mov    rdi,rbx
    0x2c1bc14: call   1f88790 <GameCore::ParentPtr<GameCore::Unit::Instance>::~ParentPtr()@plt>
    0x2c1bc19: mov    rdi,r14
    0x2c1bc1c: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c1bbe0);
}

// XP2 pending 0x2c1bd40
AutoVariableString RosterHero::toString() const {
    /* XP2 assembly
    0x2c1bd40: push   r14
    0x2c1bd42: push   rbx
    0x2c1bd43: push   rax
    0x2c1bd44: mov    r14,rsi
    0x2c1bd47: mov    rbx,rdi
    0x2c1bd4a: call   1e9e2c0 <AutoVariableString::AutoVariableString()@plt>
    0x2c1bd4f: mov    esi,0x200
    0x2c1bd54: mov    rdi,rbx
    0x2c1bd57: call   1ea50e0 <eastl::basic_string<char, eastl::allocator>::reserve(unsigned int)@plt>
    0x2c1bd5c: mov    edx,DWORD PTR [r14+0x8]
    0x2c1bd60: lea    rsi,[rip+0x355cd9]        # 2f71a40 <Serialization::CurrentVersion+0x4>
    0x2c1bd67: xor    eax,eax
    0x2c1bd69: mov    rdi,rbx
    0x2c1bd6c: call   1ef8e20 <eastl::basic_string<char, eastl::allocator>::sprintf(char const*, ...)@plt>
    0x2c1bd71: mov    rax,rbx
    0x2c1bd74: add    rsp,0x8
    0x2c1bd78: pop    rbx
    0x2c1bd79: pop    r14
    0x2c1bd7b: ret
    0x2c1bd7c: mov    r14,rax
    0x2c1bd7f: mov    rdi,rbx
    0x2c1bd82: call   1f14350 <eastl::basic_string<char, eastl::allocator>::~basic_string()@plt>
    0x2c1bd87: mov    rdi,r14
    0x2c1bd8a: call   1f76d40 <_Unwind_Resume@plt>
    */
    ::xp2::unimplemented(0x2c1bd40);
}

// XP2 pending 0x2c2d5d0
GameCore::Unit::Hero & RosterHero::Assign(const GameCore::Unit::Hero &) {
    /* XP2 assembly
    0x2c2d5d0: push   r14
    0x2c2d5d2: push   rbx
    0x2c2d5d3: push   rax
    0x2c2d5d4: mov    rbx,rsi
    0x2c2d5d7: mov    r14,rdi
    0x2c2d5da: call   1fb0b50 <GameCore::ParentPtr<GameCore::Unit::Instance>::operator=(GameCore::ParentPtr<GameCore::Unit::Instance> const&)@plt>
    0x2c2d5df: mov    eax,DWORD PTR [rbx+0x8]
    0x2c2d5e2: mov    DWORD PTR [r14+0x8],eax
    0x2c2d5e6: lea    rdi,[r14+0x10]
    0x2c2d5ea: add    rbx,0x10
    0x2c2d5ee: mov    rsi,rbx
    0x2c2d5f1: call   1f62e60 <GameCore::Player::CityID::operator=(GameCore::Player::CityID const&)@plt>
    0x2c2d5f6: mov    rax,r14
    0x2c2d5f9: add    rsp,0x8
    0x2c2d5fd: pop    rbx
    0x2c2d5fe: pop    r14
    0x2c2d600: ret
    */
    ::xp2::unimplemented(0x2c2d5d0);
}

// XP2 pending 0x2c40820
GameCore::Unit::Hero & RosterHero::Assign(GameCore::Unit::Hero &&) {
    /* XP2 assembly
    0x2c40820: push   r14
    0x2c40822: push   rbx
    0x2c40823: push   rax
    0x2c40824: mov    rbx,rsi
    0x2c40827: mov    r14,rdi
    0x2c4082a: call   1fb0b50 <GameCore::ParentPtr<GameCore::Unit::Instance>::operator=(GameCore::ParentPtr<GameCore::Unit::Instance> const&)@plt>
    0x2c4082f: mov    eax,DWORD PTR [rbx+0x8]
    0x2c40832: mov    DWORD PTR [r14+0x8],eax
    0x2c40836: lea    rdi,[r14+0x10]
    0x2c4083a: add    rbx,0x10
    0x2c4083e: mov    rsi,rbx
    0x2c40841: call   1fb0d70 <GameCore::Player::CityID::operator=(GameCore::Player::CityID&&)@plt>
    0x2c40846: mov    rax,r14
    0x2c40849: add    rsp,0x8
    0x2c4084d: pop    rbx
    0x2c4084e: pop    r14
    0x2c40850: ret
    */
    ::xp2::unimplemented(0x2c40820);
}

} // namespace c6::heroes
