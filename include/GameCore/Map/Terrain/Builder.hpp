#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Game/WorldTurn.hpp"
#include "GameCore/Map/Terrain/CoastalLowlandDataHandler.hpp"
#include "GameCore/Map/Terrain/Desert.hpp"
#include "GameCore/Map/Terrain/MountainRange.hpp"
#include "GameCore/Map/Terrain/NamedTerritory.hpp"

#include "GameCore/Unit/Operations/HarvestResource.hpp"
#include "GameCore/Map/Feature/Manager.hpp"
#include "GameCore/City/BuildQueue/Wonders.hpp"

#include <iosfwd>
#include <optional>
#include <span>
#include <variant>

namespace Simulation { struct CityStream; }
namespace GameCore::Game::Climate { struct Manager; }

namespace Simulation::Terrain {

using Builder::Hash;
using Builder::Id;
using Builder::Plot;

enum class TerrainClass { none = -1, other, mountain, desert, water };

struct TerritoryStream {
    const GameCore::AI::ValueManager& defs;
    std::span<const Hash> classes; // In resolved TerrainClass order.
    const CityStream& text;

    [[nodiscard]] Id FeatureHashToIndex(Hash) const;
    bool WriteFeatureCounts(std::ostream&, std::span<const Id>) const;
    bool ReadFeatureCounts(std::istream&, std::span<Id>) const;
    [[nodiscard]] Id ClassHashToIndex(Hash) const;
    [[nodiscard]] Hash ClassIndexToHash(Hash) const;
    void WriteIndexToHash(std::ostream&, Hash) const;
    std::ostream& WriteClass(std::ostream&, TerrainClass) const;
    std::istream& ReadClass(std::istream&, TerrainClass&) const;
};

struct TerritoryBoundaries {
    Id north, south, east, west;
    TerritoryBoundaries();
    bool operator==(const TerritoryBoundaries&) const = default;
};

struct Territory {
    Id id = -1;
    TerrainClass primary = TerrainClass::none;
    Id plots = 0, coastal = 0, coastal_rough = 0, river_edges = 0;
    Id natural_wonders = 0, total_features = 0;
    bool lake = false, sea = false;
    std::vector<Id> feature_counts{};
    TerritoryBoundaries boundaries{};
    PlotCoord sum = PlotCoord::Default(), centroid = PlotCoord::Default();
    SavedText name{};

    bool Read(std::istream&, const TerritoryStream&);
    bool Write(std::ostream&, const TerritoryStream&) const;
    Territory();
    Territory(const Territory&);
    ~Territory();
    void Initialize(std::uint32_t id, TerrainClass, const GameCore::AI::ValueManager&);
    void Uninitialize(const GameCore::AI::ValueManager&);
    void Reset(const GameCore::AI::ValueManager&);
    void ChangeCentroid(const PlotCoord&);
    [[nodiscard]] const PlotCoord& GetCentroid() const;
    void ChangePlotCount(Id delta);
    void ChangeCoastalPlotCount(Id delta);
    void ChangeCoastalHillMountainCount(Id delta);
    [[nodiscard]] Id GetRiverEdgeCount() const;
    void ChangeRiverEdgeCount(Id delta);
    [[nodiscard]] Id GetTotalNaturalWonders() const;
    void ChangeNaturalWonderCount(Id delta);
    [[nodiscard]] Id GetFeatureCount(Id feature) const;
    [[nodiscard]] Id GetTotalFeatures() const;
    void ChangeFeatureCount(Id feature, Id delta);
    void SetIsLake(bool);
    void SetIsSea(bool);
    [[nodiscard]] const TerritoryBoundaries& GetBoundaries() const;
    void SetBoundaries(const TerritoryBoundaries&);
    void GetTopAndBottomLatitudes(const GameCore::Map::IInstance&, Id* top, Id* bottom) const;
    [[nodiscard]] Id GetMaxLatitude(const GameCore::Map::IInstance&) const;
    [[nodiscard]] Id GetMinLatitude(const GameCore::Map::IInstance&) const;
    [[nodiscard]] Id GetID() const;
    [[nodiscard]] TerrainClass GetPrimaryTerrainClass() const;
    [[nodiscard]] Id GetPlotCount() const;
    [[nodiscard]] bool IsLake() const;
    [[nodiscard]] bool IsSea() const;
    [[nodiscard]] const std::string& GetName() const;
    void SetName(const std::string&);

};

}

namespace GameCore::Map::Territory {

struct Container {
    const GameCore::Map::IInstance& map;
    std::map<std::uint16_t, Simulation::Terrain::Territory> entries{}; // By recycled slot.
    std::vector<Simulation::Terrain::Id> by_plot{};
    std::vector<std::uint16_t> recycled{};
    Simulation::Terrain::Hash serial = 0;
    Simulation::Terrain::Id next_slot = 0;

    explicit Container(const GameCore::Map::IInstance&);
    static const Container& Get(const Simulation::Initialization::Initializer&);
    static const Container& Get(const GameCore::Map::Instance*);
    static const Container& Get(const GameCore::Map::Instance&);
    static Container& Edit(GameCore::Map::Instance*);
    static Container& Edit(GameCore::Map::Instance&);
    [[nodiscard]] Simulation::Terrain::Id GetCount() const;
    [[nodiscard]] Simulation::Terrain::Id GetLandCount() const;
    [[nodiscard]] Simulation::Terrain::Id GetCountOfSize(Simulation::Terrain::Id minimum, bool land_only) const;
    [[nodiscard]] const Simulation::Terrain::Territory* Get(Simulation::Terrain::Id) const;
    [[nodiscard]] Simulation::Terrain::Territory* Get(Simulation::Terrain::Id);
    Simulation::Terrain::Territory* Add();
    void Remove(Simulation::Terrain::Id);
    [[nodiscard]] const Simulation::Terrain::Territory* GetAtPlot(Simulation::Terrain::Id) const;
    [[nodiscard]] const Simulation::Terrain::Territory* GetAtPlot(Simulation::PlotCoord) const;
    const Simulation::Terrain::Territory* First(Simulation::Terrain::Id& cursor, bool reverse) const;
    Simulation::Terrain::Territory* First(Simulation::Terrain::Id& cursor, bool reverse);
    const Simulation::Terrain::Territory* Next(Simulation::Terrain::Id& cursor, bool reverse) const;
    Simulation::Terrain::Territory* Next(Simulation::Terrain::Id& cursor, bool reverse);
    [[nodiscard]] const Simulation::Terrain::Territory* FindLargest(bool water) const;
    [[nodiscard]] Simulation::Terrain::Id GetSizeNthSmallest(Simulation::Terrain::Id n, bool must_be_land);
    void Initialize();
    void Uninitialize();
    void Reset();
    [[nodiscard]] const GameCore::Map::IInstance& GetParent() const;
    const Simulation::Terrain::Territory* Find(Simulation::Terrain::Id id) const;
    Simulation::Terrain::Territory* EditAtPlot(Simulation::Terrain::Id plot);
    Simulation::Terrain::Territory* EditAtPlot(Simulation::PlotCoord location);
    void SetAtPlot(Simulation::Terrain::Id plot, const Simulation::Terrain::Territory&);
    void SetAtPlot(Simulation::PlotCoord location, const Simulation::Terrain::Territory&);

public:
    // XP2 declaration 0x2d1e290
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    // XP2 declaration 0x2d1e300
    static GameCore::Map::Territory::Container * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2d1e3e0
    // XP2 declaration 0x2d1e410
    void Destruct();
    // XP2 declaration 0x2d1e9d0
    bool Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize);
    // XP2 declaration 0x2d1ea10
    bool Write(Serialization::OStream & saveTo) const;
};

} // namespace GameCore::Map::Territory

namespace Simulation::Terrain {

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

[[nodiscard]] bool IsNamedTerritoryInList(std::span<const GameCore::Map::Terrain::NamedTerritory>, Id type);
[[nodiscard]] bool IsNameUsable(std::span<const std::optional<Hash>> links,
                                std::span<const Hash> ever_alive_majors, Hash civilization);

}

namespace GameCore::Map::Terrain {

struct Manager final : GameCore::Map::Component::IInstance {
    static const Manager& Get(const Simulation::Initialization::Initializer&);
    static Manager& Edit(Simulation::Initialization::Initializer&);
    explicit Manager(GameCore::Map::IInstance*);
    ~Manager() override;
    GameCore::Game::Climate::Manager& GetClimate() const;
    void ClearCoastalFlooding(const GameCore::City::Instance*);
    [[nodiscard]] const CoastalLowlandDataModel& GetCoastalLowlands() const;
    [[nodiscard]] CoastalLowlandDataHandler& EditCoastalLowlands();
    bool IsFlooded(int plot) const;
    bool IsSubmerged(int plot) const;
    CoastalLowlandTypes GetCoastalLowlandType(int plot) const;
    void FloodCoast(Simulation::Terrain::Id type, Simulation::Terrain::Id event);
    void SubmergeCoast(Simulation::Terrain::Id type, Simulation::Terrain::Id event);

private:
    friend struct GameCore::Game::Climate::Manager;
    GameCore::Map::IInstance* parent;
    GameCore::Game::Climate::Manager* climate = nullptr;

public:
    FAutoArchiveClassContainer<Manager> m_syncArchive;
private:
    CoastalLowlandDataHandler m_kCoastalLowlandData;
    FAutoVariable<eastl::vector<Desert>, Manager> m_aDeserts;
    FAutoVariable<eastl::vector<MountainRange>, Manager> m_aMountainRanges;
    FAutoVariable<eastl::vector<NamedTerritory>, Manager> m_aNamedLakes;
    FAutoVariable<eastl::vector<NamedTerritory>, Manager> m_aNamedOceans;
    FAutoVariable<eastl::vector<NamedTerritory>, Manager> m_aNamedSeas;

public:
    const auto& Deserts() const { return m_aDeserts.m_value; }
    auto& EditDeserts() { return m_aDeserts.edit(); }
    const auto& MountainRanges() const { return m_aMountainRanges.m_value; }
    const auto& NamedLakes() const { return m_aNamedLakes.m_value; }
    const auto& NamedOceans() const { return m_aNamedOceans.m_value; }
    const auto& NamedSeas() const { return m_aNamedSeas.m_value; }

    // The host resolves the map size and its XP2 thresholds. Missing joins skip discovery.
    std::optional<Simulation::Terrain::LabelThresholds> thresholds{};
    std::vector<Simulation::Terrain::Hash> ever_alive_major_civs{};
    Simulation::Terrain::NamePool desert_names{}, mountain_names{}, lake_names{}, ocean_names{}, sea_names{};

    void Initialize(GameCore::Map::IInstance*);
    void Uninitialize() override;
    void Reset();
    [[nodiscard]] const GameCore::Map::IInstance* GetParent() const;
    [[nodiscard]] bool IsDesertInGame(Simulation::Terrain::Id type) const;
    [[nodiscard]] bool IsMountainInGame(Simulation::Terrain::Id type) const;
    [[nodiscard]] bool IsLakeInGame(Simulation::Terrain::Id type) const;
    [[nodiscard]] bool IsOceanInGame(Simulation::Terrain::Id type) const;
    [[nodiscard]] bool IsSeaInGame(Simulation::Terrain::Id type) const;
    [[nodiscard]] Simulation::Terrain::Id ChooseDesertName(Simulation::Terrain::Hash civilization, GameCore::Random& gameplay) const;
    [[nodiscard]] Simulation::Terrain::Id ChooseMountainName(Simulation::Terrain::Hash civilization, GameCore::Random& gameplay) const;
    [[nodiscard]] Simulation::Terrain::Id ChooseLakeName(Simulation::Terrain::Hash civilization, GameCore::Random& gameplay) const;
    [[nodiscard]] Simulation::Terrain::Id ChooseOceanName(Simulation::Terrain::Hash civilization, GameCore::Random& gameplay) const;
    [[nodiscard]] Simulation::Terrain::Id ChooseSeaName(Simulation::Terrain::Hash civilization, GameCore::Random& gameplay) const;
    void DiscoverTerritory(Simulation::Terrain::Territory&, Simulation::Terrain::Id plot, Simulation::Terrain::Hash civilization, GameCore::Random& gameplay);

public:
    void ClearCoastalFlooding(Simulation::WorkerCityID city);
    static const Manager& Get(const GameCore::Map::Instance* parent);
    static const Manager& Get(const GameCore::Map::Instance& parent);
    static Manager& Edit(GameCore::Map::Instance* parent);
    static Manager& Edit(GameCore::Map::Instance& parent);
    // XP2 declaration 0x2dedae0
    static void RegisterComponent(const char * pszComponentID, GameCore::Map::CreateComponentFunc kFunc);
    static GameCore::Map::Terrain::Manager * CreateComponent(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2df0190
    bool Read(Serialization::IStream & loadFrom, unsigned int uiBlockSize);
    // XP2 declaration 0x2df02b0
    bool Write(Serialization::OStream & saveTo) const;
    [[nodiscard]] bool FillCache(Simulation::Terrain::Id plot, GameCore::Map::Reflection::CoastalLowLand1* out) const;
};

} // namespace GameCore::Map::Terrain

namespace Simulation::Terrain {

void ShuffleArray(std::span<Id> values, GameCore::Random&);
void MakeShuffledArray(std::span<Id> values, GameCore::Random&);

struct FeatureParam {
    Id type, direction;
    explicit FeatureParam(Id type);
    FeatureParam(Id type, Id direction);

    public:
        // XP2 declaration 0x2d45630
        static void Construct();
    };

struct FeatureCheckOptions {
    bool check_multi_tiled, ignore_existing;
    FeatureCheckOptions();
    explicit FeatureCheckOptions(bool check_multi_tiled);
    FeatureCheckOptions(bool check_multi_tiled, bool ignore_existing);

    struct CheckMultiTiled {
        enum class Value : bool { False = false, True = true };
        Value bValue;  // 0x0

        // XP2 declaration 0x2cce670
        CheckMultiTiled& Assign(bool bState);
        // XP2 declaration 0x2cce6d0
        CheckMultiTiled(Value eValue);
        // XP2 declaration 0x2d19c90
        operator bool() const;
    };

    struct IgnoreExistingFeature {
        enum class Value : bool { False = false, True = true };
        Value bValue;  // 0x0

        // XP2 declaration 0x2cce660
        IgnoreExistingFeature& Assign(bool bState);
        // XP2 declaration 0x2cce6e0
        IgnoreExistingFeature(Value eValue);
        // XP2 declaration 0x2d19bb0
        operator bool() const;
    };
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

}

namespace GameCore::Map::Continent {

struct Instance {
    Simulation::Terrain::Id type = -1;
    Simulation::Terrain::Boundaries boundaries{};
    Simulation::Terrain::Id plots = 0;
    Simulation::Terrain::Hash fertility = 0;
    Simulation::Terrain::Id id = -1;
    void Initialize(Simulation::Terrain::Id id, bool water);
    [[nodiscard]] Simulation::Terrain::Id GetContinentType() const;
    void SetContinentType(Simulation::Terrain::Id);
    void ChangePlotCount(Simulation::Terrain::Id);
    void ChangeFertility(Simulation::Terrain::Hash);
    [[nodiscard]] const Simulation::Terrain::Boundaries& GetBoundaries() const;
    void SetBoundaries(const Simulation::Terrain::Boundaries&);

public:
    // XP2 declaration 0x2d01810
    static void Construct();
    // XP2 declaration 0x2d01830
    void Destruct();
};

} // namespace GameCore::Map::Continent

namespace Simulation::Terrain {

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
void ShuffleContinents(std::span<Id> values, GameCore::Random&);

}

namespace GameCore::Map::Terrain {

struct Builder {
    Simulation::Harvest::World& world;
    const Simulation::Wonders::World& land;
    std::vector<Simulation::Terrain::Feature> features{};
    std::map<Simulation::Terrain::Id, Simulation::Terrain::Edges> edges{};
    Simulation::Terrain::Id land_plots = 0;
    std::map<Simulation::Terrain::Id, Simulation::Terrain::Id> area_river_edges{};
    bool world_builder_active = false;
    float avoid_feature_max_multiplier = 0.004f;
    Simulation::Terrain::Id avoid_feature_max_threshold = 24;
    // Zero falls back to shape rules. One accepts, other nonzero results reject.
    std::function<Simulation::Terrain::Id(const Simulation::Terrain::Plot&, Simulation::Terrain::Id, const std::string&, std::vector<Simulation::Terrain::Id>&)> custom_placement{};
    std::function<void(Simulation::Terrain::Hash, Simulation::PlotCoord, Simulation::Terrain::Id, Simulation::PlotCoord)> edge_report{};
    Simulation::World::Volcanoes* volcanoes = nullptr;
    std::map<Simulation::Terrain::Id, std::pair<bool, Simulation::Terrain::Hash>> volcano_by_plot{}; // Wonder flag and vector index.
    std::function<void(GameCore::Map::Feature::Volcano&)> store_volcano_data{};
    std::function<std::uint16_t()> allocate_layout{};

    std::vector<GameCore::Map::Continent::Instance> continents{};
    Simulation::Terrain::Areas areas{};
    std::map<Simulation::Terrain::Id, Simulation::PlotCoord> landmass_centroids{};
    std::function<void()> recalculate_regions{};
    std::function<void(Simulation::Terrain::Id, Simulation::Terrain::Id, std::span<Simulation::Terrain::Id>)> build_continents{};
    [[nodiscard]] GameCore::Map::Continent::Instance* GetContinentInUse(Simulation::Terrain::Id type);
    GameCore::Map::Continent::Instance* AddContinentInUse(Simulation::Terrain::Id type);
    void SetContinentType(const Simulation::Terrain::Plot&, Simulation::Terrain::Id type);
    void VisitContinent(const Simulation::Terrain::Plot&, Simulation::Terrain::Id& result) const;
    [[nodiscard]] Simulation::Terrain::Id FindClosestPrimaryContinent(Simulation::PlotCoord centroid,
        std::span<const std::pair<Simulation::Terrain::Id, Simulation::Terrain::Id>> landmass_continents) const;
    [[nodiscard]] Simulation::Terrain::Id GetClosestContinentType(Simulation::PlotCoord) const;
    void VisitWater(const Simulation::Terrain::Plot&, Simulation::Terrain::Id options, Simulation::Terrain::WaterSearch&) const;
    [[nodiscard]] Simulation::PlotCoord GetClosestWater(Simulation::PlotCoord, Simulation::Terrain::Id options, Simulation::Terrain::Id maximum) const;
    void AnalyzeChokepoints();
    void StampContinents(Simulation::Terrain::Id count, std::span<const Simulation::Terrain::Id> definitions);
    void StampContinentsByArea(Simulation::Terrain::Id count, Simulation::Terrain::Id minimum, std::span<Simulation::Terrain::Id> types);

    [[nodiscard]] GameCore::Random& GetRandom() const;
    [[nodiscard]] const Simulation::Terrain::Plot* GetInlandCorner(const Simulation::Terrain::Plot&) const;
    [[nodiscard]] bool HasCoastAtSECorner(const Simulation::Terrain::Plot&) const;
    [[nodiscard]] Simulation::Terrain::Id GetFractalFlags() const;

    [[nodiscard]] bool IsRiverSide(const Simulation::Terrain::Plot&) const;
    [[nodiscard]] bool IsRiverAdjacent(const Simulation::Terrain::Plot&) const;
    [[nodiscard]] bool NaturalWonderDistanceCheck(const Simulation::Terrain::Plot&, Simulation::Terrain::Id feature) const;
    [[nodiscard]] bool IsNearFeature(const Simulation::Terrain::Plot&, Simulation::Terrain::Id feature) const;
    [[nodiscard]] bool CanHaveFeature(const Simulation::Terrain::Plot&, Simulation::Terrain::Id feature) const;
    [[nodiscard]] bool CanHaveFeature(const Simulation::Terrain::Plot&, Simulation::Terrain::FeatureParam, Simulation::Terrain::FeatureCheckOptions) const;
    [[nodiscard]] bool CanHaveMultiTiled(const Simulation::Terrain::Plot&, Simulation::Terrain::FeatureParam, Simulation::Terrain::FeatureCheckOptions) const;
    [[nodiscard]] bool GetFeaturePlacementPlotList(Simulation::Terrain::Id x, Simulation::Terrain::Id y, Simulation::Terrain::FeatureParam, Simulation::Terrain::FeatureCheckOptions,
                                                   std::vector<Simulation::Terrain::Id>&) const;
    [[nodiscard]] bool GetFeaturePlacementPlotList(const Simulation::Terrain::Plot&, Simulation::Terrain::FeatureParam, Simulation::Terrain::FeatureCheckOptions,
                                                   std::vector<Simulation::Terrain::Id>&) const;
    [[nodiscard]] bool GetFeaturePlotList(Simulation::Terrain::Id x, Simulation::Terrain::Id y, std::vector<Simulation::Terrain::Id>&) const;
    [[nodiscard]] bool GetFeaturePlotList(const Simulation::Terrain::Plot&, std::vector<Simulation::Terrain::Id>&) const;
    [[nodiscard]] bool GetMultiTileFeaturePlotList(const Simulation::Terrain::Plot&, Simulation::Terrain::FeatureParam, Simulation::Terrain::FeatureCheckOptions,
                                                  std::vector<Simulation::Terrain::Id>&) const;
    [[nodiscard]] bool TwoAdjacent(Simulation::PlotCoord, Simulation::Terrain::FeatureParam, Simulation::Terrain::FeatureCheckOptions, std::vector<Simulation::Terrain::Id>&) const;
    [[nodiscard]] bool ThreeAdjacent(Simulation::PlotCoord, Simulation::Terrain::FeatureParam, Simulation::Terrain::FeatureCheckOptions, std::vector<Simulation::Terrain::Id>&) const;
    [[nodiscard]] bool ThreeTriangle(Simulation::PlotCoord, Simulation::Terrain::FeatureParam, Simulation::Terrain::FeatureCheckOptions, std::vector<Simulation::Terrain::Id>&) const;
    [[nodiscard]] bool FourL(Simulation::PlotCoord, Simulation::Terrain::FeatureParam, Simulation::Terrain::FeatureCheckOptions, std::vector<Simulation::Terrain::Id>&) const;
    [[nodiscard]] bool FourParallelogram(Simulation::PlotCoord, Simulation::Terrain::FeatureParam, Simulation::Terrain::FeatureCheckOptions, std::vector<Simulation::Terrain::Id>&) const;
    // One concrete direction, as tried by each of the shape searches.
    [[nodiscard]] bool TryTwoAdjacent(Simulation::PlotCoord, Simulation::Terrain::FeatureParam, Simulation::Terrain::FeatureCheckOptions, std::vector<Simulation::Terrain::Id>&) const;
    [[nodiscard]] bool TryThreeAdjacent(Simulation::PlotCoord, Simulation::Terrain::FeatureParam, Simulation::Terrain::FeatureCheckOptions, std::vector<Simulation::Terrain::Id>&) const;
    [[nodiscard]] bool TryThreeTriangle(Simulation::PlotCoord, Simulation::Terrain::FeatureParam, Simulation::Terrain::FeatureCheckOptions, std::vector<Simulation::Terrain::Id>&) const;
    [[nodiscard]] bool TryFourL(Simulation::PlotCoord, Simulation::Terrain::FeatureParam, Simulation::Terrain::FeatureCheckOptions, std::vector<Simulation::Terrain::Id>&) const;
    [[nodiscard]] bool TryFourParallelogram(Simulation::PlotCoord, Simulation::Terrain::FeatureParam, Simulation::Terrain::FeatureCheckOptions, std::vector<Simulation::Terrain::Id>&) const;
    [[nodiscard]] bool HasAdjacentLake(const std::vector<Simulation::Terrain::Id>&) const;

    void SendRiverChangedEvent(const Simulation::Terrain::Plot&, Simulation::Terrain::Id direction, bool added) const;
    void SetNEOfRiver(const Simulation::Terrain::Plot&, bool present, Simulation::Terrain::Id flow);
    void SetWOfRiver(const Simulation::Terrain::Plot&, bool present, Simulation::Terrain::Id flow);
    void SetNWOfRiver(const Simulation::Terrain::Plot&, bool present, Simulation::Terrain::Id flow);
    void SendCliffChangedEvent(const Simulation::Terrain::Plot&, Simulation::Terrain::Id direction, bool added) const;
    void SetNEOfCliff(const Simulation::Terrain::Plot&, bool present);
    void SetWOfCliff(const Simulation::Terrain::Plot&, bool present);
    void SetNWOfCliff(const Simulation::Terrain::Plot&, bool present);
    void SetCliffOnEdge(const Simulation::Terrain::Plot*, Simulation::Terrain::Id direction, bool present);
    void UpdateRiverCrossing(const Simulation::Terrain::Plot&, Simulation::Terrain::Id direction);
    void UpdateRiverCrossing(const Simulation::Terrain::Plot&);
    void UpdateCliffCrossing(const Simulation::Terrain::Plot&, Simulation::Terrain::Id direction);
    void UpdateCliffCrossing(const Simulation::Terrain::Plot&);
    bool ApplyTerrainType(const Simulation::Terrain::Plot*, Simulation::Terrain::Id terrain);
    void SetTerrainType(const Simulation::Terrain::Plot*, Simulation::Terrain::Id terrain);
    void SetTerrainType(Simulation::Terrain::Id x, Simulation::Terrain::Id y, Simulation::Terrain::Id terrain);
    void SetTerrainType(const Simulation::Terrain::Plot*, Simulation::Terrain::Id terrain, Simulation::Terrain::Id continent);
    void SetTerrainType(Simulation::Terrain::Id x, Simulation::Terrain::Id y, Simulation::Terrain::Id terrain, Simulation::Terrain::Id continent);

    using VolcanoAt = std::variant<std::monostate, const GameCore::Map::Feature::Volcano*, const GameCore::Map::Feature::NaturalWonderVolcano*>;
    [[nodiscard]] VolcanoAt GetVolcanoAt(Simulation::Terrain::Id plot) const;
    [[nodiscard]] bool IsVolcano(Simulation::Terrain::Id plot) const;
    [[nodiscard]] bool IsVolcanoInGame(Simulation::Terrain::Id type) const;
    void AddVolcano(Simulation::Terrain::Id plot);
    void AddNaturalWonderVolcano(const std::vector<Simulation::Terrain::Id>&, Simulation::Terrain::Id feature);
    void OnFeatureChanged(Simulation::Terrain::Id plot, Simulation::Terrain::Id feature, Simulation::Terrain::Id previous);
    void OnFeatureChanged(const std::vector<Simulation::Terrain::Id>&, Simulation::Terrain::Id feature, Simulation::Terrain::Id previous);
    bool SetMultiTiledFeatureType(const std::vector<Simulation::Terrain::Id>&, Simulation::Terrain::FeatureParam);
    bool SetMultiTiledFeatureType(const Simulation::Terrain::Plot&, Simulation::Terrain::FeatureParam);
    bool ApplyFeatureType(const Simulation::Terrain::Plot&, Simulation::Terrain::FeatureParam, Simulation::Terrain::Hash position);
    bool SetFeatureType(const Simulation::Terrain::Plot&, Simulation::Terrain::Id feature, Simulation::Terrain::Id direction);
    bool SetFeatureType(const Simulation::Terrain::Plot&, Simulation::Terrain::FeatureParam);
    bool SetFeatureType(Simulation::Terrain::Id x, Simulation::Terrain::Id y, Simulation::Terrain::FeatureParam);
    bool SetFeatureType(Simulation::Terrain::Id x, Simulation::Terrain::Id y, Simulation::Terrain::Id type, Simulation::Terrain::Id direction);

private:
    void ReportTerrain(const Simulation::Terrain::Plot&, Simulation::Terrain::Id terrain) const;
    void SetRiver(const Simulation::Terrain::Plot&, Simulation::Terrain::Id direction, bool present, Simulation::Terrain::Id flow);
    void SetCliff(const Simulation::Terrain::Plot&, Simulation::Terrain::Id direction, bool present);
    void ClearEdges(const Simulation::Terrain::Plot&, bool rivers);
    [[nodiscard]] Simulation::Terrain::Id FindFeature(Simulation::Terrain::Id key) const;

public:

};

} // namespace GameCore::Map::Terrain

namespace Simulation::Terrain {

struct Discovery {
    GameCore::Map::Terrain::Builder& builder;
    GameCore::Map::Terrain::Manager& terrain;
    GameCore::Map::River::Manager& rivers;
    GameCore::Map::Territory::Container& territories;
    NamePool volcano_names{};
    std::function<void(GameCore::Unit::Instance&, Id plot)> unit_volcano{};
    std::function<void(Hash, PlotCoord, Id player)> report{};

    [[nodiscard]] Id ChooseVolcanoName(Hash civilization) const;
    void DiscoverVolcano(Id plot, Hash civilization);
    void OnPlotVisibilityChanged(const Plot&, Id player, GameCore::Player::ComponentID source, Id origin, bool first);
};

// Script operations after argument conversion. River membership is separate
// from the edge flags, even for a repeated edit of the same edge.
struct RiverEdits {
    GameCore::Map::Terrain::Builder& builder;
    GameCore::Map::River::Manager& rivers;
    void SetNEOfRiver(const Plot&, bool present, Id flow, std::optional<Id> river = {});
    void SetWOfRiver(const Plot&, bool present, Id flow, std::optional<Id> river = {});
    void SetNWOfRiver(const Plot&, bool present, Id flow, std::optional<Id> river = {});

private:
    void UpdateMembership(const Plot&, MapTurn::RiverDirection, bool present, std::optional<Id> river);
};

} // namespace Simulation::Terrain
