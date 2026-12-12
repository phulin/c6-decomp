#include "c6/harvest.hpp"
#include "c6/fortify.hpp"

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
    return prevent_harvest > 0;
}

// Linux XP2 RVA 0x2b32350
bool Player::IsChopBanned(Id feature) const {
    return std::ranges::any_of(behavior, [feature](const auto& row) {
        return row.feature == feature && row.banned;
    });
}

// Linux XP2 RVA 0x2b323a0
Id Player::GetChopExtraYield(Id feature, Id yield) const {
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
    const Id bonus = lookup(State(city->key.owner).city_bonus, city->key.id);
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
    return !tile.national_park && (!tile.fallout || build.can_work_fallout(player, p.index));
}

// Linux XP2 RVA 0x2bcbb00
bool World::CanPlayerHarvestResource(const Plot* p, Id player, bool visible_only,
                                     bool allow_improved, Preview* out) const {
    if (!p) return false;
    const auto& plot = build.yields.plots.at(p->index);
    if (plot.resource == -1 || (!allow_improved && plot.improvement != -1)) return false;
    const auto& rows = lookup(resources, plot.resource);
    if (rows.empty() || !Permitted(player, *p) || State(player).IsPreventHarvestResource()) return false;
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

// Linux XP2 RVA 0x2d0c230
bool World::UpdateRevealedAt(const Plot& p, Id player) {
    const auto& game = build.game.grants.game;
    if (player == -1 || (player != 1000 && std::ranges::find(game.lists.alive, player) == game.lists.alive.end()))
        return false;
    if (visibility.GetVisibility(player).GetRevealedState(p.index) == visibility::State::unknown)
        return false;
    const Id raw = build.yields.plots.at(p.index).resource;
    const Id visible = build.yields.GetVisibleResource(player, raw);
    const bool changed = visibility.SetRevealedResourceType(player, p.index, visible);
    if (player != 1000 && resource_revealed) resource_revealed(player, raw);
    return player == game.local_observer && !visibility.AreVisibilityUpdateMessagesDisabled() && changed;
}

// Linux XP2 RVA 0x2d0c470
bool World::SetResourceCount(const Plot& p, Id count) {
    if (build.yields.plots.at(p.index).resource == -1) count = 0;
    auto& current = build.tiles.at(p.index).resource_count;
    if (current == count) return false;
    current = static_cast<std::uint16_t>(count);
    return true;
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
    tile.resource_count = static_cast<std::uint16_t>(count);
    if (resource != -1) change(resource, 1);
    else if (resource_removed) resource_removed(p, old);
    const auto& game = build.game.grants.game;
    for (Id id : game.lists.alive) UpdateRevealedAt(p, id);
    UpdateRevealedAt(p, 1000);
    const Id local = game.local_observer;
    visibility.RefreshVisibility(local, p.index, visibility.GetVisibility(local).GetRevealedState(p.index), 4);
    return true;
}

// Partial. Changes to impassable plots require additional cleanup by the host.
// Linux XP2 RVA 0x2d15250
void World::OnTerrainOrFeatureChanged(const Plot& p) {
    auto& plot = build.yields.plots.at(p.index);
    if (Hash(plot.terrain) >= build.yields.defs.terrains.size()) return;
    const bool blocked = impassable_terrain.contains(plot.terrain) || impassable_features.contains(plot.feature);
    if (blocked == plot.impassable) return;
    plot.impassable = blocked;
    build.game.plots.at(p.index).impassable = blocked;
    if (blocked) became_impassable(p);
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
    tile.layout = 0;
    tile.direction.reset();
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
    if (!visibility.AreVisibilityUpdateMessagesDisabled() && update_appeal) update_appeal(p);
}

// Partial. Only the removal branch of _SetFeatureType. The volcano manager
// returns immediately for a new feature of -1.
// Linux XP2 RVA 0x2d15b60
bool World::ClearFeature(const Plot& p) {
    auto& plot = build.yields.plots.at(p.index);
    const Id old = plot.feature;
    if (old == -1) return true;
    RemoveFeature(p, 0);
    plot.feature = -1;
    build.game.plots.at(p.index).feature = -1;
    OnTerrainOrFeatureChanged(p);
    if (feature_changed) feature_changed(p, -1);
    if (feature_removed) feature_removed(p, old);
    return true;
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
    const Id modifier = State(player).faith_percent;
    if (amount <= 0 || modifier <= 0) return;
    // XP2 divides in Q8 before multiplying by the whole award.
    const auto ratio = whole(modifier) / 100;
    const auto bonus = Id((std::int64_t{whole(amount)} * ratio) >> 8);
    auto& grants = build.game.grants;
    grants.players.at(player).religion.ChangeFaithBalance(bonus, grants.faith, grants.faith_effects);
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
