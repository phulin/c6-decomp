#pragma once

#include "c6/plot_yield/plot_yield.hpp"

namespace c6::plot_effects {

using plot_yield::CityState;
using plot_yield::Hash;
using plot_yield::Index;
using plot_yield::Player;
using plot_yield::Property;
using plot_yield::Rules;

// Definition references resolved by the argument processor. Numeric arguments
// still have their signed Q8 values.
struct Arguments {
    Index amount_q8 = 0, scaling_factor_q8 = 100 * 256;
    Index yield = -1, terrain = -1, improvement = -1, person_class = -1, resource = -1;
    std::string key{};
    Index tiles_required_q8 = 256, district = -1, feature = -1;
};

struct PlotTarget {
    Rules* rules = nullptr;
    std::function<PlotCoord()> location{}; // Empty when the object lacks IPlotInterface.
    std::function<Property()> create_map{}; // Empty uses the standard typed map.
};

struct AdjustImprovementProperty {
    Hash key = 0;
    Index amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(const PlotTarget&) const;
    bool Remove(const PlotTarget&) const;

};

struct GrantImprovementAdjacentYields {
    Index scaling_factor = 100;
    bool Initialize(const Arguments&);
    bool Apply(const PlotTarget&) const;
    bool Remove(const PlotTarget&) const;

};

struct AdjustCityYieldPerFlood {
    Index yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

};

struct AdjustTerrainYieldFromAdjacentImprovements {
    Index terrain = -1, improvement = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

};

struct AdjustCityYieldPerTerrainClassCitiesImprovement {
    Index yield = -1, improvement = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

};

struct AdjustPlayerYieldChangePerEarnedGreatPersonClassOnResource {
    Index person_class = -1, resource = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(Player&) const;
    bool Remove(Player&) const;

};

struct AdjustImprovementValidTerrain {
    Index terrain = -1, improvement = -1;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

};

struct AdjustCityAllowedImprovement {
    Index improvement = -1;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

};

struct ImprovementAdjacency {
    Index improvement = -1, district = -1, yield = -1, tiles_required = 1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

};

struct DistrictAdjacency {
    Index district = -1, yield = -1, tiles_required = 1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

};

struct FeatureAdjacency {
    Index feature = -1, district = -1, yield = -1, tiles_required = 1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

};

struct RiverAdjacency {
    Index district = -1, yield = -1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

};

struct TerrainAdjacency {
    Index district = -1, terrain = -1, yield = -1, tiles_required = 1, amount = 0;
    bool Initialize(const Arguments&);
    bool Apply(CityState&) const;
    bool Remove(CityState&) const;

};

} // namespace c6::plot_effects
