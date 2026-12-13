#include "c6/harvest.hpp"
#include "c6/parks.hpp"
#include "c6/player_events.hpp"
#include "c6/builder_operations.hpp"
#include "c6/culture_operations.hpp"
#include "c6/fortify.hpp"
#include "c6/terrain.hpp"
#include "c6/unit_lifetime.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6::harvest {
namespace ops = skip_turn;
namespace {

Id add(Id a, Id b) { return Id(Hash(a) + Hash(b)); }
Id percent(Id n, Id rate) { return Id(Hash(n) * Hash(rate)) / 100; }
Id whole(Id n) { return Id(Hash(n) << 8); }

template<class Map>
const typename Map::mapped_type& lookup(const Map& rows, typename Map::key_type key) {
    static const typename Map::mapped_type empty{};
    const auto it = rows.find(key);
    return it == rows.end() ? empty : it->second;
}

} // namespace

// Linux XP2 RVA 0x21f1320
Id NameToFormationClassType(Hash name) {
    switch (name) {
    case 0x9ad485f8: return 0;
    case 0xf1c32241: return 1;
    case 0xc2510aa7: return 2;
    case 0xfeeb5b2f: return 3;
    case 0x31b700cb: return 4;
    default: return -1;
    }
}

// Linux XP2 RVA 0x2c12c70
Id GetFormationClass(const initialization::StartingGrants& grants, const StartingUnit& unit) {
    if (Hash(unit.type) >= grants.types.size()) return -1;
    return NameToFormationClassType(grants.types[unit.type].formation_class);
}

// Linux XP2 RVA 0x2bcd360
bool Player::IsPreventHarvestResource() const {
    if (live && live->GetResources()) return live->GetResources()->IsPreventHarvestResource();
    return prevent_harvest > 0;
}

// Linux XP2 RVA 0x2b32350
bool Player::IsChopBanned(Id feature) const {
    if (live) return std::ranges::any_of(live->chop_behaviors, [feature](const auto& row) {
        return row.feature == feature && row.ban;
    });
    return std::ranges::any_of(behavior, [feature](const auto& row) {
        return row.feature == feature && row.banned;
    });
}

// Linux XP2 RVA 0x2b323a0
Id Player::GetChopExtraYield(Id feature, Id yield) const {
    if (live) {
        for (const auto& row : live->chop_behaviors)
            if (row.feature == feature && row.yield == yield) return row.amount;
        return 0;
    }
    for (const auto& row : behavior)
        if (row.feature == feature && row.yield == yield) return row.amount;
    return 0;
}

const Player& World::State(Id player) const {
    return lookup(players, player);
}

// Linux XP2 RVA 0x2a5cc90
Record* World::Find(Id player, Hash city) const {
    const auto it = build.game.players.find(player);
    if (city == initialization::none || it == build.game.players.end()) return nullptr;
    for (auto& [id, record] : it->second.cities)
        if (std::uint16_t(id) == std::uint16_t(city)) return &record;
    return nullptr;
}

// Linux XP2 RVA 0x2a597f0
Record* World::FindClosest(Id player, const Plot& p, bool prefer_owner, Id owner) const {
    auto it = build.game.players.find(player);
    if (it == build.game.players.end()) return nullptr;
    auto& cities = it->second.cities;
    const auto& plot = build.yields.plots.at(p.index);
    if (prefer_owner && plot.owner == owner && plot.city_id != initialization::none) {
        if (auto* city = Find(player, plot.city_id)) return city;
    }
    const auto& map = build.yields.map;
    Id best = INT32_MAX;
    Record* result = nullptr;
    for (auto& [id, city] : cities) {
        const auto distance = map.GetPlotDistance(p.index, map.GetPlotIndex(city.identity.location));
        // The native iterator visits recycled slots in index order.
        if (distance < best || (distance == best && result && initialization::SlotOrder{}(id, result->key.id))) {
            best = distance;
            result = &city;
        }
    }
    return result;
}

Id World::Escalate(Id amount, Id player) const {
    const auto& grants = build.game.grants;
    const auto& state = grants.players.at(player);
    const Id tech = state.techs.GetPercentCompleteAllTechs(grants.techs);
    const Id civic = state.culture.GetPercentCompleteAllCivics(grants.civics);
    return ProductionCosts{}.ComputeCostEscalation(1, amount, escalation, std::max(tech, civic));
}

Id World::ApplyBonus(Id amount, const Record* city) const {
    if (!city) return amount;
    const Id bonus = city->GetResources().GetHarvestBonusModifier();
    return percent(amount, add(100, bonus));
}

// Linux XP2 RVA 0x2be3780
Id World::CalculateHarvestYield(Id amount, Id player, const Plot& p) const {
    amount = Escalate(amount, player);
    const auto& plot = build.yields.plots.at(p.index);
    if (plot.improvement != -1) {
        const Id loss = add(improved_degradation, plot.pillaged ? pillaged_degradation : 0);
        amount = percent(amount, Id(100u - Hash(loss)));
    }
    amount = build.game.grants.AdjustForGameSpeed(amount);
    return ApplyBonus(amount, Find(plot.owner, plot.city_id));
}

bool World::Permitted(Id player, const Plot& p) const {
    const auto& tile = build.tiles.at(p.index);
    return !tile.national_park && (!build.HasFallout(p.index) || build.can_work_fallout(player, p.index));
}

bool World::IsPreventHarvestResource(Id player) const {
    const auto it = build.players.find(player);
    if (it != build.players.end() && it->second.stock) return it->second.stock->IsPreventHarvestResource();
    return State(player).IsPreventHarvestResource();
}

// Linux XP2 RVA 0x2bcbb00
bool World::CanPlayerHarvestResource(const Plot* p, Id player, bool visible_only,
                                     bool allow_improved, Preview* out) const {
    if (!p) return false;
    const auto& plot = build.yields.plots.at(p->index);
    if (plot.resource == -1 || (!allow_improved && plot.improvement != -1)) return false;
    const auto& rows = lookup(resources, plot.resource);
    if (rows.empty() || !Permitted(player, *p) || IsPreventHarvestResource(player)) return false;
    if (visible_only) return true;
    if (out) {
        for (const auto& row : rows) {
            const Id yield = build.yields.defs.types.NameToYieldType(row.yield);
            if (row.amount > 0) out->yields.push_back({yield, CalculateHarvestYield(row.amount, player, *p)});
        }
    }
    const auto& grants = build.game.grants;
    const Id tech = rows.front().tech;
    if (tech == -1 || grants.players.at(player).techs.HasTech(grants.techs, tech)) return true;
    if (out) out->missing_tech = tech;
    return false;
}

// Linux XP2 RVA 0x2bcbe60
bool World::CanUnitHarvestResource(const Plot* p, const StartingUnit* unit, bool visible_only,
                                   Preview* out) const {
    return p && unit && build.yields.plots.at(p->index).owner == unit->owner &&
           CanPlayerHarvestResource(p, unit->owner, visible_only, false, out);
}

// Linux XP2 RVA 0x2d180d0
bool World::CanPlayerRemoveFeature(const Plot* p, Id player, bool, Preview* out) const {
    if (!p) return false;
    const Id feature = build.yields.plots.at(p->index).feature;
    if (feature == -1 || !lookup(build.game.features, feature).removable || !Permitted(player, *p))
        return false;
    const auto& rule = lookup(features, feature);
    const auto& grants = build.game.grants;
    if (rule.tech != -1 && !grants.players.at(player).techs.HasTech(grants.techs, rule.tech)) {
        if (out) out->missing_tech = rule.tech;
        return false;
    }
    if (State(player).IsChopBanned(feature)) {
        if (out) out->banned = true;
        return false;
    }
    if (out) {
        out->feature = feature;
        out->added = lookup(feature_plots, p->index).added;
        if (!out->added) {
            for (const auto& row : rule.yields) {
                if (row.yield == -1) continue;
                const Id scaled = grants.AdjustForGameSpeed(Escalate(row.amount, player));
                const auto* city = FindClosest(player, *p, true, player);
                out->yields.push_back({row.yield, ApplyBonus(scaled, city)});
            }
        }
    }
    return true;
}

// Linux XP2 RVA 0x2d188e0
bool World::CanUnitRemoveFeature(const Plot* p, const StartingUnit* unit, bool, Preview* out) const {
    if (!p || !unit) return false;
    const auto& plot = build.yields.plots.at(p->index);
    return plot.GetDistrictType() == -1 && plot.improvement == -1 &&
           CanPlayerRemoveFeature(p, unit->owner, false, out);
}

// Linux XP2 RVA 0x2d0c470
bool World::SetResourceCount(const Plot& p, Id count) {
    if (build.yields.plots.at(p.index).resource == -1) count = 0;
    auto& tile = build.tiles.at(p.index);
    if (tile.GetResourceCount() == count) return false;
    tile.SetResourceCount(count);
    return true;
}

// Linux XP2 RVA 0x2d0c500
bool World::ChangeResourceCount(const Plot& p, Id delta) {
    return SetResourceCount(p, add(build.tiles.at(p.index).GetResourceCount(), delta));
}

// Linux XP2 RVA 0x2d0bf00
bool World::SetResourceType(const Plot& p, Id resource, Id count) {
    auto& plot = build.yields.plots.at(p.index);
    const Id old = plot.resource;
    if (old == resource) return SetResourceCount(p, count);
    auto& tile = build.tiles.at(p.index);
    const auto change = [&](Id type, Id delta) {
        const auto adjust = [&](auto& counts) { counts.at(type) = add(counts.at(type), delta); };
        if (tile.area != -1) adjust(area_resources.at(tile.area));
        adjust(resource_count);
        if (!plot.IsWater(build.yields.defs)) adjust(land_resource_count);
    };
    if (old != -1) change(old, -1);
    plot.resource = static_cast<std::int16_t>(resource);
    tile.SetResourceCount(count);
    if (resource != -1) change(resource, 1);
    else if (resource_removed) resource_removed(p, old);
    const auto& game = build.game.grants.game;
    for (Id id : game.lists.alive) reveal.UpdateRevealedAt(&p, id);
    reveal.UpdateRevealedAt(&p, 1000);
    const Id local = game.local_observer;
    visibility.RefreshVisibility(local, p.index, visibility.GetVisibility(local).GetRevealedState(p.index), 4);
    return true;
}

// Linux XP2 RVA 0x285e0a0
void GetConstructionsAtLocation(const CityBuildQueue& queue, Id plot, std::vector<Id>& out) {
    for (Id i = 0; i < std::ssize(queue.construction_plots); ++i)
        if (queue.construction_plots[i] == plot) out.push_back(i);
}

// Linux XP2 RVA 0x285e120
Id World::GetDistrictZonedAtLocation(const CityBuildQueue& queue, Id plot) const {
    for (Id i = 0; i < std::ssize(build.yields.defs.districts); ++i)
        if (queue.GetZoningPlot(i) == plot) return i;
    return -1;
}

// Linux XP2 RVA 0x291e6a0
bool IsCityCenter(const Record* city, const DistrictWork& district, const Map& map) {
    return city && district.GetLocation(map) == city->identity.location;
}

// Linux XP2 RVA 0x2d15250
void World::OnTerrainOrFeatureChanged(const Plot& p) {
    auto& plot = build.yields.plots.at(p.index);
    if (Hash(plot.terrain) >= build.yields.defs.terrains.size()) return;
    const bool blocked = impassable_terrain.contains(plot.terrain) ||
        (Hash(plot.feature) < build.yields.defs.features.size() && impassable_features.contains(plot.feature));
    if (blocked == plot.impassable) return;
    plot.impassable = blocked;
    build.game.plots.at(p.index).impassable = blocked;
    if (!visibility.AreVisibilityUpdateMessagesDisabled() && terrain_report)
        terrain_report(0x73d763a3, p.location, blocked);
    if (!blocked) return;
    if (became_impassable) became_impassable(p);
    if (auto* manager = culture_operations::ResolveParks(*this)) manager->RemovePark(p.index);
    SetResourceType(p, -1, 0);
    if (routes) routes->SetRouteType(&p, -1, -1);
    if (remove_portals) remove_portals(p.location);

    if (auto* city = Find(plot.owner, plot.city_id)) {
        auto& queue = city->queue;
        if (plot.GetDistrictType() != -1) {
            auto* districts = queue.effects.districts;
            auto* district = districts ? districts->EditDistrictAt(p.location) : nullptr;
            if (district) {
                if (IsCityCenter(city, *district, build.yields.map)) {
                    destroy_city_and_move_capital(*city, false);
                } else {
                    const Id type = plot.GetDistrictType();
                    remove_district(*city, *district);
                    dequeue_district(*city, type);
                }
            }
            const Id wonder = wonder_at ? wonder_at(city->buildings, p.index) : plot.wonder;
            if (wonder != -1) {
                city->buildings.RemoveBuilding(wonder, [&](Id id) {
                    if (remove_building) remove_building(*city, id);
                }, &queue);
            }
            if (!queue.effects.delayed_death) {
                std::vector<Id> constructions;
                GetConstructionsAtLocation(queue, p.index, constructions);
                for (Id type : constructions) queue.RemoveBuilding(type);
            }
        }
        if (!queue.effects.delayed_death) {
            const Id type = GetDistrictZonedAtLocation(queue, p.index);
            if (type != -1) dequeue_district(*city, type);
        }
    }
    if (plot.improvement != -1) build.SetImprovementType(&p, -1, -1, -1, false);
    for (Id layer = 0; layer < 4; ++layer) {
        const auto occupants = build.game.grants.occupants.GetUnits(p.location, layer);
        const std::vector<initialization::Occupant> snapshot(occupants.begin(), occupants.end());
        for (auto key : snapshot) {
            if (!lifetime) throw std::logic_error("impassable plot with occupants requires unit lifetime");
            auto* unit = lifetime->EditUnit(key);
            if (unit && !unit->operations.IsDelayedDeath()) lifetime->DestroyUnit(unit, false);
        }
    }
}

// Linux XP2 RVA 0x2d15f60
void World::RemoveFeature(const Plot& p, Hash depth) {
    auto& plot = build.yields.plots.at(p.index);
    const Id old = plot.feature;
    if (Hash(old) >= build.yields.defs.features.size()) return;
    auto& tile = feature_plots[p.index];
    if (depth == 0 && tile.layout && layouts.contains(tile.layout)) {
        const auto index = tile.layout;
        Hash position = 0;
        for (auto id : layouts.at(index)) {
            ++position;
            if (const auto* part = build.yields.map.GetPlot(id)) RemoveFeature(*part, position);
        }
        layouts.erase(index);
        return;
    }
    plot.feature = -1;
    build.game.plots.at(p.index).feature = -1;
    tile.SetFeatureLayoutIndex(0);
    tile.SetDirection(-1);
    if (depth <= 1 && build.yields.defs.features[old].natural_wonder) {
        natural_wonders = add(natural_wonders, -1);
        const Id area = build.tiles.at(p.index).area;
        if (area != -1) area_wonders[area] = add(area_wonders[area], -1);
    }
    if (plot.improvement != -1) {
        const auto& rows = build.definitions.at(plot.improvement).features;
        if (std::ranges::find(rows, old, &builder::Prerequisite::type) != rows.end())
            build.SetImprovementType(&p, -1, -1, -1, false);
    }
    OnTerrainOrFeatureChanged(p);
    if (!visibility.AreVisibilityUpdateMessagesDisabled()) {
        if (terrain_report) terrain_report(0xda20b653, p.location, old);
        if (update_appeal) update_appeal(p);
    }
}

// Clearance needs no feature definitions beyond the ones already in the world.
bool World::ClearFeature(const Plot& p) {
    return terrain::Builder{*this, wonders::World{build}}.SetFeatureType(p, -1, -1);
}

StartingUnit& World::Actor(const ops::Manager& manager) const {
    auto& player = build.game.grants.players.at(manager.context.owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&unit.operations != &manager.operations || &player.movement.units.at(unit.id) != &manager.unit)
        throw std::invalid_argument("Harvest operations require the live unit and queue");
    return unit;
}

const Plot& World::Location(const StartingUnit& unit) const {
    const auto* p = build.yields.map.GetPlot(unit.operations.location);
    if (!p) throw std::invalid_argument("Harvest operations require a placed unit");
    return *p;
}

void World::Award(Id player, Record* city, Id yield, Id amount) const {
    auto& grants = build.game.grants;
    const auto& types = build.yields.defs.types;
    const auto value = whole(amount);
    if (yield == types.production) {
        if (!city) return;
        auto& queue = city->queue;
        ProductionRules rules;
        if (const auto* front = queue.Front()) {
            if (!queue.effects.rules_for) throw std::invalid_argument("Missing harvest production rules");
            rules = queue.effects.rules_for(*front);
        }
        queue.AddProgress(rules, value, completion ? completion(*city) : nullptr);
    } else if (yield == types.food) {
        if (city) CityGrowth::AddGrowth(city->city, value, grants.economic,
                                      population_effects ? population_effects(*city) : nullptr);
    } else {
        grants.GrantYield(player, yield, value, types);
    }
}

void World::BonusFaith(Id player, Id amount) const {
    auto& grants = build.game.grants;
    auto& religion = grants.players.at(player).religion;
    const Id modifier = religion.GetFaithHarvestModifier();
    if (amount <= 0 || modifier <= 0) return;
    // XP2 divides in Q8 before multiplying by the whole award.
    const auto ratio = whole(modifier) / 100;
    const auto bonus = Id((std::int64_t{whole(amount)} * ratio) >> 8);
    religion.ChangeFaithBalance(bonus, grants.faith, grants.faith_effects);
}

void World::Consume(ops::Manager& manager, StartingUnit& unit, bool retain_combat) const {
    auto& grants = build.game.grants;
    builder::ChangeBuildCharges(unit, -1, manager.effects);
    if (builder::GetBuildCharges(unit) > 0 || (retain_combat && fortify::IsCombat(manager.unit))) {
        grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
    } else {
        manager.Send({static_cast<ops::EventType>(0xc1300ee7), 0, 0});
        build.game.DelayedDestroy(&unit);
    }
}

// Linux XP2 RVA 0x2d9f0d0
HarvestResource::HarvestResource(World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2d9fb60
Hash HarvestResource::GetOperationHash() {
    return 0xf4027acc;
}

// Linux XP2 RVA 0x2d9f100
bool HarvestResource::CanStart(const ops::Manager& manager, const ops::Operation&,
                               std::optional<PlotCoord> location, bool visible_only) const {
    const auto& unit = world.Actor(manager);
    const auto& rules = world.build.yields;
    if (builder::GetBuildCharges(unit) <= 0 || unit.IsGreatPerson() ||
        GetFormationClass(world.build.game.grants, unit) != 2 || !manager.unit.CanMove() ||
        rules.plots.at(world.Location(unit).index).IsCity(rules.defs)) return false;
    return world.CanUnitHarvestResource(location ? rules.map.GetPlot(*location) : nullptr,
                                        &unit, visible_only);
}

// Linux XP2 RVA 0x2d9f190
void HarvestResource::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& unit = world.Actor(manager);
    manager.Send({ops::EventType::started, hash, 0});
    const auto& p = world.Location(unit);
    const auto& plot = world.build.yields.plots.at(p.index);
    const Id resource = plot.resource;
    if (resource == -1) return;
    world.SetResourceType(p, -1, 0);
    if (plot.improvement != -1 && !world.build.CanHaveImprovement(p, plot.improvement, unit.owner, false))
        world.build.SetImprovementType(&world.Location(unit), -1, -1, -1, false);
    for (const auto& row : lookup(world.resources, resource)) {
        const Id yield = world.build.yields.defs.types.NameToYieldType(row.yield);
        if (row.amount <= 0) continue;
        const Id amount = world.CalculateHarvestYield(row.amount, unit.owner, p);
        auto* city = world.FindClosest(unit.owner, world.Location(unit), true, unit.owner);
        if (!city) continue;
        world.Award(unit.owner, city, yield, amount);
        world.BonusFaith(unit.owner, amount);
    }
    world.Consume(manager, unit, false);
    data.action = true;
}

// Linux XP2 RVA 0x2dc7380
RemoveFeature::RemoveFeature(World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2dc78b0
Hash RemoveFeature::GetOperationHash() {
    return 0xd1fde2e6;
}

// Linux XP2 RVA 0x2da8ba0
bool RemoveFeature::CanStart(const ops::Manager& manager, const ops::Operation&,
                             std::optional<PlotCoord> location, bool visible_only) const {
    const auto& unit = world.Actor(manager);
    if (builder::GetBuildCharges(unit) <= 0 || !manager.unit.CanMove() || unit.IsGreatPerson()) return false;
    const auto& rules = world.build.yields;
    const auto* p = location ? rules.map.GetPlot(*location) : nullptr;
    if (!p || rules.plots.at(p->index).owner != unit.owner) return false;
    return visible_only || world.CanUnitRemoveFeature(p, &unit, false);
}

// Linux XP2 RVA 0x2da9050
Id RemoveFeature::ObtainYield(Id player, Id feature, const StartingUnit& unit) const {
    Id total = 0;
    for (const auto& row : lookup(world.features, feature).yields) {
        if (row.yield == -1) continue;
        auto* city = world.FindClosest(player, world.Location(unit), true, unit.owner);
        Id amount = row.amount;
        if (amount > 0) {
            amount = world.build.game.grants.AdjustForGameSpeed(world.Escalate(amount, player));
            amount = world.ApplyBonus(amount, city);
        }
        world.Award(player, city, row.yield, amount);
        total = add(total, amount);
    }
    return total;
}

// Linux XP2 RVA 0x2dc73b0
void RemoveFeature::Start(ops::Manager& manager, const ops::Node&, ops::StartData& data) const {
    auto& unit = world.Actor(manager);
    const Id feature = world.build.yields.plots.at(world.Location(unit).index).feature;
    if (feature == -1) return;
    manager.Send({ops::EventType::started, hash, 0});
    world.ClearFeature(world.Location(unit));
    // XP2 sends the old feature a second time, then reads the persistent added flag.
    world.build.game.grants.game.GetSignals().feature_removed.Emit(&world.Location(unit), feature);
    if (world.feature_removed) world.feature_removed(world.Location(unit), feature);
    Id total = 0;
    if (!lookup(world.feature_plots, world.Location(unit).index).added)
        total = ObtainYield(unit.owner, feature, unit);
    world.BonusFaith(unit.owner, total);
    const auto gold = world.build.yields.defs.types.gold;
    const auto extra = world.State(unit.owner).GetChopExtraYield(feature, gold);
    if (total > 0 && extra > 0)
        world.build.game.grants.players.at(unit.owner).treasury.ChangeGoldBalance(whole(total));
    world.Consume(manager, unit, true);
    data.action = true;
}

} // namespace c6::harvest

#if 0 // XP2 scaffold
// GameCore::Map::Resource::Manager
// XP2 pending 0x2bcb9e0
bool GameCore::Map::Resource::Manager::IsResourceVisible(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource) {
    throw "TODO: reconstruct 0x2bcb9e0";
}
// XP2 pending 0x2bcba00
bool GameCore::Map::Resource::Manager::IsResourceVisible(const GameCore::Player::Instance & kPlayer, GameCore::ResourceTypes eResource) {
    throw "TODO: reconstruct 0x2bcba00";
}
// XP2 pending 0x2bcbed0
bool GameCore::Map::Resource::Manager::MoveHiddenResource(GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x2bcbed0";
}
// XP2 pending 0x2bcc040
int GameCore::Map::Resource::Manager::ScorePlotForResourceMove(GameCore::Map::Plot::Instance * pkOriginPlot, const GameCore::Map::Plot::Instance * pkTargetPlot, uint uiIndex) {
    throw "TODO: reconstruct 0x2bcc040";
}
// XP2 pending 0x2bcc1d0
bool GameCore::Map::Resource::Manager::CanAccessResourceForUnitProduction(const GameCore::City::Instance & kProductionCity, GameCore::DomainTypes eProductionDomain, GameCore::ResourceTypes eResource, GameCore::City::Operations::ResultsType * pkResults) {
    throw "TODO: reconstruct 0x2bcc1d0";
}
// XP2 pending 0x2bcc6d0
bool GameCore::Map::Resource::Manager::CanAccessResourceForUnitUpgrade(const GameCore::PlayerTypes eUnitOwner, GameCore::DomainTypes eUpgradeDomain, GameCore::ResourceTypes eResource) {
    throw "TODO: reconstruct 0x2bcc6d0";
}
// XP2 pending 0x2bcc860
bool GameCore::Map::Resource::Manager::HasResourceInTerritory(const GameCore::Player::Instance & kPlayer, GameCore::ResourceTypes eResource) {
    throw "TODO: reconstruct 0x2bcc860";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::HarvestResource
// XP2 pending 0x2d9fb80
c6::harvest::HarvestResource::~HarvestResource() {
    throw "TODO: reconstruct 0x2d9fb80";
}
// XP2 pending 0x2d9f0a0
GameCore::UnitOperationTypes c6::harvest::HarvestResource::GetOperationType() {
    throw "TODO: reconstruct 0x2d9f0a0";
}
// XP2 pending 0x2d9fb40
GameCore::Unit::Operations::Request c6::harvest::HarvestResource::MakeRequest() {
    throw "TODO: reconstruct 0x2d9fb40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::RemoveFeature
// XP2 pending 0x2da9730
c6::harvest::RemoveFeature::~RemoveFeature() {
    throw "TODO: reconstruct 0x2da9730";
}
// XP2 pending 0x2da8ad0
void c6::harvest::RemoveFeature::Register() {
    throw "TODO: reconstruct 0x2da8ad0";
}
// XP2 pending 0x2da8b00
GameCore::Unit::Operations::RemoveFeature * c6::harvest::RemoveFeature::Create() {
    throw "TODO: reconstruct 0x2da8b00";
}
// XP2 pending 0x2da9720
GameCore::Unit::Operations::Types::TypeHash c6::harvest::RemoveFeature::GetOperationHash() {
    throw "TODO: reconstruct 0x2da9720";
}
// XP2 pending 0x2da8b40
GameCore::UnitOperationTypes c6::harvest::RemoveFeature::GetOperationType() {
    throw "TODO: reconstruct 0x2da8b40";
}
// XP2 pending 0x2da8b70
c6::harvest::RemoveFeature::RemoveFeature() {
    throw "TODO: reconstruct 0x2da8b70";
}
// XP2 pending 0x2da8c30
void c6::harvest::RemoveFeature::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData) {
    throw "TODO: reconstruct 0x2da8c30";
}
// XP2 pending 0x2da9030
GameCore::Unit::Operations::Request c6::harvest::RemoveFeature::MakeRequest() {
    throw "TODO: reconstruct 0x2da9030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::RemoveFeature
// XP2 pending 0x2dc78c0
c6::harvest::RemoveFeature::~RemoveFeature() {
    throw "TODO: reconstruct 0x2dc78c0";
}
// XP2 pending 0x2dc7350
GameCore::UnitOperationTypes c6::harvest::RemoveFeature::GetOperationType() {
    throw "TODO: reconstruct 0x2dc7350";
}
#endif // XP2 scaffold
