#include "GameCore/Game/StartingGrants.hpp"
#include "GameCore/City/Founding.hpp"
#include "GameCore/City/BuildQueue.hpp"
#include "GameCore/Game/Initialization.hpp"
#include "GameCore/City/Districts/Production.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Game/NationalParks.hpp"
#include "GameCore/Player/EventManager.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Route/Builder.hpp"
#include "GameCore/Unit/RockBand.hpp"
#include "GameCore/Unit/Operations/Fortify.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Unit/Manager.hpp"

#include <algorithm>
#include <stdexcept>

namespace Simulation::Harvest {

World::World(GameCore::Map::Improvement::Builder& builder, GameCore::Map::Player::Visibility::Manager& sight,
             MapCounts* mapCounts)
    : build(builder), visibility(sight),
      standaloneCounts(mapCounts ? nullptr : std::make_unique<MapCounts>()),
      counts(mapCounts ? *mapCounts : *standaloneCounts) {}

Initialization::Initializer& World::Game() const { return build.game.grants.game; }

namespace ops = SkipTurn;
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
Id GetFormationClass(const Initialization::StartingGrants& grants, const GameCore::Unit::Instance& unit) {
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
GameCore::City::Instance* World::Find(Id player, Hash city) const {
    const auto it = build.game.players.find(player);
    if (city == Initialization::none || it == build.game.players.end()) return nullptr;
    for (auto&& [id, record] : it->second.cities)
        if (std::uint16_t(id) == std::uint16_t(city)) return &record;
    return nullptr;
}

// Linux XP2 RVA 0x2a597f0
GameCore::City::Instance* World::FindClosest(Id player, const Plot& p, bool prefer_owner, Id owner) const {
    auto it = build.game.players.find(player);
    if (it == build.game.players.end()) return nullptr;
    auto& cities = it->second.cities;
    const auto& plot = build.yields.plots.at(p.index);
    if (prefer_owner && plot.owner == owner && plot.city_id != Initialization::none) {
        if (auto* city = Find(player, plot.city_id)) return city;
    }
    const auto& map = build.yields.map;
    Id best = INT32_MAX;
    GameCore::City::Instance* result = nullptr;
    for (auto&& [id, city] : cities) {
        const auto distance = map.GetPlotDistance(p.index, map.GetPlotIndex(city.identity.location));
        // The native iterator visits recycled slots in index order.
        if (distance < best || (distance == best && result && Initialization::SlotOrder{}(id, result->key.id))) {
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

Id World::ApplyBonus(Id amount, const GameCore::City::Instance* city) const {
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
    return !tile.national_park && (!build.HasFallout(p.index) || build.CanWorkFallout(player, p.index));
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
bool World::CanUnitHarvestResource(const Plot* p, const GameCore::Unit::Instance* unit, bool visible_only,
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
bool World::CanUnitRemoveFeature(const Plot* p, const GameCore::Unit::Instance* unit, bool, Preview* out) const {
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
    auto& game = build.game.grants.game;
    if (resource != -1) change(resource, 1);
    else {
        // The native event carries a mutable plot. The geometry view above is read-only.
        game.GetSignals().resource_harvested.Emit(const_cast<Plot*>(&p), old);
        if (resource_removed) resource_removed(p, old);
    }
    for (Id id : game.lists.alive) reveal.UpdateRevealedAt(&p, id);
    reveal.UpdateRevealedAt(&p, 1000);
    const Id local = game.local_observer;
    visibility.RefreshVisibility(local, p.index, visibility.GetVisibility(local).GetRevealedState(p.index), 4);
    return true;
}

// Linux XP2 RVA 0x285e0a0
void GetConstructionsAtLocation(const GameCore::City::BuildQueue& queue, Id plot, std::vector<Id>& out) {
    for (Id i = 0; i < std::ssize(queue.construction_plots); ++i)
        if (queue.construction_plots[i] == plot) out.push_back(i);
}

// Linux XP2 RVA 0x285e120
Id World::GetDistrictZonedAtLocation(const GameCore::City::BuildQueue& queue, Id plot) const {
    for (Id i = 0; i < std::ssize(build.yields.defs.districts); ++i)
        if (queue.GetZoningPlot(i) == plot) return i;
    return -1;
}

// Linux XP2 RVA 0x291e6a0
bool IsCityCenter(const GameCore::City::Instance* city, const DistrictWork& district, const GameCore::Map::IInstance& map) {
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
    if (auto* manager = CultureOperations::ResolveParks(*this)) manager->RemovePark(p.index);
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
        const auto& occupants = build.game.grants.occupants.GetUnits(p.location, layer);
        const std::vector<GameCore::Player::ComponentID> snapshot(occupants.begin(), occupants.end());
        for (auto key : snapshot) {
            auto* units = lifetime;
            if (!units && Game().components) units = GameCore::Unit::Manager::Edit(*Game().components);
            if (!units) throw std::logic_error("impassable plot with occupants requires unit lifetime");
            auto* unit = units->EditUnit(key);
            if (unit && !unit->operations.IsDelayedDeath()) units->DestroyUnit(unit, false);
        }
    }
}

// Linux XP2 RVA 0x2d15f60
void World::RemoveFeature(const Plot& p, Hash depth) {
    auto& plot = build.yields.plots.at(p.index);
    const Id old = plot.feature;
    if (Hash(old) >= build.yields.defs.features.size()) return;
    auto& tile = feature_plots[p.index];
    const auto index = tile.GetFeatureLayoutIndex();
    const auto* layout = index ? GameCore::Map::FeaturePlots::GetLayout(layouts, index) : nullptr;
    if (depth == 0 && layout) {
        Hash position = 0;
        for (auto id : layout->GetPlots()) {
            ++position;
            if (const auto* part = build.yields.map.GetPlot(id)) RemoveFeature(*part, position);
        }
        GameCore::Map::FeaturePlots::DeallocateLayout(layouts, index);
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
        if (std::ranges::find(rows, old, &Builder::Prerequisite::type) != rows.end())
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
    return GameCore::Map::Terrain::Builder{*this, Wonders::World{build}}.SetFeatureType(p, -1, -1);
}

GameCore::Unit::Instance& World::Actor(const GameCore::Unit::Operations::Manager& manager) const {
    auto& player = build.game.grants.players.at(manager.context.owner);
    auto& unit = player.units.at(manager.context.unit_id);
    if (&unit.operations != &manager.operations || &player.movement.units.at(unit.id) != &manager.unit)
        throw std::invalid_argument("Harvest operations require the live unit and queue");
    return unit;
}

const Plot& World::Location(const GameCore::Unit::Instance& unit) const {
    const auto* p = build.yields.map.GetPlot(unit.operations.location);
    if (!p) throw std::invalid_argument("Harvest operations require a placed unit");
    return *p;
}

void World::Award(Id player, GameCore::City::Instance* city, Id yield, Id amount) const {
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
        if (city) GameCore::City::Growth::AddGrowth(city->city, value, grants.economic,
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

void World::Consume(GameCore::Unit::Operations::Manager& manager, GameCore::Unit::Instance& unit, bool retain_combat) const {
    auto& grants = build.game.grants;
    Builder::ChangeBuildCharges(unit, -1, manager.effects);
    if (Builder::GetBuildCharges(unit) > 0 || (retain_combat && Fortify::IsCombat(manager.unit))) {
        grants.players.at(unit.owner).movement.FinishUnitMoves(unit.id, grants.reports);
    } else {
        manager.Send({static_cast<ops::EventType>(0xc1300ee7), 0, 0});
        build.game.DelayedDestroy(&unit);
    }
}

}

namespace GameCore::Unit::Operations {

// Linux XP2 RVA 0x2d9f0d0
HarvestResource::HarvestResource(Simulation::Harvest::World& world) : BaseHandler(GetOperationHash()), world(world) {}

// Linux XP2 RVA 0x2d9fb60
Simulation::Harvest::Hash HarvestResource::GetOperationHash() {
    return 0xf4027acc;
}

// Linux XP2 RVA 0x2d9f100
bool HarvestResource::CanStart(const Manager& manager, const Simulation::SkipTurn::Operation&,
                               std::optional<Simulation::PlotCoord> location, bool visible_only) const {
    const auto& unit = world.Actor(manager);
    const auto& rules = world.build.yields;
    if (Simulation::Builder::GetBuildCharges(unit) <= 0 || unit.IsGreatPerson() ||
        Simulation::Harvest::GetFormationClass(world.build.game.grants, unit) != 2 || !manager.unit.CanMove() ||
        rules.plots.at(world.Location(unit).index).IsCity(rules.defs)) return false;
    return world.CanUnitHarvestResource(location ? rules.map.GetPlot(*location) : nullptr,
                                        &unit, visible_only);
}

// Linux XP2 RVA 0x2d9f190
void HarvestResource::Start(Manager& manager, const Node&, Simulation::SkipTurn::StartData& data) const {
    auto& unit = world.Actor(manager);
    manager.Send({Simulation::SkipTurn::EventType::started, hash, 0});
    const auto& p = world.Location(unit);
    const auto& plot = world.build.yields.plots.at(p.index);
    const Simulation::Harvest::Id resource = plot.resource;
    if (resource == -1) return;
    world.SetResourceType(p, -1, 0);
    if (plot.improvement != -1 && !world.build.CanHaveImprovement(p, plot.improvement, unit.owner, false))
        world.build.SetImprovementType(&world.Location(unit), -1, -1, -1, false);
    for (const auto& row : Simulation::Harvest::lookup(world.resources, resource)) {
        const Simulation::Harvest::Id yield = world.build.yields.defs.types.NameToYieldType(row.yield);
        if (row.amount <= 0) continue;
        const Simulation::Harvest::Id amount = world.CalculateHarvestYield(row.amount, unit.owner, p);
        auto* city = world.FindClosest(unit.owner, world.Location(unit), true, unit.owner);
        if (!city) continue;
        world.Award(unit.owner, city, yield, amount);
        world.BonusFaith(unit.owner, amount);
    }
    world.Consume(manager, unit, false);
    data.action = true;
}

// Linux XP2 RVA 0x2d9f0a0
Simulation::Harvest::Id HarvestResource::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2d9fb40
Simulation::SkipTurn::Request HarvestResource::MakeRequest(const Simulation::SkipTurn::Context& context) {
    return {{GetOperationType(context)}};
}

// Linux XP2 RVA 0x2d9fb80
HarvestResource::~HarvestResource() = default;

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

// Linux XP2 RVA 0x2dc7350
Simulation::Harvest::Id RemoveFeature::GetOperationType(const Simulation::SkipTurn::Context& context) {
    return context.GetHandlerIDFromHash(GetOperationHash());
}

// Linux XP2 RVA 0x2dc7380
RemoveFeature::RemoveFeature(World& world) : Simulation::Harvest::BaseRemoveFeature(world) {}

// Linux XP2 RVA 0x2dc78b0
Simulation::Harvest::Hash RemoveFeature::GetOperationHash() {
    return 0xd1fde2e6;
}

// Linux XP2 RVA 0x2dc73b0
void RemoveFeature::Start(GameCore::Unit::Operations::Manager& manager, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData& data) const {
    auto& unit = world.Actor(manager);
    const Simulation::Harvest::Id feature = world.build.yields.plots.at(world.Location(unit).index).feature;
    if (feature == -1) return;
    const Simulation::Harvest::Id total = ClearAndAward(manager, unit, feature);
    const auto gold = world.build.yields.defs.types.gold;
    const auto extra = world.State(unit.owner).GetChopExtraYield(feature, gold);
    if (total > 0 && extra > 0)
        world.build.game.grants.players.at(unit.owner).treasury.ChangeGoldBalance(Simulation::Harvest::whole(total));
    world.Consume(manager, unit, true);
    data.action = true;
}

// Linux XP2 RVA 0x2dc78c0
RemoveFeature::~RemoveFeature() = default;

} // namespace GameCore::Unit::Operations::XP2
