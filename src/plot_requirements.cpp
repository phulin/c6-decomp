#include "c6/requirements/game_effects_requirements_plot_wonder_era.hpp"
#include "c6/plot_requirements.hpp"
#include "c6/requirements/game_effects_requirements_plot_near_capital.hpp"
#include "c6/requirements/game_effects_requirements_plot_improvement_tag_matches.hpp"
#include "c6/requirements/game_effects_requirements_plot_any_adjacent_resource.hpp"
#include "c6/requirements/game_effects_requirements_plot_adjacent_terrain_type_matches.hpp"
#include "c6/parks.hpp"
#include "c6/elimination.hpp"
#include "c6/modifier_arguments.hpp"

#include "c6/city_requirements.hpp"
#include "c6/district_placement.hpp"
#include "c6/found_city_effects.hpp"
#include "c6/player_effects.hpp"
#include "c6/plot_views.hpp"
#include "c6/requirement_system.hpp"
#include "c6/stats.hpp"
#include "c6/teleport_operations.hpp"
#include "c6/terrain.hpp"

namespace c6::requirements {

PlotLeaf::~PlotLeaf() {
    if (placed_) placed_();
    if (removed_) removed_();
}

PlotArguments PlotLeaf::Arguments(const Parameters& p) const {
    return data_.arguments ? data_.arguments(p) : PlotArguments{};
}

const plot_yield::Plot& PlotLeaf::Tile(const Plot& plot) const {
    return data_.terrain.world.build.yields.plots.at(plot.index);
}

const plot_yield::Definitions& PlotLeaf::Definitions() const {
    return data_.terrain.world.build.yields.defs;
}

bool PlotLeaf::Shallow(const Plot& plot) const {
    const auto& tile = Tile(plot);
    return tile.IsWater(Definitions()) && data_.terrain.land.shallow_terrains.contains(tile.GetTerrainType());
}

bool PlotLeaf::MutableFeature(Int feature) const {
    const auto& rows = Definitions().features;
    return Hash(feature) >= rows.size() || !rows[feature].natural_wonder;
}

State PlotLeaf::AdjacentState(bool match) const {
    return IsFixedPlot() ? (match ? AlwaysMet : NeverMet) : (match ? Met : NotMet);
}

void PlotLeaf::WatchFeature(Signal<const Plot*, Int>::Callback callback) {
    if (placed_) placed_();
    if (removed_) removed_();
    placed_ = data_.placed.Subscribe(callback);
    removed_ = data_.removed.Subscribe(std::move(callback));
}

// Linux XP2 RVA 0x238e9b0
bool PlotNearCapital::PlotRequirement_OnInitialize(const Parameters& p) {
    modifiers::ArgumentProcessor args(p.definition->GetArguments(), {});
    m_iMinDistance = std::max(0, args.GetNumericValue("MinDistance", 0) >> 8);
    m_iMaxDistance = std::min(999, args.GetNumericValue("MaxDistance", 999 * 256) >> 8);
    events_.Clear();
    if (!data_.player || data_.player(GetSubject()) == -1 || !data_.city_signals) return false;
    events_.handles.push_back(data_.city_signals->capital_changed.Subscribe(
        // Linux XP2 RVA 0x2407030
        [this](const CityView& city) { OnCapitalCityChanged(city.identity.owner); }));
    return true;
}

// Linux XP2 RVA 0x238eb90
State PlotNearCapital::TestPlot(const Plot* plot) {
    if (!plot || !data_.player) return NotMet;
    const auto owner = data_.player(GetSubject());
    const auto& build = data_.terrain.world.build;
    const auto& players = build.game.grants.game.players;
    if (Hash(owner) >= players.size()) return NotMet;
    const auto* capital = elimination::World::GetCapitalCity(players[owner], build.game, owner);
    if (!capital) return NotMet;
    const auto& map = build.yields.map;
    const auto* origin = capital->GetPlot(map);
    if (!origin) return NotMet;
    const auto distance = map.GetPlotDistance(origin->index, plot->index);
    return distance >= m_iMinDistance && distance <= m_iMaxDistance ? Met : NotMet;
}

// Linux XP2 RVA 0x238ec40
void PlotNearCapital::OnCapitalCityChanged(Int owner) {
    if (data_.player && data_.player(GetSubject()) == owner) Invalidate();
}

// Linux XP2 RVA 0x23c4c50
bool PlotAdjacentTerrainTypeMatches::AdjacentPlotRequirement_OnInitialize(const Parameters& p) {
    m_eTerrainType = Arguments(p).terrain;
    events_.Clear();
    events_.handles.push_back(data_.annexed.Subscribe([weak = weak_from_this()](const Plot* plot) {
        if (auto ptr = weak.lock()) static_cast<PlotAdjacentTerrainTypeMatches&>(*ptr).OnPlotChanged(plot);
    }));
    return true;
}

// Linux XP2 RVA 0x23c4f10
State PlotAdjacentTerrainTypeMatches::TestAdjacentPlot(const Plot*, const Plot* neighbor) {
    return Tile(*neighbor).GetTerrainType() == m_eTerrainType ? Met : NotMet;
}

// Linux XP2 RVA 0x23c4f30
void PlotAdjacentTerrainTypeMatches::OnPlotChanged(const Plot* plot) {
    if (data_.SubjectAt(GetSubject(), plot)) SetState(true);
}

// Linux XP2 RVA 0x23c5690
bool PlotAnyAdjacentResource::AdjacentPlotRequirement_OnInitialize(const Parameters&) {
    events_.Clear();
    auto weak = weak_from_this();
    events_.handles.push_back(data_.annexed.Subscribe([weak](const Plot* plot) {
        if (auto ptr = weak.lock()) static_cast<PlotAnyAdjacentResource&>(*ptr).OnResourceChanged(plot);
    }));
    auto changed = [weak](const Plot* plot) {
        if (auto ptr = weak.lock()) static_cast<PlotAnyAdjacentResource&>(*ptr).OnResourceChangedConst(plot);
    };
    events_.handles.push_back(data_.harvested.Subscribe(changed));
    events_.handles.push_back(data_.owner_visibility.Subscribe(changed));
    return true;
}

// Linux XP2 RVA 0x23c5b80
State PlotAnyAdjacentResource::TestAdjacentPlot(const Plot* center, const Plot* neighbor) {
    if (!neighbor || GrowthPlots::GetResourceType(Tile(*neighbor)) == -1) return NotMet;
    const auto id = Tile(*neighbor).GetOwner();
    if (id == -1) return NotMet;
    const auto& rules = data_.terrain.world.build.yields;
    const auto* owner = rules.players.GetValidPlayer(id);
    // XP2 asks the neighbor's owner about the center tile's resource.
    return owner && rules.IsResourceVisible(*owner, GrowthPlots::GetResourceType(Tile(*center))) ? Met : NotMet;
}

// Linux XP2 RVA 0x23c5bf0
void PlotAnyAdjacentResource::OnResourceChanged(const Plot* plot) {
    if (data_.SubjectAt(GetSubject(), plot)) SetState(true);
}

// Linux XP2 RVA 0x23c5c40
void PlotAnyAdjacentResource::OnResourceChangedConst(const Plot* plot) {
    if (data_.SubjectAt(GetSubject(), plot)) SetState(true);
}

// Linux XP2 RVA 0x238da00
bool PlotImprovementTagMatches::PlotRequirement_OnInitialize(const Parameters& p) {
    m_Tag = Arguments(p).tag;
    events_.Clear();
    events_.handles.push_back(data_.constructed.Subscribe(
        [this](const Plot* plot, Int) { OnImprovementConstructedOrDestroyed(plot); }));
    events_.handles.push_back(data_.destroyed.Subscribe(
        [this](const Plot* plot, Int, Int) { OnImprovementConstructedOrDestroyed(plot); }));
    return true;
}

// Linux XP2 RVA 0x238dce0
State PlotImprovementTagMatches::TestPlot(const Plot* plot) {
    const auto& tile = Tile(*plot);
    const auto type = Hash(tile.GetImprovementType());
    const auto& rows = Definitions().improvements;
    if (type >= rows.size() || tile.IsImprovementPillaged()) return NotMet;
    return data_.tags && data_.tags->HasTag(rows[type].hash, m_Tag) ? Met : NotMet;
}

// Linux XP2 RVA 0x238dd60
void PlotImprovementTagMatches::OnImprovementConstructedOrDestroyed(const Plot* plot) {
    const auto* current = data_.subject.plot(GetSubject());
    if (current && current->index == plot->index) SetState(true);
}

// Linux XP2 RVA 0x2373b90
bool AdjacentPlotRequirement::AdjacentPlotRequirement_OnInitialize(const Parameters&) { return true; }

// Linux XP2 RVA 0x2373ba0
bool AdjacentPlotRequirement::PlotRequirement_OnInitialize(const Parameters& parameters) {
    const auto args = Arguments(parameters);
    minimum_ = static_cast<std::uint8_t>(player_effects::AsInt(args.min_range_q8));
    maximum_ = static_cast<std::uint8_t>(player_effects::AsInt(args.max_range_q8));
    return AdjacentPlotRequirement_OnInitialize(parameters);
}

// Linux XP2 RVA 0x2373ca0
State AdjacentPlotRequirement::TestPlot(const Plot* center) {
    if (!center) return NotMet;
    const auto& map = data_.terrain.world.build.yields.map;
    bool any = false;
    if (IsFixedPlot()) {
        bool all_always = true, all_never = true;
        map.IterateNeighbors(center, maximum_,
            // Linux XP2 RVA 0x23fd010
            [&](const Plot* plot) {
                if (!all_always && !all_never && any) return;
                if (map.GetPlotDistance(center->index, plot->index) < minimum_) return;
                switch (TestAdjacentPlot(center, plot)) {
                case Met: all_never = all_always = false; any = true; break;
                case NotMet: all_never = all_always = false; break;
                case AlwaysMet: all_never = false; any = true; break;
                case NeverMet: all_always = false; break;
                default: break;
                }
            });
        if (all_never) return NeverMet;
        if (all_always) return AlwaysMet;
    } else {
        map.IterateNeighbors(center, maximum_,
            // Linux XP2 RVA 0x23fd1b0
            [&](const Plot* plot) {
                if (any || map.GetPlotDistance(center->index, plot->index) < minimum_) return;
                const auto result = TestAdjacentPlot(center, plot);
                any = result == Met || result == AlwaysMet;
            });
    }
    return any ? Met : NotMet;
}

// Linux XP2 RVA 0x238a270
std::string_view PlotAdjacentFeatureTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_FEATURE_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238a290
bool PlotAdjacentFeatureTypeMatches::AdjacentPlotRequirement_OnInitialize(const Parameters& p) {
    feature_ = Arguments(p).feature;
    mutable_ = MutableFeature(feature_);
    WatchFeature(
        // Linux XP2 RVA 0x2405780
        [this](const Plot*, Int feature) { OnFeaturePlacedOrRemoved(feature); });
    return true;
}

// Linux XP2 RVA 0x238a510
void PlotAdjacentFeatureTypeMatches::OnFeaturePlacedOrRemoved(Int feature) {
    if (feature == feature_) SetState(true);
}

// Linux XP2 RVA 0x238a4e0
State PlotAdjacentFeatureTypeMatches::TestAdjacentPlot(const Plot*, const Plot* plot) {
    if (plot && teleport_operations::GetFeatureType(Tile(*plot)) == feature_) return Met;
    return mutable_ ? NotMet : NeverMet;
}

// Linux XP2 RVA 0x238bc50
std::string_view PlotAdjacentToCoast::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_COAST"; }

// Linux XP2 RVA 0x238bc70
State PlotAdjacentToCoast::TestAdjacentPlot(const Plot*, const Plot* plot) {
    return AdjacentState(plot && Shallow(*plot));
}

// Linux XP2 RVA 0x238bcb0
std::string_view PlotAdjacentToLake::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_LAKE"; }

// Linux XP2 RVA 0x238bcd0
State PlotAdjacentToLake::TestAdjacentPlot(const Plot*, const Plot* plot) {
    return AdjacentState(plot && data_.terrain.land.IsLake(*plot));
}

// Linux XP2 RVA 0x238bd10
std::string_view PlotAdjacentToMountain::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_MOUNTAIN"; }

// Linux XP2 RVA 0x238bd30
State PlotAdjacentToMountain::TestAdjacentPlot(const Plot*, const Plot* plot) {
    return AdjacentState(plot && stats::IsMountain(Tile(*plot)));
}

// Linux XP2 RVA 0x238bd70
std::string_view PlotAdjacentToNaturalWonder::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_NATURAL_WONDER"; }

// Linux XP2 RVA 0x238bd90
State PlotAdjacentToNaturalWonder::TestAdjacentPlot(const Plot*, const Plot* plot) {
    return AdjacentState(plot && Tile(*plot).IsNaturalWonder(Definitions()));
}

// Linux XP2 RVA 0x238c2f0
std::string_view PlotAdjacentToRiver::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_RIVER"; }

// Linux XP2 RVA 0x238c310
State PlotAdjacentToRiver::TestPlot(const Plot* plot) {
    return AdjacentState(plot && plot_views::Instance{data_.terrain, *plot}.IsRiver());
}

// Linux XP2 RVA 0x238cc50
std::string_view PlotFeatureTagMatches::GetTypeName() { return "REQUIREMENT_PLOT_FEATURE_TAG_MATCHES"; }

// Linux XP2 RVA 0x238cc70
bool PlotFeatureTagMatches::PlotRequirement_OnInitialize(const Parameters& p) {
    tag_ = Arguments(p).tag;
    WatchFeature(
        // Linux XP2 RVA 0x24062c0
        [this](const Plot*, Int) { OnFeaturePlacedOrRemoved(); });
    return true;
}

// Linux XP2 RVA 0x238cf80
void PlotFeatureTagMatches::OnFeaturePlacedOrRemoved() {
    Invalidate();
}

// Linux XP2 RVA 0x238cf20
State PlotFeatureTagMatches::TestPlot(const Plot* plot) {
    if (!plot) return NotMet;
    const auto feature = Hash(teleport_operations::GetFeatureType(Tile(*plot)));
    const auto& rows = Definitions().features;
    if (feature >= rows.size() || !data_.tags) return NotMet;
    return data_.tags->HasTag(rows[feature].hash, tag_) ? Met : NotMet;
}

// Linux XP2 RVA 0x238cf90
std::string_view PlotFeatureTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_FEATURE_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238cfe0
bool PlotFeatureTypeMatches::PlotRequirement_OnInitialize(const Parameters& p) {
    feature_ = Arguments(p).feature;
    mutable_ = MutableFeature(feature_);
    WatchFeature(
        // Linux XP2 RVA 0x24063a0
        [this](const Plot*, Int feature) { OnFeaturePlacedOrRemoved(feature); });
    return true;
}

// Linux XP2 RVA 0x238d260
void PlotFeatureTypeMatches::OnFeaturePlacedOrRemoved(Int feature) {
    if (feature == feature_) Invalidate();
}

// Linux XP2 RVA 0x238d230
State PlotFeatureTypeMatches::TestPlot(const Plot* plot) {
    if (plot && teleport_operations::GetFeatureType(Tile(*plot)) == feature_) return Met;
    return mutable_ ? NotMet : NeverMet;
}

// Linux XP2 RVA 0x238e6b0
std::string_view PlotIsCoast::GetTypeName() { return "REQUIREMENT_PLOT_IS_COAST"; }

// Linux XP2 RVA 0x238e6d0
State PlotIsCoast::TestPlot(const Plot* plot) {
    return plot && Shallow(*plot) ? Met : NotMet;
}

// Linux XP2 RVA 0x238e6f0
std::string_view PlotIsCoastalLand::GetTypeName() { return "REQUIREMENT_PLOT_IS_COASTAL_LAND"; }

// Linux XP2 RVA 0x238e710
State PlotIsCoastalLand::TestPlot(const Plot* plot) {
    return plot && data_.terrain.world.build.game.IsCoastalLand(*plot, -1) ? Met : NotMet;
}

// Linux XP2 RVA 0x238e730
std::string_view PlotIsFreshWater::GetTypeName() { return "REQUIREMENT_PLOT_IS_FRESH_WATER"; }

// Linux XP2 RVA 0x238e750
State PlotIsFreshWater::TestPlot(const Plot* plot) {
    return plot && plot_views::Instance{data_.terrain, *plot}.IsFreshWater() ? AlwaysMet : NeverMet;
}

// Linux XP2 RVA 0x238e770
std::string_view PlotIsHills::GetTypeName() { return "REQUIREMENT_PLOT_IS_HILLS"; }

// Linux XP2 RVA 0x238e790
State PlotIsHills::TestPlot(const Plot* plot) {
    return plot && Tile(*plot).IsHills(Definitions()) ? Met : NotMet;
}

// Linux XP2 RVA 0x238e7b0
std::string_view PlotIsLake::GetTypeName() { return "REQUIREMENT_PLOT_IS_LAKE"; }

// Linux XP2 RVA 0x238e7d0
State PlotIsLake::TestPlot(const Plot* plot) {
    return plot && data_.terrain.land.IsLake(*plot) ? Met : NotMet;
}

// Linux XP2 RVA 0x238e7f0
std::string_view PlotIsOwnerCapitalContinent::GetTypeName() { return "REQUIREMENT_PLOT_IS_OWNER_CAPITAL_CONTINENT"; }

// Linux XP2 RVA 0x238e810
State PlotIsOwnerCapitalContinent::TestPlot(const Plot* plot) {
    if (!plot || Tile(*plot).GetOwner() == -1) return NotMet;
    const auto& player = data_.terrain.world.build.game.players.at(Tile(*plot).GetOwner());
    const bool has_capital = std::ranges::any_of(player.cities, [](const auto& entry) {
        return entry.second.identity.capital;
    });
    return has_capital && Tile(*plot).GetContinentType() != player.home_continent ? NotMet : Met;
}

// Linux XP2 RVA 0x238fe10
std::string_view PlotTerrainClassMatches::GetTypeName() { return "REQUIREMENT_PLOT_TERRAIN_CLASS_MATCHES"; }

// Linux XP2 RVA 0x238fe90
bool PlotTerrainClassMatches::PlotRequirement_OnInitialize(const Parameters& p) {
    hash_ = Arguments(p).terrain_class;
    return true;
}

// Linux XP2 RVA 0x238ff00
State PlotTerrainClassMatches::TestPlot(const Plot* plot) {
    if (!plot || !hash_) return NeverMet;
    const auto type = Hash(Tile(*plot).GetTerrainType());
    const auto& rows = Definitions().terrains;
    if (type >= rows.size()) return NeverMet;
    for (auto index : rows[type].classes) {
        if (Hash(index) < data_.terrain_classes.size() && data_.terrain_classes[index] == hash_)
            return AlwaysMet;
    }
    return NeverMet;
}

// Linux XP2 RVA 0x238ffb0
std::string_view PlotTerrainTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_TERRAIN_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238ffd0
bool PlotTerrainTypeMatches::PlotRequirement_OnInitialize(const Parameters& p) {
    terrain_ = Arguments(p).terrain;
    return true;
}

// Linux XP2 RVA 0x2390040
State PlotTerrainTypeMatches::TestPlot(const Plot* plot) {
    return plot && Tile(*plot).GetTerrainType() == terrain_ ? AlwaysMet : NeverMet;
}

// Linux XP2 RVA 0x23c70f0
std::string_view PlotHasAnyFeature::GetTypeName() { return "REQUIREMENT_PLOT_HAS_ANY_FEATURE"; }

// Linux XP2 RVA 0x23c7110
bool PlotHasAnyFeature::PlotRequirement_OnInitialize(const Parameters&) {
    if (placed_) placed_();
    if (removed_) removed_();
    const auto weak = weak_from_this();
    placed_ = data_.placed.Subscribe(
        // Linux XP2 RVA 0x2418310
        [weak](const Plot* plot, Int feature) {
            if (auto ptr = weak.lock()) static_cast<PlotHasAnyFeature&>(*ptr).OnFeatureChanged(plot, feature);
        });
    removed_ = data_.removed.Subscribe(
        // Linux XP2 RVA 0x24184b0
        [weak](const Plot* plot, Int feature) {
            if (auto ptr = weak.lock()) static_cast<PlotHasAnyFeature&>(*ptr).OnFeatureChanged(plot, feature);
        });
    return true;
}

// Linux XP2 RVA 0x23c74e0
void PlotHasAnyFeature::OnFeatureChanged(const Plot* plot, Int) {
    if (!plot) return;
    if (queries_.plot_index) {
        if (queries_.plot_index(GetSubject()) != plot->index) return;
    } else {
        const auto* current = queries_.plot(GetSubject());
        if (!current || current->index != plot->index) return;
    }
    SetState(true);
}

// Linux XP2 RVA 0x23c74b0
State PlotHasAnyFeature::TestPlot(const Plot* plot) {
    return plot && teleport_operations::GetFeatureType(Tile(*plot)) != -1 ? Met : NotMet;
}

// Linux XP2 RVA 0x23c7b50
std::string_view PlotIsImpassable::GetTypeName() { return "REQUIREMENT_PLOT_IS_IMPASSABLE"; }

// Linux XP2 RVA 0x23c7b70
State PlotIsImpassable::TestPlot(const Plot* plot) {
    return plot && teleport_operations::IsImpassable(Tile(*plot)) ? AlwaysMet : NeverMet;
}

// Linux XP2 RVA 0x23c7ba0
std::string_view PlotIsMountain::GetTypeName() { return "REQUIREMENT_PLOT_IS_MOUNTAIN"; }

// Linux XP2 RVA 0x23c7bc0
State PlotIsMountain::TestPlot(const Plot* plot) {
    return plot && stats::IsMountain(Tile(*plot)) ? AlwaysMet : NeverMet;
}

bool PlotConditions::SubjectAt(const Object& object, const Plot* p) const {
    if (!p || (has_plot && !has_plot(object))) return false;
    if (subject.plot_index) return subject.plot_index(object) == p->index;
    const auto* current = subject.plot(object);
    return current && current->index == p->index;
}

PlotSubscriptions::~PlotSubscriptions() { Clear(); }

void PlotSubscriptions::Clear() {
    for (auto& unsub : handles) unsub();
    handles.clear();
}

void PlotSubscriptions::Improvements(PlotConditions& data,
    Signal<const Map::Plot*, std::int32_t>::Callback constructed,
    Signal<const Map::Plot*, std::int32_t, std::int32_t>::Callback destroyed,
    Signal<const Map::Plot*, std::int32_t>::Callback pillaged,
    Signal<const Map::Plot*, std::int32_t>::Callback repaired) {
    handles.push_back(data.constructed.Subscribe(std::move(constructed)));
    handles.push_back(data.destroyed.Subscribe(std::move(destroyed)));
    handles.push_back(data.pillaged.Subscribe(pillaged));
    handles.push_back(data.repaired.Subscribe(repaired ? std::move(repaired) : std::move(pillaged)));
}

const plot_yield::Resource* PlotLeaf::ResourceAt(const Plot* plot) const {
    if (!plot) return nullptr;
    const auto resource = Hash(GrowthPlots::GetResourceType(Tile(*plot)));
    const auto& rows = Definitions().resources;
    return resource < rows.size() ? &rows[resource] : nullptr;
}

void PlotLeaf::RefreshPlot(const Plot* plot) {
    if (data_.SubjectAt(GetSubject(), plot)) SetState(true);
}

void PlotLeaf::RefreshPlayer(Int player) {
    if (player != -1 && data_.player && data_.player(GetContext()) == player) SetState(true);
}

// Linux XP2 RVA 0x238b590
std::string_view PlotAdjacentImprovementTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_IMPROVEMENT_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238b5b0
bool PlotAdjacentImprovementTypeMatches::AdjacentPlotRequirement_OnInitialize(const Parameters& p) {
    improvement_ = Arguments(p).improvement;
    events_.Clear();
    // The destruction callback passes the player argument in edx to the type filter.
    events_.Improvements(data_,
        // Linux XP2 RVA 0x2405a20
        [this](const Plot*, Int type) { OnImprovementConstructedOrDestroyed(type); },
        // Linux XP2 RVA 0x2405b40
        [this](const Plot*, Int player, Int) { OnImprovementConstructedOrDestroyed(player); },
        // Linux XP2 RVA 0x2405c60
        [this](const Plot*, Int type) { OnImprovementConstructedOrDestroyed(type); });
    return true;
}

// Linux XP2 RVA 0x238b920
State PlotAdjacentImprovementTypeMatches::TestAdjacentPlot(const Plot*, const Plot* plot) {
    return plot && Tile(*plot).GetImprovementType() == improvement_ &&
           !Tile(*plot).IsImprovementPillaged() ? Met : NotMet;
}

// Linux XP2 RVA 0x238b960
void PlotAdjacentImprovementTypeMatches::OnImprovementConstructedOrDestroyed(Int type) {
    if (type == improvement_) SetState(true);
}

// Linux XP2 RVA 0x238b980
std::string_view PlotAdjacentResourceClassTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_RESOURCE_CLASS_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238b9a0
bool PlotAdjacentResourceClassTypeMatches::AdjacentPlotRequirement_OnInitialize(const Parameters& p) {
    class_ = Arguments(p).resource_class;
    events_.Clear();
    events_.handles.push_back(data_.harvested.Subscribe(
        // Linux XP2 RVA 0x2405d80
        [this](const Plot*) { OnResourceHarvested(); }));
    return true;
}

// Linux XP2 RVA 0x238bbd0
State PlotAdjacentResourceClassTypeMatches::TestAdjacentPlot(const Plot*, const Plot* plot) {
    const auto* row = ResourceAt(plot);
    return row && row->class_name == class_ ? Met : NotMet;
}

// Linux XP2 RVA 0x238bc40
void PlotAdjacentResourceClassTypeMatches::OnResourceHarvested() {
    Invalidate();
}

// Linux XP2 RVA 0x238d270
std::string_view PlotHasAnyImprovement::GetTypeName() { return "REQUIREMENT_PLOT_HAS_ANY_IMPROVEMENT"; }

// Linux XP2 RVA 0x238d290
bool PlotHasAnyImprovement::PlotRequirement_OnInitialize(const Parameters&) {
    events_.Clear();
    events_.Improvements(data_,
        // Linux XP2 RVA 0x2406480
        [this](const Plot* p, Int) { OnImprovementConstructedOrDestroyed(p); },
        // Linux XP2 RVA 0x2406560
        [this](const Plot* p, Int, Int) { OnImprovementConstructedOrDestroyed(p); },
        // Linux XP2 RVA 0x2406640
        [this](const Plot* p, Int) { OnImprovementConstructedOrDestroyed(p); },
        // Linux XP2 RVA 0x2406720
        [this](const Plot* p, Int) { OnImprovementConstructedOrDestroyed(p); });
    return true;
}

// Linux XP2 RVA 0x238d5d0
State PlotHasAnyImprovement::TestPlot(const Plot* plot) {
    return plot && Tile(*plot).GetImprovementType() != -1 ? Met : NotMet;
}

// Linux XP2 RVA 0x238d600
void PlotHasAnyImprovement::OnImprovementConstructedOrDestroyed(const Plot* plot) {
    RefreshPlot(plot);
}

// Linux XP2 RVA 0x238ddc0
std::string_view PlotImprovementTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_IMPROVEMENT_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238dde0
bool PlotImprovementTypeMatches::OnInitialize(const Parameters& p) {
    if (!data_.subject.plot || (data_.has_plot && !data_.has_plot(GetSubject()))) return false;
    improvement_ = data_.arguments ? data_.arguments(p).improvement : -1;
    fixed_ = !data_.fixed_location || data_.fixed_location(GetSubject());
    player_ = data_.player ? data_.player(GetSubject()) : -1;
    events_.Clear();
    events_.Improvements(data_,
        // Linux XP2 RVA 0x2406bd0
        [this](const Plot* p, Int) { OnImprovementConstructedOrDestroyed(p); },
        // Linux XP2 RVA 0x2406cb0
        [this](const Plot* p, Int, Int) { OnImprovementConstructedOrDestroyed(p); },
        // Linux XP2 RVA 0x2406d90
        [this](const Plot* p, Int) { OnImprovementConstructedOrDestroyed(p); });
    if (data_.subject.unit_moves) {
        if (auto* moves = data_.subject.unit_moves(GetSubject()))
            events_.handles.push_back(moves->Subscribe(
                // Linux XP2 RVA 0x2406e70
                [this] { Invalidate(); }));
    }
    return true;
}

// Linux XP2 RVA 0x238e2d0
State PlotImprovementTypeMatches::Test() {
    if (!data_.subject.plot || (data_.has_plot && !data_.has_plot(GetSubject()))) return NeverMet;
    const auto* plot = data_.subject.plot(GetSubject());
    if (!plot) return NotMet;
    if (data_.plot_yields) {
        const auto* yields = data_.plot_yields(GetSubject());
        const auto type = yields ? yields->GetImprovementOverride() : -1;
        if (type != -1 && type == improvement_) return Met;
    }
    const auto& builder = data_.terrain.world.build;
    const auto& tile = builder.yields.plots.at(plot->index);
    if (tile.GetImprovementType() == improvement_ && !tile.IsImprovementPillaged()) return Met;
    return builder.CanEverHave(improvement_, player_) ? NotMet : NeverMet;
}

// Linux XP2 RVA 0x238e3b0
void PlotImprovementTypeMatches::OnImprovementConstructedOrDestroyed(const Plot* plot) {
    if (data_.SubjectAt(GetSubject(), plot)) SetState(true);
}

// Linux XP2 RVA 0x238f240
std::string_view PlotResourceClassTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_RESOURCE_CLASS_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238f260
bool PlotResourceClassTypeMatches::PlotRequirement_OnInitialize(const Parameters& p) {
    class_ = Arguments(p).resource_class;
    events_.Clear();
    auto weak = weak_from_this();
    events_.handles.push_back(data_.harvested.Subscribe(
        // Linux XP2 RVA 0x2407480
        [weak](const Plot* plot) {
            if (auto ptr = weak.lock()) static_cast<PlotResourceClassTypeMatches&>(*ptr).OnResourceChangedConst(plot);
        }));
    return true;
}

// Linux XP2 RVA 0x238f5b0
State PlotResourceClassTypeMatches::TestPlot(const Plot* plot) {
    const auto* row = ResourceAt(plot);
    return row && row->class_name == class_ ? Met : NotMet;
}

// Linux XP2 RVA 0x238f630
void PlotResourceClassTypeMatches::OnResourceChangedConst(const Plot* plot) {
    RefreshPlot(plot);
}

// Linux XP2 RVA 0x238f680
std::string_view PlotResourceTagMatches::GetTypeName() { return "REQUIREMENT_PLOT_RESOURCE_TAG_MATCHES"; }

// Linux XP2 RVA 0x238f6a0
bool PlotResourceTagMatches::PlotRequirement_OnInitialize(const Parameters& p) {
    tag_ = Arguments(p).tag;
    return true;
}

// Linux XP2 RVA 0x238f7a0
State PlotResourceTagMatches::TestPlot(const Plot* plot) {
    const auto* row = ResourceAt(plot);
    return row && data_.tags && data_.tags->HasTag(row->hash, tag_) ? Met : NotMet;
}

// Linux XP2 RVA 0x238f800
std::string_view PlotResourceTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_RESOURCE_TYPE_MATCHES"; }

// Linux XP2 RVA 0x238f8b0
bool PlotResourceTypeMatches::PlotRequirement_OnInitialize(const Parameters& p) {
    resources_ = Arguments(p).resources;
    events_.Clear();
    auto weak = weak_from_this();
    events_.handles.push_back(data_.harvested.Subscribe(
        // Linux XP2 RVA 0x2407620
        [weak](const Plot* plot) {
            if (auto ptr = weak.lock()) static_cast<PlotResourceTypeMatches&>(*ptr).OnResourceChangedConst(plot);
        }));
    return true;
}

// Linux XP2 RVA 0x238fb30
State PlotResourceTypeMatches::TestPlot(const Plot* plot) {
    for (const auto type : resources_)
        if (plot && type == GrowthPlots::GetResourceType(Tile(*plot))) return Met;
    return NeverMet;
}

// Linux XP2 RVA 0x238fba0
void PlotResourceTypeMatches::OnResourceChangedConst(const Plot* plot) {
    RefreshPlot(plot);
}

// Linux XP2 RVA 0x238fc70
std::string_view PlotResourceVisible::GetTypeName() { return "REQUIREMENT_PLOT_RESOURCE_VISIBLE"; }

// Linux XP2 RVA 0x238fc90
bool PlotResourceVisible::PlotRequirement_OnInitialize(const Parameters&) {
    events_.Clear();
    events_.handles.push_back(data_.tile_visibility.Subscribe(
        // Linux XP2 RVA 0x2407740
        [this](Int player) { OnTileResourceVisiblityChanged(player); }));
    return true;
}

// Linux XP2 RVA 0x238fd40
State PlotResourceVisible::TestPlot(const Plot* plot) {
    const auto player = data_.player ? data_.player(GetContext()) : -1;
    if (!plot || player == -1) return NotMet;
    return data_.terrain.world.build.yields.ReadRevealedResource(player, plot->index) != -1 ? Met : NotMet;
}

// Linux XP2 RVA 0x238fdb0
void PlotResourceVisible::OnTileResourceVisiblityChanged(Int player) {
    RefreshPlayer(player);
}

// Linux XP2 RVA 0x23c7530
std::string_view PlotHasAnyResource::GetTypeName() { return "REQUIREMENT_PLOT_HAS_ANY_RESOURCE"; }

// Linux XP2 RVA 0x23c7550
bool PlotHasAnyResource::PlotRequirement_OnInitialize(const Parameters&) {
    events_.Clear();
    auto weak = weak_from_this();
    events_.handles.push_back(data_.annexed.Subscribe(
        // Linux XP2 RVA 0x2418670
        [weak](const Plot* plot) {
            if (auto ptr = weak.lock()) static_cast<PlotHasAnyResource&>(*ptr).OnResourceChanged(plot);
        }));
    events_.handles.push_back(data_.harvested.Subscribe(
        // Linux XP2 RVA 0x2418810
        [weak](const Plot* plot) {
            if (auto ptr = weak.lock()) static_cast<PlotHasAnyResource&>(*ptr).OnResourceChangedConst(plot);
        }));
    events_.handles.push_back(data_.owner_visibility.Subscribe(
        // Linux XP2 RVA 0x24189b0
        [weak](const Plot* plot) {
            if (auto ptr = weak.lock()) static_cast<PlotHasAnyResource&>(*ptr).OnResourceChangedConst(plot);
        }));
    return true;
}

// Linux XP2 RVA 0x23c7a40
State PlotHasAnyResource::TestPlot(const Plot* plot) {
    if (!plot) return NotMet;
    const auto& tile = Tile(*plot);
    const auto type = GrowthPlots::GetResourceType(tile);
    if (type == -1) return NotMet;
    if (tile.GetOwner() == -1) return Met;
    const auto& rules = data_.terrain.world.build.yields;
    const auto* owner = rules.players.GetValidPlayer(tile.GetOwner());
    return owner && rules.IsResourceVisible(*owner, type) ? Met : NotMet;
}

// Linux XP2 RVA 0x23c7ab0
void PlotHasAnyResource::OnResourceChanged(const Plot* plot) {
    RefreshPlot(plot);
}

// Linux XP2 RVA 0x23c7b00
void PlotHasAnyResource::OnResourceChangedConst(const Plot* plot) {
    RefreshPlot(plot);
}

// Linux XP2 RVA 0x2641520
std::string_view PlotImprovedResourceClassTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_IMPROVED_RESOURCE_CLASS_TYPE_MATCHES"; }

// Linux XP2 RVA 0x2641540
bool PlotImprovedResourceClassTypeMatches::PlotRequirement_OnInitialize(const Parameters& p) {
    class_ = Arguments(p).resource_class;
    events_.Clear();
    auto weak = weak_from_this();
    events_.handles.push_back(data_.harvested.Subscribe(
        // Linux XP2 RVA 0x2641fa0
        [weak](const Plot* plot) {
            if (auto ptr = weak.lock()) static_cast<PlotImprovedResourceClassTypeMatches&>(*ptr).OnResourceChangedConst(plot);
        }));
    events_.handles.push_back(data_.tile_visibility.Subscribe(
        // Linux XP2 RVA 0x26420c0
        [this](Int player) { OnTileResourceVisiblityChanged(player); }));
    events_.Improvements(data_,
        // Linux XP2 RVA 0x26421a0
        [this](const Plot* p, Int) { OnImprovementConstructedOrDestroyed(p); },
        // Linux XP2 RVA 0x2642280
        [this](const Plot* p, Int, Int) { OnImprovementConstructedOrDestroyed(p); },
        // Linux XP2 RVA 0x2642360
        [this](const Plot* p, Int) { OnImprovementConstructedOrDestroyed(p); });
    return true;
}

// Linux XP2 RVA 0x2641be0
State PlotImprovedResourceClassTypeMatches::TestPlot(const Plot* plot) {
    if (!plot) return NotMet;
    const auto& tile = Tile(*plot);
    if (tile.GetOwner() == -1) return NotMet;
    const auto& builder = data_.terrain.world.build;
    const auto visible = Hash(builder.yields.GetVisibleResource(tile.GetOwner(), GrowthPlots::GetResourceType(tile)));
    const auto& rows = Definitions().resources;
    if (visible >= rows.size() || rows[visible].class_name != class_) return NotMet;
    const auto improvement = Hash(tile.GetImprovementType());
    if (improvement >= builder.definitions.size() || tile.IsImprovementPillaged()) return NotMet;
    State result = NotMet;
    for (const auto& ref : builder.definitions[improvement].resources)
        if (Hash(ref.type) < rows.size() && rows[ref.type].hash == rows[visible].hash) result = Met;
    return result;
}

// Linux XP2 RVA 0x2641d50
void PlotImprovedResourceClassTypeMatches::OnResourceChangedConst(const Plot* plot) {
    RefreshPlot(plot);
}

// Linux XP2 RVA 0x2641da0
void PlotImprovedResourceClassTypeMatches::OnImprovementConstructedOrDestroyed(const Plot* plot) {
    RefreshPlot(plot);
}

// Linux XP2 RVA 0x2641df0
void PlotImprovedResourceClassTypeMatches::OnTileResourceVisiblityChanged(Int player) {
    RefreshPlayer(player);
}

const DistrictWork* PlotLeaf::DistrictAt(const Plot* plot) const {
    const auto* state = plot ? Tile(*plot).district : nullptr;
    return state ? state->instance : nullptr;
}

const DistrictRules& PlotLeaf::Districts() const {
    static const DistrictRules defaults{};
    return data_.district_rules ? *data_.district_rules : defaults;
}

void PlotLeaf::WatchDistricts(bool functioning, Signal<const DistrictWork&>::Callback constructed,
                              Signal<const DistrictWork&>::Callback changed) {
    events_.Clear();
    events_.handles.push_back(data_.district_constructed.Subscribe(std::move(constructed)));
    events_.handles.push_back(data_.district_destroyed.Subscribe(changed));
    if (functioning) {
        events_.handles.push_back(data_.district_pillaged.Subscribe(changed));
        events_.handles.push_back(data_.district_repaired.Subscribe(std::move(changed)));
    }
}

void PlotLeaf::RefreshDistrict(const DistrictWork& district) {
    if (data_.has_plot && !data_.has_plot(GetSubject())) return;
    const auto location = district.GetLocation(data_.terrain.world.build.yields.map);
    if (data_.location) {
        if (data_.location(GetSubject()) == location) Invalidate();
    } else if (const auto* subject = queries_.plot(GetSubject()); subject && subject->location == location) {
        Invalidate();
    }
}

void PlotLeaf::RefreshWonder(Int owner, Int building) {
    if (data_.terrain.land.definitions.contains(building) && data_.city_owner &&
        owner != -1 && data_.city_owner(GetSubject()) == owner) Invalidate();
}

// Linux XP2 RVA 0x2389e60
std::string_view PlotAdjacentBuildingTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_BUILDING_TYPE_MATCHES"; }

// Linux XP2 RVA 0x2389ec0
bool PlotAdjacentBuildingTypeMatches::AdjacentPlotRequirement_OnInitialize(const Parameters& p) {
    building_ = Arguments(p).building;
    if (building_ == -1) return false;
    events_.Clear();
    // Linux XP2 RVA 0x24055c0
    const auto change = [this](Int, Int building) { OnBuildingChanged(building); };
    events_.handles.push_back(data_.building_constructed.Subscribe(change));
    events_.handles.push_back(data_.building_destroyed.Subscribe(change));
    events_.handles.push_back(data_.building_pillage.Subscribe(
        // Linux XP2 RVA 0x24056a0
        [this](Int, Int building) { OnBuildingChanged(building); }));
    return true;
}

// Linux XP2 RVA 0x238a1a0
State PlotAdjacentBuildingTypeMatches::TestAdjacentPlot(const Plot*, const Plot* plot) {
    if (!plot) return NotMet;
    const auto& tile = Tile(*plot);
    const auto* city = data_.terrain.world.Find(tile.owner, tile.city_id);
    if (!city) return NotMet;
    const bool pillaged = city->buildings.IsPillaged(building_);
    const auto location = city->buildings.GetBuildingLocation(building_);
    return !pillaged && location == plot->index ? Met : NotMet;
}

// Linux XP2 RVA 0x238a250
void PlotAdjacentBuildingTypeMatches::OnBuildingChanged(Int building) {
    if (building == building_) SetState(true);
}

// Linux XP2 RVA 0x238c350
std::string_view PlotAdjacentToWonder::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_TO_WONDER"; }

// Linux XP2 RVA 0x238c370
bool PlotAdjacentToWonder::AdjacentPlotRequirement_OnInitialize(const Parameters&) {
    events_.Clear();
    events_.handles.push_back(data_.building_constructed.Subscribe(
        // Linux XP2 RVA 0x2405f40
        [this](Int owner, Int building) { OnBuildingConstructed(owner, building); }));
    events_.handles.push_back(data_.building_destroyed.Subscribe(
        // Linux XP2 RVA 0x2406020
        [this](Int owner, Int building) { OnBuildingDestroyed(owner, building); }));
    events_.handles.push_back(data_.building_pillage.Subscribe(
        // Linux XP2 RVA 0x2406100
        [this](Int owner, Int building) { OnBuildingPillageChanged(owner, building); }));
    return true;
}

// Linux XP2 RVA 0x238c610
State PlotAdjacentToWonder::TestAdjacentPlot(const Plot* center, const Plot* plot) {
    if (!plot) return NeverMet;
    const auto& tile = Tile(*plot);
    if (!center || Tile(*center).GetOwner() != tile.GetOwner() || tile.IsDistrictPillaged()) return NotMet;
    return data_.terrain.world.build.yields.IsWonderComplete(tile) ? Met : NotMet;
}

// Linux XP2 RVA 0x238c680
void PlotAdjacentToWonder::OnBuildingConstructed(Int owner, Int building) {
    RefreshWonder(owner, building);
}

// Linux XP2 RVA 0x238c700
void PlotAdjacentToWonder::OnBuildingDestroyed(Int owner, Int building) {
    RefreshWonder(owner, building);
}

// Linux XP2 RVA 0x238c780
void PlotAdjacentToWonder::OnBuildingPillageChanged(Int owner, Int building) {
    RefreshWonder(owner, building);
}

// Linux XP2 RVA 0x238cbe0
std::string_view PlotDistrictIsDefended::GetTypeName() { return "REQUIREMENT_PLOT_DISTRICT_IS_DEFENDED"; }

// Linux XP2 RVA 0x238cc00
State PlotDistrictIsDefended::TestPlot(const Plot* plot) {
    const auto* district = DistrictAt(plot);
    return district && district->combat && district_placement::IsDefensible(*district) ? Met : NotMet;
}

// Linux XP2 RVA 0x23c4760
std::string_view PlotAdjacentDistrictTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_ADJACENT_DISTRICT_TYPE_MATCHES"; }

// Linux XP2 RVA 0x23c4780
bool PlotAdjacentDistrictTypeMatches::AdjacentPlotRequirement_OnInitialize(const Parameters& p) {
    district_ = Arguments(p).district;
    WatchDistricts(false,
        // Linux XP2 RVA 0x2416f70
        [this](const DistrictWork& district) { OnDistrictBuiltOrDestroyed(district); },
        // Linux XP2 RVA 0x2417050
        [this](const DistrictWork& district) { OnDistrictBuiltOrDestroyed(district); });
    return true;
}

// Linux XP2 RVA 0x23c49b0
State PlotAdjacentDistrictTypeMatches::TestAdjacentPlot(const Plot*, const Plot* plot) {
    if (!plot) return NotMet;
    const auto& tile = Tile(*plot);
    return Definitions().AreSameOrReplacement(tile.GetDistrictType(), district_) &&
           tile.IsDistrictComplete() && !tile.IsDistrictPillaged() ? Met : NotMet;
}

// Linux XP2 RVA 0x23c4a30
void PlotAdjacentDistrictTypeMatches::OnDistrictBuiltOrDestroyed(const DistrictWork& district) {
    if (district.GetType() == district_) SetState(true);
}

// Linux XP2 RVA 0x23c5c90
std::string_view PlotDistrictIsFunctioning::GetTypeName() { return "REQUIREMENT_PLOT_DISTRICT_IS_FUNCTIONING"; }

// Linux XP2 RVA 0x23c5cc0
bool PlotDistrictIsFunctioning::PlotRequirement_OnInitialize(const Parameters&) {
    WatchDistricts(true,
        // Linux XP2 RVA 0x2417b90
        [this](const DistrictWork& district) { OnDistrictUpdated(district); },
        // Linux XP2 RVA 0x2417c70
        [this](const DistrictWork& district) { OnDistrictUpdated(district); });
    return true;
}

// Linux XP2 RVA 0x23c5fc0
State PlotDistrictIsFunctioning::TestPlot(const Plot* plot) {
    const auto* district = DistrictAt(plot);
    if (!Districts().IsFunctioning(district)) return NotMet;
    const auto type = Hash(district->GetType());
    const auto& rows = Definitions().districts;
    return type < rows.size() && !rows[type].internal_only ? Met : NotMet;
}

// Linux XP2 RVA 0x23c6030
void PlotDistrictIsFunctioning::OnDistrictUpdated(const DistrictWork& district) {
    RefreshDistrict(district);
}

// Linux XP2 RVA 0x23c6090
std::string_view PlotDistrictTagMatches::GetTypeName() { return "REQUIREMENT_PLOT_DISTRICT_TAG_MATCHES"; }

// Linux XP2 RVA 0x23c6130
bool PlotDistrictTagMatches::PlotRequirement_OnInitialize(const Parameters& p) {
    tag_ = Arguments(p).tag;
    if (tag_.empty()) return false;
    functioning_ = data_.district_tag_functioning;
    WatchDistricts(functioning_,
        // Linux XP2 RVA 0x2417d50
        [this](const DistrictWork& district) { OnDistrictUpdated(district); },
        // Linux XP2 RVA 0x2417e30
        [this](const DistrictWork& district) { OnDistrictUpdated(district); });
    return true;
}

// Linux XP2 RVA 0x23c6580
State PlotDistrictTagMatches::TestPlot(const Plot* plot) {
    const auto* district = DistrictAt(plot);
    if (!Districts().IsActive(district) || (functioning_ && !Districts().IsFunctioning(district))) return NotMet;
    const auto type = Hash(district->GetType());
    const auto& rows = Definitions().districts;
    return type < rows.size() && data_.tags && data_.tags->HasTag(rows[type].hash, tag_) ? Met : NotMet;
}

// Linux XP2 RVA 0x23c6620
void PlotDistrictTagMatches::OnDistrictUpdated(const DistrictWork& district) {
    RefreshDistrict(district);
}

// Linux XP2 RVA 0x23c6680
std::string_view PlotDistrictTypeMatches::GetTypeName() { return "REQUIREMENT_PLOT_DISTRICT_TYPE_MATCHES"; }

// Linux XP2 RVA 0x23c6770
bool PlotDistrictTypeMatches::PlotRequirement_OnInitialize(const Parameters& p) {
    const auto args = Arguments(p);
    district_ = args.district;
    exact_ = args.exact_match;
    functioning_ = args.must_be_functioning;
    if (district_ == -1) return false;
    WatchDistricts(functioning_,
        // Linux XP2 RVA 0x2417f10
        [this](const DistrictWork& district) { OnDistrictUpdated(district); },
        // Linux XP2 RVA 0x2417ff0
        [this](const DistrictWork& district) { OnDistrictUpdated(district); });
    return true;
}

// Linux XP2 RVA 0x23c6b50
State PlotDistrictTypeMatches::TestPlot(const Plot* plot) {
    const auto* district = DistrictAt(plot);
    if (!Districts().IsActive(district) || !Districts().DistrictsMatch(district, district_, exact_)) return NotMet;
    return !functioning_ || Districts().IsFunctioning(district) ? Met : NotMet;
}

// Linux XP2 RVA 0x23c6be0
void PlotDistrictTypeMatches::OnDistrictUpdated(const DistrictWork& district) {
    RefreshDistrict(district);
}

// Linux XP2 RVA 0x23c6c40
std::string_view PlotHasAnyDistrict::GetTypeName() { return "REQUIREMENT_PLOT_HAS_ANY_DISTRICT"; }

// Linux XP2 RVA 0x23c6cb0
bool PlotHasAnyDistrict::PlotRequirement_OnInitialize(const Parameters& p) {
    functioning_ = Arguments(p).must_be_functioning;
    WatchDistricts(functioning_,
        // Linux XP2 RVA 0x24180d0
        [this](const DistrictWork& district) { OnDistrictUpdated(district); },
        // Linux XP2 RVA 0x24181b0
        [this](const DistrictWork& district) { OnDistrictUpdated(district); });
    return true;
}

// Linux XP2 RVA 0x23c7000
State PlotHasAnyDistrict::TestPlot(const Plot* plot) {
    const auto* district = DistrictAt(plot);
    if (!Districts().IsActive(district)) return NotMet;
    const auto type = Hash(district->GetType());
    const auto& rows = Definitions().districts;
    if (type >= rows.size() || rows[type].internal_only) return NotMet;
    return !functioning_ || Districts().IsFunctioning(district) ? Met : NotMet;
}

// Linux XP2 RVA 0x23c70a0
void PlotHasAnyDistrict::OnDistrictUpdated(const DistrictWork& district) {
    RefreshPlot(district.GetPlot(data_.terrain.world.build.yields.map));
}

bool PlotConditions::Register(modifiers::RequirementSystem& system, std::uint32_t type, std::string_view name) {
    modifiers::RequirementSystem::Factory factory;
    if (name == PlotAdjacentFeatureTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentFeatureTypeMatches>(*this); };
    else if (name == PlotAdjacentToCoast::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentToCoast>(*this); };
    else if (name == PlotAdjacentToLake::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentToLake>(*this); };
    else if (name == PlotAdjacentToMountain::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentToMountain>(*this); };
    else if (name == PlotAdjacentToNaturalWonder::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentToNaturalWonder>(*this); };
    else if (name == PlotAdjacentToRiver::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentToRiver>(*this); };
    else if (name == PlotAdjacentTerrainTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentTerrainTypeMatches>(*this); };
    else if (name == PlotAnyAdjacentResource::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAnyAdjacentResource>(*this); };
    else if (name == PlotImprovementTagMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotImprovementTagMatches>(*this); };
    else if (name == PlotWonderEra::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotWonderEra>(*this); };
    else if (name == PlotNearCapital::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotNearCapital>(*this); };
    else if (name == PlotFeatureTagMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotFeatureTagMatches>(*this); };
    else if (name == PlotFeatureTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotFeatureTypeMatches>(*this); };
    else if (name == PlotIsCoast::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotIsCoast>(*this); };
    else if (name == PlotIsCoastalLand::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotIsCoastalLand>(*this); };
    else if (name == PlotIsFreshWater::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotIsFreshWater>(*this); };
    else if (name == PlotIsHills::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotIsHills>(*this); };
    else if (name == PlotIsLake::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotIsLake>(*this); };
    else if (name == PlotIsOwnerCapitalContinent::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotIsOwnerCapitalContinent>(*this); };
    else if (name == PlotTerrainClassMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotTerrainClassMatches>(*this); };
    else if (name == PlotTerrainTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotTerrainTypeMatches>(*this); };
    else if (name == PlotHasAnyFeature::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotHasAnyFeature>(*this); };
    else if (name == PlotIsImpassable::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotIsImpassable>(*this); };
    else if (name == PlotIsMountain::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotIsMountain>(*this); };
    else if (name == PlotAdjacentImprovementTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentImprovementTypeMatches>(*this); };
    else if (name == PlotAdjacentResourceClassTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentResourceClassTypeMatches>(*this); };
    else if (name == PlotHasAnyImprovement::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotHasAnyImprovement>(*this); };
    else if (name == PlotImprovementTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotImprovementTypeMatches>(*this); };
    else if (name == PlotResourceClassTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotResourceClassTypeMatches>(*this); };
    else if (name == PlotResourceTagMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotResourceTagMatches>(*this); };
    else if (name == PlotResourceTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotResourceTypeMatches>(*this); };
    else if (name == PlotResourceVisible::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotResourceVisible>(*this); };
    else if (name == PlotHasAnyResource::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotHasAnyResource>(*this); };
    else if (name == PlotImprovedResourceClassTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotImprovedResourceClassTypeMatches>(*this); };
    else if (name == PlotAdjacentBuildingTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentBuildingTypeMatches>(*this); };
    else if (name == PlotAdjacentToWonder::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentToWonder>(*this); };
    else if (name == PlotDistrictIsDefended::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotDistrictIsDefended>(*this); };
    else if (name == PlotAdjacentDistrictTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotAdjacentDistrictTypeMatches>(*this); };
    else if (name == PlotDistrictIsFunctioning::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotDistrictIsFunctioning>(*this); };
    else if (name == PlotDistrictTagMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotDistrictTagMatches>(*this); };
    else if (name == PlotDistrictTypeMatches::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotDistrictTypeMatches>(*this); };
    else if (name == PlotHasAnyDistrict::GetTypeName())
        factory.create = [this] { return std::make_shared<PlotHasAnyDistrict>(*this); };
    else if (name == UnitPlotHasNationalPark::GetTypeName())
        factory.create = [this] { return std::make_shared<UnitPlotHasNationalPark>(*this); };
    else return RegisterUnitPlot(system, type, name);
    system.leaf_types[type] = std::move(factory);
    return true;
}

// Linux XP2 RVA 0x2390850
bool PlotWonderEra::PlotRequirement_OnInitialize(const Parameters& p) {
    const auto args = Arguments(p);
    const auto& eras = data_.terrain.world.build.game.grants.game.config.eras;
    auto chronology = [&](Int index) {
        return Hash(index) < eras.size() ? eras[index].chronology : index;
    };
    m_EraAtLeastIndex = chronology(args.earliest_era);
    m_EraAtMostIndex = chronology(args.latest_era);
    events_.Clear();
    events_.handles.push_back(data_.building_constructed.Subscribe(
        // Linux XP2 RVA 0x24079e0
        [this](Int owner, Int type) { OnBuildingConstructed(owner, type); }));
    events_.handles.push_back(data_.building_destroyed.Subscribe(
        // Linux XP2 RVA 0x2407ac0
        [this](Int owner, Int type) { OnBuildingDestroyed(owner, type); }));
    events_.handles.push_back(data_.building_pillage.Subscribe(
        // Linux XP2 RVA 0x2407ba0
        [this](Int owner, Int type) { OnBuildingPillageChanged(owner, type); }));
    return true;
}

// Linux XP2 RVA 0x2390be0
State PlotWonderEra::TestPlot(const Plot* plot) {
    if (!plot) return NeverMet;
    const auto type = Tile(*plot).GetWonderType();
    if (Hash(type) >= data_.buildings.size()) return NotMet;
    const auto& building = data_.buildings[type];
    const auto& eras = data_.terrain.world.build.game.grants.game.config.eras;
    Int era = -1;
    if (Hash(building.tech_era) < eras.size()) era = eras[building.tech_era].chronology;
    if (Hash(building.civic_era) < eras.size()) era = eras[building.civic_era].chronology;
    if (era == -1 || (m_EraAtLeastIndex != -1 && era < m_EraAtLeastIndex)) return NotMet;
    return m_EraAtMostIndex != -1 && era > m_EraAtMostIndex ? NotMet : Met;
}

// Linux XP2 RVA 0x2390d00
void PlotWonderEra::OnBuildingConstructed(Int owner, Int building) {
    RefreshWonder(owner, building);
}

// Linux XP2 RVA 0x2390d80
void PlotWonderEra::OnBuildingDestroyed(Int owner, Int building) {
    RefreshWonder(owner, building);
}

// Linux XP2 RVA 0x2390e00
void PlotWonderEra::OnBuildingPillageChanged(Int owner, Int building) {
    RefreshWonder(owner, building);
}

} // namespace c6::requirements

#if 0 // XP2 scaffold
// GameEffects::Requirements::AdjacentPlotRequirement
// XP2 pending 0x2434f90
c6::requirements::AdjacentPlotRequirement::~AdjacentPlotRequirement() {
    throw "TODO: reconstruct 0x2434f90";
}
// XP2 pending 0x2539b20
c6::requirements::AdjacentPlotRequirement::AdjacentPlotRequirement() {
    throw "TODO: reconstruct 0x2539b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentBuildingTypeMatches
// XP2 pending 0x238a0d0
c6::requirements::PlotAdjacentBuildingTypeMatches::~PlotAdjacentBuildingTypeMatches() {
    throw "TODO: reconstruct 0x238a0d0";
}
// XP2 pending 0x238a180
c6::requirements::PlotAdjacentBuildingTypeMatches::~PlotAdjacentBuildingTypeMatches() {
    throw "TODO: reconstruct 0x238a180";
}
// XP2 pending 0x2389e70
void c6::requirements::PlotAdjacentBuildingTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2389e70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentDistrictTypeMatches
// XP2 pending 0x23c4910
c6::requirements::PlotAdjacentDistrictTypeMatches::~PlotAdjacentDistrictTypeMatches() {
    throw "TODO: reconstruct 0x23c4910";
}
// XP2 pending 0x23c4990
c6::requirements::PlotAdjacentDistrictTypeMatches::~PlotAdjacentDistrictTypeMatches() {
    throw "TODO: reconstruct 0x23c4990";
}
// XP2 pending 0x23c4770
void c6::requirements::PlotAdjacentDistrictTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c4770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentFeatureTypeMatches
// XP2 pending 0x238a440
c6::requirements::PlotAdjacentFeatureTypeMatches::~PlotAdjacentFeatureTypeMatches() {
    throw "TODO: reconstruct 0x238a440";
}
// XP2 pending 0x238a4c0
c6::requirements::PlotAdjacentFeatureTypeMatches::~PlotAdjacentFeatureTypeMatches() {
    throw "TODO: reconstruct 0x238a4c0";
}
// XP2 pending 0x238a280
void c6::requirements::PlotAdjacentFeatureTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238a280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentImprovementTypeMatches
// XP2 pending 0x238b830
c6::requirements::PlotAdjacentImprovementTypeMatches::~PlotAdjacentImprovementTypeMatches() {
    throw "TODO: reconstruct 0x238b830";
}
// XP2 pending 0x238b900
c6::requirements::PlotAdjacentImprovementTypeMatches::~PlotAdjacentImprovementTypeMatches() {
    throw "TODO: reconstruct 0x238b900";
}
// XP2 pending 0x238b5a0
void c6::requirements::PlotAdjacentImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238b5a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches
// XP2 pending 0x238bb40
c6::requirements::PlotAdjacentResourceClassTypeMatches::~PlotAdjacentResourceClassTypeMatches() {
    throw "TODO: reconstruct 0x238bb40";
}
// XP2 pending 0x238bbb0
c6::requirements::PlotAdjacentResourceClassTypeMatches::~PlotAdjacentResourceClassTypeMatches() {
    throw "TODO: reconstruct 0x238bbb0";
}
// XP2 pending 0x238b990
void c6::requirements::PlotAdjacentResourceClassTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238b990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToCoast
// XP2 pending 0x2435380
c6::requirements::PlotAdjacentToCoast::~PlotAdjacentToCoast() {
    throw "TODO: reconstruct 0x2435380";
}
// XP2 pending 0x253d4e0
c6::requirements::PlotAdjacentToCoast::PlotAdjacentToCoast() {
    throw "TODO: reconstruct 0x253d4e0";
}
// XP2 pending 0x238bc60
void c6::requirements::PlotAdjacentToCoast::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238bc60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToLake
// XP2 pending 0x24353a0
c6::requirements::PlotAdjacentToLake::~PlotAdjacentToLake() {
    throw "TODO: reconstruct 0x24353a0";
}
// XP2 pending 0x253dcd0
c6::requirements::PlotAdjacentToLake::PlotAdjacentToLake() {
    throw "TODO: reconstruct 0x253dcd0";
}
// XP2 pending 0x238bcc0
void c6::requirements::PlotAdjacentToLake::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238bcc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToMountain
// XP2 pending 0x24353c0
c6::requirements::PlotAdjacentToMountain::~PlotAdjacentToMountain() {
    throw "TODO: reconstruct 0x24353c0";
}
// XP2 pending 0x253e4c0
c6::requirements::PlotAdjacentToMountain::PlotAdjacentToMountain() {
    throw "TODO: reconstruct 0x253e4c0";
}
// XP2 pending 0x238bd20
void c6::requirements::PlotAdjacentToMountain::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238bd20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToNaturalWonder
// XP2 pending 0x24353e0
c6::requirements::PlotAdjacentToNaturalWonder::~PlotAdjacentToNaturalWonder() {
    throw "TODO: reconstruct 0x24353e0";
}
// XP2 pending 0x253ecb0
c6::requirements::PlotAdjacentToNaturalWonder::PlotAdjacentToNaturalWonder() {
    throw "TODO: reconstruct 0x253ecb0";
}
// XP2 pending 0x238bd80
void c6::requirements::PlotAdjacentToNaturalWonder::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238bd80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToRiver
// XP2 pending 0x2435400
c6::requirements::PlotAdjacentToRiver::~PlotAdjacentToRiver() {
    throw "TODO: reconstruct 0x2435400";
}
// XP2 pending 0x253fcb0
c6::requirements::PlotAdjacentToRiver::PlotAdjacentToRiver() {
    throw "TODO: reconstruct 0x253fcb0";
}
// XP2 pending 0x238c300
void c6::requirements::PlotAdjacentToRiver::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238c300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToWonder
// XP2 pending 0x238c540
c6::requirements::PlotAdjacentToWonder::~PlotAdjacentToWonder() {
    throw "TODO: reconstruct 0x238c540";
}
// XP2 pending 0x238c5f0
c6::requirements::PlotAdjacentToWonder::~PlotAdjacentToWonder() {
    throw "TODO: reconstruct 0x238c5f0";
}
// XP2 pending 0x238c360
void c6::requirements::PlotAdjacentToWonder::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238c360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotDistrictIsDefended
// XP2 pending 0x2435420
c6::requirements::PlotDistrictIsDefended::~PlotDistrictIsDefended() {
    throw "TODO: reconstruct 0x2435420";
}
// XP2 pending 0x2541510
c6::requirements::PlotDistrictIsDefended::PlotDistrictIsDefended() {
    throw "TODO: reconstruct 0x2541510";
}
// XP2 pending 0x238cbf0
void c6::requirements::PlotDistrictIsDefended::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238cbf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotDistrictIsFunctioning
// XP2 pending 0x23c5ed0
c6::requirements::PlotDistrictIsFunctioning::~PlotDistrictIsFunctioning() {
    throw "TODO: reconstruct 0x23c5ed0";
}
// XP2 pending 0x23c5fa0
c6::requirements::PlotDistrictIsFunctioning::~PlotDistrictIsFunctioning() {
    throw "TODO: reconstruct 0x23c5fa0";
}
// XP2 pending 0x23c5ca0
void c6::requirements::PlotDistrictIsFunctioning::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c5ca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotDistrictTagMatches
// XP2 pending 0x23c6480
c6::requirements::PlotDistrictTagMatches::~PlotDistrictTagMatches() {
    throw "TODO: reconstruct 0x23c6480";
}
// XP2 pending 0x23c6560
c6::requirements::PlotDistrictTagMatches::~PlotDistrictTagMatches() {
    throw "TODO: reconstruct 0x23c6560";
}
// XP2 pending 0x23c60a0
void c6::requirements::PlotDistrictTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c60a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotDistrictTypeMatches
// XP2 pending 0x23c6a60
c6::requirements::PlotDistrictTypeMatches::~PlotDistrictTypeMatches() {
    throw "TODO: reconstruct 0x23c6a60";
}
// XP2 pending 0x23c6b30
c6::requirements::PlotDistrictTypeMatches::~PlotDistrictTypeMatches() {
    throw "TODO: reconstruct 0x23c6b30";
}
// XP2 pending 0x23c6690
void c6::requirements::PlotDistrictTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c6690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotFeatureTagMatches
// XP2 pending 0x238ce70
c6::requirements::PlotFeatureTagMatches::~PlotFeatureTagMatches() {
    throw "TODO: reconstruct 0x238ce70";
}
// XP2 pending 0x238cf00
c6::requirements::PlotFeatureTagMatches::~PlotFeatureTagMatches() {
    throw "TODO: reconstruct 0x238cf00";
}
// XP2 pending 0x238cc60
void c6::requirements::PlotFeatureTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238cc60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotFeatureTypeMatches
// XP2 pending 0x238d190
c6::requirements::PlotFeatureTypeMatches::~PlotFeatureTypeMatches() {
    throw "TODO: reconstruct 0x238d190";
}
// XP2 pending 0x238d210
c6::requirements::PlotFeatureTypeMatches::~PlotFeatureTypeMatches() {
    throw "TODO: reconstruct 0x238d210";
}
// XP2 pending 0x238cfa0
void c6::requirements::PlotFeatureTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238cfa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotHasAnyDistrict
// XP2 pending 0x23c6f10
c6::requirements::PlotHasAnyDistrict::~PlotHasAnyDistrict() {
    throw "TODO: reconstruct 0x23c6f10";
}
// XP2 pending 0x23c6fe0
c6::requirements::PlotHasAnyDistrict::~PlotHasAnyDistrict() {
    throw "TODO: reconstruct 0x23c6fe0";
}
// XP2 pending 0x23c6c50
void c6::requirements::PlotHasAnyDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c6c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotHasAnyFeature
// XP2 pending 0x23c7410
c6::requirements::PlotHasAnyFeature::~PlotHasAnyFeature() {
    throw "TODO: reconstruct 0x23c7410";
}
// XP2 pending 0x23c7490
c6::requirements::PlotHasAnyFeature::~PlotHasAnyFeature() {
    throw "TODO: reconstruct 0x23c7490";
}
// XP2 pending 0x23c7100
void c6::requirements::PlotHasAnyFeature::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c7100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotHasAnyImprovement
// XP2 pending 0x238d4e0
c6::requirements::PlotHasAnyImprovement::~PlotHasAnyImprovement() {
    throw "TODO: reconstruct 0x238d4e0";
}
// XP2 pending 0x238d5b0
c6::requirements::PlotHasAnyImprovement::~PlotHasAnyImprovement() {
    throw "TODO: reconstruct 0x238d5b0";
}
// XP2 pending 0x238d280
void c6::requirements::PlotHasAnyImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238d280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotHasAnyResource
// XP2 pending 0x23c7970
c6::requirements::PlotHasAnyResource::~PlotHasAnyResource() {
    throw "TODO: reconstruct 0x23c7970";
}
// XP2 pending 0x23c7a20
c6::requirements::PlotHasAnyResource::~PlotHasAnyResource() {
    throw "TODO: reconstruct 0x23c7a20";
}
// XP2 pending 0x23c7540
void c6::requirements::PlotHasAnyResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c7540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotImprovedResourceClassTypeMatches
// XP2 pending 0x2641a90
c6::requirements::PlotImprovedResourceClassTypeMatches::~PlotImprovedResourceClassTypeMatches() {
    throw "TODO: reconstruct 0x2641a90";
}
// XP2 pending 0x2641bc0
c6::requirements::PlotImprovedResourceClassTypeMatches::~PlotImprovedResourceClassTypeMatches() {
    throw "TODO: reconstruct 0x2641bc0";
}
// XP2 pending 0x2641530
void c6::requirements::PlotImprovedResourceClassTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x2641530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotImprovementTypeMatches
// XP2 pending 0x238e1c0
c6::requirements::PlotImprovementTypeMatches::~PlotImprovementTypeMatches() {
    throw "TODO: reconstruct 0x238e1c0";
}
// XP2 pending 0x238e2b0
c6::requirements::PlotImprovementTypeMatches::~PlotImprovementTypeMatches() {
    throw "TODO: reconstruct 0x238e2b0";
}
// XP2 pending 0x238ddd0
void c6::requirements::PlotImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238ddd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsCoast
// XP2 pending 0x2435440
c6::requirements::PlotIsCoast::~PlotIsCoast() {
    throw "TODO: reconstruct 0x2435440";
}
// XP2 pending 0x2545b80
c6::requirements::PlotIsCoast::PlotIsCoast() {
    throw "TODO: reconstruct 0x2545b80";
}
// XP2 pending 0x238e6c0
void c6::requirements::PlotIsCoast::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238e6c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsCoastalLand
// XP2 pending 0x2435460
c6::requirements::PlotIsCoastalLand::~PlotIsCoastalLand() {
    throw "TODO: reconstruct 0x2435460";
}
// XP2 pending 0x2546360
c6::requirements::PlotIsCoastalLand::PlotIsCoastalLand() {
    throw "TODO: reconstruct 0x2546360";
}
// XP2 pending 0x238e700
void c6::requirements::PlotIsCoastalLand::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238e700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsFreshWater
// XP2 pending 0x2435480
c6::requirements::PlotIsFreshWater::~PlotIsFreshWater() {
    throw "TODO: reconstruct 0x2435480";
}
// XP2 pending 0x2546b40
c6::requirements::PlotIsFreshWater::PlotIsFreshWater() {
    throw "TODO: reconstruct 0x2546b40";
}
// XP2 pending 0x238e740
void c6::requirements::PlotIsFreshWater::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238e740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsHills
// XP2 pending 0x24354a0
c6::requirements::PlotIsHills::~PlotIsHills() {
    throw "TODO: reconstruct 0x24354a0";
}
// XP2 pending 0x2547320
c6::requirements::PlotIsHills::PlotIsHills() {
    throw "TODO: reconstruct 0x2547320";
}
// XP2 pending 0x238e780
void c6::requirements::PlotIsHills::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238e780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsImpassable
// XP2 pending 0x2437190
c6::requirements::PlotIsImpassable::~PlotIsImpassable() {
    throw "TODO: reconstruct 0x2437190";
}
// XP2 pending 0x25d88f0
c6::requirements::PlotIsImpassable::PlotIsImpassable() {
    throw "TODO: reconstruct 0x25d88f0";
}
// XP2 pending 0x23c7b60
void c6::requirements::PlotIsImpassable::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c7b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsLake
// XP2 pending 0x24354c0
c6::requirements::PlotIsLake::~PlotIsLake() {
    throw "TODO: reconstruct 0x24354c0";
}
// XP2 pending 0x2547b00
c6::requirements::PlotIsLake::PlotIsLake() {
    throw "TODO: reconstruct 0x2547b00";
}
// XP2 pending 0x238e7c0
void c6::requirements::PlotIsLake::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238e7c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsMountain
// XP2 pending 0x24371b0
c6::requirements::PlotIsMountain::~PlotIsMountain() {
    throw "TODO: reconstruct 0x24371b0";
}
// XP2 pending 0x25d90d0
c6::requirements::PlotIsMountain::PlotIsMountain() {
    throw "TODO: reconstruct 0x25d90d0";
}
// XP2 pending 0x23c7bb0
void c6::requirements::PlotIsMountain::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x23c7bb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsOwnerCapitalContinent
// XP2 pending 0x24354e0
c6::requirements::PlotIsOwnerCapitalContinent::~PlotIsOwnerCapitalContinent() {
    throw "TODO: reconstruct 0x24354e0";
}
// XP2 pending 0x25482e0
c6::requirements::PlotIsOwnerCapitalContinent::PlotIsOwnerCapitalContinent() {
    throw "TODO: reconstruct 0x25482e0";
}
// XP2 pending 0x238e800
void c6::requirements::PlotIsOwnerCapitalContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238e800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotResourceClassTypeMatches
// XP2 pending 0x238f520
c6::requirements::PlotResourceClassTypeMatches::~PlotResourceClassTypeMatches() {
    throw "TODO: reconstruct 0x238f520";
}
// XP2 pending 0x238f590
c6::requirements::PlotResourceClassTypeMatches::~PlotResourceClassTypeMatches() {
    throw "TODO: reconstruct 0x238f590";
}
// XP2 pending 0x238f250
void c6::requirements::PlotResourceClassTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238f250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotResourceTagMatches
// XP2 pending 0x2435500
c6::requirements::PlotResourceTagMatches::~PlotResourceTagMatches() {
    throw "TODO: reconstruct 0x2435500";
}
// XP2 pending 0x2435530
c6::requirements::PlotResourceTagMatches::~PlotResourceTagMatches() {
    throw "TODO: reconstruct 0x2435530";
}
// XP2 pending 0x254a590
c6::requirements::PlotResourceTagMatches::PlotResourceTagMatches() {
    throw "TODO: reconstruct 0x254a590";
}
// XP2 pending 0x238f690
void c6::requirements::PlotResourceTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238f690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotResourceTypeMatches
// XP2 pending 0x238f820
c6::requirements::PlotResourceTypeMatches::~PlotResourceTypeMatches() {
    throw "TODO: reconstruct 0x238f820";
}
// XP2 pending 0x238f890
c6::requirements::PlotResourceTypeMatches::~PlotResourceTypeMatches() {
    throw "TODO: reconstruct 0x238f890";
}
// XP2 pending 0x238f810
void c6::requirements::PlotResourceTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238f810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotResourceVisible
// XP2 pending 0x238fbf0
c6::requirements::PlotResourceVisible::~PlotResourceVisible() {
    throw "TODO: reconstruct 0x238fbf0";
}
// XP2 pending 0x238fc50
c6::requirements::PlotResourceVisible::~PlotResourceVisible() {
    throw "TODO: reconstruct 0x238fc50";
}
// XP2 pending 0x238fc80
void c6::requirements::PlotResourceVisible::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238fc80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotTerrainClassMatches
// XP2 pending 0x2435550
c6::requirements::PlotTerrainClassMatches::~PlotTerrainClassMatches() {
    throw "TODO: reconstruct 0x2435550";
}
// XP2 pending 0x254bdf0
c6::requirements::PlotTerrainClassMatches::PlotTerrainClassMatches() {
    throw "TODO: reconstruct 0x254bdf0";
}
// XP2 pending 0x238fe20
void c6::requirements::PlotTerrainClassMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238fe20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotTerrainTypeMatches
// XP2 pending 0x2435570
c6::requirements::PlotTerrainTypeMatches::~PlotTerrainTypeMatches() {
    throw "TODO: reconstruct 0x2435570";
}
// XP2 pending 0x254c600
c6::requirements::PlotTerrainTypeMatches::PlotTerrainTypeMatches() {
    throw "TODO: reconstruct 0x254c600";
}
// XP2 pending 0x238ffc0
void c6::requirements::PlotTerrainTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    throw "TODO: reconstruct 0x238ffc0";
}
#endif // XP2 scaffold
