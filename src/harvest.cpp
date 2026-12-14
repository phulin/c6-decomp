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

// Linux XP2 RVA 0x2da9720
Hash BaseRemoveFeature::GetOperationHash() {
    return 0xd1fde2e6;
}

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
// GameCore::Unit::Operations::HarvestResource
// XP2 pending 0x2d9fb80
c6::harvest::HarvestResource::~HarvestResource() {
    /* XP2 assembly
    0x2d9fb80: push   rbx
    0x2d9fb81: mov    rbx,rdi
    0x2d9fb84: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2d9fb89: mov    rdi,rbx
    0x2d9fb8c: pop    rbx
    0x2d9fb8d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2d9fb80";
}
// XP2 pending 0x2d9f0a0
GameCore::UnitOperationTypes c6::harvest::HarvestResource::GetOperationType() {
    /* XP2 assembly
    0x2d9f0a0: push   r14
    0x2d9f0a2: push   rbx
    0x2d9f0a3: push   rax
    0x2d9f0a4: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2d9f0a9: mov    rbx,rax
    0x2d9f0ac: mov    rax,QWORD PTR [rbx]
    0x2d9f0af: mov    r14,QWORD PTR [rax+0xa0]
    0x2d9f0b6: call   1e75520 <GameCore::Unit::Operations::HarvestResource::GetOperationHash()@plt>
    0x2d9f0bb: mov    rdi,rbx
    0x2d9f0be: mov    esi,eax
    0x2d9f0c0: mov    rax,r14
    0x2d9f0c3: add    rsp,0x8
    0x2d9f0c7: pop    rbx
    0x2d9f0c8: pop    r14
    0x2d9f0ca: jmp    rax
    */
    throw "TODO: reconstruct 0x2d9f0a0";
}
// XP2 pending 0x2d9fb40
GameCore::Unit::Operations::Request c6::harvest::HarvestResource::MakeRequest() {
    /* XP2 assembly
    0x2d9fb40: push   rbx
    0x2d9fb41: mov    rbx,rdi
    0x2d9fb44: call   1eabc00 <GameCore::Unit::Operations::HarvestResource::GetOperationType()@plt>
    0x2d9fb49: mov    rdi,rbx
    0x2d9fb4c: mov    esi,eax
    0x2d9fb4e: call   1f80d90 <GameCore::Unit::Operations::Request::Request(GameCore::UnitOperationTypes)@plt>
    0x2d9fb53: mov    rax,rbx
    0x2d9fb56: pop    rbx
    0x2d9fb57: ret
    */
    throw "TODO: reconstruct 0x2d9fb40";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::RemoveFeature
// XP2 pending 0x2da9730
c6::harvest::RemoveFeature::~RemoveFeature() {
    /* XP2 assembly
    0x2da9730: push   rbx
    0x2da9731: mov    rbx,rdi
    0x2da9734: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2da9739: mov    rdi,rbx
    0x2da973c: pop    rbx
    0x2da973d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2da9730";
}
// XP2 pending 0x2da8ad0
void c6::harvest::RemoveFeature::Register() {
    /* XP2 assembly
    0x2da8ad0: push   r14
    0x2da8ad2: push   rbx
    0x2da8ad3: push   rax
    0x2da8ad4: call   1fb5340 <GameCore::Unit::Operations::Manager::Edit()@plt>
    0x2da8ad9: mov    rbx,rax
    0x2da8adc: mov    rax,QWORD PTR [rbx]
    0x2da8adf: mov    r14,QWORD PTR [rax+0xb8]
    0x2da8ae6: call   1e6e870 <GameCore::Unit::Operations::RemoveFeature::Create()@plt>
    0x2da8aeb: mov    rdi,rbx
    0x2da8aee: mov    rsi,rax
    0x2da8af1: mov    rax,r14
    0x2da8af4: add    rsp,0x8
    0x2da8af8: pop    rbx
    0x2da8af9: pop    r14
    0x2da8afb: jmp    rax
    */
    throw "TODO: reconstruct 0x2da8ad0";
}
// XP2 pending 0x2da8b00
GameCore::Unit::Operations::RemoveFeature * c6::harvest::RemoveFeature::Create() {
    /* XP2 assembly
    0x2da8b00: push   rbx
    0x2da8b01: call   1e316e0 <Platform::GetMemBlockType()@plt>
    0x2da8b06: lea    rdx,[rip+0x1ee41f]        # 2f96f2c <typeinfo name for GameCore::Unit::Operations::ReligiousHeal+0x2c>
    0x2da8b0d: mov    edi,0x10
    0x2da8b12: mov    ecx,0x2c
    0x2da8b17: mov    r8d,0x33
    0x2da8b1d: xor    r9d,r9d
    0x2da8b20: mov    esi,eax
    0x2da8b22: call   1faf3a0 <operator new(unsigned long, int, char const*, int, int, int)@plt>
    0x2da8b27: mov    rbx,rax
    0x2da8b2a: mov    rdi,rbx
    0x2da8b2d: call   1f51900 <GameCore::Unit::Operations::RemoveFeature::RemoveFeature()@plt>
    0x2da8b32: mov    rax,rbx
    0x2da8b35: pop    rbx
    0x2da8b36: ret
    */
    throw "TODO: reconstruct 0x2da8b00";
}
// XP2 pending 0x2da8b40
GameCore::UnitOperationTypes c6::harvest::RemoveFeature::GetOperationType() {
    /* XP2 assembly
    0x2da8b40: push   r14
    0x2da8b42: push   rbx
    0x2da8b43: push   rax
    0x2da8b44: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2da8b49: mov    rbx,rax
    0x2da8b4c: mov    rax,QWORD PTR [rbx]
    0x2da8b4f: mov    r14,QWORD PTR [rax+0xa0]
    0x2da8b56: call   1e80030 <GameCore::Unit::Operations::RemoveFeature::GetOperationHash()@plt>
    0x2da8b5b: mov    rdi,rbx
    0x2da8b5e: mov    esi,eax
    0x2da8b60: mov    rax,r14
    0x2da8b63: add    rsp,0x8
    0x2da8b67: pop    rbx
    0x2da8b68: pop    r14
    0x2da8b6a: jmp    rax
    */
    throw "TODO: reconstruct 0x2da8b40";
}
// XP2 pending 0x2da8b70
c6::harvest::RemoveFeature::RemoveFeature() {
    /* XP2 assembly
    0x2da8b70: push   rbx
    0x2da8b71: mov    rbx,rdi
    0x2da8b74: call   1e27e20 <GameCore::Unit::Operations::BaseHandler::BaseHandler()@plt>
    0x2da8b79: mov    rax,QWORD PTR [rip+0xd77f38]        # 3b20ab8 <vtable for GameCore::Unit::Operations::RemoveFeature+0x20758>
    0x2da8b80: add    rax,0x10
    0x2da8b84: mov    QWORD PTR [rbx],rax
    0x2da8b87: call   1e80030 <GameCore::Unit::Operations::RemoveFeature::GetOperationHash()@plt>
    0x2da8b8c: mov    DWORD PTR [rbx+0xc],eax
    0x2da8b8f: pop    rbx
    0x2da8b90: ret
    */
    throw "TODO: reconstruct 0x2da8b70";
}
// XP2 pending 0x2da8c30
void c6::harvest::RemoveFeature::Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData) {
    /* XP2 assembly
    0x2da8c30: push   rbp
    0x2da8c31: push   r15
    0x2da8c33: push   r14
    0x2da8c35: push   r13
    0x2da8c37: push   r12
    0x2da8c39: push   rbx
    0x2da8c3a: sub    rsp,0xf8
    0x2da8c41: mov    QWORD PTR [rsp+0x18],rcx
    0x2da8c46: mov    r13,rsi
    0x2da8c49: mov    r12,rdi
    0x2da8c4c: mov    rdi,r13
    0x2da8c4f: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2da8c54: mov    edi,eax
    0x2da8c56: call   1f31060 <GameCore::Context::Globals::ObserverCanSeePlayer(GameCore::PlayerTypes)@plt>
    0x2da8c5b: test   al,al
    0x2da8c5d: je     2da8c8e
    0x2da8c5f: lea    rdi,[rsp+0x70]
    0x2da8c64: mov    esi,0xb6b48d9c
    0x2da8c69: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2da8c6e: mov    rdi,r13
    0x2da8c71: call   1ee4260 <GameCore::Unit::IInstance::GetX() const@plt>
    0x2da8c76: mov    ebp,eax
    0x2da8c78: mov    rdi,r13
    0x2da8c7b: call   1f16440 <GameCore::Unit::IInstance::GetY() const@plt>
    0x2da8c80: mov    rdi,QWORD PTR [rsp+0x70]
    0x2da8c85: mov    esi,ebp
    0x2da8c87: mov    edx,eax
    0x2da8c89: call   1e8db60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, int, int)@plt>
    0x2da8c8e: mov    rdi,r13
    0x2da8c91: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2da8c96: mov    edi,eax
    0x2da8c98: call   1f84f90 <GameCore::Context::Globals::GetPlayer(GameCore::PlayerTypes)@plt>
    0x2da8c9d: mov    rbx,rax
    0x2da8ca0: mov    rdi,r13
    0x2da8ca3: call   1e9ef10 <GameCore::Unit::IInstance::GetPlot() const@plt>
    0x2da8ca8: mov    rdi,rax
    0x2da8cab: call   1f76400 <GameCore::Map::Plot::Instance::GetFeatureType() const@plt>
    0x2da8cb0: mov    r14d,eax
    0x2da8cb3: cmp    r14d,0xffffffff
    0x2da8cb7: je     2da8fbf
    0x2da8cbd: mov    QWORD PTR [rsp+0x10],rbx
    0x2da8cc2: call   1ef3910 <GameCore::Context::Globals::GetLocalPlayerVisibility()@plt>
    0x2da8cc7: mov    rbp,rax
    0x2da8cca: mov    rdi,r13
    0x2da8ccd: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2da8cd2: mov    rdi,rbp
    0x2da8cd5: mov    rsi,rax
    0x2da8cd8: call   1f16c10 <GameCore::Map::Player::Visibility::Instance::IsVisible(GameCore::PlotCoord const&) const@plt>
    0x2da8cdd: mov    ebp,eax
    0x2da8cdf: mov    rax,QWORD PTR [r12]
    0x2da8ce3: mov    rdi,r12
    0x2da8ce6: call   QWORD PTR [rax+0x10]
    0x2da8ce9: lea    rdi,[rsp+0x68]
    0x2da8cee: mov    esi,0x3d4006f2
    0x2da8cf3: mov    edx,eax
    0x2da8cf5: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2da8cfa: lea    r15,[rsp+0x78]
    0x2da8cff: mov    rdi,r15
    0x2da8d02: mov    rsi,r13
    0x2da8d05: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2da8d0a: mov    rdi,QWORD PTR [rsp+0x68]
    0x2da8d0f: xor    edx,edx
    0x2da8d11: mov    rsi,r15
    0x2da8d14: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2da8d19: test   bpl,bpl
    0x2da8d1c: je     2da8d4f
    0x2da8d1e: lea    rdi,[rsp+0x60]
    0x2da8d23: mov    esi,0x981a9186
    0x2da8d28: mov    edx,0xb208f5a8
    0x2da8d2d: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2da8d32: lea    rbp,[rsp+0x78]
    0x2da8d37: mov    rdi,rbp
    0x2da8d3a: mov    rsi,r13
    0x2da8d3d: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2da8d42: mov    rdi,QWORD PTR [rsp+0x60]
    0x2da8d47: mov    rsi,rbp
    0x2da8d4a: call   1eaf290 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&)@plt>
    0x2da8d4f: lea    rdi,[rsp+0x58]
    0x2da8d54: mov    esi,0x878cd252
    0x2da8d59: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2da8d5e: mov    rdi,r13
    0x2da8d61: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2da8d66: mov    rdi,QWORD PTR [rsp+0x58]
    0x2da8d6b: xor    edx,edx
    0x2da8d6d: mov    rsi,rax
    0x2da8d70: call   1e09b60 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::PlotCoord const&, int)@plt>
    0x2da8d75: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2da8d7a: mov    rdi,rax
    0x2da8d7d: call   1f235f0 <GameCore::Map::Instance::GetTerrainBuilder()@plt>
    0x2da8d82: mov    r15,rax
    0x2da8d85: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2da8d8a: mov    rbx,rax
    0x2da8d8d: mov    rax,QWORD PTR [rbx]
    0x2da8d90: mov    rbp,QWORD PTR [rax+0x70]
    0x2da8d94: mov    rdi,r13
    0x2da8d97: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2da8d9c: mov    rdi,rbx
    0x2da8d9f: mov    rsi,rax
    0x2da8da2: call   rbp
    0x2da8da4: mov    edx,0xffffffff
    0x2da8da9: mov    ecx,0xffffffff
    0x2da8dae: mov    rdi,r15
    0x2da8db1: mov    rsi,rax
    0x2da8db4: call   1ed22c0 <GameCore::Map::Terrain::Builder::SetFeatureType(GameCore::Map::Plot::Instance*, GameCore::FeatureTypes, GameCore::DirectionTypes)@plt>
    0x2da8db9: call   1f78450 <GameCore::Context::Globals::GetGame()@plt>
    0x2da8dbe: mov    rdi,rax
    0x2da8dc1: call   1e88b20 <GameCore::Game::Instance::GetSignals()@plt>
    0x2da8dc6: lea    r15,[rax+0x648]
    0x2da8dcd: call   1ec1860 <GameCore::Context::Globals::EditMap()@plt>
    0x2da8dd2: mov    rbp,rax
    0x2da8dd5: mov    rax,QWORD PTR [rbp+0x0]
    0x2da8dd9: mov    rbx,QWORD PTR [rax+0x70]
    0x2da8ddd: mov    rdi,r13
    0x2da8de0: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2da8de5: mov    rdi,rbp
    0x2da8de8: mov    rsi,rax
    0x2da8deb: call   rbx
    0x2da8ded: mov    rdi,r15
    0x2da8df0: mov    rsi,rax
    0x2da8df3: mov    edx,r14d
    0x2da8df6: call   1ecdda0 <GameCore::Message::SignalBase::ProtoSignal<void (GameCore::Map::Plot::Instance*, GameCore::FeatureTypes), GameCore::Message::SignalBase::CollectorDefault<void> >::Dispatch(GameCore::Map::Plot::Instance*, GameCore::FeatureTypes)@plt>
    0x2da8dfb: mov    rdi,r13
    0x2da8dfe: call   1e150a0 <GameCore::Unit::IInstance::GetLocation() const@plt>
    0x2da8e03: lea    rbx,[rsp+0x50]
    0x2da8e08: mov    rdi,rbx
    0x2da8e0b: mov    rsi,rax
    0x2da8e0e: call   1fa5850 <GameCore::PlotCoord::PlotCoord(GameCore::PlotCoord const&)@plt>
    0x2da8e13: call   1e77230 <GameCore::Context::Globals::GetMap()@plt>
    0x2da8e18: mov    rcx,QWORD PTR [rax]
    0x2da8e1b: mov    rdi,rax
    0x2da8e1e: mov    rsi,rbx
    0x2da8e21: call   QWORD PTR [rcx+0x78]
    0x2da8e24: mov    rdi,rax
    0x2da8e27: call   1fb8880 <GameCore::Map::Plot::Instance::HasFeatureBeenAdded() const@plt>
    0x2da8e2c: test   al,al
    0x2da8e2e: mov    rbp,QWORD PTR [rsp+0x10]
    0x2da8e33: mov    ebx,0x0
    0x2da8e38: jne    2da8e52
    0x2da8e3a: mov    rax,QWORD PTR [r12]
    0x2da8e3e: mov    rdi,r12
    0x2da8e41: mov    rsi,rbp
    0x2da8e44: mov    edx,r14d
    0x2da8e47: mov    rcx,r13
    0x2da8e4a: call   QWORD PTR [rax+0xc8]
    0x2da8e50: mov    ebx,eax
    0x2da8e52: mov    rdi,rbp
    0x2da8e55: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2da8e5a: mov    rdi,rax
    0x2da8e5d: call   1dff5a0 <GameCore::Player::Religion::GetFaithHarvestModifier() const@plt>
    0x2da8e62: test   ebx,ebx
    0x2da8e64: jle    2da8f89
    0x2da8e6a: test   eax,eax
    0x2da8e6c: jle    2da8f89
    0x2da8e72: mov    rdi,rbp
    0x2da8e75: call   1e76360 <GameCore::Player::Instance::GetReligion() const@plt>
    0x2da8e7a: mov    rdi,rax
    0x2da8e7d: call   1dff5a0 <GameCore::Player::Religion::GetFaithHarvestModifier() const@plt>
    0x2da8e82: mov    r12,rbp
    0x2da8e85: lea    r15,[rsp+0x48]
    0x2da8e8a: mov    rdi,r15
    0x2da8e8d: mov    esi,eax
    0x2da8e8f: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2da8e94: lea    r14,[rsp+0x40]
    0x2da8e99: mov    rdi,r14
    0x2da8e9c: mov    esi,ebx
    0x2da8e9e: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2da8ea3: lea    rbp,[rsp+0x20]
    0x2da8ea8: mov    esi,0x64
    0x2da8ead: mov    rdi,rbp
    0x2da8eb0: call   1f567e0 <FixedPointT<8u>::FixedPointT(int)@plt>
    0x2da8eb5: lea    rbx,[rsp+0x78]
    0x2da8eba: mov    rdi,rbx
    0x2da8ebd: mov    rsi,r15
    0x2da8ec0: mov    rdx,rbp
    0x2da8ec3: call   1dff260 <FixedPointT<8u>::operator/(FixedPointT<8u> const&) const@plt>
    0x2da8ec8: lea    r15,[rsp+0x8]
    0x2da8ecd: mov    rdi,r15
    0x2da8ed0: mov    rsi,r14
    0x2da8ed3: mov    rdx,rbx
    0x2da8ed6: call   1e67fc0 <FixedPointT<8u>::operator*(FixedPointT<8u> const&) const@plt>
    0x2da8edb: mov    rdi,r12
    0x2da8ede: call   1e6e590 <GameCore::Player::Instance::EditReligion()@plt>
    0x2da8ee3: mov    rbx,rax
    0x2da8ee6: lea    rbp,[rsp+0x38]
    0x2da8eeb: mov    rdi,rbp
    0x2da8eee: mov    rsi,r15
    0x2da8ef1: call   1e43290 <FixedPointT<8u>::FixedPointT(FixedPointT<8u> const&)@plt>
    0x2da8ef6: mov    rdi,rbx
    0x2da8ef9: mov    rsi,rbp
    0x2da8efc: call   1fb90a0 <GameCore::Player::Religion::ChangeFaithBalance(FixedPointT<8u>)@plt>
    0x2da8f01: mov    rdi,r13
    0x2da8f04: call   1e41bc0 <GameCore::Unit::IInstance::GetOwner() const@plt>
    0x2da8f09: mov    edi,eax
    0x2da8f0b: call   1f31060 <GameCore::Context::Globals::ObserverCanSeePlayer(GameCore::PlayerTypes)@plt>
    0x2da8f10: test   al,al
    0x2da8f12: je     2da8f84
    0x2da8f14: lea    rsi,[rip+0x1e9986]        # 2f928a1 <typeinfo name for GameCore::Unit::Commands::HeroForceLevyMilitary+0xc1>
    0x2da8f1b: lea    rbx,[rsp+0x78]
    0x2da8f20: mov    rdi,rbx
    0x2da8f23: call   1efe2d0 <Localization::Lookup(char const*)@plt>
    0x2da8f28: lea    rdi,[rsp+0x8]
    0x2da8f2d: call   1edd680 <FixedPointT<8u>::AsInt() const@plt>
    0x2da8f32: mov    rdi,rbx
    0x2da8f35: mov    esi,eax
    0x2da8f37: call   1f688c0 <Localization::String& operator<< <int>(Localization::String&, int)@plt>
    0x2da8f3c: mov    rax,QWORD PTR [rip+0xd66b35]        # 3b0fa78 <GameCore::YIELD_FAITH-0xf7e7c>
    0x2da8f43: mov    edx,DWORD PTR [rax]
    0x2da8f45: lea    rdi,[rsp+0x30]
    0x2da8f4a: mov    esi,0x45b517d6
    0x2da8f4f: call   1ee2720 <GameCore::Reporting::Event::Type::Type(unsigned int, unsigned int)@plt>
    0x2da8f54: lea    rdi,[rsp+0x20]
    0x2da8f59: mov    rsi,r13
    0x2da8f5c: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2da8f61: mov    rdi,QWORD PTR [rsp+0x30]
    0x2da8f66: lea    rsi,[rsp+0x20]
    0x2da8f6b: lea    rdx,[rsp+0x50]
    0x2da8f70: lea    rcx,[rsp+0x78]
    0x2da8f75: call   1efeeb0 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, GameCore::PlotCoord const&, Localization::String&)@plt>
    0x2da8f7a: lea    rdi,[rsp+0x78]
    0x2da8f7f: call   1e2f960 <Localization::String::~String()@plt>
    0x2da8f84: mov    rbp,QWORD PTR [rsp+0x10]
    0x2da8f89: mov    esi,0xffffffff
    0x2da8f8e: mov    rdi,r13
    0x2da8f91: call   1f2c0f0 <GameCore::Unit::Instance::ChangeBuildCharges(int)@plt>
    0x2da8f96: mov    rdi,r13
    0x2da8f99: call   1f52500 <GameCore::Unit::Instance::GetBuildCharges() const@plt>
    0x2da8f9e: test   eax,eax
    0x2da8fa0: jg     2da8fae
    0x2da8fa2: mov    rdi,r13
    0x2da8fa5: call   1e094b0 <GameCore::Unit::Instance::IsCombat() const@plt>
    0x2da8faa: test   al,al
    0x2da8fac: je     2da8fd1
    0x2da8fae: mov    rdi,r13
    0x2da8fb1: call   1e3c890 <GameCore::Unit::Instance::FinishMoves()@plt>
    0x2da8fb6: mov    rax,QWORD PTR [rsp+0x18]
    0x2da8fbb: mov    BYTE PTR [rax+0x1],0x1
    0x2da8fbf: add    rsp,0xf8
    0x2da8fc6: pop    rbx
    0x2da8fc7: pop    r12
    0x2da8fc9: pop    r13
    0x2da8fcb: pop    r14
    0x2da8fcd: pop    r15
    0x2da8fcf: pop    rbp
    0x2da8fd0: ret
    0x2da8fd1: lea    rdi,[rsp+0x28]
    0x2da8fd6: mov    esi,0xc1300ee7
    0x2da8fdb: call   1e51cb0 <GameCore::Reporting::Event::Type::Type(unsigned int)@plt>
    0x2da8fe0: lea    rbx,[rsp+0x78]
    0x2da8fe5: mov    rdi,rbx
    0x2da8fe8: mov    rsi,r13
    0x2da8feb: call   1f16bf0 <GameCore::Unit::IInstance::GetComponentID() const@plt>
    0x2da8ff0: mov    rdi,QWORD PTR [rsp+0x28]
    0x2da8ff5: xor    edx,edx
    0x2da8ff7: mov    rsi,rbx
    0x2da8ffa: call   1fb5910 <GameCore::Reporting::Event::Send(GameCore::Reporting::Event::Type, GameCore::Player::ComponentID const&, int)@plt>
    0x2da8fff: mov    rdi,rbp
    0x2da9002: call   1f9dbc0 <GameCore::Player::Instance::EditUnits()@plt>
    0x2da9007: mov    rdi,rax
    0x2da900a: mov    rsi,r13
    0x2da900d: call   1dffee0 <GameCore::Player::Units::DelayedDestroy(GameCore::Unit::Instance*)@plt>
    0x2da9012: jmp    2da8fb6
    0x2da9014: jmp    2da9016
    0x2da9016: mov    rbx,rax
    0x2da9019: lea    rdi,[rsp+0x78]
    0x2da901e: call   1e2f960 <Localization::String::~String()@plt>
    0x2da9023: mov    rdi,rbx
    0x2da9026: call   1f76d40 <_Unwind_Resume@plt>
    */
    throw "TODO: reconstruct 0x2da8c30";
}
// XP2 pending 0x2da9030
GameCore::Unit::Operations::Request c6::harvest::RemoveFeature::MakeRequest() {
    /* XP2 assembly
    0x2da9030: push   rbx
    0x2da9031: mov    rbx,rdi
    0x2da9034: call   1e63830 <GameCore::Unit::Operations::RemoveFeature::GetOperationType()@plt>
    0x2da9039: mov    rdi,rbx
    0x2da903c: mov    esi,eax
    0x2da903e: call   1f80d90 <GameCore::Unit::Operations::Request::Request(GameCore::UnitOperationTypes)@plt>
    0x2da9043: mov    rax,rbx
    0x2da9046: pop    rbx
    0x2da9047: ret
    */
    throw "TODO: reconstruct 0x2da9030";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::RemoveFeature
// XP2 pending 0x2dc78c0
c6::harvest::RemoveFeature::~RemoveFeature() {
    /* XP2 assembly
    0x2dc78c0: push   rbx
    0x2dc78c1: mov    rbx,rdi
    0x2dc78c4: call   1ee23e0 <GameCore::Unit::Operations::BaseHandler::~BaseHandler()@plt>
    0x2dc78c9: mov    rdi,rbx
    0x2dc78cc: pop    rbx
    0x2dc78cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2dc78c0";
}
// XP2 pending 0x2dc7350
GameCore::UnitOperationTypes c6::harvest::RemoveFeature::GetOperationType() {
    /* XP2 assembly
    0x2dc7350: push   r14
    0x2dc7352: push   rbx
    0x2dc7353: push   rax
    0x2dc7354: call   1f37a00 <GameCore::Unit::Operations::Manager::Get()@plt>
    0x2dc7359: mov    rbx,rax
    0x2dc735c: mov    rax,QWORD PTR [rbx]
    0x2dc735f: mov    r14,QWORD PTR [rax+0xa0]
    0x2dc7366: call   1e90a50 <GameCore::Unit::Operations::XP2::RemoveFeature::GetOperationHash()@plt>
    0x2dc736b: mov    rdi,rbx
    0x2dc736e: mov    esi,eax
    0x2dc7370: mov    rax,r14
    0x2dc7373: add    rsp,0x8
    0x2dc7377: pop    rbx
    0x2dc7378: pop    r14
    0x2dc737a: jmp    rax
    */
    throw "TODO: reconstruct 0x2dc7350";
}
#endif // XP2 scaffold
