#include "c6/heroes.hpp"
#include "c6/archaeology.hpp"
#include "c6/city_transfer.hpp"
#include "c6/building_overrides.hpp"
#include "c6/cleanup_orders.hpp"
#include "c6/eras.hpp"
#include "c6/fortify.hpp"
#include "c6/player_grants.hpp"
#include "c6/training.hpp"
#include "c6/player_events.hpp"
#include "c6/ranged_operations.hpp"
#include "c6/turn.hpp"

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

// Linux XP2 RVA 0x26594f0
bool Manager::TryPlaceHeroEpic(const Unit* unit, Int work) {
    if (!unit || !world->culture) return false;
    auto& culture = *world->culture;
    const auto roster = world->cities.players.find(unit->owner);
    if (roster == world->cities.players.end()) return false;
    CityRecord* best = nullptr;
    Int best_distance = INT32_MAX, best_slot = -1, building = -1;
    for (auto& [id, city] : roster->second.cities) {
        auto& slots = world->GreatWorks(city);
        if (!slots.CanAddGreatWork(work, culture, &building)) continue;
        const auto slot = slots.GetFreeSlotOfType(building, hero_slot);
        if (slot < 0) continue;
        if (id == unit->hero_origin.id) {
            best = &city;
            best_slot = slot;
            break;
        }
        const auto distance = game(*this).map->GetPlotDistance(city.GetLocation(), unit->operations.location);
        if (!best || distance < best_distance) {
            best = &city;
            best_slot = slot;
            best_distance = distance;
        }
    }
    if (!best) return false;
    // XP2 retains the best city and slot, but reuses the last building output.
    world->GreatWorks(*best).AddGreatWorkToSlot(work, building, best_slot, culture);
    if (culture.report) culture.report({unit->owner, UINT32_MAX, best->GetLocation(), building, work});
    return true;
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
        if (!cleanup_orders::Property{value.type, value.bits, value.flags}) return;
        if (!can_resurrect) throw std::logic_error("missing hero resurrection query");
        if (can_resurrect(*hero, *other)) {
            if (!resurrect) throw std::logic_error("missing hero resurrection handler");
            resurrect(*hero, *other, result.GetLocation(), final_damage - damage);
        }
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

#if 0 // XP2 scaffold
// GameCore::Game::HeroesManager
// XP2 pending 0x2654b60
const GameCore::Game::HeroesManager & c6::heroes::Manager::Get() {
    throw "TODO: reconstruct 0x2654b60";
}
// XP2 pending 0x2654c20
GameCore::Game::HeroesManager * c6::heroes::Manager::CreateComponent() {
    throw "TODO: reconstruct 0x2654c20";
}
// XP2 pending 0x2654c90
c6::heroes::Manager::Manager() {
    throw "TODO: reconstruct 0x2654c90";
}
// XP2 pending 0x26550c0
c6::heroes::Manager::~Manager() {
    throw "TODO: reconstruct 0x26550c0";
}
// XP2 pending 0x26551e0
c6::heroes::Manager::~Manager() {
    throw "TODO: reconstruct 0x26551e0";
}
// XP2 pending 0x2655220
void c6::heroes::Manager::Initialize(GameCore::Game::IInstance * pkParent) {
    throw "TODO: reconstruct 0x2655220";
}
// XP2 pending 0x2655da0
void c6::heroes::Manager::Uninitialize() {
    throw "TODO: reconstruct 0x2655da0";
}
// XP2 pending 0x2656090
const GameCore::Game::Instance * c6::heroes::Manager::GetParent() const {
    throw "TODO: reconstruct 0x2656090";
}
// XP2 pending 0x26560a0
GameCore::Game::Instance * c6::heroes::Manager::EditParent() {
    throw "TODO: reconstruct 0x26560a0";
}
// XP2 pending 0x2657a00
void c6::heroes::Manager::LogEvent(GameCore::HeroClassTypes eHeroClass, GameCore::PlayerTypes ePlayer, String::Basic sEvent) const {
    throw "TODO: reconstruct 0x2657a00";
}
// XP2 pending 0x2658c00
bool c6::heroes::Manager::IsHeroUnitSpawnAtHolySite(GameCore::UnitTypes eUnitType) const {
    throw "TODO: reconstruct 0x2658c00";
}
// XP2 pending 0x2659750
bool c6::heroes::Manager::TryAddHeroArtifactToBuilding(GameCore::Unit::Instance * pkUnit) {
    throw "TODO: reconstruct 0x2659750";
}
// XP2 pending 0x2659c60
bool c6::heroes::Manager::CanStartCommand(const uint32 uiCommandHash, const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Commands::Command & kRequest, bool bIsExclusionTest, GameCore::Unit::Commands::ResultsType * pkResults) {
    throw "TODO: reconstruct 0x2659c60";
}
// XP2 pending 0x2658660
bool c6::heroes::Manager::CanResurrectKill(const GameCore::Unit::Instance * pkHeroUnit, const GameCore::Unit::Instance * pkVictimUnit) {
    throw "TODO: reconstruct 0x2658660";
}
// XP2 pending 0x26586f0
void c6::heroes::Manager::ResurrectKill(const GameCore::Unit::Instance * pkHeroUnit, const GameCore::Unit::Instance * pkVictimUnit, const GameCore::PlotCoord & kLocation, int iPreCombatDamage) {
    throw "TODO: reconstruct 0x26586f0";
}
// XP2 pending 0x2655360
void c6::heroes::Manager::SubscribeToSignals() {
    throw "TODO: reconstruct 0x2655360";
}
// XP2 pending 0x2655df0
void c6::heroes::Manager::UnsubscribeFromSignals() {
    throw "TODO: reconstruct 0x2655df0";
}
// XP2 pending 0x2658530
void c6::heroes::Manager::OnMetPlayer(GameCore::Player::Instance * pkFirstPlayer, GameCore::Player::Instance * pkSecondPlayer) {
    throw "TODO: reconstruct 0x2658530";
}
// XP2 pending 0x26585d0
void c6::heroes::Manager::OnPlayerGaveInfluenceToken(GameCore::Player::Instance * pkFromPlayer, GameCore::Player::Instance * pkToPlayer, int iTokensReceived) {
    throw "TODO: reconstruct 0x26585d0";
}
// XP2 pending 0x2657370
void c6::heroes::Manager::OnArtifactExtracted(GameCore::Unit::Instance * pkUnit, GameCore::Map::Plot::Instance * pkPlot, GameCore::GreatWorkTypes eGreatWork) {
    throw "TODO: reconstruct 0x2657370";
}
// XP2 pending 0x2657600
void c6::heroes::Manager::OnUnitFindWonder(const GameCore::Unit::Instance * pkViewingUnit, GameCore::FeatureTypes eNaturalWonderFeature, GameCore::PlotCoord kLocation) {
    throw "TODO: reconstruct 0x2657600";
}
// XP2 pending 0x2657720
void c6::heroes::Manager::OnUnitFindNewContinent(const GameCore::Unit::Instance * pkViewingUnit, GameCore::ContinentTypes eContinent) {
    throw "TODO: reconstruct 0x2657720";
}
// XP2 pending 0x2657840
void c6::heroes::Manager::OnCheckNewFaithPurchases(GameCore::PlayerTypes ePlayer, GameCore::FixedPoint xNewFaithTotal, GameCore::FixedPoint xOldFaithTotal) {
    throw "TODO: reconstruct 0x2657840";
}
// XP2 pending 0x2655c50
void c6::heroes::Manager::InitializeLogging() {
    throw "TODO: reconstruct 0x2655c50";
}
// XP2 pending 0x2657c60
void c6::heroes::Manager::SendHeroClaimedByPlayerNotifications(const GameCore::Player::Instance & kClaimingPlayer, const GameCore::Definition::HeroClass & kHeroInfo, const GameCore::PlotCoord & kLocation) const {
    throw "TODO: reconstruct 0x2657c60";
}
// XP2 pending 0x2658930
void c6::heroes::Manager::SendHeroRecalledByPlayerNotifications(const GameCore::Player::Instance & kClaimingPlayer, const GameCore::Definition::HeroClass & kHeroInfo, const GameCore::PlotCoord & kLocation) const {
    throw "TODO: reconstruct 0x2658930";
}
// XP2 pending 0x2658210
void c6::heroes::Manager::SendHeroExpiredNotifications(const GameCore::Unit::Instance & pkHeroUnit, const GameCore::PlotCoord & kLocation, const bool bKilled) const {
    throw "TODO: reconstruct 0x2658210";
}
// XP2 pending 0x2658840
void c6::heroes::Manager::SendCanFaithPurchaseHeroNotification(const GameCore::City::Instance & kCity, const GameCore::Definition::HeroClass & kHeroInfo) const {
    throw "TODO: reconstruct 0x2658840";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::HeroesManager::HeroTrackingData
// XP2 pending 0x265a680
GameCore::Game::HeroesManager::HeroTrackingData::HeroTrackingData() {
    throw "TODO: reconstruct 0x265a680";
}
// XP2 pending 0x265a700
GameCore::Game::HeroesManager::HeroTrackingData::~HeroTrackingData() {
    throw "TODO: reconstruct 0x265a700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Game::HeroesManager::PlayerHeroesTrackingData
// XP2 pending 0x265a630
GameCore::Game::HeroesManager::PlayerHeroesTrackingData::PlayerHeroesTrackingData() {
    throw "TODO: reconstruct 0x265a630";
}
// XP2 pending 0x265a670
GameCore::Game::HeroesManager::PlayerHeroesTrackingData::~PlayerHeroesTrackingData() {
    throw "TODO: reconstruct 0x265a670";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::HeroClaimData
// XP2 pending 0x269df60
AutoVariableString c6::heroes::Claim::toString() const {
    throw "TODO: reconstruct 0x269df60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Player::Heroes
// XP2 pending 0x269b610
c6::heroes::Player::Player(GameCore::Player::Instance * pkParent) {
    throw "TODO: reconstruct 0x269b610";
}
// XP2 pending 0x269b910
c6::heroes::Player::~Player() {
    throw "TODO: reconstruct 0x269b910";
}
// XP2 pending 0x269b9a0
void c6::heroes::Player::Initialize(GameCore::Player::Instance * pkPlayer) {
    throw "TODO: reconstruct 0x269b9a0";
}
// XP2 pending 0x269bdb0
void c6::heroes::Player::Uninitialize() {
    throw "TODO: reconstruct 0x269bdb0";
}
// XP2 pending 0x265b010
GameCore::Player::HeroDiscoveryWeightArray c6::heroes::Player::GetDiscoveryOrder() const {
    throw "TODO: reconstruct 0x265b010";
}
// XP2 pending 0x269c3c0
String::Basic c6::heroes::Player::DiscoveryOrderToString() const {
    throw "TODO: reconstruct 0x269c3c0";
}
// XP2 pending 0x269cad0
bool c6::heroes::Player::AIAttemptDiscoverHero() {
    throw "TODO: reconstruct 0x269cad0";
}
// XP2 pending 0x269cf90
GameCore::HeroClassTypes c6::heroes::Player::InfluenceCityStateAttemptDiscoverHero(GameCore::Player::Instance * pkToPlayer, bool bForce) {
    throw "TODO: reconstruct 0x269cf90";
}
// XP2 pending 0x269d7f0
bool c6::heroes::Player::CanAIClaimHeroNow(GameCore::HeroClassTypes eHeroClassType) const {
    throw "TODO: reconstruct 0x269d7f0";
}
// XP2 pending 0x269bb90
void c6::heroes::Player::SubscribeToSignals() {
    throw "TODO: reconstruct 0x269bb90";
}
// XP2 pending 0x269be30
void c6::heroes::Player::UnsubscribeFromSignals() {
    throw "TODO: reconstruct 0x269be30";
}
// XP2 pending 0x269da30
void c6::heroes::Player::OnPlayerInitialized(GameCore::Player::Instance * pkPlayer) {
    throw "TODO: reconstruct 0x269da30";
}
// XP2 pending 0x269da70
void c6::heroes::Player::OnPlayerPropertyChanged(const GameCore::Player::Instance * pkPlayer, uint uiKey, int iDelta) {
    throw "TODO: reconstruct 0x269da70";
}
// XP2 pending 0x269dc40
void c6::heroes::Player::OnCityPropertyChanged(const GameCore::City::Instance * pkCity, uint uiKey, int iDelta) {
    throw "TODO: reconstruct 0x269dc40";
}
// XP2 pending 0x269de80
void c6::heroes::Player::OnBuildingConstructed(GameCore::City::Instance * pkCity, GameCore::BuildingTypes eBuilding, int iPlotIndex, bool bOriginalConstruction) {
    throw "TODO: reconstruct 0x269de80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Hero
// XP2 pending 0x265af40
c6::heroes::RosterHero::RosterHero(const GameCore::Unit::Hero &) {
    throw "TODO: reconstruct 0x265af40";
}
// XP2 pending 0x265afb0
c6::heroes::RosterHero::~RosterHero() {
    throw "TODO: reconstruct 0x265afb0";
}
// XP2 pending 0x2c2d5d0
GameCore::Unit::Hero & c6::heroes::RosterHero::operator=(const GameCore::Unit::Hero &) {
    throw "TODO: reconstruct 0x2c2d5d0";
}
// XP2 pending 0x2c40820
GameCore::Unit::Hero & c6::heroes::RosterHero::operator=(GameCore::Unit::Hero &&) {
    throw "TODO: reconstruct 0x2c40820";
}
// XP2 pending 0x2c1bbe0
c6::heroes::RosterHero::RosterHero() {
    throw "TODO: reconstruct 0x2c1bbe0";
}
// XP2 pending 0x265b2c0
const GameCore::Unit::Instance * c6::heroes::RosterHero::GetUnit() const {
    throw "TODO: reconstruct 0x265b2c0";
}
// XP2 pending 0x2c1bd40
AutoVariableString c6::heroes::RosterHero::toString() const {
    throw "TODO: reconstruct 0x2c1bd40";
}
#endif // XP2 scaffold
