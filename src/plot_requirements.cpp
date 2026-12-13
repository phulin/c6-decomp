#include "c6/plot_requirements.hpp"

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
    else return false;
    system.leaf_types[type] = std::move(factory);
    return true;
}

} // namespace c6::requirements
