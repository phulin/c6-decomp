#include "c6/wonders.hpp"
#include "c6/player_events.hpp"

#include "c6/climate.hpp"
#include "c6/district_placement.hpp"
#include "c6/stats.hpp"
#include "c6/fallout.hpp"
#include "c6/improvement_capture.hpp"
#include "c6/harvest.hpp"
#include "c6/unit_pillage.hpp"

#include <algorithm>
#include <stdexcept>

namespace c6 {

// Linux XP2 RVA 0x2886df0
void DistrictWork::MarkForDelete() noexcept {
    marked_for_delete = true;
}

// Linux XP2 RVA 0x20bcfa0
bool DistrictWork::IsMarkedForDelete() const noexcept {
    return marked_for_delete;
}

// Linux XP2 RVA 0x28862a0
const DistrictWork* DistrictProduction::GetDistrictAt(std::int32_t plot) const {
    for (const auto* district : districts)
        if (district && district->plot == plot) return district;
    return nullptr;
}

// Linux XP2 RVA 0x2886330
DistrictWork* DistrictProduction::EditDistrictAt(std::int32_t plot) const {
    for (auto* district : districts)
        if (district && district->plot == plot) return district;
    return nullptr;
}

// Linux XP2 RVA 0x285c730
bool CityBuildQueue::PreCreateCanalConnection(std::int32_t index, std::int32_t plot, std::int32_t connection) {
    if (!effects.districts || !effects.buildings || !effects.buildings->wonders) return false;
    auto& construction = *effects.buildings->wonders;
    auto& world = construction.world;
    auto& rules = world.builder.yields;
    const auto* p = rules.map.GetPlot(plot);
    const auto* other = rules.map.GetPlot(connection);
    if (!p || !other) return false;
    const auto* sites = effects.districts->sites;
    const bool allowed = sites ? sites->world.CanHaveCanal(p, other, true) :
        world.can_connect_canal && world.can_connect_canal(*p, *other, true);
    if (allowed && world.CanCityAutoHarvestResource(p, construction.city, false)) {
        if (world.harvest) world.harvest->SetResourceType(*p, -1, 0);
        else {
            rules.plots.at(plot).resource = -1;
            world.builder.tiles.at(plot).resource_count = 0;
        }
    }
    // Even a failed canal check reaches district placement.
    return PreCreateDistrict(index, plot);
}

// Linux XP2 RVA 0x2423210
void CityBuildQueue::SetModifierValidFeatureWonders(std::int32_t feature, bool valid) {
    valid_wonder_features.at(feature) = valid;
}

// Linux XP2 RVA 0x2857130
bool CityBuildQueue::GetValidFeatureForWonder(std::int32_t feature) const noexcept {
    return static_cast<std::size_t>(feature) < valid_wonder_features.size() && valid_wonder_features[feature];
}

} // namespace c6

namespace c6::wonders {

// Linux XP2 RVA 0x2a3d7e0
void AdjacentImprovement::operator()(const Plot* p) {
    if (!p || found) return;
    const auto& plot = world.builder.yields.plots.at(p->index);
    if (plot.owner == -1 || plot.improvement != required || plot.pillaged) return;
    const auto it = world.improvements.find(plot.owner);
    if (it != world.improvements.end() && it->second->IsOccupiedByEnemy(p->index)) return;
    found = true;
}

namespace {

CityRecord* find_city(found_city::World& game, Id player, Hash city) {
    const auto owner = game.players.find(player);
    if (owner == game.players.end()) return nullptr;
    const auto record = owner->second.cities.find(city);
    return record == owner->second.cities.end() ? nullptr : &record->second;
}

bool harvestable(const World& world, Id resource) {
    if (!world.harvest) return world.builder.harvestable.contains(resource);
    const auto& rows = world.harvest->resources;
    const auto it = rows.find(resource);
    return it != rows.end() && !it->second.empty();
}

bool bridge_site(const World& world, const Plot& p) {
    const auto& rules = world.builder.yields;
    if (!rules.plots.at(p.index).IsWater(rules.defs)) return false;
    bool previous = false;
    Id changes = 0;
    // Start with direction zero and do not wrap back to it from direction five.
    for (Id d = 0; d < 6; ++d) {
        const auto* q = rules.map.GetAdjacentPlot(p.location, d);
        if (!q) continue;
        const auto& tile = rules.plots.at(q->index);
        const bool shallow = tile.IsWater(rules.defs) && world.shallow_terrains.contains(tile.terrain);
        if (d && previous != shallow) ++changes;
        previous = shallow;
    }
    if (changes != 3 && changes != 4) return false;
    for (Id d = 0; d < 3; ++d) {
        const auto* first = rules.map.GetAdjacentPlot(p.location, d);
        const auto* last = rules.map.GetAdjacentPlot(p.location, d + 3);
        if (!first || !last) continue;
        const auto& a = rules.plots.at(first->index);
        const auto& b = rules.plots.at(last->index);
        if (!a.IsWater(rules.defs) && !b.IsWater(rules.defs) && !a.impassable && !b.impassable)
            return true;
    }
    return false;
}

} // namespace

// Linux XP2 RVA 0x2d02740
bool World::LandmassIsLake(bool water, Id size) const {
    return water && size <= lake_max_size;
}

// Linux XP2 RVA 0x2bc9ae0
bool World::IsLake(const Plot& p) const {
    const auto& game = builder.game;
    const auto it = game.landmass_sizes.find(game.plots.at(p.index).landmass);
    return it != game.landmass_sizes.end() &&
        LandmassIsLake(builder.yields.plots.at(p.index).IsWater(builder.yields.defs), it->second);
}

// Linux XP2 RVA 0x2a3c4e0
bool World::CanHaveWonder(const Plot* p, Id building, Id player, Permissions flags,
                          const CityRecord* city) const {
    const auto& rules = builder.yields;
    const auto& map = rules.map;
    const auto row = definitions.find(building);
    if (!p || row == definitions.end()) return false;
    const auto& def = row->second;
    const auto& plot = rules.plots.at(p->index);
    const auto& tile = builder.tiles.at(p->index);
    if (plot.IsCity(rules.defs) || plot.GetDistrictType() != -1 || tile.national_park) return false;
    if (!flags.potential && (player == -1 || plot.owner != player)) return false;
    if (city) {
        if (!(flags.potential && plot.city_id == UINT32_MAX) && plot.city_id != city->key.id) return false;
        if (map.GetPlotDistance(map.GetPlotIndex(city->identity.location), p->index) > 3) return false;
    }
    if (rules.GetVisibleResource(player, plot.resource) != -1 &&
        (!flags.harvest || !harvestable(*this, plot.resource))) return false;
    if (rules.IsWonderComplete(plot) || (def.river && !plot.river) || (def.coast && !tile.coastal_land) ||
        (def.lake && !IsLake(*p))) return false;

    const auto adjacent = [&](auto matches) {
        bool found = false;
        for (Id d = 0; d < 6; ++d) {
            const auto* q = map.GetAdjacentPlot(p->location, d);
            if (q && matches(*q)) found = true;
        }
        return found;
    };
    if (def.adjacent_land && !adjacent([&](const Plot& q) {
        return !rules.plots.at(q.index).IsWater(rules.defs);
    })) return false;
    if (def.not_lake && IsLake(*p)) return false;
    if (plot.improvement != -1 && !removable_improvements.contains(plot.improvement)) return false;
    if (def.adjacent_mountain && !adjacent([&](const Plot& q) {
        return builder.tiles.at(q.index).mountain;
    })) return false;
    if (def.adjacent_capital && !adjacent([&](const Plot& q) {
        const auto& other = rules.plots.at(q.index);
        if (!other.IsCity(rules.defs)) return false;
        const auto* capital = find_city(builder.game, other.owner, other.city_id);
        return capital && capital->identity.capital && capital->key.owner == plot.owner;
    })) return false;
    if (def.adjacent_improvement != -1) {
        AdjacentImprovement visit{*this, def.adjacent_improvement};
        map.IterateRing(p->location.x, p->location.y, 1, std::ref(visit));
        if (!visit.found) return false;
    }

    const auto feature = plot.feature;
    bool on_feature = false;
    if (!def.required_features.empty()) {
        if (feature == -1 || !def.required_features.contains(feature)) return false;
        on_feature = true;
    } else if (feature != -1 && !flags.valid_feature && !valid_wonder_placement.contains(feature)) {
        const auto it = builder.game.features.find(feature);
        if (!(flags.remove_feature && it != builder.game.features.end() && it->second.removable)) {
            if (!def.valid_features.contains(feature)) return false;
            on_feature = true;
        }
    }
    const auto* contamination = fallout ? fallout : builder.fallout;
    if ((contamination ? contamination->GetFalloutPreventsWork(p->index) : tile.fallout) ||
        (climate ? climate->IsFlooded(p->index) : tile.flooded)) return false;
    // Only the building's own matching feature bypasses terrain. XP2 IsCanyon always returns false.
    if (!on_feature) {
        if (!def.valid_terrains.empty()) {
            if (!def.valid_terrains.contains(plot.terrain)) return false;
        } else if (plot.IsWater(rules.defs) || plot.impassable || tile.mountain) return false;
    }
    if (def.bridge) {
        if (!bridge_site(*this, *p)) return false;
    } else if (def.canal) {
        if (can_have_canal(*p) || canal_wonder_direction(*p) == -1) return false;
    }

    const bool district_ok = def.adjacent_district == -1 || flags.skip_district || adjacent([&](const Plot& q) {
        const auto& other = rules.plots.at(q.index);
        if (other.owner != player || other.owner != plot.owner || other.city_id != plot.city_id) return false;
        const auto type = other.GetDistrictType();
        const auto& replacements = rules.defs.districts.at(def.adjacent_district).replaced_by;
        return type != -1 && (type == def.adjacent_district ||
            std::ranges::find(replacements, type) != replacements.end()) && other.IsDistrictComplete();
    });
    const bool resource_ok = def.adjacent_resource == -1 || adjacent([&](const Plot& q) {
        return rules.plots.at(q.index).resource == def.adjacent_resource;
    });
    return district_ok && resource_ok;
}

namespace {

bool can_clear(const World& world, Id player, const Plot& p) {
    const auto& tile = world.builder.tiles.at(p.index);
    if (tile.national_park) return false;
    const bool fallout = world.fallout ? world.fallout->HasFallout(p.index) : world.builder.HasFallout(p.index);
    return !fallout || (world.builder.can_work_fallout && world.builder.can_work_fallout(player, p.index));
}

Id prerequisite(const std::map<Id, Id>& requirements, Id type) {
    const auto it = requirements.find(type);
    return it == requirements.end() ? -1 : it->second;
}

bool researched(const World& world, Id player, Id tech, ProductionDiagnostics* out) {
    const auto& grants = world.builder.game.grants;
    if (tech == -1 || grants.players.at(player).techs.HasTech(grants.techs, tech)) return true;
    if (out) out->AddString(ProductionDiagnostics::failure, {"LOC_OPERATION_HARVEST_REQUIRES_TECH", {tech}});
    return false;
}

const char* feature_yield(const plot_yield::YieldTypes& types, Id yield) {
    if (yield == types.culture) return "LOC_OPERATION_REMOVE_FEATURE_YIELDS_CULTURE_AMOUNT";
    if (yield == types.faith) return "LOC_OPERATION_REMOVE_FEATURE_YIELDS_FAITH_AMOUNT";
    if (yield == types.food) return "LOC_OPERATION_REMOVE_FEATURE_YIELDS_FOOD_AMOUNT";
    if (yield == types.gold) return "LOC_OPERATION_REMOVE_FEATURE_YIELDS_GOLD_AMOUNT";
    if (yield == types.production) return "LOC_OPERATION_REMOVE_FEATURE_YIELDS_PRODUCTION_AMOUNT";
    if (yield == types.science) return "LOC_OPERATION_REMOVE_FEATURE_YIELDS_SCIENCE_AMOUNT";
    return nullptr;
}

bool belongs_to(const plot_yield::Plot& plot, const CityRecord& city) {
    return plot.owner == city.key.owner && plot.city_id == city.key.id;
}

} // namespace

// Linux XP2 RVA 0x2b32350
bool World::IsChopBanned(Id player, Id feature) const {
    if (harvest) {
        const auto it = harvest->players.find(player);
        return it != harvest->players.end() && it->second.IsChopBanned(feature);
    }
    const auto it = chop_rules.find(player);
    if (it == chop_rules.end()) return false;
    for (const auto& [type, banned] : it->second) {
        if (type == feature && banned) return true;
    }
    return false;
}

// Linux XP2 RVA 0x2bcd360
bool World::IsPreventHarvestResource(Id player) const {
    if (harvest) return harvest->IsPreventHarvestResource(player);
    const auto owner = builder.players.find(player);
    if (owner != builder.players.end() && owner->second.stock) return owner->second.stock->IsPreventHarvestResource();
    const auto it = prevent_harvest.find(player);
    return it != prevent_harvest.end() && it->second > 0;
}

// Linux XP2 RVA 0x2d180d0
bool World::CanPlayerRemoveFeature(const Plot* p, Id player, bool /* visible_only */, ProductionDiagnostics* out) const {
    if (!p) return false;
    const auto feature = builder.yields.plots.at(p->index).feature;
    const auto it = builder.game.features.find(feature);
    if (feature == -1 || it == builder.game.features.end() || !it->second.removable ||
        !can_clear(*this, player, *p)) return false;
    const auto* row = harvest && harvest->features.contains(feature) ? &harvest->features.at(feature) : nullptr;
    const auto tech = row ? row->tech : prerequisite(feature_remove_tech, feature);
    if (!researched(*this, player, tech, out)) return false;
    using D = ProductionDiagnostics;
    if (IsChopBanned(player, feature)) {
        if (out) out->AddString(D::description, {"LOC_OPERATION_REMOVE_FEATURE_BANNED"});
        return false;
    }
    if (!out) return true;
    out->values[D::removed_feature] = feature;
    if (harvest && harvest->feature_plots.contains(p->index) && harvest->feature_plots.at(p->index).added) {
        out->AddString(D::description, {"LOC_OPERATION_REMOVE_FEATURE_SECOND_GROWTH", {feature}});
        return true;
    }
    if (row) {
        const auto& grants = builder.game.grants;
        const auto& owner = grants.players.at(player);
        for (const auto& change : row->yields) {
            if (change.yield == -1) continue;
            const auto progress = std::max(owner.techs.GetPercentCompleteAllTechs(grants.techs),
                owner.culture.GetPercentCompleteAllCivics(grants.civics));
            const auto scaled = ProductionCosts{}.ComputeCostEscalation(1, change.amount, harvest->escalation, progress);
            auto amount = grants.AdjustForGameSpeed(scaled);
            if (const auto* city = harvest->FindClosest(player, *p, true, player)) {
                const auto bonus = city->GetResources().GetHarvestBonusModifier();
                amount = Id(Hash(amount) * (100u + Hash(bonus))) / 100;
            }
            if (const auto* key = feature_yield(builder.yields.defs.types, change.yield))
                out->AddString(D::description, {key, {amount, change.yield}});
        }
    }
    out->AddString(D::description, {"LOC_OPERATION_REMOVE_FEATURE_REMOVES_FEATURE", {feature}});
    return true;
}

// Linux XP2 RVA 0x2d18040
bool World::CanCityRemoveFeature(const Plot* p, const CityRecord& city, bool potential) const {
    if (!p || (!potential && !belongs_to(builder.yields.plots.at(p->index), city))) return false;
    return CanPlayerRemoveFeature(p, city.key.owner);
}

// Linux XP2 RVA 0x2bcbb00
bool World::CanPlayerHarvestResource(const Plot* p, Id player, bool ignore_tech, bool allow_improvement,
                                     ProductionDiagnostics* out) const {
    if (!p) return false;
    const auto& plot = builder.yields.plots.at(p->index);
    const auto resource = plot.resource;
    if (resource == -1 || (!allow_improvement && plot.improvement != -1) ||
        static_cast<std::size_t>(resource) >= builder.yields.defs.resources.size() ||
        !harvestable(*this, resource) || !can_clear(*this, player, *p) || IsPreventHarvestResource(player))
        return false;
    if (ignore_tech) return true;
    if (out) {
        using D = ProductionDiagnostics;
        if (harvest) {
            for (const auto& row : harvest->resources.at(resource)) {
                if (row.amount <= 0) continue;
                const auto yield = builder.yields.defs.types.NameToYieldType(row.yield);
                const auto amount = harvest->CalculateHarvestYield(row.amount, player, *p);
                out->AddString(D::description, {"LOC_OPERATION_HARVEST_YIELDS_RESOURCE_AMOUNT", {amount, yield}});
            }
        }
        out->AddString(D::description, {"LOC_OPERATION_HARVEST_REMOVES_RESOURCE", {resource}});
    }
    const auto tech = harvest ? harvest->resources.at(resource).front().tech : prerequisite(first_harvest_tech, resource);
    return researched(*this, player, tech, out);
}

// Linux XP2 RVA 0x2bcba70
bool World::CanCityAutoHarvestResource(const Plot* p, const CityRecord& city, bool potential) const {
    if (!p || (!potential && !belongs_to(builder.yields.plots.at(p->index), city))) return false;
    return CanPlayerHarvestResource(p, city.key.owner, false, true);
}

// Linux XP2 RVA 0x2bd5a70
bool World::CanHaveWonder(const Plot* p, Id building, Id player, Hash city) const {
    if (!p || !builder.yields.players.IsValid(player)) return false;
    const auto* record = find_city(builder.game, player, city);
    if (!record) return false;
    const bool valid = record->queue.GetValidFeatureForWonder(builder.yields.plots.at(p->index).feature);
    const bool remove = CanCityRemoveFeature(p, *record, true);
    const bool harvest = CanCityAutoHarvestResource(p, *record, true);
    return CanHaveWonder(p, building, player, {true, remove, harvest, false, valid}, record);
}

// Linux XP2 RVA 0x2a3e320
void SetWonderType(plot_yield::Plot& plot, Id building) {
    plot.wonder = static_cast<std::int16_t>(building);
}

// Linux XP2 RVA 0x2884f30
void World::DestroyDistrict(CityRecord& city, DistrictWork* district) {
    if (!district) return;
    auto* districts = city.queue.effects.districts;
    if (!districts) throw std::invalid_argument("missing owner district list");
    district->MarkForDelete();
    if (report_destroy) report_destroy(city, *district); // 0xfdf12323
    if (!shutting_down) {
        if (player_destroy) player_destroy(city, *district);
        builder.game.grants.game.GetSignals().district_destroyed.Emit(district);
        if (game_destroy) game_destroy(city, *district);
    }
    const auto plot = district->plot;
    auto& work = *districts;
    builder.yields.plots.at(plot).district = nullptr;
    auto& tile = builder.game.plots.at(plot);
    tile.district = -1;
    tile.SetDistrict(UINT32_MAX);
    const auto type = district->GetType();
    if (static_cast<std::size_t>(type) < work.player.definitions.size() && work.player.definitions[type].canal)
        tile.SetDomainValid(1, false);
    auto& ids = city.districts.ids;
    if (const auto it = std::ranges::find(ids, district->GetID()); it != ids.end()) ids.erase(it);
    if (const auto it = std::ranges::find(work.districts, district); it != work.districts.end())
        work.districts.erase(it);
    for (auto& state : builder.yields.cities)
        if (state.key == city.key) std::erase(state.districts, &district->state);
    std::erase(city.plot_state.districts, &district->state);
    if (city.yields) {
        for (auto& building : city.yields->buildings)
            if (building.prerequisite == &district->state) building.prerequisite = nullptr;
    }
    work.player.Destroy(district);
    if (work.sites) {
        auto& sites = work.sites->world;
        if (sites.unregister_district) sites.unregister_district(city.key.owner, *district);
        sites.placed.erase(plot);
    } else if (destroy_district) destroy_district(city, plot);
}

// Linux XP2 RVA 0x2a3c230
bool World::SetWonderType(const Plot* p, Id building, Id player) {
    if (!p) return false;
    auto& rules = builder.yields;
    auto& plot = rules.plots.at(p->index);
    if (plot.wonder == building) return false;
    if (plot.improvement != -1) {
        if (pillage) pillage->SetImprovementPillaged(p, false, -1);
        else if (!plot.impassable) plot.pillaged = false;
        builder.SetImprovementType(p, -1, player, -1, false);
    }
    auto* city = find_city(builder.game, plot.owner, plot.city_id);
    if (!city) {
        wonders::SetWonderType(plot, -1);
        return false;
    }
    const auto& rows = rules.defs.districts;
    const auto it = std::ranges::find(rows, 0x62f1b509u, &plot_yield::District::hash);
    const auto district = it == rows.end() ? -1 : static_cast<Id>(it - rows.begin());
    auto* districts = city->queue.effects.districts;
    if (building == -1) {
        wonders::SetWonderType(plot, -1);
        auto* current = districts ? districts->EditDistrictAt(p->index) : nullptr;
        if (current && district != -1 && current->GetType() == district) DestroyDistrict(*city, current);
        return true;
    }
    if (!definitions.contains(building) || !districts) return false;
    const auto* current = districts->GetDistrictAt(p->index);
    if (!current && district != -1) {
        city->queue.CreateDistrict(district, p->index, 100);
        current = districts->GetDistrictAt(p->index);
    }
    if (!current) return false;
    wonders::SetWonderType(plot, building);
    const auto& game = builder.game.grants.game;
    const auto* sight = game.visibility ? game.visibility : rules.visibility;
    if (sight && !sight->AreVisibilityUpdateMessagesDisabled() &&
        sight->GetRevealedResourceType(game.local_observer, p->index) != -1 && builder.plot_report)
        builder.plot_report(0x9aea8529, p->location, 0);
    return true;
}

// Linux XP2 RVA 0x2a3c1f0
bool World::SetWonderType(Id x, Id y, Id building, Id player) {
    return SetWonderType(builder.yields.map.GetPlot(x, y), building, player);
}

// Linux XP2 RVA 0x2860260
Id Construction::GetYieldPerWonderComplete(Id yield) const {
    return yield_percent.at(yield);
}

// Linux XP2 RVA 0x2423b80
void Construction::ChangeYieldPerWonderComplete(Id yield, Id delta) {
    auto& value = yield_percent.at(yield);
    value = static_cast<Id>(std::int64_t{value} + delta);
}

// Linux XP2 RVA 0x26ac220
const Plot* Construction::GetBestWonderLocation(Id building) const {
    using found_city::CityHexspace;
    const auto& rules = world.builder.yields;
    for (std::uint32_t i = 1; i < CityHexspace::GetNumPlots(); ++i) {
        const auto* p = CityHexspace::GetPlotFromCityIndex(rules.map, city, i);
        if (p && rules.plots.at(p->index).wonder == building) return p;
    }
    // Unlike the public construction query this second pass supplies five false flags.
    for (std::uint32_t i = 1; i < CityHexspace::GetNumPlots(); ++i) {
        const auto* p = CityHexspace::GetPlotFromCityIndex(rules.map, city, i);
        if (p && world.CanHaveWonder(p, building, city.key.owner, {}, &city)) return p;
    }
    return nullptr;
}

// Linux XP2 RVA 0x2855e60
bool Construction::Allows(Id building, Id plot, ProductionDiagnostics* diagnostics) const {
    using D = ProductionDiagnostics;
    const auto& rules = world.builder.yields;
    const auto owner = city.key.owner;
    const auto& queue = city.queue;
    const auto permissions = [&](const Plot* p) {
        Permissions flags;
        flags.valid_feature = queue.GetValidFeatureForWonder(rules.plots.at(p->index).feature);
        flags.remove_feature = world.CanCityRemoveFeature(p, city, false);
        flags.harvest = world.CanCityAutoHarvestResource(p, city, false);
        return flags;
    };
    if (plot != -1) {
        const auto* p = rules.map.GetPlot(plot);
        auto flags = p ? permissions(p) : Permissions{};
        if (!p || !world.CanHaveWonder(p, building, owner, flags, &city)) {
            if (diagnostics) diagnostics->values[D::invalid_location] = true;
            return false;
        }
        if (!diagnostics) return true;

        const auto& tile = rules.plots.at(plot);
        const auto improvement = tile.improvement;
        const bool remove = flags.remove_feature;
        flags.remove_feature = false;
        const bool keep_feature = world.CanHaveWonder(p, building, owner, flags, &city);
        flags.remove_feature = remove;
        flags.harvest = false;
        const bool keep_resource = world.CanHaveWonder(p, building, owner, flags, &city);
        const auto feature = keep_feature ? -1 : tile.feature;
        const auto warn = [&](const char* key, Id type) {
            if (type != -1) diagnostics->AddString(D::warning, {key, {type}});
        };
        warn("LOC_DISTRICT_ZONE_WILL_REMOVE_FEATURE", feature);
        if (!keep_resource) warn("LOC_DISTRICT_ZONE_WILL_HARVEST_RESOURCE", tile.resource);
        warn("LOC_DISTRICT_ZONE_WILL_REMOVE_IMPROVEMENT", improvement);

        const auto cost = queue.GetBuildingProductionCost(building, feature);
        const auto extra = static_cast<Id>(std::int64_t{cost} - queue.GetBuildingProductionCost(building));
        if (extra > 0) {
            const auto& catalog = *queue.effects.buildings;
            const auto turns = [&](Id removal) {
                const auto yield = catalog.production_yield_q8 ? catalog.production_yield_q8() : 0;
                return queue.GetTurnsLeft({ProductionKind::building, building}, catalog.definitions[building].rules,
                    yield, 0, removal);
            };
            const auto with_removal = turns(feature);
            const auto delta = static_cast<Id>(std::int64_t{with_removal} - turns(-1));
            diagnostics->AddString(D::warning, {"LOC_DISTRICT_ZONE_WILL_COST_EXTRA_PRODUCTION", {delta, extra}});
        }
        return true;
    }

    using found_city::CityHexspace;
    D::Plots valid, potential, mountains;
    for (std::uint32_t i = 1; i < CityHexspace::GetNumPlots(); ++i) {
        const auto* p = CityHexspace::GetPlotFromCityIndex(rules.map, city, i);
        if (!p) continue;
        auto flags = permissions(p);
        if (world.CanHaveWonder(p, building, owner, flags, &city)) {
            valid.push_back(p->index);
        } else if (rules.plots.at(p->index).owner == owner) {
            if (world.builder.tiles.at(p->index).mountain) mountains.push_back(p->index);
            flags.potential = flags.remove_feature = flags.harvest = true;
            if (world.CanHaveWonder(p, building, owner, flags, &city)) potential.push_back(p->index);
        }
    }
    const bool found = !valid.empty();
    if (diagnostics) {
        if (!mountains.empty()) diagnostics->values[D::mountains] = std::move(mountains);
        if (!potential.empty()) diagnostics->values[D::potential_sites] = std::move(potential);
        if (found) diagnostics->values[D::valid_sites] = std::move(valid);
        else {
            diagnostics->AddString(D::failure, {"LOC_BUILDING_CONSTRUCT_NO_SUITABLE_LOCATION"});
            diagnostics->values[D::invalid_location] = true;
        }
    }
    return found;
}

namespace {
Id canal_type(const DistrictProduction& districts) {
    if (districts.sites) return districts.sites->world.GetCanalDistrict();
    const auto rows = districts.player.definitions;
    const auto it = std::ranges::find(rows, true, &ZoningDefinition::canal);
    return it == rows.end() ? -1 : static_cast<Id>(it - rows.begin());
}

ProductionRules next_order(const CityBuildQueue& queue) {
    const auto* node = queue.Front();
    if (!node) return {};
    if (queue.effects.rules_for) return queue.effects.rules_for(*node);
    if (node->item.kind == ProductionKind::building && queue.effects.buildings &&
        static_cast<std::size_t>(node->item.index) < queue.effects.buildings->definitions.size())
        return queue.effects.buildings->definitions[node->item.index].rules;
    if (node->item.kind == ProductionKind::unit && queue.effects.units && queue.effects.units->rules_for)
        return queue.effects.units->rules_for(*node);
    if ((node->item.kind == ProductionKind::district && queue.effects.districts) ||
        (node->item.kind == ProductionKind::project && queue.effects.projects)) return {};
    throw std::invalid_argument("missing next order after wonder salvage");
}
} // namespace

// Linux XP2 RVA 0x2bd6560
void World::MarkAdjacentCitiesNavigable(const Plot& site) {
    const auto& rules = builder.yields;
    for (Id d = 0; d < 6; ++d) {
        const auto* p = rules.map.GetAdjacentPlot(site.location, d);
        if (!p || !rules.plots.at(p->index).IsCity(rules.defs)) continue;
        auto& city = builder.game.plots.at(p->index);
        if (!(city.valid_domains & 1)) city.SetDomainValid(1, true);
    }
}

void World::VisitCanalConnections(CityBuildQueue& queue, const Plot& site,
    const std::function<void(DistrictProduction&, Id, const Plot&)>& visit) const {
    auto* districts = queue.effects.districts;
    if (!districts) return;
    const auto type = canal_type(*districts);
    if (type == -1) return;
    const auto& rules = builder.yields;
    for (Id d = 0; d < 6; ++d) {
        const auto* p = rules.map.GetAdjacentPlot(site.location, d);
        if (!p) continue;
        const auto& plot = rules.plots.at(p->index);
        if (plot.GetDistrictType() == type && !plot.IsDistrictComplete()) visit(*districts, type, *p);
    }
}

// Linux XP2 RVA 0x2bd6740
bool Construction::OnPreCreateWonder(Id building, const Plot& site) {
    auto* districts = city.queue.effects.districts;
    if (!districts || !world.definitions.contains(building) || !world.definitions.at(building).canal) return true;
    const auto canal = canal_type(*districts);
    if (canal == -1 || !world.canal_wonder_direction) return true;
    const auto direction = world.canal_wonder_direction(site);
    const auto& rules = world.builder.yields;
    for (auto d : {direction, Hexspace::Direction::TurnAround(direction)}) {
        const auto* p = rules.map.GetAdjacentPlot(site.location, d);
        if (!p) continue;
        const auto& tile = rules.plots.at(p->index);
        if ((tile.IsWater(rules.defs) && world.shallow_terrains.contains(tile.terrain)) || tile.IsCity(rules.defs))
            continue;
        city.queue.PreCreateCanalConnection(canal, p->index, site.index);
    }
    return true;
}

// Linux XP2 RVA 0x2bd6b30
void World::RemoveWonderFromCities(Id building, WorkerCityID winner) {
    auto& game = builder.game.grants.game;
    const auto row = definitions.find(building);
    const bool canal = row != definitions.end() && row->second.canal;
    for (auto owner : game.lists.alive) {
        const auto player = builder.game.players.find(owner);
        if (player == builder.game.players.end()) continue;
        // The high word changes when a slot is reused. RecycledIDContainer walks slots.
        std::vector<Hash> ids;
        for (const auto& [id, city] : player->second.cities) ids.push_back(id);
        std::ranges::sort(ids, initialization::SlotOrder{});
        for (auto id : ids) {
            auto& city = player->second.cities.at(id);
            auto& queue = city.queue;
            const auto plot = queue.GetConstructionPlot(building);
            Id salvage = 0;
            if (plot >= 0 && city.key != winner) {
                // XP2 converts the whole progress back to Q8 before the two fixed-point operations.
                const auto progress = queue.GetProgress({ProductionKind::building, building});
                const auto product = static_cast<Id>(std::int64_t{progress} * 256 * 50);
                salvage = product / 100;
                const auto stats = statistics.find(owner);
                if (progress > 0 && stats != statistics.end() && stats->second)
                    stats->second->AddWonderLostPlot(plot);
            }
            const bool removed = queue.RemoveBuilding(building);
            if (plot >= 0 && canal) {
                const auto* site = builder.yields.map.GetPlot(plot);
                if (site) VisitCanalConnections(queue, *site, [&](DistrictProduction& districts, Id, const Plot& p) {
                    auto* instance = districts.EditDistrictAt(p.index);
                    if (instance && !instance->IsComplete()) DestroyDistrict(city, instance);
                });
            }
            if (salvage > 0) {
                const auto active = game.processor.players.at(owner).IsTurnActive();
                queue.AddSalvageProgress(active ? next_order(queue) : ProductionRules{}, salvage,
                    active ? ProductionOwnerTurn::active : ProductionOwnerTurn::inactive);
                if (notify) notify(WonderNotice::salvage, owner, city.key, building,
                    builder.yields.map.GetPlotIndex(city.identity.location), salvage >> 8);
            }
            if (removed) queue.CheckActiveProduction();
        }
    }
}

// Linux XP2 RVA 0x2bd4de0
void Construction::WonderConstructionComplete(Id building, Id plot, bool transfer) {
    const auto* catalog = city.queue.effects.buildings;
    if (transfer || !catalog || static_cast<std::size_t>(building) >= catalog->definitions.size() ||
        !catalog->definitions[building].rules.wonder) return;
    const auto& game = world.builder.game.grants.game;
    for (auto recipient : game.lists.alive) {
        if (!game.processor.players.at(recipient).human) continue;
        const bool own = recipient == city.key.owner;
        if (own && !game.config.IsAnyMultiplayer()) continue;
        const auto notice = own ? WonderNotice::own :
            world.has_met && world.has_met(recipient, city.key.owner) ? WonderNotice::met : WonderNotice::unmet;
        if (world.notify) world.notify(notice, recipient, city.key, building, plot, 0);
    }
    world.RemoveWonderFromCities(building, city.key);
}

// Linux XP2 RVA 0x2423b00
void Construction::ChangeWonderGrantEnvoys(Id delta) {
    grant_envoys = static_cast<Id>(std::int64_t{grant_envoys} + delta);
}

// Linux XP2 RVA 0x2bd7b60
Id Construction::GetWonderGrantEnvoys() const {
    return grant_envoys;
}

// Linux XP2 RVA 0x2bd5110
void Construction::PostWonderConstructionComplete(Id building, bool transfer) {
    const auto* catalog = city.queue.effects.buildings;
    if (transfer || !catalog || static_cast<std::size_t>(building) >= catalog->definitions.size() ||
        !catalog->definitions[building].rules.wonder) return;
    if (GetWonderGrantEnvoys() > 0 && influence)
        influence->ChangeTokensToGive(GetWonderGrantEnvoys(), observe_influence);
}

// Placement and clearing use the initialized map and district bindings.
// Linux XP2 RVA 0x2852980
bool Construction::Start(Id building, Id plot, const BuildingWork& work) {
    auto& queue = city.queue;
    auto& rules = world.builder.yields;
    const auto* p = plot == -1 ? GetBestWonderLocation(building) : rules.map.GetPlot(plot);
    if (!p) return false;
    plot = p->index;
    if (!queue.HasProductionProgress({ProductionKind::building, building}) &&
        queue.GetConstructionPlot(building) == -1) {
        auto& tile = rules.plots.at(plot);
        const auto owner = city.key.owner;
        Permissions flags;
        flags.remove_feature = world.CanCityRemoveFeature(p, city, false);
        flags.harvest = world.CanCityAutoHarvestResource(p, city, false);
        flags.valid_feature = queue.GetValidFeatureForWonder(tile.feature);
        const bool allowed = world.CanHaveWonder(p, building, owner, flags, &city);
        auto no_removal = flags;
        no_removal.remove_feature = false;
        const bool keep_feature = world.CanHaveWonder(p, building, owner, no_removal, &city);
        flags.harvest = false;
        const bool keep_resource = world.CanHaveWonder(p, building, owner, flags, &city);

        // PreCreateBuilding uses the three answers only to decide what to clear.
        OnPreCreateWonder(building, *p);
        if (pre_create) pre_create(building, plot);
        if (!world.SetWonderType(p, building, owner)) return false;
        queue.SetConstructionPlot(building, plot);
        if (work.report) work.report(BuildingEvent::started, building, plot, 0);
        if (!work.visibility_disabled && work.revealed) {
            const auto state = work.revealed(plot);
            if (state && work.report) work.report(BuildingEvent::revealed, building, plot, state);
        }
        if (allowed && !keep_feature) {
            if (work.report) work.report(BuildingEvent::feature_removed, building, plot, 0);
            if (world.harvest) world.harvest->ClearFeature(*p);
            else world.builder.game.plots.at(plot).feature = tile.feature = -1;
        }
        if (allowed && !keep_resource) {
            if (world.harvest) world.harvest->SetResourceType(*p, -1, 0);
            else {
                tile.resource = -1;
                world.builder.tiles.at(plot).resource_count = 0;
            }
            if (tile.improvement != -1 && !world.builder.CanHaveImprovement(*p, tile.improvement, owner, false))
                world.builder.SetImprovementType(p, -1, -1, -1, false);
        }
        if (started) started(building);
    }
    if (reallocate_citizens) reallocate_citizens();
    return true;
}

} // namespace c6::wonders

#if 0 // XP2 scaffold
// GameCore::Rules::Cities::Instance
// XP2 pending 0x2bd7be0
GameCore::Rules::Cities::Instance::~Instance() {
    throw "TODO: reconstruct 0x2bd7be0";
}
// XP2 pending 0x2bd7c10
GameCore::Rules::Cities::Instance::~Instance() {
    throw "TODO: reconstruct 0x2bd7c10";
}
// XP2 pending 0x2bd4110
GameCore::Rules::Cities::Instance::Instance() {
    throw "TODO: reconstruct 0x2bd4110";
}
// XP2 pending 0x2bd40e0
bool GameCore::Rules::Cities::Instance::IsKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2bd40e0";
}
// XP2 pending 0x2bd4100
bool GameCore::Rules::Cities::Instance::IsFinalKindOf(uint uiType) const {
    throw "TODO: reconstruct 0x2bd4100";
}
// XP2 pending 0x2bd7c30
uint GameCore::Rules::Cities::Instance::GetID() const {
    throw "TODO: reconstruct 0x2bd7c30";
}
// XP2 pending 0x2bd41a0
void GameCore::Rules::Cities::Instance::Initialize() {
    throw "TODO: reconstruct 0x2bd41a0";
}
// XP2 pending 0x2bd4320
void GameCore::Rules::Cities::Instance::InitializePostLoad() {
    throw "TODO: reconstruct 0x2bd4320";
}
// XP2 pending 0x2bd4330
void GameCore::Rules::Cities::Instance::Uninitialize() {
    throw "TODO: reconstruct 0x2bd4330";
}
// XP2 pending 0x2bd5f10
GameCore::DirectionTypes GameCore::Rules::Cities::Instance::GetCanalWonderDirection(const GameCore::Map::Plot::Instance * pkPlot) {
    throw "TODO: reconstruct 0x2bd5f10";
}
// XP2 pending 0x2bd68e0
void GameCore::Rules::Cities::Instance::OnPlotSubmergedStateChanged(const GameCore::PlotCoord & kLocation, bool bState) {
    throw "TODO: reconstruct 0x2bd68e0";
}
// XP2 pending 0x2bd4180
void GameCore::Rules::Cities::Instance::Read(Serialization::IStream & stream) {
    throw "TODO: reconstruct 0x2bd4180";
}
// XP2 pending 0x2bd4190
void GameCore::Rules::Cities::Instance::Write(Serialization::OStream & stream) {
    throw "TODO: reconstruct 0x2bd4190";
}
// XP2 pending 0x2bd41b0
void GameCore::Rules::Cities::Instance::SubscribeToSignals() {
    throw "TODO: reconstruct 0x2bd41b0";
}
// XP2 pending 0x2bd4360
void GameCore::Rules::Cities::Instance::UnsubscribeFromSignals() {
    throw "TODO: reconstruct 0x2bd4360";
}
#endif // XP2 scaffold
