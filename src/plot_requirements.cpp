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
    /* XP2 assembly
    0x2434f90: ud2
    */
    throw "TODO: reconstruct 0x2434f90";
}
// XP2 pending 0x2539b20
c6::requirements::AdjacentPlotRequirement::AdjacentPlotRequirement() {
    /* XP2 assembly
    0x2539b20: push   rbx
    0x2539b21: mov    rbx,rdi
    0x2539b24: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2539b29: mov    rax,QWORD PTR [rip+0x15d6dd8]        # 3b10908 <vtable for GameEffects::Requirements::AdjacentPlotRequirement+0xc5c20>
    0x2539b30: add    rax,0x10
    0x2539b34: mov    QWORD PTR [rbx],rax
    0x2539b37: pop    rbx
    0x2539b38: ret
    */
    throw "TODO: reconstruct 0x2539b20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentBuildingTypeMatches
// XP2 pending 0x238a0d0
c6::requirements::PlotAdjacentBuildingTypeMatches::~PlotAdjacentBuildingTypeMatches() {
    /* XP2 assembly
    0x238a0d0: push   r15
    0x238a0d2: push   r14
    0x238a0d4: push   r12
    0x238a0d6: push   rbx
    0x238a0d7: push   rax
    0x238a0d8: mov    r12,rdi
    0x238a0db: mov    rax,QWORD PTR [rip+0x178a0ee]        # 3b141d0 <vtable for GameEffects::Requirements::PlotAdjacentBuildingTypeMatches+0xe6160>
    0x238a0e2: add    rax,0x10
    0x238a0e6: mov    QWORD PTR [r12],rax
    0x238a0ea: lea    r14,[r12+0xa8]
    0x238a0f2: mov    rdi,r14
    0x238a0f5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238a0fa: lea    r15,[r12+0xb8]
    0x238a102: mov    rdi,r15
    0x238a105: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238a10a: lea    rbx,[r12+0xc8]
    0x238a112: mov    rdi,rbx
    0x238a115: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238a11a: mov    rdi,rbx
    0x238a11d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a122: mov    rdi,r15
    0x238a125: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a12a: mov    rdi,r14
    0x238a12d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a132: mov    rdi,r12
    0x238a135: add    rsp,0x8
    0x238a139: pop    rbx
    0x238a13a: pop    r12
    0x238a13c: pop    r14
    0x238a13e: pop    r15
    0x238a140: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238a145: mov    rbx,rax
    0x238a148: lea    rdi,[r12+0xc8]
    0x238a150: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a155: lea    rdi,[r12+0xb8]
    0x238a15d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a162: mov    rdi,r14
    0x238a165: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a16a: mov    rdi,r12
    0x238a16d: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238a172: mov    rdi,rbx
    0x238a175: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238a0d0";
}
// XP2 pending 0x238a180
c6::requirements::PlotAdjacentBuildingTypeMatches::~PlotAdjacentBuildingTypeMatches() {
    /* XP2 assembly
    0x238a180: push   rbx
    0x238a181: mov    rbx,rdi
    0x238a184: call   1f8e6c0 <GameEffects::Requirements::PlotAdjacentBuildingTypeMatches::~PlotAdjacentBuildingTypeMatches()@plt>
    0x238a189: mov    rdi,rbx
    0x238a18c: pop    rbx
    0x238a18d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238a180";
}
// XP2 pending 0x2389e70
void c6::requirements::PlotAdjacentBuildingTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2389e70: push   rbx
    0x2389e71: mov    rbx,rdi
    0x2389e74: lea    rsi,[rip+0xb12f96]        # 2e9ce11 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x76e1>
    0x2389e7b: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x2389e80: lea    rsi,[rip+0xb849a1]        # 2f0e828 <typeinfo name for GameCore::Lua::MethodWrapper<GameCore::Cache::Lua::IGameGreatPeople, GameCore::Cache::Game::GreatPeople>+0x118>
    0x2389e87: mov    rdi,rbx
    0x2389e8a: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x2389e8f: lea    rsi,[rip+0xb0e847]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x2389e96: mov    rdi,rax
    0x2389e99: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x2389e9e: lea    rsi,[rip+0xb0f9db]        # 2e99880 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x4150>
    0x2389ea5: mov    rdi,rax
    0x2389ea8: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x2389ead: mov    rdi,rax
    0x2389eb0: pop    rbx
    0x2389eb1: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x2389e70";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentDistrictTypeMatches
// XP2 pending 0x23c4910
c6::requirements::PlotAdjacentDistrictTypeMatches::~PlotAdjacentDistrictTypeMatches() {
    /* XP2 assembly
    0x23c4910: push   r15
    0x23c4912: push   r14
    0x23c4914: push   rbx
    0x23c4915: mov    r15,rdi
    0x23c4918: mov    rax,QWORD PTR [rip+0x1755e01]        # 3b1a720 <vtable for GameEffects::Requirements::PlotAdjacentDistrictTypeMatches+0xe5630>
    0x23c491f: add    rax,0x10
    0x23c4923: mov    QWORD PTR [r15],rax
    0x23c4926: lea    r14,[r15+0xa8]
    0x23c492d: mov    rdi,r14
    0x23c4930: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c4935: lea    rbx,[r15+0xb8]
    0x23c493c: mov    rdi,rbx
    0x23c493f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c4944: mov    rdi,rbx
    0x23c4947: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c494c: mov    rdi,r14
    0x23c494f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4954: mov    rdi,r15
    0x23c4957: pop    rbx
    0x23c4958: pop    r14
    0x23c495a: pop    r15
    0x23c495c: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c4961: mov    rbx,rax
    0x23c4964: lea    rdi,[r15+0xb8]
    0x23c496b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4970: mov    rdi,r14
    0x23c4973: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c4978: mov    rdi,r15
    0x23c497b: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c4980: mov    rdi,rbx
    0x23c4983: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c4910";
}
// XP2 pending 0x23c4990
c6::requirements::PlotAdjacentDistrictTypeMatches::~PlotAdjacentDistrictTypeMatches() {
    /* XP2 assembly
    0x23c4990: push   rbx
    0x23c4991: mov    rbx,rdi
    0x23c4994: call   1eb65a0 <GameEffects::Requirements::PlotAdjacentDistrictTypeMatches::~PlotAdjacentDistrictTypeMatches()@plt>
    0x23c4999: mov    rdi,rbx
    0x23c499c: pop    rbx
    0x23c499d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c4990";
}
// XP2 pending 0x23c4770
void c6::requirements::PlotAdjacentDistrictTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c4770: ret
    */
    throw "TODO: reconstruct 0x23c4770";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentFeatureTypeMatches
// XP2 pending 0x238a440
c6::requirements::PlotAdjacentFeatureTypeMatches::~PlotAdjacentFeatureTypeMatches() {
    /* XP2 assembly
    0x238a440: push   r15
    0x238a442: push   r14
    0x238a444: push   rbx
    0x238a445: mov    r15,rdi
    0x238a448: mov    rax,QWORD PTR [rip+0x1783859]        # 3b0dca8 <vtable for GameEffects::Requirements::PlotAdjacentFeatureTypeMatches+0xdfb48>
    0x238a44f: add    rax,0x10
    0x238a453: mov    QWORD PTR [r15],rax
    0x238a456: lea    r14,[r15+0xb0]
    0x238a45d: mov    rdi,r14
    0x238a460: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238a465: lea    rbx,[r15+0xc0]
    0x238a46c: mov    rdi,rbx
    0x238a46f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238a474: mov    rdi,rbx
    0x238a477: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a47c: mov    rdi,r14
    0x238a47f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a484: mov    rdi,r15
    0x238a487: pop    rbx
    0x238a488: pop    r14
    0x238a48a: pop    r15
    0x238a48c: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238a491: mov    rbx,rax
    0x238a494: lea    rdi,[r15+0xc0]
    0x238a49b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a4a0: mov    rdi,r14
    0x238a4a3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238a4a8: mov    rdi,r15
    0x238a4ab: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238a4b0: mov    rdi,rbx
    0x238a4b3: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238a440";
}
// XP2 pending 0x238a4c0
c6::requirements::PlotAdjacentFeatureTypeMatches::~PlotAdjacentFeatureTypeMatches() {
    /* XP2 assembly
    0x238a4c0: push   rbx
    0x238a4c1: mov    rbx,rdi
    0x238a4c4: call   1e5d590 <GameEffects::Requirements::PlotAdjacentFeatureTypeMatches::~PlotAdjacentFeatureTypeMatches()@plt>
    0x238a4c9: mov    rdi,rbx
    0x238a4cc: pop    rbx
    0x238a4cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238a4c0";
}
// XP2 pending 0x238a280
void c6::requirements::PlotAdjacentFeatureTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238a280: ret
    */
    throw "TODO: reconstruct 0x238a280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentImprovementTypeMatches
// XP2 pending 0x238b830
c6::requirements::PlotAdjacentImprovementTypeMatches::~PlotAdjacentImprovementTypeMatches() {
    /* XP2 assembly
    0x238b830: push   r15
    0x238b832: push   r14
    0x238b834: push   r13
    0x238b836: push   r12
    0x238b838: push   rbx
    0x238b839: mov    r13,rdi
    0x238b83c: mov    rax,QWORD PTR [rip+0x1786605]        # 3b11e48 <vtable for GameEffects::Requirements::PlotAdjacentImprovementTypeMatches+0xe3a58>
    0x238b843: add    rax,0x10
    0x238b847: mov    QWORD PTR [r13+0x0],rax
    0x238b84b: lea    r14,[r13+0xa8]
    0x238b852: mov    rdi,r14
    0x238b855: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238b85a: lea    r15,[r13+0xb8]
    0x238b861: mov    rdi,r15
    0x238b864: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238b869: lea    r12,[r13+0xc8]
    0x238b870: mov    rdi,r12
    0x238b873: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238b878: lea    rbx,[r13+0xd8]
    0x238b87f: mov    rdi,rbx
    0x238b882: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238b887: mov    rdi,rbx
    0x238b88a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b88f: mov    rdi,r12
    0x238b892: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b897: mov    rdi,r15
    0x238b89a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b89f: mov    rdi,r14
    0x238b8a2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b8a7: mov    rdi,r13
    0x238b8aa: pop    rbx
    0x238b8ab: pop    r12
    0x238b8ad: pop    r13
    0x238b8af: pop    r14
    0x238b8b1: pop    r15
    0x238b8b3: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238b8b8: mov    rbx,rax
    0x238b8bb: lea    rdi,[r13+0xd8]
    0x238b8c2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b8c7: lea    rdi,[r13+0xc8]
    0x238b8ce: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b8d3: lea    rdi,[r13+0xb8]
    0x238b8da: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b8df: mov    rdi,r14
    0x238b8e2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238b8e7: mov    rdi,r13
    0x238b8ea: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238b8ef: mov    rdi,rbx
    0x238b8f2: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238b830";
}
// XP2 pending 0x238b900
c6::requirements::PlotAdjacentImprovementTypeMatches::~PlotAdjacentImprovementTypeMatches() {
    /* XP2 assembly
    0x238b900: push   rbx
    0x238b901: mov    rbx,rdi
    0x238b904: call   1e3df50 <GameEffects::Requirements::PlotAdjacentImprovementTypeMatches::~PlotAdjacentImprovementTypeMatches()@plt>
    0x238b909: mov    rdi,rbx
    0x238b90c: pop    rbx
    0x238b90d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238b900";
}
// XP2 pending 0x238b5a0
void c6::requirements::PlotAdjacentImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238b5a0: ret
    */
    throw "TODO: reconstruct 0x238b5a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches
// XP2 pending 0x238bb40
c6::requirements::PlotAdjacentResourceClassTypeMatches::~PlotAdjacentResourceClassTypeMatches() {
    /* XP2 assembly
    0x238bb40: push   r15
    0x238bb42: push   r14
    0x238bb44: push   rbx
    0x238bb45: mov    rbx,rdi
    0x238bb48: mov    rax,QWORD PTR [rip+0x1789d31]        # 3b15880 <vtable for GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches+0xe73a0>
    0x238bb4f: add    rax,0x10
    0x238bb53: mov    QWORD PTR [rbx],rax
    0x238bb56: lea    r14,[rbx+0xa8]
    0x238bb5d: mov    rdi,r14
    0x238bb60: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238bb65: lea    rdi,[rbx+0xb8]
    0x238bb6c: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238bb71: mov    rdi,r14
    0x238bb74: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238bb79: mov    rdi,rbx
    0x238bb7c: pop    rbx
    0x238bb7d: pop    r14
    0x238bb7f: pop    r15
    0x238bb81: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238bb86: mov    r15,rax
    0x238bb89: lea    rdi,[rbx+0xb8]
    0x238bb90: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238bb95: mov    rdi,r14
    0x238bb98: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238bb9d: mov    rdi,rbx
    0x238bba0: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238bba5: mov    rdi,r15
    0x238bba8: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238bb40";
}
// XP2 pending 0x238bbb0
c6::requirements::PlotAdjacentResourceClassTypeMatches::~PlotAdjacentResourceClassTypeMatches() {
    /* XP2 assembly
    0x238bbb0: push   rbx
    0x238bbb1: mov    rbx,rdi
    0x238bbb4: call   1f1f020 <GameEffects::Requirements::PlotAdjacentResourceClassTypeMatches::~PlotAdjacentResourceClassTypeMatches()@plt>
    0x238bbb9: mov    rdi,rbx
    0x238bbbc: pop    rbx
    0x238bbbd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238bbb0";
}
// XP2 pending 0x238b990
void c6::requirements::PlotAdjacentResourceClassTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238b990: ret
    */
    throw "TODO: reconstruct 0x238b990";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToCoast
// XP2 pending 0x2435380
c6::requirements::PlotAdjacentToCoast::~PlotAdjacentToCoast() {
    /* XP2 assembly
    0x2435380: push   rbx
    0x2435381: mov    rbx,rdi
    0x2435384: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2435389: mov    rdi,rbx
    0x243538c: pop    rbx
    0x243538d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435380";
}
// XP2 pending 0x253d4e0
c6::requirements::PlotAdjacentToCoast::PlotAdjacentToCoast() {
    /* XP2 assembly
    0x253d4e0: push   rbx
    0x253d4e1: mov    rbx,rdi
    0x253d4e4: call   1e55470 <GameEffects::Requirements::AdjacentPlotRequirement::AdjacentPlotRequirement()@plt>
    0x253d4e9: mov    rax,QWORD PTR [rip+0x15cf3f8]        # 3b0c8e8 <vtable for GameEffects::Requirements::PlotAdjacentToCoast+0xbf230>
    0x253d4f0: add    rax,0x10
    0x253d4f4: mov    QWORD PTR [rbx],rax
    0x253d4f7: pop    rbx
    0x253d4f8: ret
    */
    throw "TODO: reconstruct 0x253d4e0";
}
// XP2 pending 0x238bc60
void c6::requirements::PlotAdjacentToCoast::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238bc60: ret
    */
    throw "TODO: reconstruct 0x238bc60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToLake
// XP2 pending 0x24353a0
c6::requirements::PlotAdjacentToLake::~PlotAdjacentToLake() {
    /* XP2 assembly
    0x24353a0: push   rbx
    0x24353a1: mov    rbx,rdi
    0x24353a4: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x24353a9: mov    rdi,rbx
    0x24353ac: pop    rbx
    0x24353ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24353a0";
}
// XP2 pending 0x253dcd0
c6::requirements::PlotAdjacentToLake::PlotAdjacentToLake() {
    /* XP2 assembly
    0x253dcd0: push   rbx
    0x253dcd1: mov    rbx,rdi
    0x253dcd4: call   1e55470 <GameEffects::Requirements::AdjacentPlotRequirement::AdjacentPlotRequirement()@plt>
    0x253dcd9: mov    rax,QWORD PTR [rip+0x15dcd70]        # 3b1aa50 <vtable for GameEffects::Requirements::PlotAdjacentToLake+0xcd288>
    0x253dce0: add    rax,0x10
    0x253dce4: mov    QWORD PTR [rbx],rax
    0x253dce7: pop    rbx
    0x253dce8: ret
    */
    throw "TODO: reconstruct 0x253dcd0";
}
// XP2 pending 0x238bcc0
void c6::requirements::PlotAdjacentToLake::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238bcc0: ret
    */
    throw "TODO: reconstruct 0x238bcc0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToMountain
// XP2 pending 0x24353c0
c6::requirements::PlotAdjacentToMountain::~PlotAdjacentToMountain() {
    /* XP2 assembly
    0x24353c0: push   rbx
    0x24353c1: mov    rbx,rdi
    0x24353c4: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x24353c9: mov    rdi,rbx
    0x24353cc: pop    rbx
    0x24353cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24353c0";
}
// XP2 pending 0x253e4c0
c6::requirements::PlotAdjacentToMountain::PlotAdjacentToMountain() {
    /* XP2 assembly
    0x253e4c0: push   rbx
    0x253e4c1: mov    rbx,rdi
    0x253e4c4: call   1e55470 <GameEffects::Requirements::AdjacentPlotRequirement::AdjacentPlotRequirement()@plt>
    0x253e4c9: mov    rax,QWORD PTR [rip+0x15d8dc8]        # 3b17298 <vtable for GameEffects::Requirements::PlotAdjacentToMountain+0xc99c0>
    0x253e4d0: add    rax,0x10
    0x253e4d4: mov    QWORD PTR [rbx],rax
    0x253e4d7: pop    rbx
    0x253e4d8: ret
    */
    throw "TODO: reconstruct 0x253e4c0";
}
// XP2 pending 0x238bd20
void c6::requirements::PlotAdjacentToMountain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238bd20: ret
    */
    throw "TODO: reconstruct 0x238bd20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToNaturalWonder
// XP2 pending 0x24353e0
c6::requirements::PlotAdjacentToNaturalWonder::~PlotAdjacentToNaturalWonder() {
    /* XP2 assembly
    0x24353e0: push   rbx
    0x24353e1: mov    rbx,rdi
    0x24353e4: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x24353e9: mov    rdi,rbx
    0x24353ec: pop    rbx
    0x24353ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24353e0";
}
// XP2 pending 0x253ecb0
c6::requirements::PlotAdjacentToNaturalWonder::PlotAdjacentToNaturalWonder() {
    /* XP2 assembly
    0x253ecb0: push   rbx
    0x253ecb1: mov    rbx,rdi
    0x253ecb4: call   1e55470 <GameEffects::Requirements::AdjacentPlotRequirement::AdjacentPlotRequirement()@plt>
    0x253ecb9: mov    rax,QWORD PTR [rip+0x15d2900]        # 3b115c0 <vtable for GameEffects::Requirements::PlotAdjacentToNaturalWonder+0xc3bd8>
    0x253ecc0: add    rax,0x10
    0x253ecc4: mov    QWORD PTR [rbx],rax
    0x253ecc7: pop    rbx
    0x253ecc8: ret
    */
    throw "TODO: reconstruct 0x253ecb0";
}
// XP2 pending 0x238bd80
void c6::requirements::PlotAdjacentToNaturalWonder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238bd80: ret
    */
    throw "TODO: reconstruct 0x238bd80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToRiver
// XP2 pending 0x2435400
c6::requirements::PlotAdjacentToRiver::~PlotAdjacentToRiver() {
    /* XP2 assembly
    0x2435400: push   rbx
    0x2435401: mov    rbx,rdi
    0x2435404: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2435409: mov    rdi,rbx
    0x243540c: pop    rbx
    0x243540d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435400";
}
// XP2 pending 0x253fcb0
c6::requirements::PlotAdjacentToRiver::PlotAdjacentToRiver() {
    /* XP2 assembly
    0x253fcb0: push   rbx
    0x253fcb1: mov    rbx,rdi
    0x253fcb4: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x253fcb9: mov    rax,QWORD PTR [rip+0x15d7e08]        # 3b17ac8 <vtable for GameEffects::Requirements::PlotAdjacentToRiver+0xc9fb0>
    0x253fcc0: add    rax,0x10
    0x253fcc4: mov    QWORD PTR [rbx],rax
    0x253fcc7: pop    rbx
    0x253fcc8: ret
    */
    throw "TODO: reconstruct 0x253fcb0";
}
// XP2 pending 0x238c300
void c6::requirements::PlotAdjacentToRiver::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238c300: ret
    */
    throw "TODO: reconstruct 0x238c300";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotAdjacentToWonder
// XP2 pending 0x238c540
c6::requirements::PlotAdjacentToWonder::~PlotAdjacentToWonder() {
    /* XP2 assembly
    0x238c540: push   r15
    0x238c542: push   r14
    0x238c544: push   r12
    0x238c546: push   rbx
    0x238c547: push   rax
    0x238c548: mov    r12,rdi
    0x238c54b: mov    rax,QWORD PTR [rip+0x17955c6]        # 3b21b18 <vtable for GameEffects::Requirements::PlotAdjacentToWonder+0xf3478>
    0x238c552: add    rax,0x10
    0x238c556: mov    QWORD PTR [r12],rax
    0x238c55a: lea    r14,[r12+0xa8]
    0x238c562: mov    rdi,r14
    0x238c565: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238c56a: lea    r15,[r12+0xb8]
    0x238c572: mov    rdi,r15
    0x238c575: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238c57a: lea    rbx,[r12+0xc8]
    0x238c582: mov    rdi,rbx
    0x238c585: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238c58a: mov    rdi,rbx
    0x238c58d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c592: mov    rdi,r15
    0x238c595: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c59a: mov    rdi,r14
    0x238c59d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c5a2: mov    rdi,r12
    0x238c5a5: add    rsp,0x8
    0x238c5a9: pop    rbx
    0x238c5aa: pop    r12
    0x238c5ac: pop    r14
    0x238c5ae: pop    r15
    0x238c5b0: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238c5b5: mov    rbx,rax
    0x238c5b8: lea    rdi,[r12+0xc8]
    0x238c5c0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c5c5: lea    rdi,[r12+0xb8]
    0x238c5cd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c5d2: mov    rdi,r14
    0x238c5d5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238c5da: mov    rdi,r12
    0x238c5dd: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238c5e2: mov    rdi,rbx
    0x238c5e5: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238c540";
}
// XP2 pending 0x238c5f0
c6::requirements::PlotAdjacentToWonder::~PlotAdjacentToWonder() {
    /* XP2 assembly
    0x238c5f0: push   rbx
    0x238c5f1: mov    rbx,rdi
    0x238c5f4: call   1f2ccd0 <GameEffects::Requirements::PlotAdjacentToWonder::~PlotAdjacentToWonder()@plt>
    0x238c5f9: mov    rdi,rbx
    0x238c5fc: pop    rbx
    0x238c5fd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238c5f0";
}
// XP2 pending 0x238c360
void c6::requirements::PlotAdjacentToWonder::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238c360: ret
    */
    throw "TODO: reconstruct 0x238c360";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotDistrictIsDefended
// XP2 pending 0x2435420
c6::requirements::PlotDistrictIsDefended::~PlotDistrictIsDefended() {
    /* XP2 assembly
    0x2435420: push   rbx
    0x2435421: mov    rbx,rdi
    0x2435424: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2435429: mov    rdi,rbx
    0x243542c: pop    rbx
    0x243542d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435420";
}
// XP2 pending 0x2541510
c6::requirements::PlotDistrictIsDefended::PlotDistrictIsDefended() {
    /* XP2 assembly
    0x2541510: push   rbx
    0x2541511: mov    rbx,rdi
    0x2541514: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2541519: mov    rax,QWORD PTR [rip+0x15cbec8]        # 3b0d3e8 <vtable for GameEffects::Requirements::PlotDistrictIsDefended+0xbf790>
    0x2541520: add    rax,0x10
    0x2541524: mov    QWORD PTR [rbx],rax
    0x2541527: pop    rbx
    0x2541528: ret
    */
    throw "TODO: reconstruct 0x2541510";
}
// XP2 pending 0x238cbf0
void c6::requirements::PlotDistrictIsDefended::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238cbf0: ret
    */
    throw "TODO: reconstruct 0x238cbf0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotDistrictIsFunctioning
// XP2 pending 0x23c5ed0
c6::requirements::PlotDistrictIsFunctioning::~PlotDistrictIsFunctioning() {
    /* XP2 assembly
    0x23c5ed0: push   r15
    0x23c5ed2: push   r14
    0x23c5ed4: push   r13
    0x23c5ed6: push   r12
    0x23c5ed8: push   rbx
    0x23c5ed9: mov    r13,rdi
    0x23c5edc: mov    rax,QWORD PTR [rip+0x1758c05]        # 3b1eae8 <vtable for GameEffects::Requirements::PlotDistrictIsFunctioning+0xe9568>
    0x23c5ee3: add    rax,0x10
    0x23c5ee7: mov    QWORD PTR [r13+0x0],rax
    0x23c5eeb: lea    r14,[r13+0xa0]
    0x23c5ef2: mov    rdi,r14
    0x23c5ef5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c5efa: lea    r15,[r13+0xb0]
    0x23c5f01: mov    rdi,r15
    0x23c5f04: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c5f09: lea    r12,[r13+0xc0]
    0x23c5f10: mov    rdi,r12
    0x23c5f13: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c5f18: lea    rbx,[r13+0xd0]
    0x23c5f1f: mov    rdi,rbx
    0x23c5f22: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c5f27: mov    rdi,rbx
    0x23c5f2a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5f2f: mov    rdi,r12
    0x23c5f32: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5f37: mov    rdi,r15
    0x23c5f3a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5f3f: mov    rdi,r14
    0x23c5f42: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5f47: mov    rdi,r13
    0x23c5f4a: pop    rbx
    0x23c5f4b: pop    r12
    0x23c5f4d: pop    r13
    0x23c5f4f: pop    r14
    0x23c5f51: pop    r15
    0x23c5f53: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c5f58: mov    rbx,rax
    0x23c5f5b: lea    rdi,[r13+0xd0]
    0x23c5f62: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5f67: lea    rdi,[r13+0xc0]
    0x23c5f6e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5f73: lea    rdi,[r13+0xb0]
    0x23c5f7a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5f7f: mov    rdi,r14
    0x23c5f82: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c5f87: mov    rdi,r13
    0x23c5f8a: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c5f8f: mov    rdi,rbx
    0x23c5f92: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c5ed0";
}
// XP2 pending 0x23c5fa0
c6::requirements::PlotDistrictIsFunctioning::~PlotDistrictIsFunctioning() {
    /* XP2 assembly
    0x23c5fa0: push   rbx
    0x23c5fa1: mov    rbx,rdi
    0x23c5fa4: call   1f36320 <GameEffects::Requirements::PlotDistrictIsFunctioning::~PlotDistrictIsFunctioning()@plt>
    0x23c5fa9: mov    rdi,rbx
    0x23c5fac: pop    rbx
    0x23c5fad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c5fa0";
}
// XP2 pending 0x23c5ca0
void c6::requirements::PlotDistrictIsFunctioning::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c5ca0: push   rbx
    0x23c5ca1: mov    rbx,rdi
    0x23c5ca4: lea    rsi,[rip+0xadaadd]        # 2ea0788 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb058>
    0x23c5cab: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23c5cb0: mov    rdi,rbx
    0x23c5cb3: pop    rbx
    0x23c5cb4: jmp    1f7e4e0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotInterface>()@plt>
    */
    throw "TODO: reconstruct 0x23c5ca0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotDistrictTagMatches
// XP2 pending 0x23c6480
c6::requirements::PlotDistrictTagMatches::~PlotDistrictTagMatches() {
    /* XP2 assembly
    0x23c6480: push   r15
    0x23c6482: push   r14
    0x23c6484: push   r13
    0x23c6486: push   r12
    0x23c6488: push   rbx
    0x23c6489: mov    r13,rdi
    0x23c648c: mov    rax,QWORD PTR [rip+0x174e8ed]        # 3b14d80 <vtable for GameEffects::Requirements::PlotDistrictTagMatches+0xdf720>
    0x23c6493: add    rax,0x10
    0x23c6497: mov    QWORD PTR [r13+0x0],rax
    0x23c649b: lea    r14,[r13+0xc0]
    0x23c64a2: mov    rdi,r14
    0x23c64a5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c64aa: lea    r15,[r13+0xd0]
    0x23c64b1: mov    rdi,r15
    0x23c64b4: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c64b9: lea    r12,[r13+0xe0]
    0x23c64c0: mov    rdi,r12
    0x23c64c3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c64c8: lea    rbx,[r13+0xf0]
    0x23c64cf: mov    rdi,rbx
    0x23c64d2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c64d7: mov    rdi,rbx
    0x23c64da: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c64df: mov    rdi,r12
    0x23c64e2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c64e7: mov    rdi,r15
    0x23c64ea: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c64ef: mov    rdi,r14
    0x23c64f2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c64f7: lea    rdi,[r13+0xa0]
    0x23c64fe: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23c6503: mov    rdi,r13
    0x23c6506: pop    rbx
    0x23c6507: pop    r12
    0x23c6509: pop    r13
    0x23c650b: pop    r14
    0x23c650d: pop    r15
    0x23c650f: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c6514: mov    rbx,rax
    0x23c6517: lea    rdi,[r13+0xf0]
    0x23c651e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6523: lea    rdi,[r13+0xe0]
    0x23c652a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c652f: lea    rdi,[r13+0xd0]
    0x23c6536: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c653b: mov    rdi,r14
    0x23c653e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6543: lea    rdi,[r13+0xa0]
    0x23c654a: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x23c654f: mov    rdi,r13
    0x23c6552: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c6557: mov    rdi,rbx
    0x23c655a: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c6480";
}
// XP2 pending 0x23c6560
c6::requirements::PlotDistrictTagMatches::~PlotDistrictTagMatches() {
    /* XP2 assembly
    0x23c6560: push   rbx
    0x23c6561: mov    rbx,rdi
    0x23c6564: call   1f7a0a0 <GameEffects::Requirements::PlotDistrictTagMatches::~PlotDistrictTagMatches()@plt>
    0x23c6569: mov    rdi,rbx
    0x23c656c: pop    rbx
    0x23c656d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c6560";
}
// XP2 pending 0x23c60a0
void c6::requirements::PlotDistrictTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c60a0: push   rbx
    0x23c60a1: mov    rbx,rdi
    0x23c60a4: lea    rsi,[rip+0xada70d]        # 2ea07b8 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb088>
    0x23c60ab: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23c60b0: mov    rdi,rbx
    0x23c60b3: call   1f7e4e0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotInterface>()@plt>
    0x23c60b8: lea    rsi,[rip+0xbc30d2]        # 2f89191 <GameCore::Stopwatch::Log(char const*, double)::ms_nestingOffset+0x171>
    0x23c60bf: mov    rdi,rbx
    0x23c60c2: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c60c7: lea    rsi,[rip+0xada724]        # 2ea07f2 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb0c2>
    0x23c60ce: mov    rdi,rax
    0x23c60d1: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c60d6: lea    rsi,[rip+0xbb9980]        # 2f7fa5d <typeinfo name for GameCore::Lua::IGameEffects+0x37d>
    0x23c60dd: mov    rdi,rax
    0x23c60e0: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c60e5: mov    rdi,rax
    0x23c60e8: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23c60ed: lea    rsi,[rip+0xad96cb]        # 2e9f7bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa08f>
    0x23c60f4: mov    rdi,rbx
    0x23c60f7: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c60fc: lea    rsi,[rip+0xada71c]        # 2ea081f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb0ef>
    0x23c6103: mov    rdi,rax
    0x23c6106: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c610b: lea    rsi,[rip+0xad1ed1]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23c6112: mov    rdi,rax
    0x23c6115: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c611a: lea    rsi,[rip+0xad2fcf]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x23c6121: mov    rdi,rax
    0x23c6124: pop    rbx
    0x23c6125: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23c60a0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotDistrictTypeMatches
// XP2 pending 0x23c6a60
c6::requirements::PlotDistrictTypeMatches::~PlotDistrictTypeMatches() {
    /* XP2 assembly
    0x23c6a60: push   r15
    0x23c6a62: push   r14
    0x23c6a64: push   r13
    0x23c6a66: push   r12
    0x23c6a68: push   rbx
    0x23c6a69: mov    r13,rdi
    0x23c6a6c: mov    rax,QWORD PTR [rip+0x1748165]        # 3b0ebd8 <vtable for GameEffects::Requirements::PlotDistrictTypeMatches+0xd9498>
    0x23c6a73: add    rax,0x10
    0x23c6a77: mov    QWORD PTR [r13+0x0],rax
    0x23c6a7b: lea    r14,[r13+0xa8]
    0x23c6a82: mov    rdi,r14
    0x23c6a85: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c6a8a: lea    r15,[r13+0xb8]
    0x23c6a91: mov    rdi,r15
    0x23c6a94: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c6a99: lea    r12,[r13+0xc8]
    0x23c6aa0: mov    rdi,r12
    0x23c6aa3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c6aa8: lea    rbx,[r13+0xd8]
    0x23c6aaf: mov    rdi,rbx
    0x23c6ab2: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c6ab7: mov    rdi,rbx
    0x23c6aba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6abf: mov    rdi,r12
    0x23c6ac2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6ac7: mov    rdi,r15
    0x23c6aca: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6acf: mov    rdi,r14
    0x23c6ad2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6ad7: mov    rdi,r13
    0x23c6ada: pop    rbx
    0x23c6adb: pop    r12
    0x23c6add: pop    r13
    0x23c6adf: pop    r14
    0x23c6ae1: pop    r15
    0x23c6ae3: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c6ae8: mov    rbx,rax
    0x23c6aeb: lea    rdi,[r13+0xd8]
    0x23c6af2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6af7: lea    rdi,[r13+0xc8]
    0x23c6afe: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6b03: lea    rdi,[r13+0xb8]
    0x23c6b0a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6b0f: mov    rdi,r14
    0x23c6b12: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6b17: mov    rdi,r13
    0x23c6b1a: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c6b1f: mov    rdi,rbx
    0x23c6b22: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c6a60";
}
// XP2 pending 0x23c6b30
c6::requirements::PlotDistrictTypeMatches::~PlotDistrictTypeMatches() {
    /* XP2 assembly
    0x23c6b30: push   rbx
    0x23c6b31: mov    rbx,rdi
    0x23c6b34: call   1f172d0 <GameEffects::Requirements::PlotDistrictTypeMatches::~PlotDistrictTypeMatches()@plt>
    0x23c6b39: mov    rdi,rbx
    0x23c6b3c: pop    rbx
    0x23c6b3d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c6b30";
}
// XP2 pending 0x23c6690
void c6::requirements::PlotDistrictTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c6690: push   r14
    0x23c6692: push   rbx
    0x23c6693: push   rax
    0x23c6694: mov    rbx,rdi
    0x23c6697: lea    rsi,[rip+0xada1b5]        # 2ea0853 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb123>
    0x23c669e: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23c66a3: mov    rdi,rbx
    0x23c66a6: call   1f7e4e0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotInterface>()@plt>
    0x23c66ab: lea    rsi,[rip+0xb6a4d6]        # 2f30b88 <Serialization::CurrentVersion+0x80>
    0x23c66b2: mov    rdi,rbx
    0x23c66b5: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c66ba: lea    rsi,[rip+0xad9071]        # 2e9f732 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa002>
    0x23c66c1: mov    rdi,rax
    0x23c66c4: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c66c9: lea    rsi,[rip+0xad200d]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x23c66d0: mov    rdi,rax
    0x23c66d3: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c66d8: lea    rsi,[rip+0xad510b]        # 2e9b7ea <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x60ba>
    0x23c66df: mov    rdi,rax
    0x23c66e2: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x23c66e7: mov    rdi,rax
    0x23c66ea: call   1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    0x23c66ef: lea    rsi,[rip+0xad9063]        # 2e9f759 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa029>
    0x23c66f6: mov    rdi,rbx
    0x23c66f9: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c66fe: lea    rsi,[rip+0xad905f]        # 2e9f764 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa034>
    0x23c6705: mov    rdi,rax
    0x23c6708: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c670d: lea    r14,[rip+0xad18cf]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23c6714: mov    rdi,rax
    0x23c6717: mov    rsi,r14
    0x23c671a: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c671f: lea    rsi,[rip+0xad29ca]        # 2e990f0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x39c0>
    0x23c6726: mov    rdi,rax
    0x23c6729: call   1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    0x23c672e: lea    rsi,[rip+0xad908a]        # 2e9f7bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa08f>
    0x23c6735: mov    rdi,rbx
    0x23c6738: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c673d: lea    rsi,[rip+0xada0db]        # 2ea081f <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb0ef>
    0x23c6744: mov    rdi,rax
    0x23c6747: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c674c: mov    rdi,rax
    0x23c674f: mov    rsi,r14
    0x23c6752: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c6757: lea    rsi,[rip+0xad67dc]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x23c675e: mov    rdi,rax
    0x23c6761: add    rsp,0x8
    0x23c6765: pop    rbx
    0x23c6766: pop    r14
    0x23c6768: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23c6690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotFeatureTagMatches
// XP2 pending 0x238ce70
c6::requirements::PlotFeatureTagMatches::~PlotFeatureTagMatches() {
    /* XP2 assembly
    0x238ce70: push   r15
    0x238ce72: push   r14
    0x238ce74: push   rbx
    0x238ce75: mov    rbx,rdi
    0x238ce78: mov    rax,QWORD PTR [rip+0x177b2c9]        # 3b08148 <vtable for GameEffects::Requirements::PlotFeatureTagMatches+0xd98e8>
    0x238ce7f: add    rax,0x10
    0x238ce83: mov    QWORD PTR [rbx],rax
    0x238ce86: lea    r14,[rbx+0xa0]
    0x238ce8d: mov    rdi,r14
    0x238ce90: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238ce95: lea    r15,[rbx+0xb0]
    0x238ce9c: mov    rdi,r15
    0x238ce9f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238cea4: lea    rdi,[rbx+0xc0]
    0x238ceab: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238ceb0: mov    rdi,r15
    0x238ceb3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238ceb8: mov    rdi,r14
    0x238cebb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238cec0: mov    rdi,rbx
    0x238cec3: pop    rbx
    0x238cec4: pop    r14
    0x238cec6: pop    r15
    0x238cec8: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238cecd: mov    r15,rax
    0x238ced0: lea    rdi,[rbx+0xc0]
    0x238ced7: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238cedc: lea    rdi,[rbx+0xb0]
    0x238cee3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238cee8: mov    rdi,r14
    0x238ceeb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238cef0: mov    rdi,rbx
    0x238cef3: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238cef8: mov    rdi,r15
    0x238cefb: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238ce70";
}
// XP2 pending 0x238cf00
c6::requirements::PlotFeatureTagMatches::~PlotFeatureTagMatches() {
    /* XP2 assembly
    0x238cf00: push   rbx
    0x238cf01: mov    rbx,rdi
    0x238cf04: call   1e516b0 <GameEffects::Requirements::PlotFeatureTagMatches::~PlotFeatureTagMatches()@plt>
    0x238cf09: mov    rdi,rbx
    0x238cf0c: pop    rbx
    0x238cf0d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238cf00";
}
// XP2 pending 0x238cc60
void c6::requirements::PlotFeatureTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238cc60: ret
    */
    throw "TODO: reconstruct 0x238cc60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotFeatureTypeMatches
// XP2 pending 0x238d190
c6::requirements::PlotFeatureTypeMatches::~PlotFeatureTypeMatches() {
    /* XP2 assembly
    0x238d190: push   r15
    0x238d192: push   r14
    0x238d194: push   rbx
    0x238d195: mov    r15,rdi
    0x238d198: mov    rax,QWORD PTR [rip+0x17857f9]        # 3b12998 <vtable for GameEffects::Requirements::PlotFeatureTypeMatches+0xe4058>
    0x238d19f: add    rax,0x10
    0x238d1a3: mov    QWORD PTR [r15],rax
    0x238d1a6: lea    r14,[r15+0xa0]
    0x238d1ad: mov    rdi,r14
    0x238d1b0: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238d1b5: lea    rbx,[r15+0xb0]
    0x238d1bc: mov    rdi,rbx
    0x238d1bf: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238d1c4: mov    rdi,rbx
    0x238d1c7: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d1cc: mov    rdi,r14
    0x238d1cf: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d1d4: mov    rdi,r15
    0x238d1d7: pop    rbx
    0x238d1d8: pop    r14
    0x238d1da: pop    r15
    0x238d1dc: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238d1e1: mov    rbx,rax
    0x238d1e4: lea    rdi,[r15+0xb0]
    0x238d1eb: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d1f0: mov    rdi,r14
    0x238d1f3: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d1f8: mov    rdi,r15
    0x238d1fb: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238d200: mov    rdi,rbx
    0x238d203: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238d190";
}
// XP2 pending 0x238d210
c6::requirements::PlotFeatureTypeMatches::~PlotFeatureTypeMatches() {
    /* XP2 assembly
    0x238d210: push   rbx
    0x238d211: mov    rbx,rdi
    0x238d214: call   1f08660 <GameEffects::Requirements::PlotFeatureTypeMatches::~PlotFeatureTypeMatches()@plt>
    0x238d219: mov    rdi,rbx
    0x238d21c: pop    rbx
    0x238d21d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238d210";
}
// XP2 pending 0x238cfa0
void c6::requirements::PlotFeatureTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238cfa0: push   rax
    0x238cfa1: lea    rsi,[rip+0xbf3d99]        # 2f80d41 <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0x581>
    0x238cfa8: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x238cfad: lea    rsi,[rip+0xb0b729]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x238cfb4: mov    rdi,rax
    0x238cfb7: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x238cfbc: lea    rsi,[rip+0xb0c83f]        # 2e99802 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x40d2>
    0x238cfc3: mov    rdi,rax
    0x238cfc6: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x238cfcb: mov    rdi,rax
    0x238cfce: pop    rax
    0x238cfcf: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x238cfa0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotHasAnyDistrict
// XP2 pending 0x23c6f10
c6::requirements::PlotHasAnyDistrict::~PlotHasAnyDistrict() {
    /* XP2 assembly
    0x23c6f10: push   r15
    0x23c6f12: push   r14
    0x23c6f14: push   r13
    0x23c6f16: push   r12
    0x23c6f18: push   rbx
    0x23c6f19: mov    r13,rdi
    0x23c6f1c: mov    rax,QWORD PTR [rip+0x173f11d]        # 3b06040 <vtable for GameEffects::Requirements::PlotHasAnyDistrict+0xd0820>
    0x23c6f23: add    rax,0x10
    0x23c6f27: mov    QWORD PTR [r13+0x0],rax
    0x23c6f2b: lea    r14,[r13+0xa8]
    0x23c6f32: mov    rdi,r14
    0x23c6f35: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c6f3a: lea    r15,[r13+0xb8]
    0x23c6f41: mov    rdi,r15
    0x23c6f44: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c6f49: lea    r12,[r13+0xc8]
    0x23c6f50: mov    rdi,r12
    0x23c6f53: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c6f58: lea    rbx,[r13+0xd8]
    0x23c6f5f: mov    rdi,rbx
    0x23c6f62: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c6f67: mov    rdi,rbx
    0x23c6f6a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6f6f: mov    rdi,r12
    0x23c6f72: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6f77: mov    rdi,r15
    0x23c6f7a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6f7f: mov    rdi,r14
    0x23c6f82: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6f87: mov    rdi,r13
    0x23c6f8a: pop    rbx
    0x23c6f8b: pop    r12
    0x23c6f8d: pop    r13
    0x23c6f8f: pop    r14
    0x23c6f91: pop    r15
    0x23c6f93: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c6f98: mov    rbx,rax
    0x23c6f9b: lea    rdi,[r13+0xd8]
    0x23c6fa2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6fa7: lea    rdi,[r13+0xc8]
    0x23c6fae: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6fb3: lea    rdi,[r13+0xb8]
    0x23c6fba: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6fbf: mov    rdi,r14
    0x23c6fc2: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c6fc7: mov    rdi,r13
    0x23c6fca: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c6fcf: mov    rdi,rbx
    0x23c6fd2: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c6f10";
}
// XP2 pending 0x23c6fe0
c6::requirements::PlotHasAnyDistrict::~PlotHasAnyDistrict() {
    /* XP2 assembly
    0x23c6fe0: push   rbx
    0x23c6fe1: mov    rbx,rdi
    0x23c6fe4: call   1e4f680 <GameEffects::Requirements::PlotHasAnyDistrict::~PlotHasAnyDistrict()@plt>
    0x23c6fe9: mov    rdi,rbx
    0x23c6fec: pop    rbx
    0x23c6fed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c6fe0";
}
// XP2 pending 0x23c6c50
void c6::requirements::PlotHasAnyDistrict::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c6c50: push   rbx
    0x23c6c51: mov    rbx,rdi
    0x23c6c54: lea    rsi,[rip+0xad9c3e]        # 2ea0899 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb169>
    0x23c6c5b: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x23c6c60: mov    rdi,rbx
    0x23c6c63: call   1f7e4e0 <GameEffects::TypeInfo& GameEffects::TypeInfo::SubjectInterface<GameEffects::IPlotInterface>()@plt>
    0x23c6c68: lea    rsi,[rip+0xad8b50]        # 2e9f7bf <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xa08f>
    0x23c6c6f: mov    rdi,rbx
    0x23c6c72: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x23c6c77: lea    rsi,[rip+0xad9c43]        # 2ea08c1 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0xb191>
    0x23c6c7e: mov    rdi,rax
    0x23c6c81: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x23c6c86: lea    rsi,[rip+0xad1356]        # 2e97fe3 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x28b3>
    0x23c6c8d: mov    rdi,rax
    0x23c6c90: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x23c6c95: lea    rsi,[rip+0xad629e]        # 2e9cf3a <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x780a>
    0x23c6c9c: mov    rdi,rax
    0x23c6c9f: pop    rbx
    0x23c6ca0: jmp    1f90d50 <GameEffects::TypeInfoArgument::DefaultValue(char const*)@plt>
    */
    throw "TODO: reconstruct 0x23c6c50";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotHasAnyFeature
// XP2 pending 0x23c7410
c6::requirements::PlotHasAnyFeature::~PlotHasAnyFeature() {
    /* XP2 assembly
    0x23c7410: push   r15
    0x23c7412: push   r14
    0x23c7414: push   rbx
    0x23c7415: mov    r15,rdi
    0x23c7418: mov    rax,QWORD PTR [rip+0x1753219]        # 3b1a638 <vtable for GameEffects::Requirements::PlotHasAnyFeature+0xe4d38>
    0x23c741f: add    rax,0x10
    0x23c7423: mov    QWORD PTR [r15],rax
    0x23c7426: lea    r14,[r15+0xa0]
    0x23c742d: mov    rdi,r14
    0x23c7430: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c7435: lea    rbx,[r15+0xb0]
    0x23c743c: mov    rdi,rbx
    0x23c743f: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c7444: mov    rdi,rbx
    0x23c7447: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c744c: mov    rdi,r14
    0x23c744f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c7454: mov    rdi,r15
    0x23c7457: pop    rbx
    0x23c7458: pop    r14
    0x23c745a: pop    r15
    0x23c745c: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c7461: mov    rbx,rax
    0x23c7464: lea    rdi,[r15+0xb0]
    0x23c746b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c7470: mov    rdi,r14
    0x23c7473: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c7478: mov    rdi,r15
    0x23c747b: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c7480: mov    rdi,rbx
    0x23c7483: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c7410";
}
// XP2 pending 0x23c7490
c6::requirements::PlotHasAnyFeature::~PlotHasAnyFeature() {
    /* XP2 assembly
    0x23c7490: push   rbx
    0x23c7491: mov    rbx,rdi
    0x23c7494: call   1f1f4e0 <GameEffects::Requirements::PlotHasAnyFeature::~PlotHasAnyFeature()@plt>
    0x23c7499: mov    rdi,rbx
    0x23c749c: pop    rbx
    0x23c749d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c7490";
}
// XP2 pending 0x23c7100
void c6::requirements::PlotHasAnyFeature::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c7100: ret
    */
    throw "TODO: reconstruct 0x23c7100";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotHasAnyImprovement
// XP2 pending 0x238d4e0
c6::requirements::PlotHasAnyImprovement::~PlotHasAnyImprovement() {
    /* XP2 assembly
    0x238d4e0: push   r15
    0x238d4e2: push   r14
    0x238d4e4: push   r13
    0x238d4e6: push   r12
    0x238d4e8: push   rbx
    0x238d4e9: mov    r13,rdi
    0x238d4ec: mov    rax,QWORD PTR [rip+0x178200d]        # 3b0f500 <vtable for GameEffects::Requirements::PlotHasAnyImprovement+0xe0ae0>
    0x238d4f3: add    rax,0x10
    0x238d4f7: mov    QWORD PTR [r13+0x0],rax
    0x238d4fb: lea    r14,[r13+0xa0]
    0x238d502: mov    rdi,r14
    0x238d505: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238d50a: lea    r15,[r13+0xb0]
    0x238d511: mov    rdi,r15
    0x238d514: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238d519: lea    r12,[r13+0xc0]
    0x238d520: mov    rdi,r12
    0x238d523: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238d528: lea    rbx,[r13+0xd0]
    0x238d52f: mov    rdi,rbx
    0x238d532: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238d537: mov    rdi,rbx
    0x238d53a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d53f: mov    rdi,r12
    0x238d542: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d547: mov    rdi,r15
    0x238d54a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d54f: mov    rdi,r14
    0x238d552: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d557: mov    rdi,r13
    0x238d55a: pop    rbx
    0x238d55b: pop    r12
    0x238d55d: pop    r13
    0x238d55f: pop    r14
    0x238d561: pop    r15
    0x238d563: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238d568: mov    rbx,rax
    0x238d56b: lea    rdi,[r13+0xd0]
    0x238d572: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d577: lea    rdi,[r13+0xc0]
    0x238d57e: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d583: lea    rdi,[r13+0xb0]
    0x238d58a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d58f: mov    rdi,r14
    0x238d592: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238d597: mov    rdi,r13
    0x238d59a: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238d59f: mov    rdi,rbx
    0x238d5a2: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238d4e0";
}
// XP2 pending 0x238d5b0
c6::requirements::PlotHasAnyImprovement::~PlotHasAnyImprovement() {
    /* XP2 assembly
    0x238d5b0: push   rbx
    0x238d5b1: mov    rbx,rdi
    0x238d5b4: call   1e93450 <GameEffects::Requirements::PlotHasAnyImprovement::~PlotHasAnyImprovement()@plt>
    0x238d5b9: mov    rdi,rbx
    0x238d5bc: pop    rbx
    0x238d5bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238d5b0";
}
// XP2 pending 0x238d280
void c6::requirements::PlotHasAnyImprovement::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238d280: ret
    */
    throw "TODO: reconstruct 0x238d280";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotHasAnyResource
// XP2 pending 0x23c7970
c6::requirements::PlotHasAnyResource::~PlotHasAnyResource() {
    /* XP2 assembly
    0x23c7970: push   r15
    0x23c7972: push   r14
    0x23c7974: push   r12
    0x23c7976: push   rbx
    0x23c7977: push   rax
    0x23c7978: mov    r12,rdi
    0x23c797b: mov    rax,QWORD PTR [rip+0x1748a56]        # 3b103d8 <vtable for GameEffects::Requirements::PlotHasAnyResource+0xda9f8>
    0x23c7982: add    rax,0x10
    0x23c7986: mov    QWORD PTR [r12],rax
    0x23c798a: lea    r14,[r12+0xa0]
    0x23c7992: mov    rdi,r14
    0x23c7995: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c799a: lea    r15,[r12+0xb0]
    0x23c79a2: mov    rdi,r15
    0x23c79a5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c79aa: lea    rbx,[r12+0xc0]
    0x23c79b2: mov    rdi,rbx
    0x23c79b5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x23c79ba: mov    rdi,rbx
    0x23c79bd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c79c2: mov    rdi,r15
    0x23c79c5: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c79ca: mov    rdi,r14
    0x23c79cd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c79d2: mov    rdi,r12
    0x23c79d5: add    rsp,0x8
    0x23c79d9: pop    rbx
    0x23c79da: pop    r12
    0x23c79dc: pop    r14
    0x23c79de: pop    r15
    0x23c79e0: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c79e5: mov    rbx,rax
    0x23c79e8: lea    rdi,[r12+0xc0]
    0x23c79f0: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c79f5: lea    rdi,[r12+0xb0]
    0x23c79fd: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c7a02: mov    rdi,r14
    0x23c7a05: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x23c7a0a: mov    rdi,r12
    0x23c7a0d: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x23c7a12: mov    rdi,rbx
    0x23c7a15: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x23c7970";
}
// XP2 pending 0x23c7a20
c6::requirements::PlotHasAnyResource::~PlotHasAnyResource() {
    /* XP2 assembly
    0x23c7a20: push   rbx
    0x23c7a21: mov    rbx,rdi
    0x23c7a24: call   1ea84a0 <GameEffects::Requirements::PlotHasAnyResource::~PlotHasAnyResource()@plt>
    0x23c7a29: mov    rdi,rbx
    0x23c7a2c: pop    rbx
    0x23c7a2d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x23c7a20";
}
// XP2 pending 0x23c7540
void c6::requirements::PlotHasAnyResource::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c7540: ret
    */
    throw "TODO: reconstruct 0x23c7540";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotImprovedResourceClassTypeMatches
// XP2 pending 0x2641a90
c6::requirements::PlotImprovedResourceClassTypeMatches::~PlotImprovedResourceClassTypeMatches() {
    /* XP2 assembly
    0x2641a90: push   rbp
    0x2641a91: push   r15
    0x2641a93: push   r14
    0x2641a95: push   r13
    0x2641a97: push   r12
    0x2641a99: push   rbx
    0x2641a9a: push   rax
    0x2641a9b: mov    rbx,rdi
    0x2641a9e: mov    rax,QWORD PTR [rip+0x14c9dbb]        # 3b0b860 <vtable for GameEffects::Requirements::PlotImprovedResourceClassTypeMatches+0x624c0>
    0x2641aa5: add    rax,0x10
    0x2641aa9: mov    QWORD PTR [rbx],rax
    0x2641aac: lea    rdi,[rbx+0xb8]
    0x2641ab3: mov    QWORD PTR [rsp],rdi
    0x2641ab7: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2641abc: lea    r15,[rbx+0xc8]
    0x2641ac3: mov    rdi,r15
    0x2641ac6: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2641acb: lea    r12,[rbx+0xd8]
    0x2641ad2: mov    rdi,r12
    0x2641ad5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2641ada: lea    r13,[rbx+0xe8]
    0x2641ae1: mov    rdi,r13
    0x2641ae4: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2641ae9: lea    rbp,[rbx+0xf8]
    0x2641af0: mov    rdi,rbp
    0x2641af3: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2641af8: lea    r14,[rbx+0x108]
    0x2641aff: mov    rdi,r14
    0x2641b02: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x2641b07: mov    rdi,r14
    0x2641b0a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b0f: mov    rdi,rbp
    0x2641b12: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b17: mov    rdi,r13
    0x2641b1a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b1f: mov    rdi,r12
    0x2641b22: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b27: mov    rdi,r15
    0x2641b2a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b2f: mov    rdi,QWORD PTR [rsp]
    0x2641b33: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b38: lea    rdi,[rbx+0xa0]
    0x2641b3f: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2641b44: mov    rdi,rbx
    0x2641b47: add    rsp,0x8
    0x2641b4b: pop    rbx
    0x2641b4c: pop    r12
    0x2641b4e: pop    r13
    0x2641b50: pop    r14
    0x2641b52: pop    r15
    0x2641b54: pop    rbp
    0x2641b55: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2641b5a: mov    r15,rax
    0x2641b5d: lea    rdi,[rbx+0x108]
    0x2641b64: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b69: lea    rdi,[rbx+0xf8]
    0x2641b70: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b75: lea    rdi,[rbx+0xe8]
    0x2641b7c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b81: lea    rdi,[rbx+0xd8]
    0x2641b88: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b8d: lea    rdi,[rbx+0xc8]
    0x2641b94: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641b99: mov    rdi,QWORD PTR [rsp]
    0x2641b9d: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x2641ba2: lea    rdi,[rbx+0xa0]
    0x2641ba9: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x2641bae: mov    rdi,rbx
    0x2641bb1: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2641bb6: mov    rdi,r15
    0x2641bb9: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x2641a90";
}
// XP2 pending 0x2641bc0
c6::requirements::PlotImprovedResourceClassTypeMatches::~PlotImprovedResourceClassTypeMatches() {
    /* XP2 assembly
    0x2641bc0: push   rbx
    0x2641bc1: mov    rbx,rdi
    0x2641bc4: call   1f64da0 <GameEffects::Requirements::PlotImprovedResourceClassTypeMatches::~PlotImprovedResourceClassTypeMatches()@plt>
    0x2641bc9: mov    rdi,rbx
    0x2641bcc: pop    rbx
    0x2641bcd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2641bc0";
}
// XP2 pending 0x2641530
void c6::requirements::PlotImprovedResourceClassTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x2641530: ret
    */
    throw "TODO: reconstruct 0x2641530";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotImprovementTypeMatches
// XP2 pending 0x238e1c0
c6::requirements::PlotImprovementTypeMatches::~PlotImprovementTypeMatches() {
    /* XP2 assembly
    0x238e1c0: push   rbp
    0x238e1c1: push   r15
    0x238e1c3: push   r14
    0x238e1c5: push   r13
    0x238e1c7: push   r12
    0x238e1c9: push   rbx
    0x238e1ca: push   rax
    0x238e1cb: mov    rbx,rdi
    0x238e1ce: mov    rax,QWORD PTR [rip+0x17850d3]        # 3b132a8 <vtable for GameEffects::Requirements::PlotImprovementTypeMatches+0xe45f8>
    0x238e1d5: add    rax,0x10
    0x238e1d9: mov    QWORD PTR [rbx],rax
    0x238e1dc: lea    r14,[rbx+0xa0]
    0x238e1e3: mov    rdi,r14
    0x238e1e6: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238e1eb: lea    r15,[rbx+0xb0]
    0x238e1f2: mov    rdi,r15
    0x238e1f5: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238e1fa: lea    r12,[rbx+0xc0]
    0x238e201: mov    rdi,r12
    0x238e204: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238e209: lea    rbp,[rbx+0xd0]
    0x238e210: mov    rdi,rbp
    0x238e213: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238e218: lea    r13,[rbx+0x90]
    0x238e21f: mov    rdi,r13
    0x238e222: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238e227: mov    rdi,rbp
    0x238e22a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e22f: mov    rdi,r12
    0x238e232: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e237: mov    rdi,r15
    0x238e23a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e23f: mov    rdi,r14
    0x238e242: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e247: mov    rdi,r13
    0x238e24a: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e24f: mov    rdi,rbx
    0x238e252: add    rsp,0x8
    0x238e256: pop    rbx
    0x238e257: pop    r12
    0x238e259: pop    r13
    0x238e25b: pop    r14
    0x238e25d: pop    r15
    0x238e25f: pop    rbp
    0x238e260: jmp    1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238e265: mov    rbp,rax
    0x238e268: lea    rdi,[rbx+0xd0]
    0x238e26f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e274: lea    rdi,[rbx+0xc0]
    0x238e27b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e280: lea    rdi,[rbx+0xb0]
    0x238e287: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e28c: mov    rdi,r14
    0x238e28f: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e294: lea    rdi,[rbx+0x90]
    0x238e29b: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238e2a0: mov    rdi,rbx
    0x238e2a3: call   1efe340 <GameEffects::Requirements::SimpleRequirement::~SimpleRequirement()@plt>
    0x238e2a8: mov    rdi,rbp
    0x238e2ab: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238e1c0";
}
// XP2 pending 0x238e2b0
c6::requirements::PlotImprovementTypeMatches::~PlotImprovementTypeMatches() {
    /* XP2 assembly
    0x238e2b0: push   rbx
    0x238e2b1: mov    rbx,rdi
    0x238e2b4: call   1f7be30 <GameEffects::Requirements::PlotImprovementTypeMatches::~PlotImprovementTypeMatches()@plt>
    0x238e2b9: mov    rdi,rbx
    0x238e2bc: pop    rbx
    0x238e2bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238e2b0";
}
// XP2 pending 0x238ddd0
void c6::requirements::PlotImprovementTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238ddd0: ret
    */
    throw "TODO: reconstruct 0x238ddd0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsCoast
// XP2 pending 0x2435440
c6::requirements::PlotIsCoast::~PlotIsCoast() {
    /* XP2 assembly
    0x2435440: push   rbx
    0x2435441: mov    rbx,rdi
    0x2435444: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2435449: mov    rdi,rbx
    0x243544c: pop    rbx
    0x243544d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435440";
}
// XP2 pending 0x2545b80
c6::requirements::PlotIsCoast::PlotIsCoast() {
    /* XP2 assembly
    0x2545b80: push   rbx
    0x2545b81: mov    rbx,rdi
    0x2545b84: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2545b89: mov    rax,QWORD PTR [rip+0x15c0880]        # 3b06410 <vtable for GameEffects::Requirements::PlotIsCoast+0xb85d8>
    0x2545b90: add    rax,0x10
    0x2545b94: mov    QWORD PTR [rbx],rax
    0x2545b97: pop    rbx
    0x2545b98: ret
    */
    throw "TODO: reconstruct 0x2545b80";
}
// XP2 pending 0x238e6c0
void c6::requirements::PlotIsCoast::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238e6c0: ret
    */
    throw "TODO: reconstruct 0x238e6c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsCoastalLand
// XP2 pending 0x2435460
c6::requirements::PlotIsCoastalLand::~PlotIsCoastalLand() {
    /* XP2 assembly
    0x2435460: push   rbx
    0x2435461: mov    rbx,rdi
    0x2435464: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2435469: mov    rdi,rbx
    0x243546c: pop    rbx
    0x243546d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435460";
}
// XP2 pending 0x2546360
c6::requirements::PlotIsCoastalLand::PlotIsCoastalLand() {
    /* XP2 assembly
    0x2546360: push   rbx
    0x2546361: mov    rbx,rdi
    0x2546364: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2546369: mov    rax,QWORD PTR [rip+0x15d9538]        # 3b1f8a8 <vtable for GameEffects::Requirements::PlotIsCoastalLand+0xd1970>
    0x2546370: add    rax,0x10
    0x2546374: mov    QWORD PTR [rbx],rax
    0x2546377: pop    rbx
    0x2546378: ret
    */
    throw "TODO: reconstruct 0x2546360";
}
// XP2 pending 0x238e700
void c6::requirements::PlotIsCoastalLand::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238e700: ret
    */
    throw "TODO: reconstruct 0x238e700";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsFreshWater
// XP2 pending 0x2435480
c6::requirements::PlotIsFreshWater::~PlotIsFreshWater() {
    /* XP2 assembly
    0x2435480: push   rbx
    0x2435481: mov    rbx,rdi
    0x2435484: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2435489: mov    rdi,rbx
    0x243548c: pop    rbx
    0x243548d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435480";
}
// XP2 pending 0x2546b40
c6::requirements::PlotIsFreshWater::PlotIsFreshWater() {
    /* XP2 assembly
    0x2546b40: push   rbx
    0x2546b41: mov    rbx,rdi
    0x2546b44: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2546b49: mov    rax,QWORD PTR [rip+0x15c3fa8]        # 3b0aaf8 <vtable for GameEffects::Requirements::PlotIsFreshWater+0xbcac0>
    0x2546b50: add    rax,0x10
    0x2546b54: mov    QWORD PTR [rbx],rax
    0x2546b57: pop    rbx
    0x2546b58: ret
    */
    throw "TODO: reconstruct 0x2546b40";
}
// XP2 pending 0x238e740
void c6::requirements::PlotIsFreshWater::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238e740: ret
    */
    throw "TODO: reconstruct 0x238e740";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsHills
// XP2 pending 0x24354a0
c6::requirements::PlotIsHills::~PlotIsHills() {
    /* XP2 assembly
    0x24354a0: push   rbx
    0x24354a1: mov    rbx,rdi
    0x24354a4: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x24354a9: mov    rdi,rbx
    0x24354ac: pop    rbx
    0x24354ad: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24354a0";
}
// XP2 pending 0x2547320
c6::requirements::PlotIsHills::PlotIsHills() {
    /* XP2 assembly
    0x2547320: push   rbx
    0x2547321: mov    rbx,rdi
    0x2547324: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2547329: mov    rax,QWORD PTR [rip+0x15d6b70]        # 3b1dea0 <vtable for GameEffects::Requirements::PlotIsHills+0xcfd68>
    0x2547330: add    rax,0x10
    0x2547334: mov    QWORD PTR [rbx],rax
    0x2547337: pop    rbx
    0x2547338: ret
    */
    throw "TODO: reconstruct 0x2547320";
}
// XP2 pending 0x238e780
void c6::requirements::PlotIsHills::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238e780: ret
    */
    throw "TODO: reconstruct 0x238e780";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsImpassable
// XP2 pending 0x2437190
c6::requirements::PlotIsImpassable::~PlotIsImpassable() {
    /* XP2 assembly
    0x2437190: push   rbx
    0x2437191: mov    rbx,rdi
    0x2437194: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2437199: mov    rdi,rbx
    0x243719c: pop    rbx
    0x243719d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2437190";
}
// XP2 pending 0x25d88f0
c6::requirements::PlotIsImpassable::PlotIsImpassable() {
    /* XP2 assembly
    0x25d88f0: push   rbx
    0x25d88f1: mov    rbx,rdi
    0x25d88f4: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x25d88f9: mov    rax,QWORD PTR [rip+0x153fe70]        # 3b18770 <vtable for GameEffects::Requirements::PlotIsImpassable+0xc1408>
    0x25d8900: add    rax,0x10
    0x25d8904: mov    QWORD PTR [rbx],rax
    0x25d8907: pop    rbx
    0x25d8908: ret
    */
    throw "TODO: reconstruct 0x25d88f0";
}
// XP2 pending 0x23c7b60
void c6::requirements::PlotIsImpassable::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c7b60: ret
    */
    throw "TODO: reconstruct 0x23c7b60";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsLake
// XP2 pending 0x24354c0
c6::requirements::PlotIsLake::~PlotIsLake() {
    /* XP2 assembly
    0x24354c0: push   rbx
    0x24354c1: mov    rbx,rdi
    0x24354c4: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x24354c9: mov    rdi,rbx
    0x24354cc: pop    rbx
    0x24354cd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24354c0";
}
// XP2 pending 0x2547b00
c6::requirements::PlotIsLake::PlotIsLake() {
    /* XP2 assembly
    0x2547b00: push   rbx
    0x2547b01: mov    rbx,rdi
    0x2547b04: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x2547b09: mov    rax,QWORD PTR [rip+0x15c7f78]        # 3b0fa88 <vtable for GameEffects::Requirements::PlotIsLake+0xc1850>
    0x2547b10: add    rax,0x10
    0x2547b14: mov    QWORD PTR [rbx],rax
    0x2547b17: pop    rbx
    0x2547b18: ret
    */
    throw "TODO: reconstruct 0x2547b00";
}
// XP2 pending 0x238e7c0
void c6::requirements::PlotIsLake::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238e7c0: ret
    */
    throw "TODO: reconstruct 0x238e7c0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsMountain
// XP2 pending 0x24371b0
c6::requirements::PlotIsMountain::~PlotIsMountain() {
    /* XP2 assembly
    0x24371b0: push   rbx
    0x24371b1: mov    rbx,rdi
    0x24371b4: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x24371b9: mov    rdi,rbx
    0x24371bc: pop    rbx
    0x24371bd: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24371b0";
}
// XP2 pending 0x25d90d0
c6::requirements::PlotIsMountain::PlotIsMountain() {
    /* XP2 assembly
    0x25d90d0: push   rbx
    0x25d90d1: mov    rbx,rdi
    0x25d90d4: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x25d90d9: mov    rax,QWORD PTR [rip+0x1531a70]        # 3b0ab50 <vtable for GameEffects::Requirements::PlotIsMountain+0xb36e8>
    0x25d90e0: add    rax,0x10
    0x25d90e4: mov    QWORD PTR [rbx],rax
    0x25d90e7: pop    rbx
    0x25d90e8: ret
    */
    throw "TODO: reconstruct 0x25d90d0";
}
// XP2 pending 0x23c7bb0
void c6::requirements::PlotIsMountain::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x23c7bb0: ret
    */
    throw "TODO: reconstruct 0x23c7bb0";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotIsOwnerCapitalContinent
// XP2 pending 0x24354e0
c6::requirements::PlotIsOwnerCapitalContinent::~PlotIsOwnerCapitalContinent() {
    /* XP2 assembly
    0x24354e0: push   rbx
    0x24354e1: mov    rbx,rdi
    0x24354e4: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x24354e9: mov    rdi,rbx
    0x24354ec: pop    rbx
    0x24354ed: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x24354e0";
}
// XP2 pending 0x25482e0
c6::requirements::PlotIsOwnerCapitalContinent::PlotIsOwnerCapitalContinent() {
    /* XP2 assembly
    0x25482e0: push   rbx
    0x25482e1: mov    rbx,rdi
    0x25482e4: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x25482e9: mov    rax,QWORD PTR [rip+0x15ce698]        # 3b16988 <vtable for GameEffects::Requirements::PlotIsOwnerCapitalContinent+0xc8650>
    0x25482f0: add    rax,0x10
    0x25482f4: mov    QWORD PTR [rbx],rax
    0x25482f7: pop    rbx
    0x25482f8: ret
    */
    throw "TODO: reconstruct 0x25482e0";
}
// XP2 pending 0x238e800
void c6::requirements::PlotIsOwnerCapitalContinent::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238e800: ret
    */
    throw "TODO: reconstruct 0x238e800";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotResourceClassTypeMatches
// XP2 pending 0x238f520
c6::requirements::PlotResourceClassTypeMatches::~PlotResourceClassTypeMatches() {
    /* XP2 assembly
    0x238f520: push   r15
    0x238f522: push   r14
    0x238f524: push   rbx
    0x238f525: mov    rbx,rdi
    0x238f528: mov    rax,QWORD PTR [rip+0x178cee9]        # 3b1c418 <vtable for GameEffects::Requirements::PlotResourceClassTypeMatches+0xed328>
    0x238f52f: add    rax,0x10
    0x238f533: mov    QWORD PTR [rbx],rax
    0x238f536: lea    r14,[rbx+0xb8]
    0x238f53d: mov    rdi,r14
    0x238f540: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238f545: mov    rdi,r14
    0x238f548: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238f54d: lea    rdi,[rbx+0xa0]
    0x238f554: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238f559: mov    rdi,rbx
    0x238f55c: pop    rbx
    0x238f55d: pop    r14
    0x238f55f: pop    r15
    0x238f561: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238f566: mov    r15,rax
    0x238f569: mov    rdi,r14
    0x238f56c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238f571: lea    rdi,[rbx+0xa0]
    0x238f578: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x238f57d: mov    rdi,rbx
    0x238f580: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238f585: mov    rdi,r15
    0x238f588: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238f520";
}
// XP2 pending 0x238f590
c6::requirements::PlotResourceClassTypeMatches::~PlotResourceClassTypeMatches() {
    /* XP2 assembly
    0x238f590: push   rbx
    0x238f591: mov    rbx,rdi
    0x238f594: call   1f6b980 <GameEffects::Requirements::PlotResourceClassTypeMatches::~PlotResourceClassTypeMatches()@plt>
    0x238f599: mov    rdi,rbx
    0x238f59c: pop    rbx
    0x238f59d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238f590";
}
// XP2 pending 0x238f250
void c6::requirements::PlotResourceClassTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238f250: ret
    */
    throw "TODO: reconstruct 0x238f250";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotResourceTagMatches
// XP2 pending 0x2435500
c6::requirements::PlotResourceTagMatches::~PlotResourceTagMatches() {
    /* XP2 assembly
    0x2435500: push   rbx
    0x2435501: mov    rbx,rdi
    0x2435504: mov    rax,QWORD PTR [rip+0x16e7cad]        # 3b1d1b8 <vtable for GameEffects::Requirements::PlotResourceTagMatches+0xced20>
    0x243550b: add    rax,0x10
    0x243550f: mov    QWORD PTR [rbx],rax
    0x2435512: lea    rdi,[rbx+0xa0]
    0x2435519: call   1f26280 <std::__1::basic_string<char, std::__1::char_traits<char>, std::__1::allocator<char> >::~basic_string()@plt>
    0x243551e: mov    rdi,rbx
    0x2435521: pop    rbx
    0x2435522: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    */
    throw "TODO: reconstruct 0x2435500";
}
// XP2 pending 0x2435530
c6::requirements::PlotResourceTagMatches::~PlotResourceTagMatches() {
    /* XP2 assembly
    0x2435530: push   rbx
    0x2435531: mov    rbx,rdi
    0x2435534: call   1e63d30 <GameEffects::Requirements::PlotResourceTagMatches::~PlotResourceTagMatches()@plt>
    0x2435539: mov    rdi,rbx
    0x243553c: pop    rbx
    0x243553d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435530";
}
// XP2 pending 0x254a590
c6::requirements::PlotResourceTagMatches::PlotResourceTagMatches() {
    /* XP2 assembly
    0x254a590: push   rbx
    0x254a591: mov    rbx,rdi
    0x254a594: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x254a599: mov    rax,QWORD PTR [rip+0x15d2c18]        # 3b1d1b8 <vtable for GameEffects::Requirements::PlotResourceTagMatches+0xced20>
    0x254a5a0: add    rax,0x10
    0x254a5a4: mov    QWORD PTR [rbx],rax
    0x254a5a7: xorps  xmm0,xmm0
    0x254a5aa: movups XMMWORD PTR [rbx+0xa0],xmm0
    0x254a5b1: mov    QWORD PTR [rbx+0xb0],0x0
    0x254a5bc: pop    rbx
    0x254a5bd: ret
    */
    throw "TODO: reconstruct 0x254a590";
}
// XP2 pending 0x238f690
void c6::requirements::PlotResourceTagMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238f690: ret
    */
    throw "TODO: reconstruct 0x238f690";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotResourceTypeMatches
// XP2 pending 0x238f820
c6::requirements::PlotResourceTypeMatches::~PlotResourceTypeMatches() {
    /* XP2 assembly
    0x238f820: push   r15
    0x238f822: push   r14
    0x238f824: push   rbx
    0x238f825: mov    rbx,rdi
    0x238f828: mov    rax,QWORD PTR [rip+0x1785651]        # 3b14e80 <vtable for GameEffects::Requirements::PlotResourceTypeMatches+0xe5cb0>
    0x238f82f: add    rax,0x10
    0x238f833: mov    QWORD PTR [rbx],rax
    0x238f836: lea    r14,[rbx+0xb8]
    0x238f83d: mov    rdi,r14
    0x238f840: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238f845: mov    rdi,r14
    0x238f848: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238f84d: lea    rdi,[rbx+0xa0]
    0x238f854: call   1fb89d0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x238f859: mov    rdi,rbx
    0x238f85c: pop    rbx
    0x238f85d: pop    r14
    0x238f85f: pop    r15
    0x238f861: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238f866: mov    r15,rax
    0x238f869: mov    rdi,r14
    0x238f86c: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238f871: lea    rdi,[rbx+0xa0]
    0x238f878: call   1fb89d0 <Types::Vector<GameCore::ResourceTypes, Types::LinearAlloc::Default<1u, 0u> >::~Vector()@plt>
    0x238f87d: mov    rdi,rbx
    0x238f880: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238f885: mov    rdi,r15
    0x238f888: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238f820";
}
// XP2 pending 0x238f890
c6::requirements::PlotResourceTypeMatches::~PlotResourceTypeMatches() {
    /* XP2 assembly
    0x238f890: push   rbx
    0x238f891: mov    rbx,rdi
    0x238f894: call   1f26300 <GameEffects::Requirements::PlotResourceTypeMatches::~PlotResourceTypeMatches()@plt>
    0x238f899: mov    rdi,rbx
    0x238f89c: pop    rbx
    0x238f89d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238f890";
}
// XP2 pending 0x238f810
void c6::requirements::PlotResourceTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238f810: ret
    */
    throw "TODO: reconstruct 0x238f810";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotResourceVisible
// XP2 pending 0x238fbf0
c6::requirements::PlotResourceVisible::~PlotResourceVisible() {
    /* XP2 assembly
    0x238fbf0: push   r15
    0x238fbf2: push   r14
    0x238fbf4: push   rbx
    0x238fbf5: mov    rbx,rdi
    0x238fbf8: mov    rax,QWORD PTR [rip+0x17811e1]        # 3b10de0 <vtable for GameEffects::Requirements::PlotResourceVisible+0xe1b30>
    0x238fbff: add    rax,0x10
    0x238fc03: mov    QWORD PTR [rbx],rax
    0x238fc06: lea    r14,[rbx+0xa0]
    0x238fc0d: mov    rdi,r14
    0x238fc10: call   1f63960 <GameCore::Message::Handle::Unsubscribe()@plt>
    0x238fc15: mov    rdi,r14
    0x238fc18: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238fc1d: mov    rdi,rbx
    0x238fc20: pop    rbx
    0x238fc21: pop    r14
    0x238fc23: pop    r15
    0x238fc25: jmp    1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238fc2a: mov    r15,rax
    0x238fc2d: mov    rdi,r14
    0x238fc30: call   1fb9748 <GameCore::Message::Handle::~Handle()@plt>
    0x238fc35: mov    rdi,rbx
    0x238fc38: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x238fc3d: mov    rdi,r15
    0x238fc40: call   1fcd1f0 <__clang_call_terminate>
    */
    throw "TODO: reconstruct 0x238fbf0";
}
// XP2 pending 0x238fc50
c6::requirements::PlotResourceVisible::~PlotResourceVisible() {
    /* XP2 assembly
    0x238fc50: push   rbx
    0x238fc51: mov    rbx,rdi
    0x238fc54: call   1e2bc10 <GameEffects::Requirements::PlotResourceVisible::~PlotResourceVisible()@plt>
    0x238fc59: mov    rdi,rbx
    0x238fc5c: pop    rbx
    0x238fc5d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x238fc50";
}
// XP2 pending 0x238fc80
void c6::requirements::PlotResourceVisible::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238fc80: ret
    */
    throw "TODO: reconstruct 0x238fc80";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotTerrainClassMatches
// XP2 pending 0x2435550
c6::requirements::PlotTerrainClassMatches::~PlotTerrainClassMatches() {
    /* XP2 assembly
    0x2435550: push   rbx
    0x2435551: mov    rbx,rdi
    0x2435554: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2435559: mov    rdi,rbx
    0x243555c: pop    rbx
    0x243555d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435550";
}
// XP2 pending 0x254bdf0
c6::requirements::PlotTerrainClassMatches::PlotTerrainClassMatches() {
    /* XP2 assembly
    0x254bdf0: push   rbx
    0x254bdf1: mov    rbx,rdi
    0x254bdf4: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x254bdf9: mov    rax,QWORD PTR [rip+0x15d09f0]        # 3b1c7f0 <vtable for GameEffects::Requirements::PlotTerrainClassMatches+0xce218>
    0x254be00: add    rax,0x10
    0x254be04: mov    QWORD PTR [rbx],rax
    0x254be07: pop    rbx
    0x254be08: ret
    */
    throw "TODO: reconstruct 0x254bdf0";
}
// XP2 pending 0x238fe20
void c6::requirements::PlotTerrainClassMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238fe20: push   rbx
    0x238fe21: mov    rbx,rdi
    0x238fe24: lea    rsi,[rip+0xb0d3f3]        # 2e9d21e <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7aee>
    0x238fe2b: call   1e9b9a0 <GameEffects::TypeInfo::CommonName(char const*)@plt>
    0x238fe30: lea    rsi,[rip+0xb0d3ff]        # 2e9d236 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7b06>
    0x238fe37: mov    rdi,rbx
    0x238fe3a: call   1e12a20 <GameEffects::TypeInfo::Description(char const*)@plt>
    0x238fe3f: lea    rsi,[rip+0xbf16f6]        # 2f8153c <typeinfo name for GameCore::Lua::IMap::lGetNeighborPlots(lua_State*)::$_1+0xd7c>
    0x238fe46: mov    rdi,rbx
    0x238fe49: call   1ee16c0 <GameEffects::TypeInfo::Argument(char const*)@plt>
    0x238fe4e: lea    rsi,[rip+0xb0d43f]        # 2e9d294 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7b64>
    0x238fe55: mov    rdi,rax
    0x238fe58: call   1e0be80 <GameEffects::TypeInfoArgument::Description(char const*)@plt>
    0x238fe5d: lea    rsi,[rip+0xb08879]        # 2e986dd <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x2fad>
    0x238fe64: mov    rdi,rax
    0x238fe67: call   1f9bcc0 <GameEffects::TypeInfoArgument::ArgumentType(char const*)@plt>
    0x238fe6c: lea    rsi,[rip+0xb0d43d]        # 2e9d2b0 <typeinfo name for GameEffects::Requirements::UnitPlotHasNationalPark::Test()::$_588+0x7b80>
    0x238fe73: mov    rdi,rax
    0x238fe76: call   1f41a90 <GameEffects::TypeInfoArgument::DatabaseKind(char const*)@plt>
    0x238fe7b: mov    rdi,rax
    0x238fe7e: pop    rbx
    0x238fe7f: jmp    1ea4c90 <GameEffects::TypeInfoArgument::IsRequired()@plt>
    */
    throw "TODO: reconstruct 0x238fe20";
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameEffects::Requirements::PlotTerrainTypeMatches
// XP2 pending 0x2435570
c6::requirements::PlotTerrainTypeMatches::~PlotTerrainTypeMatches() {
    /* XP2 assembly
    0x2435570: push   rbx
    0x2435571: mov    rbx,rdi
    0x2435574: call   1fa4eb0 <GameEffects::Requirements::PlotRequirement::~PlotRequirement()@plt>
    0x2435579: mov    rdi,rbx
    0x243557c: pop    rbx
    0x243557d: jmp    1e79f60 <operator delete(void*)@plt>
    */
    throw "TODO: reconstruct 0x2435570";
}
// XP2 pending 0x254c600
c6::requirements::PlotTerrainTypeMatches::PlotTerrainTypeMatches() {
    /* XP2 assembly
    0x254c600: push   rbx
    0x254c601: mov    rbx,rdi
    0x254c604: call   1e05bb0 <GameEffects::Requirements::PlotRequirement::PlotRequirement()@plt>
    0x254c609: mov    rax,QWORD PTR [rip+0x15c8650]        # 3b14c60 <vtable for GameEffects::Requirements::PlotTerrainTypeMatches+0xc6588>
    0x254c610: add    rax,0x10
    0x254c614: mov    QWORD PTR [rbx],rax
    0x254c617: pop    rbx
    0x254c618: ret
    */
    throw "TODO: reconstruct 0x254c600";
}
// XP2 pending 0x238ffc0
void c6::requirements::PlotTerrainTypeMatches::GetTypeInfo(GameEffects::TypeInfo & info) {
    /* XP2 assembly
    0x238ffc0: ret
    */
    throw "TODO: reconstruct 0x238ffc0";
}
#endif // XP2 scaffold
