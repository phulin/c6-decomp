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

#if 0 // XP2 scaffold
// GameCore::Map::Territory::Instance
public:
    // XP2 declaration 0x2d1f470
    Territory(const GameCore::Map::Territory::Instance &);
    // XP2 declaration 0x2d04130  stock constructor
    Territory();
    // XP2 declaration 0x2d04190
    ~Territory();
    // XP2 declaration 0x2d041b0  stock conditional
    void Initialize(uint iID, GameCore::TerrainClassTypes eType);
    // XP2 declaration 0x2d04280
    void Uninitialize();
    // XP2 declaration 0x2d04210  stock conditional
    void Reset();
    // No separate body
    void SetID(int);
    // XP2 declaration 0x2d04290  stock conditional
    void ChangeCentroid(const GameCore::PlotCoord & kDelta);
    // XP2 declaration 0x2ccf780
    const GameCore::PlotCoord & GetCentroid() const;
    // XP2 declaration 0x2d042c0  stock conditional
    void ChangePlotCount(int iChange);
    // No separate body
    int GetCoastalPlotCount() const;
    // XP2 declaration 0x2d042f0  stock conditional
    void ChangeCoastalPlotCount(int iChange);
    // No separate body
    int GetCoastalHillMountainCount() const;
    // XP2 declaration 0x2d04300  stock conditional
    void ChangeCoastalHillMountainCount(int iChange);
    // No separate body
    bool HasNoFlatCoast() const;
    // XP2 declaration 0x2ccf720
    int GetRiverEdgeCount() const;
    // XP2 declaration 0x2d04310  stock conditional
    void ChangeRiverEdgeCount(int iChange);
    // No separate body
    int GetNaturalWonderCount() const;
    // XP2 declaration 0x2ccf730
    int GetTotalNaturalWonders() const;
    // XP2 declaration 0x2d04320  stock conditional
    void ChangeNaturalWonderCount(int iChange);
    // XP2 declaration 0x2d04330
    int GetFeatureCount(GameCore::FeatureTypes eFeature) const;
    // XP2 declaration 0x2ccf760
    int GetTotalFeatures() const;
    // XP2 declaration 0x2d04370  stock conditional
    void ChangeFeatureCount(GameCore::FeatureTypes eFeature, int iChange);
    // XP2 declaration 0x2d043c0  stock conditional
    void SetIsLake(bool bIsLake);
    // XP2 declaration 0x2d043e0  stock conditional
    void SetIsSea(bool bIsSea);
    // XP2 declaration 0x2ccf770  stock game-access
    const GameCore::Map::Territory::Boundaries & GetBoundaries() const;
    // XP2 declaration 0x2d04400  stock conditional
    void SetBoundaries(const GameCore::Map::Territory::Boundaries & newBoundaries);
    // XP2 declaration 0x2d04410
    void GetTopAndBottomLatitudes(int * piTopLatitude, int * piBottomLatitude) const;
    // XP2 declaration 0x2d044f0
    int GetMaxLatitude() const;
    // XP2 declaration 0x2d04510
    int GetMinLatitude() const;
    // XP2 declaration 0x2d03fc0
    bool Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2d03e90
    bool Write(Serialization::OStream & saveTo) const;
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::Territory::Container
public:
    // XP2 declaration 0x2d1e1d0
    static const GameCore::Map::Territory::Container & Get();
    // XP2 declaration 0x2d1e1f0
    static const GameCore::Map::Territory::Container & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1e210  stock game-access
    static const GameCore::Map::Territory::Container & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2d1e250  stock game-access
    static GameCore::Map::Territory::Container & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1e270  stock game-access
    static GameCore::Map::Territory::Container & Edit(GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2d1e290
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2d1e300
    static GameCore::Map::Territory::Container * CreateComponent(GameCore::Map::IInstance * pkParent);
    // No separate body
    GameCore::Map::Instance & EditParent();
    // XP2 declaration 0x2d1e380
    Territories(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1e3e0
    // XP2 declaration 0x2d1e410
    virtual ~Territories();  // virtual slot 0
    // XP2 declaration 0x2d1e9d0
    virtual bool Read(Serialization::IStream & loadFrom, uint uiBlockSize);  // virtual slot 9
    // XP2 declaration 0x2d1ea10
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 10
    // XP2 declaration 0x2ccef60  stock game-access
    int GetCount() const;
    // XP2 declaration 0x2d1e430
    int GetLandCount() const;
    // XP2 declaration 0x2d1e4e0
    int GetCountOfSize(int iPlotCount, bool bMustBeLand) const;
    // XP2 declaration 0x2d1e5c0
    const GameCore::Map::Territory::Instance * Get(GameCore::Map::Territory::IDType iID) const;
    // XP2 declaration 0x2d1e5d0
    GameCore::Map::Territory::Instance * Get(GameCore::Map::Territory::IDType iID);
    // XP2 declaration 0x2d1e5e0  stock conditional
    GameCore::Map::Territory::Instance * Add();
    // XP2 declaration 0x2d1e610
    void Remove(GameCore::Map::Territory::IDType iID);
    // XP2 declaration 0x2d1ea50  stock game-access
    const GameCore::Map::Territory::Instance * GetAtPlot(int iPlotIndex) const;
    // XP2 declaration 0x2d1eaa0  stock game-access
    const GameCore::Map::Territory::Instance * GetAtPlot(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2d1e620
    const GameCore::Map::Territory::Instance * First(int * pIterIdx, bool bRev) const;
    // XP2 declaration 0x2d1e640
    GameCore::Map::Territory::Instance * First(int * pIterIdx, bool bRev);
    // XP2 declaration 0x2d1e660
    const GameCore::Map::Territory::Instance * Next(int * pIterIdx, bool bRev) const;
    // XP2 declaration 0x2d1e680
    GameCore::Map::Territory::Instance * Next(int * pIterIdx, bool bRev);
    // XP2 declaration 0x2d1e6a0
    const GameCore::Map::Territory::Instance * FindLargest(bool bCheckWater) const;
    // XP2 declaration 0x2d1e770
    int GetSizeNthSmallest(int n, bool bMustBeLand);
    // No separate body
    const GameCore::Map::Territory::TerritoryArray & GetTerritorys() const;
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::Terrain::Manager
public:
    // XP2 declaration 0x2df3290
    // XP2 declaration 0x2df3300
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2deda20  stock game-access
    static const GameCore::Map::Terrain::Manager & Get();
    // XP2 declaration 0x2deda40
    static const GameCore::Map::Terrain::Manager & Get(const GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2deda60
    static const GameCore::Map::Terrain::Manager & Get(const GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2deda80  stock game-access
    static GameCore::Map::Terrain::Manager & Edit();
    // XP2 declaration 0x2dedaa0
    static GameCore::Map::Terrain::Manager & Edit(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2dedac0
    static GameCore::Map::Terrain::Manager & Edit(GameCore::Map::IInstance & kParent);
    // XP2 declaration 0x2dedae0
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2dedb50
    static GameCore::Map::Terrain::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    // No separate body
    GameCore::XP2::Map::Instance & EditParent();
    // XP2 declaration 0x2defea0
    Manager(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2df0190
    virtual bool Read(Serialization::IStream & loadFrom, uint uiBlockSize);  // virtual slot 9
    // XP2 declaration 0x2df02b0
    virtual bool Write(Serialization::OStream & saveTo) const;  // virtual slot 10
    // XP2 declaration 0x2bd7ac0
    void ClearCoastalFlooding(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x2ccea80
    void ClearCoastalFlooding(const GameCore::Player::CityID kCityID);
    // XP2 declaration 0x2df1450
    bool FillCache(int iPlotIndex, GameCore::Map::Reflection::CoastalLowLand1 * pOut) const;
#endif // XP2 scaffold
};

void ShuffleArray(std::span<Id> values, Random&);
void MakeShuffledArray(std::span<Id> values, Random&);

struct FeatureParam {
    Id type, direction;
    explicit FeatureParam(Id type);
    FeatureParam(Id type, Id direction);

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::Builder::FeatureParam
public:
    // XP2 declaration 0x2d45630
    FeatureParam();
#endif // XP2 scaffold
};

struct FeatureCheckOptions {
    bool check_multi_tiled, ignore_existing;
    FeatureCheckOptions();
    explicit FeatureCheckOptions(bool check_multi_tiled);
    FeatureCheckOptions(bool check_multi_tiled, bool ignore_existing);

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::Builder::FeatureCheckOptions
public:
    // No separate body
    FeatureCheckOptions(c6::terrain::FeatureCheckOptions::IgnoreExistingFeature);
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Map::Continent::Instance
public:
    // XP2 declaration 0x2d01810
    Continent();
    // XP2 declaration 0x2d01830
    ~Continent();
    // XP2 declaration 0x2d01840
    void Initialize(int iID, bool bWater);
    // No separate body
    void SetID(int);
    // No separate body
    int GetID() const;
    // No separate body
    int GetPlotCount() const;
    // No separate body
    unsigned int GetFertility() const;
#endif // XP2 scaffold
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

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled
namespace GameCore::Map::Terrain {
class Builder::FeatureCheckOptions::CheckMultiTiled {
public:
    GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::Value bValue;  // offset 0x0
private:
    enum class Value : bool { False = 0, True = -1, };
public:
    // XP2 declaration 0x2cce6d0
    CheckMultiTiled(GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled::Value eValue);
    // XP2 declaration 0x2d19c90
    operator bool() const;
    // XP2 declaration 0x2cce670
    GameCore::Map::Terrain::Builder::FeatureCheckOptions::CheckMultiTiled & operator=(bool bState);
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature
namespace GameCore::Map::Terrain {
class Builder::FeatureCheckOptions::IgnoreExistingFeature {
public:
    GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::Value bValue;  // offset 0x0
private:
    enum class Value : bool { False = 0, True = -1, };
public:
    // XP2 declaration 0x2cce6e0
    IgnoreExistingFeature(GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature::Value eValue);
    // XP2 declaration 0x2d19bb0
    operator bool() const;
    // XP2 declaration 0x2cce660
    GameCore::Map::Terrain::Builder::FeatureCheckOptions::IgnoreExistingFeature & operator=(bool bState);
};
}
#endif // XP2 scaffold
