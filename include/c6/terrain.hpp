#pragma once

#include "c6/harvest.hpp"
#include "c6/map_turn.hpp"
#include "c6/wonders.hpp"

#include <optional>
#include <span>
#include <variant>

namespace c6::climate { struct Manager; }

namespace c6::terrain {

using builder::Hash;
using builder::Id;
using builder::Plot;

enum class TerrainClass { other, mountain, desert, water };

struct Territory {
    Id id;
    TerrainClass primary;
    Id plots;
    bool lake = false, sea = false;
    std::string name{};
    [[nodiscard]] Id GetID() const;
    [[nodiscard]] TerrainClass GetPrimaryTerrainClass() const;
    [[nodiscard]] Id GetPlotCount() const;
    [[nodiscard]] bool IsLake() const;
    [[nodiscard]] bool IsSea() const;
    [[nodiscard]] const std::string& GetName() const;
    void SetName(const std::string&);
};

struct Territories {
    const Map& map;
    std::map<std::uint16_t, Territory> entries{}; // By recycled slot.
    std::vector<Id> by_plot{};
    void Initialize();
    void Uninitialize();
    void Reset();
    [[nodiscard]] const Map& GetParent() const;
    Territory* Find(Id id);
    Territory* EditAtPlot(Id plot);
    Territory* EditAtPlot(PlotCoord location);
    void SetAtPlot(Id plot, const Territory&);
    void SetAtPlot(PlotCoord location, const Territory&);
};

struct NamedTerritory {
    Id type, territory;
    Hash civilization;
    std::string custom_name{};
};

struct NamePool {
    struct Link {
        std::optional<Hash> civilization;
        std::optional<Id> type;
    };
    struct Definition {
        Id type;
        std::string name;
        std::vector<std::optional<Hash>> civilizations{};
    };
    std::vector<Link> links{};
    std::vector<Definition> definitions{};
};

struct LabelThresholds {
    Id mountain, desert, lake, sea, ocean;
};

[[nodiscard]] bool IsNamedTerritoryInList(std::span<const NamedTerritory>, Id type);
[[nodiscard]] bool IsNameUsable(std::span<const std::optional<Hash>> links,
                                std::span<const Hash> ever_alive_majors, Hash civilization);

struct Manager {
    // The existing climate component holds the live lowland model and handler.
    climate::Manager& lowlands;
    [[nodiscard]] const climate::Manager& GetCoastalLowlands() const;
    [[nodiscard]] climate::Manager& EditCoastalLowlands();
    void FloodCoast(Id type, Id event);
    void SubmergeCoast(Id type, Id event);

    const Map* parent = nullptr;
    // The host resolves the map size and its XP2 thresholds. Missing joins skip discovery.
    std::optional<LabelThresholds> thresholds{};
    std::vector<Hash> ever_alive_major_civs{};
    NamePool desert_names{}, mountain_names{}, lake_names{}, ocean_names{}, sea_names{};
    std::vector<NamedTerritory> deserts{}, mountains{}, lakes{}, oceans{}, seas{};

    void Initialize(const Map*);
    void Uninitialize();
    void Reset();
    [[nodiscard]] const Map* GetParent() const;
    [[nodiscard]] bool IsDesertInGame(Id type) const;
    [[nodiscard]] bool IsMountainInGame(Id type) const;
    [[nodiscard]] bool IsLakeInGame(Id type) const;
    [[nodiscard]] bool IsOceanInGame(Id type) const;
    [[nodiscard]] bool IsSeaInGame(Id type) const;
    [[nodiscard]] Id ChooseDesertName(Hash civilization, Random& gameplay) const;
    [[nodiscard]] Id ChooseMountainName(Hash civilization, Random& gameplay) const;
    [[nodiscard]] Id ChooseLakeName(Hash civilization, Random& gameplay) const;
    [[nodiscard]] Id ChooseOceanName(Hash civilization, Random& gameplay) const;
    [[nodiscard]] Id ChooseSeaName(Hash civilization, Random& gameplay) const;
    void DiscoverTerritory(Territory&, Id plot, Hash civilization, Random& gameplay);
};

void ShuffleArray(std::span<Id> values, Random&);
void MakeShuffledArray(std::span<Id> values, Random&);

struct FeatureParam {
    Id type, direction;
    explicit FeatureParam(Id type);
    FeatureParam(Id type, Id direction);
};

struct FeatureCheckOptions {
    bool check_multi_tiled, ignore_existing;
    FeatureCheckOptions();
    explicit FeatureCheckOptions(bool check_multi_tiled);
    FeatureCheckOptions(bool check_multi_tiled, bool ignore_existing);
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
    // Flow bytes for the local east, southeast and southwest edges.
    std::array<std::int8_t, 3> flow{-1, -1, -1};
    // Reflected flags are independent of the definition and neighbor queries.
    bool hills = false, adjacent_to_land = false;
    [[nodiscard]] bool IsRiverCrossing(Id direction) const;
};

struct Boundaries {
    Id north, south, east, west;
    Boundaries();
    bool operator==(const Boundaries&) const = default;
};

struct Continent {
    Id type = -1;
    Boundaries boundaries{};
    Id plots = 0;
    Hash fertility = 0;
    Id id = -1;
    [[nodiscard]] Id GetContinentType() const;
    void SetContinentType(Id);
    void ChangePlotCount(Id);
    void ChangeFertility(Hash);
    [[nodiscard]] const Boundaries& GetBoundaries() const;
    void SetBoundaries(const Boundaries&);
};

struct Areas {
    struct Area { Id plots; bool water; };
    std::vector<Area> entries{};
    [[nodiscard]] Id GetCountOfSize(Id minimum, bool land_only) const;
    static bool LargerFirst(Id lhs, Id rhs);
    [[nodiscard]] Id GetSizeNthSmallest(Id rank, bool land_only) const;
};

struct WaterSearch {
    static constexpr Id sea = 1, lake = 2, shallow = 4, deep = 8;
    static constexpr Id defer_lake = 16, skip_sea = 32;
    const Plot* first_lake = nullptr;
    const Plot* first_sea = nullptr;
};

[[nodiscard]] bool ContainsIndex(Id index, std::span<const Id> plots);
void ShuffleContinents(std::span<Id> values, Random&);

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

    std::vector<Continent> continents{};
    Areas areas{};
    std::map<Id, PlotCoord> landmass_centroids{};
    std::function<void()> recalculate_regions{};
    std::function<void(Id, Id, std::span<Id>)> build_continents{};
    [[nodiscard]] Continent* GetContinentInUse(Id type);
    Continent* AddContinentInUse(Id type);
    void SetContinentType(const Plot&, Id type);
    void VisitContinent(const Plot&, Id& result) const;
    [[nodiscard]] Id FindClosestPrimaryContinent(PlotCoord centroid,
        std::span<const std::pair<Id, Id>> landmass_continents) const;
    [[nodiscard]] Id GetClosestContinentType(PlotCoord) const;
    void VisitWater(const Plot&, Id options, WaterSearch&) const;
    [[nodiscard]] PlotCoord GetClosestWater(PlotCoord, Id options, Id maximum) const;
    void AnalyzeChokepoints();
    void StampContinents(Id count, std::span<const Id> definitions);
    void StampContinentsByArea(Id count, Id minimum, std::span<Id> types);

    [[nodiscard]] Random& GetRandom() const;
    [[nodiscard]] const Plot* GetInlandCorner(const Plot&) const;
    [[nodiscard]] bool HasCoastAtSECorner(const Plot&) const;
    [[nodiscard]] Id GetFractalFlags() const;

    [[nodiscard]] bool IsRiverSide(const Plot&) const;
    [[nodiscard]] bool IsRiverAdjacent(const Plot&) const;
    [[nodiscard]] bool NaturalWonderDistanceCheck(const Plot&, Id feature) const;
    [[nodiscard]] bool IsNearFeature(const Plot&, Id feature) const;
    [[nodiscard]] bool CanHaveFeature(const Plot&, Id feature) const;
    [[nodiscard]] bool CanHaveFeature(const Plot&, FeatureParam, FeatureCheckOptions) const;
    [[nodiscard]] bool CanHaveMultiTiled(const Plot&, FeatureParam, FeatureCheckOptions) const;
    [[nodiscard]] bool GetFeaturePlacementPlotList(Id x, Id y, FeatureParam, FeatureCheckOptions,
                                                   std::vector<Id>&) const;
    [[nodiscard]] bool GetFeaturePlacementPlotList(const Plot&, FeatureParam, FeatureCheckOptions,
                                                   std::vector<Id>&) const;
    [[nodiscard]] bool GetFeaturePlotList(Id x, Id y, std::vector<Id>&) const;
    [[nodiscard]] bool GetFeaturePlotList(const Plot&, std::vector<Id>&) const;
    [[nodiscard]] bool GetMultiTileFeaturePlotList(const Plot&, FeatureParam, FeatureCheckOptions,
                                                  std::vector<Id>&) const;
    [[nodiscard]] bool TwoAdjacent(PlotCoord, FeatureParam, FeatureCheckOptions, std::vector<Id>&) const;
    [[nodiscard]] bool ThreeAdjacent(PlotCoord, FeatureParam, FeatureCheckOptions, std::vector<Id>&) const;
    [[nodiscard]] bool ThreeTriangle(PlotCoord, FeatureParam, FeatureCheckOptions, std::vector<Id>&) const;
    [[nodiscard]] bool FourL(PlotCoord, FeatureParam, FeatureCheckOptions, std::vector<Id>&) const;
    [[nodiscard]] bool FourParallelogram(PlotCoord, FeatureParam, FeatureCheckOptions, std::vector<Id>&) const;
    // One concrete direction, as tried by each of the shape searches.
    [[nodiscard]] bool TryTwoAdjacent(PlotCoord, FeatureParam, FeatureCheckOptions, std::vector<Id>&) const;
    [[nodiscard]] bool TryThreeAdjacent(PlotCoord, FeatureParam, FeatureCheckOptions, std::vector<Id>&) const;
    [[nodiscard]] bool TryThreeTriangle(PlotCoord, FeatureParam, FeatureCheckOptions, std::vector<Id>&) const;
    [[nodiscard]] bool TryFourL(PlotCoord, FeatureParam, FeatureCheckOptions, std::vector<Id>&) const;
    [[nodiscard]] bool TryFourParallelogram(PlotCoord, FeatureParam, FeatureCheckOptions, std::vector<Id>&) const;
    [[nodiscard]] bool HasAdjacentLake(const std::vector<Id>&) const;

    void SendRiverChangedEvent(const Plot&, Id direction, bool added) const;
    void SetNEOfRiver(const Plot&, bool present, Id flow);
    void SetWOfRiver(const Plot&, bool present, Id flow);
    void SetNWOfRiver(const Plot&, bool present, Id flow);
    void SendCliffChangedEvent(const Plot&, Id direction, bool added) const;
    void SetNEOfCliff(const Plot&, bool present);
    void SetWOfCliff(const Plot&, bool present);
    void SetNWOfCliff(const Plot&, bool present);
    void SetCliffOnEdge(const Plot*, Id direction, bool present);
    void UpdateRiverCrossing(const Plot&, Id direction);
    void UpdateRiverCrossing(const Plot&);
    void UpdateCliffCrossing(const Plot&, Id direction);
    void UpdateCliffCrossing(const Plot&);
    bool ApplyTerrainType(const Plot*, Id terrain);
    void SetTerrainType(const Plot*, Id terrain);
    void SetTerrainType(Id x, Id y, Id terrain);
    void SetTerrainType(const Plot*, Id terrain, Id continent);
    void SetTerrainType(Id x, Id y, Id terrain, Id continent);

    using VolcanoAt = std::variant<std::monostate, const world::Volcano*, const world::NaturalWonderVolcano*>;
    [[nodiscard]] VolcanoAt GetVolcanoAt(Id plot) const;
    [[nodiscard]] bool IsVolcano(Id plot) const;
    [[nodiscard]] bool IsVolcanoInGame(Id type) const;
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
    bool SetFeatureType(Id x, Id y, Id type, Id direction);

private:
    void ReportTerrain(const Plot&, Id terrain) const;
    void SetRiver(const Plot&, Id direction, bool present, Id flow);
    void SetCliff(const Plot&, Id direction, bool present);
    void ClearEdges(const Plot&, bool rivers);
    [[nodiscard]] Id FindFeature(Id key) const;
};

struct Discovery {
    Builder& builder;
    Manager& terrain;
    map_turn::RiverManager& rivers;
    Territories& territories;
    NamePool volcano_names{};
    std::function<void(initialization::StartingUnit&, Id plot)> unit_volcano{};
    std::function<void(Hash, PlotCoord, Id player)> report{};

    [[nodiscard]] Id ChooseVolcanoName(Hash civilization) const;
    void DiscoverVolcano(Id plot, Hash civilization);
    void OnPlotVisibilityChanged(const Plot&, Id player, NotificationTarget source, Id origin, bool first);
};

// Script operations after argument conversion. River membership is separate
// from the edge flags, even for a repeated edit of the same edge.
struct RiverEdits {
    Builder& builder;
    map_turn::RiverManager& rivers;
    void SetNEOfRiver(const Plot&, bool present, Id flow, std::optional<Id> river = {});
    void SetWOfRiver(const Plot&, bool present, Id flow, std::optional<Id> river = {});
    void SetNWOfRiver(const Plot&, bool present, Id flow, std::optional<Id> river = {});

private:
    void UpdateMembership(const Plot&, map_turn::RiverDirection, bool present, std::optional<Id> river);
};

} // namespace c6::terrain
