#pragma once

#include "c6/harvest.hpp"
#include "c6/map_turn.hpp"
#include "c6/wonders.hpp"

namespace c6::terrain {

using builder::Hash;
using builder::Id;
using builder::Plot;

struct FeatureParam {
    Id type, direction;
    explicit FeatureParam(Id type);
    FeatureParam(Id type, Id direction);
};

struct FeatureCheckOptions {
    bool check_multi_tiled = true, ignore_existing = false;
};

// Parallel to plot_yield::Definitions::features. Reference lists use collection
// indices, with -1 for an unresolved row.
struct Feature {
    Id tiles = 1;
    bool lake = false, volcano = false, follow_rules_in_wb = false;
    bool no_coast = false, coast = false, no_river = false, requires_river = false;
    bool no_adjacent_features = false;
    Id max_distance_land = 0, min_distance_land = 0, min_distance_wonder = 0;
    std::vector<Id> adjacent_terrains{}, adjacent_features{}, not_adjacent_terrains{};
    std::vector<Id> not_near_features{}, valid_terrains{};
    std::string custom_placement{};
};

struct Edges {
    // Each plot stores only edges in directions 1, 2, 3. Crossing masks cover all six.
    std::uint8_t rivers = 0, cliffs = 0;
    std::int8_t river_count = 0, river_crossings = 0, cliff_crossings = 0;
    [[nodiscard]] bool IsRiverCrossing(Id direction) const;
};

struct Builder {
    harvest::World& world;
    const wonders::World& land;
    std::vector<Feature> features{};
    std::map<Id, Edges> edges{};
    Id land_plots = 0;
    std::map<Id, Id> area_river_edges{};
    bool world_builder_active = false;
    float avoid_feature_max_multiplier = 0.004f;
    Id avoid_feature_max_threshold = 24;
    // Zero falls back to shape rules. One accepts, other nonzero results reject.
    std::function<Id(const Plot&, Id, const std::string&, std::vector<Id>&)> custom_placement{};
    std::function<void(Hash, PlotCoord, Id, PlotCoord)> edge_report{};
    world::Volcanoes* volcanoes = nullptr;
    std::map<Id, std::pair<bool, Hash>> volcano_by_plot{}; // Wonder flag and vector index.
    std::function<void(world::Volcano&)> store_volcano_data{};
    std::function<std::uint16_t()> allocate_layout{};

    [[nodiscard]] bool IsRiverSide(const Plot&) const;
    [[nodiscard]] bool IsRiverAdjacent(const Plot&) const;
    [[nodiscard]] bool NaturalWonderDistanceCheck(const Plot&, Id feature) const;
    [[nodiscard]] bool IsNearFeature(const Plot&, Id feature) const;
    [[nodiscard]] bool CanHaveFeature(const Plot&, Id feature) const;
    [[nodiscard]] bool CanHaveFeature(const Plot&, FeatureParam, FeatureCheckOptions) const;
    [[nodiscard]] bool CanHaveMultiTiled(const Plot&, FeatureParam, FeatureCheckOptions) const;
    [[nodiscard]] bool GetMultiTileFeaturePlotList(const Plot&, FeatureParam, FeatureCheckOptions,
                                                  std::vector<Id>&) const;
    [[nodiscard]] bool TwoAdjacent(PlotCoord, FeatureParam, FeatureCheckOptions, std::vector<Id>&) const;
    [[nodiscard]] bool ThreeAdjacent(PlotCoord, FeatureParam, FeatureCheckOptions, std::vector<Id>&) const;
    [[nodiscard]] bool ThreeTriangle(PlotCoord, FeatureParam, FeatureCheckOptions, std::vector<Id>&) const;
    [[nodiscard]] bool FourL(PlotCoord, FeatureParam, FeatureCheckOptions, std::vector<Id>&) const;
    [[nodiscard]] bool FourParallelogram(PlotCoord, FeatureParam, FeatureCheckOptions, std::vector<Id>&) const;
    [[nodiscard]] bool HasAdjacentLake(const std::vector<Id>&) const;

    void UpdateRiverCrossing(const Plot&, Id direction);
    void UpdateRiverCrossing(const Plot&);
    void UpdateCliffCrossing(const Plot&, Id direction);
    void UpdateCliffCrossing(const Plot&);
    bool ApplyTerrainType(const Plot*, Id terrain);
    void SetTerrainType(const Plot*, Id terrain);

    void AddVolcano(Id plot);
    void AddNaturalWonderVolcano(const std::vector<Id>&, Id feature);
    void OnFeatureChanged(Id plot, Id feature, Id previous);
    void OnFeatureChanged(const std::vector<Id>&, Id feature, Id previous);
    bool SetMultiTiledFeatureType(const std::vector<Id>&, FeatureParam);
    bool SetMultiTiledFeatureType(const Plot&, FeatureParam);
    bool ApplyFeatureType(const Plot&, FeatureParam, Hash position);
    bool SetFeatureType(const Plot&, Id feature, Id direction);
    bool SetFeatureType(const Plot&, FeatureParam);
    bool SetFeatureType(Id x, Id y, FeatureParam);

private:
    void ClearEdges(const Plot&, bool rivers);
    [[nodiscard]] Id FindFeature(Id key) const;
};

} // namespace c6::terrain
