#pragma once

#include "GameCore/City/WorkerCityID.hpp"
#include "XP2/Types.hpp"
#include "Simulation/Movement/PathCallbacks.hpp"
#include "FAutoArchive.hpp"

#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/Territory/Builder.hpp"
#include "GameCore/Map/Region/RegionSplitter.hpp"
#include "GameCore/Map/StartPositioner.hpp"
#include "Data/TypedVariantManager.hpp"
#include <unordered_map>

namespace GameCore::Game::Fallout { struct Manager; }
namespace GameCore::Game { struct NationalParks; }
namespace Simulation { struct AutoplayEffects; }

namespace Simulation::Map {

using Builder::Id;
using Builder::Hash;
using Terrain::Boundaries;
using Initialization::MapParameters;
}

namespace GameCore::Map { struct Instance; }

namespace Simulation::Map {
[[nodiscard]] const GameCore::Map::Instance& Get(const Initialization::Initializer&);
[[nodiscard]] GameCore::Map::Instance& EditInstance(Initialization::Initializer&);
[[nodiscard]] GameCore::Map::Instance& Edit(Initialization::Initializer&);

}

namespace GameCore::City {

// The caller supplies a read-only map and player view for cached core queries.
struct CManager {
    GameCore::Map::Instance& live;
    const GameCore::Map::Instance* cache = nullptr;
    enum class Core { live, cached };
    [[nodiscard]] static const Instance* GetCity(const Player::ComponentID& id, const Map::Improvement::Builder& builder);
    [[nodiscard]] static const Instance* GetCity(PlayerTypes owner, unsigned id, const Map::Improvement::Builder& builder);
    [[nodiscard]] const Instance* GetCityAt(Simulation::Map::Hash index) const;
    [[nodiscard]] const Instance* GetCity(Core, GameCore::Player::ComponentID) const;
    [[nodiscard]] const Instance* GetCityAt(Core, Simulation::Map::Hash index) const;
    [[nodiscard]] const Instance* GetCityAt(Core, Simulation::PlotCoord) const;
    [[nodiscard]] const Instance* GetCityAt(const Interfaces::ICore&, const Simulation::PlotCoord&) const;
    [[nodiscard]] const Instance* GetCityAt(const Interfaces::ICore&, unsigned int) const;
    [[nodiscard]] Instance* EditCityAt(Simulation::Map::Hash index) const;
    [[nodiscard]] Instance* EditCityAt(Simulation::PlotCoord) const;

public:
    // XP2 declaration 0x286e4d0
    static const char * GetTypeName(const GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x286e520
    static const char * GetTypeName(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x286e550
    static const char * GetOwnerName(const GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x286e5d0
    static const char * GetOwnerCivilizationAdjective(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x286e650
    static const char * GetName(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x286e680
    static const char * GetOwnerName(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x286e6c0
    static const char * GetOwnerName(const GameCore::Player::ComponentID & kID);
};

} // namespace GameCore::City

namespace Simulation::Map {

// Border ranking borrows the attributes without owning their allocation.
struct CityPlotView {
    GameCore::City::Placement& world;
    static constexpr WorkerCityID empty{-1, UINT32_MAX};
    [[nodiscard]] WorkerCityID GetPurchasedByCityID(PlotCoord) const;
};

}

namespace GameCore::Map {

struct CityPlots : Simulation::Map::CityPlotView {
    explicit CityPlots(GameCore::City::Placement&);
    ~CityPlots();
    CityPlots(const CityPlots&) = delete;
    CityPlots& operator=(const CityPlots&) = delete;
    bool initialized = false;
    bool Initialize();
    void Uninitialize();
    void RestorePlotYieldData();
    [[nodiscard]] const GameEffects::PlotYieldData* GetPlotYieldData(Simulation::Map::Id) const;
    [[nodiscard]] GameCore::Map::Plot::CityAttributes& EditAttributes(GameCore::Map::Plot::CityAttributes&);
    void SetWorkingCity(Simulation::PlotCoord, const Simulation::WorkerCityID&);
    [[nodiscard]] GameCore::City::Instance* EditWorkingCity(Simulation::PlotCoord);
    [[nodiscard]] Simulation::WorkerCityID GetWorkingCityID(Simulation::PlotCoord) const;
    void SetPurchasedByCity(Simulation::PlotCoord, const Simulation::WorkerCityID&);
    [[nodiscard]] GameCore::City::Instance* EditPurchasedByCity(Simulation::PlotCoord);
    void Clear(int x, int y);
    void Clear(const GameCore::Map::CityPlotArray&);
};

struct FeaturePlots {
    enum Values { EMPTY_FEATURE_LAYOUT = 0 };
    bool m_bInitialized;
    Instance* m_pkParent;

    FeaturePlots(Instance* pkParent, Simulation::Harvest::World&);
    ~FeaturePlots();
    bool Initialize();
    void Uninitialize();
    [[nodiscard]] const FeatureLayout* GetLayout(int iX, int iY) const;
    [[nodiscard]] const FeatureLayout* GetLayoutIndex(unsigned uiIndex) const;
    void Clear(int iX, int iY);

    // XP2's file-static cache belongs to the current game. Pass it explicitly
    // so independent simulations can alternate on the same thread.
    using Layouts = RecycledIDContainer<FeatureLayout, 8, 16>;
    [[nodiscard]] static const FeatureLayout* GetLayout(const Layouts&, unsigned uiIndex);
    [[nodiscard]] static FeatureLayout* EditLayout(Layouts&, unsigned uiIndex);
    static unsigned AllocateLayout(Layouts&);
    static void DeallocateLayout(Layouts&, unsigned uiIndex);

    void Write(Serialization::OStream & saveTo) const;
    void Read(Serialization::IStream & loadFrom);
};

static_assert(sizeof(FeaturePlots) == 16);

} // namespace GameCore::Map

namespace Simulation::Map {

void InitializeUtilities(const GameCore::AI::ValueManager&, std::vector<Id>& classes);


}

namespace Serialization {
IStream& operator>>(IStream&, GameCore::Map::Area::Instance&);
}

namespace GameCore::Map::Area {

struct Instance {
    Instance();
    Instance(const Instance&);
    ~Instance();
    Instance& operator=(const Instance&) = default;
    // Resources, improvements, rivers and wonders live on the existing world
    // tables, which are also updated by harvest and construction.
    GameCore::Map::Terrain::Builder* terrain = nullptr;
    Simulation::Map::Id id = -1;
    Simulation::Map::Id plots = 0, coastal = 0, coastal_rough = 0;
    Simulation::Map::Id owned = 0, units = 0, cities = 0, population = 0, starts = 0;
    std::array<Simulation::Map::Id, 64> player_units{}, player_cities{}, player_population{}, free_specialists{}, revealed{};
    bool water = false, mountains = false, canyons = false;
    Simulation::Terrain::Boundaries boundaries{};
    std::array<std::vector<Simulation::Map::Id>, 64> player_yields{};
    void Initialize(Simulation::Map::Id, bool);
    void Reset();
    void ResetPlayerYields(std::vector<Simulation::Map::Id>&) const;
    void Uninitialize();
    [[nodiscard]] Simulation::Map::Id GetID() const;
    [[nodiscard]] Simulation::Map::Id GetPlotCount() const;
    [[nodiscard]] Simulation::Map::Id GetCoastalPlotCount() const;
    [[nodiscard]] Simulation::Map::Id GetCoastalHillMountainCount() const;
    [[nodiscard]] Simulation::Map::Id GetRiverEdgeCount() const;
    [[nodiscard]] Simulation::Map::Id GetTotalNaturalWonders() const;
    [[nodiscard]] Simulation::Map::Id GetResourceCount(Simulation::Map::Id) const;
    [[nodiscard]] Simulation::Map::Id GetImprovementCount(Simulation::Map::Id) const;
    [[nodiscard]] Simulation::Map::Id GetTotalImprovements() const;
    [[nodiscard]] Simulation::Map::Id GetTotalResources() const;
    [[nodiscard]] bool IsWater() const;
    [[nodiscard]] bool IsMountains() const;
    [[nodiscard]] bool IsCanyons() const;
    [[nodiscard]] bool HasNoFlatCoast() const;
    void ChangePlotCount(Simulation::Map::Id);
    void ChangeCoastalPlotCount(Simulation::Map::Id);
    void ChangeCoastalHillMountainCount(Simulation::Map::Id);
    void ChangeRiverEdgeCount(Simulation::Map::Id);
    void ChangeNaturalWonderCount(Simulation::Map::Id);
    void ChangeResourceCount(Simulation::Map::Id, Simulation::Map::Id);
    void SetMountains(bool);
    void SetCanyons(bool);
    [[nodiscard]] const Simulation::Terrain::Boundaries& GetBoundaries() const;
    void SetBoundaries(const Simulation::Terrain::Boundaries&);
    void GetTopAndBottomLatitudes(Simulation::Map::Id* top, Simulation::Map::Id* bottom) const;
    [[nodiscard]] Simulation::Map::Id GetAreaMaxLatitude() const;
    [[nodiscard]] Simulation::Map::Id GetAreaMinLatitude() const;

private:
    friend struct Container;
    friend Serialization::IStream& Serialization::operator>>(Serialization::IStream&, Instance&);
    // Pool entries read the live world tables. Copies own independent counts.
    struct Counts {
        Simulation::Map::Id edges = 0, wonders = 0;
        std::vector<Simulation::Map::Id> resources{}, improvements{};
    };
    std::optional<Counts> local{Counts{}};
    Simulation::Map::Id& river_edges();
    Simulation::Map::Id& natural_wonders();
    std::vector<Simulation::Map::Id>& resources();
    std::vector<Simulation::Map::Id>& improvements();
};

struct Container {
    explicit Container(GameCore::Map::Instance&);
    GameCore::Map::Instance& parent;
    Simulation::Regions::Slots<Instance> slots{};
    void Initialize();
    [[nodiscard]] const Simulation::Regions::Slots<Instance>& GetAreas() const;
    [[nodiscard]] Simulation::Map::Hash GetCount() const;
    [[nodiscard]] Simulation::Map::Id GetLandCount() const;
    [[nodiscard]] Simulation::Map::Id GetImprovementCount(Simulation::Map::Id) const;
    [[nodiscard]] const Instance* FindBiggestArea(bool water) const;
    [[nodiscard]] Instance* Get(Simulation::Map::Id);
    [[nodiscard]] const Instance* Get(Simulation::Map::Id) const;
    [[nodiscard]] Instance* First(Simulation::Map::Id& cursor, bool reverse = false);
    [[nodiscard]] const Instance* First(Simulation::Map::Id& cursor, bool reverse = false) const;
    [[nodiscard]] Instance* Next(Simulation::Map::Id& cursor, bool reverse = false);
    [[nodiscard]] const Instance* Next(Simulation::Map::Id& cursor, bool reverse = false) const;
    Instance* Add();
    void Remove(Simulation::Map::Id);
    void Clear();
    void Publish();

    ~Container();
};

} // namespace GameCore::Map::Area

namespace GameCore::Map::Landmass {

struct Instance {
    Simulation::Map::Id id, plots;
    bool water;
    Simulation::PlotCoord sum, centroid;
    Instance();
    Instance(const Instance&);
    ~Instance();
    void Initialize(Simulation::Map::Id, bool);
    void SetID(Simulation::Map::Id);
    [[nodiscard]] Simulation::Map::Id GetID() const;
    [[nodiscard]] Simulation::Map::Id GetPlotCount() const;
    [[nodiscard]] bool IsWater() const;
    void ChangePlotCount(Simulation::Map::Id);
    void ChangeCentroid(Simulation::PlotCoord);
    [[nodiscard]] const Simulation::PlotCoord& GetCentroid() const;
};

struct Container {
    explicit Container(GameCore::Map::Instance&);
    ~Container();
    GameCore::Map::Instance& parent;
    Simulation::Regions::Slots<Instance> slots{};
    [[nodiscard]] const Simulation::Regions::Slots<Instance>& GetLandmasses() const;
    [[nodiscard]] const Instance* Get(Simulation::Map::Id) const;
    [[nodiscard]] Instance* Get(Simulation::Map::Id);
    Instance* Add();
    void Remove(Simulation::Map::Id);
    void Clear();
    void Publish();

    [[nodiscard]] int GetCountOfSize(int minimum, bool land_only) const;
    [[nodiscard]] int GetSizeNthSmallest(int rank, bool land_only) const;
    const Instance* First(int* index, bool reverse) const;
    Instance* First(int* index, bool reverse);
    const Instance* Next(int* index, bool reverse) const;
    Instance* Next(int* index, bool reverse);
};

} // namespace GameCore::Map::Landmass

namespace Simulation::Map {

struct LandmassBuilder {
    explicit LandmassBuilder(GameCore::Map::Instance&);
    GameCore::Map::Instance& parent;
    GameCore::Map::Landmass::Instance* current = nullptr;
    void Initialize();
    void Recalculate();
    void Calculate();
    bool LandmassValid(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode&);
    bool JoinLandmass(GameCore::Pathfinder::WorkingNode&, Id event);
};

}

namespace GameCore::Map::Area {

struct Builder : Simulation::Movement::PathCallbacks {
    explicit Builder(GameCore::Map::Instance&);
    GameCore::Map::Instance& parent;
    std::unique_ptr<GameCore::Pathfinder::TwoLayer> finder{};
    Instance* current = nullptr;
    // Both flood fills reuse the same search with different delegates.
    Simulation::Map::LandmassBuilder* landmass = nullptr;
    void Initialize();
    [[nodiscard]] GameCore::Pathfinder::TwoLayer* GetPathfinder();
    void Recalculate();
    void Calculate();
    bool PathDest(Simulation::PlotCoord) const override;
    bool AreaValid(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode&);
    bool JoinArea(GameCore::Pathfinder::WorkingNode&, Simulation::Map::Id event);
    bool PathValid(GameCore::Pathfinder::WorkingNode*, GameCore::Pathfinder::WorkingNode&) override;
    bool PathNodeAdd(GameCore::Pathfinder::WorkingNode&, Simulation::Map::Id event) override;

    ~Builder();
};

} // namespace GameCore::Map::Area

namespace GameCore::Map {

struct Instance : IInstance {
    IInstance& grid;
    Improvement::Builder& build;
    Simulation::Initialization::Initializer& game;
private:
    friend struct InstanceValues;
    Simulation::Harvest::MapCounts counts;
public:
    // Standalone worlds own their components until the XP2 registry takes them.
    mutable std::unique_ptr<Territory::Container> standalone_territories;
    mutable std::unique_ptr<Territory::Builder> standalone_builder;
    Territory::Container& Territories() const;
    Territory::Builder& TerritoryBuilder() const;
    Terrain::Manager* TerrainManager() const;
    GameCore::Map::Terrain::Manager* terrain_manager = nullptr;
    GameCore::Game::Fallout::Manager* fallout = nullptr;
    GameCore::Game::NationalParks* parks = nullptr;
    Simulation::Map::Id owned_plots = 0;
    std::vector<Simulation::Map::Id> terrain_classes{};
    std::function<void(std::string_view)> register_key{};
    std::function<void(Instance&)> formation_movement{}, trade_movement{}, initialized{};
    FAutoArchiveClassContainer<Instance> m_syncArchive;
private:
    std::unique_ptr<InstanceValues> m_pkValues;
public:
    std::unique_ptr<GameCore::Cache::Map::Instance> cache;
    Instance(IInstance&, const Simulation::Wonders::World&, Simulation::ArchiveSync* = nullptr);
    ~Instance() override;
    Instance(const Instance&) = delete;
    Instance& operator=(const Instance&) = delete;
    void Initialize();
    void Initialize(const Simulation::Initialization::MapParameters&);
    void Uninitialize();
    void Reset(const Simulation::Initialization::MapParameters&);
    void InitPlots();
    void ResizePlotStorage(Simulation::Map::Hash count);
    [[nodiscard]] Simulation::Map::Hash StoredPlotCount() const;
    [[nodiscard]] GameCore::Game::Instance* GetGame() const;
    [[nodiscard]] IInstance::Plot* EditPlot(Simulation::Map::Id index);
    [[nodiscard]] IInstance::Plot* EditPlotUnchecked(Simulation::Map::Id index);
    [[nodiscard]] IInstance::Plot* EditPlot(Simulation::Map::Id x, Simulation::Map::Id y);
    [[nodiscard]] GameCore::Game::Instance& EditParent();
    [[nodiscard]] IInstance::Plot* EditPlotCheckInvalid(Simulation::Map::Id x, Simulation::Map::Id y);
    [[nodiscard]] IInstance::Plot* EditPlotCheckInvalid(Simulation::PlotCoord);
    [[nodiscard]] IInstance::Plot* EditPlotUnchecked(Simulation::Map::Id x, Simulation::Map::Id y);
    [[nodiscard]] IInstance::Plot* EditPlotUnchecked(Simulation::PlotCoord);
    void RestoreMapSize(Simulation::Map::Hash size);
    [[nodiscard]] GameCore::Player::ComponentID GetCity(Simulation::Map::Hash plot) const;
    [[nodiscard]] const GameCore::Map::Plot::CityAttributes& GetCityAttributes(Simulation::PlotCoord) const;
    [[nodiscard]] GameCore::Map::Improvement::Yields& GetImprovementYields();
    [[nodiscard]] const GameCore::Map::Improvement::Yields& GetImprovementYields() const;
    [[nodiscard]] bool CanAccessResourceForProjectProduction(const GameCore::City::Instance&, Simulation::Map::Id resource) const;
    [[nodiscard]] GameCore::Map::Territory::Container& EditTerritories();
    bool RestoreVisibility(Simulation::Map::Hash mask);
    bool SwapVisibility(Simulation::Map::Id previous);
    bool GameRestoreVisibility();
    bool GameSwapVisibility(Simulation::Map::Id previous);
    void BindVisibility(Simulation::AutoplayEffects&);
    void InitializeComponents();
    void UninitializeComponents();
    [[nodiscard]] CityPlots& GetCityPlots();
    [[nodiscard]] const CityPlots& GetCityPlots() const;
    [[nodiscard]] FeaturePlots& EditFeaturePlots();
    [[nodiscard]] const FeaturePlots& GetFeaturePlots() const;
    [[nodiscard]] GameCore::Map::Player::Visibility::Manager& EditPlayerVisibility();
    [[nodiscard]] GameCore::Map::Player::Visibility::Manager& GetPlayerVisibility();
    [[nodiscard]] const GameCore::Map::Player::Visibility::Manager& GetPlayerVisibility() const;
    [[nodiscard]] const GameCore::Map::Player::Visibility::Instance& GetPlayerVisibility(Simulation::Map::Id player) const;
    [[nodiscard]] UnitContainer& EditUnits();
    [[nodiscard]] const UnitContainer& GetUnits() const;
    [[nodiscard]] CityContainer& EditCities();
    [[nodiscard]] const CityContainer& GetCities() const override;
    [[nodiscard]] GameCore::Map::Area::Container& EditAreas();
    [[nodiscard]] const GameCore::Map::Area::Container& GetAreas() const;
    [[nodiscard]] GameCore::Map::Landmass::Container& EditLandmasses();
    [[nodiscard]] const GameCore::Map::Landmass::Container& GetLandmasses() const;
    [[nodiscard]] GameCore::Map::Region::Container& EditRegions();
    [[nodiscard]] const GameCore::Map::Region::Container& GetRegions() const;
    [[nodiscard]] Continent::Instance* GetContinentInUse(GameCore::ContinentTypes);
    Continent::Instance* AddContinentInUse(GameCore::ContinentTypes);
    [[nodiscard]] eastl::vector<Continent::Instance, eastl::allocator>& EditContinents();
    [[nodiscard]] const eastl::vector<Continent::Instance, eastl::allocator>& GetContinents() const;
    [[nodiscard]] GameCore::Map::Area::Builder& GetAreaBuilder();
    [[nodiscard]] const GameCore::Map::Area::Builder& GetAreaBuilder() const;
    [[nodiscard]] Simulation::Map::LandmassBuilder& GetLandmassBuilder();
    [[nodiscard]] const Simulation::Map::LandmassBuilder& GetLandmassBuilder() const;
    [[nodiscard]] GameCore::Map::Region::Builder& GetRegionBuilder();
    [[nodiscard]] const GameCore::Map::Region::Builder& GetRegionBuilder() const;
    [[nodiscard]] StartPositioner& GetStartPositioner();
    [[nodiscard]] const StartPositioner& GetStartPositioner() const;
    [[nodiscard]] GameCore::Map::Terrain::Builder& GetTerrainBuilder();
    [[nodiscard]] const GameCore::Map::Terrain::Builder& GetTerrainBuilder() const;
    [[nodiscard]] GameCore::Map::Improvement::Builder& GetImprovementBuilder();
    [[nodiscard]] const GameCore::Map::Improvement::Builder& GetImprovementBuilder() const;
    [[nodiscard]] Resource::Builder& GetResourceBuilder();
    [[nodiscard]] const Resource::Builder& GetResourceBuilder() const;
    [[nodiscard]] GameCore::Map::Route::Builder* GetRouteBuilder();
    [[nodiscard]] const GameCore::Map::Route::Builder* GetRouteBuilder() const;
    [[nodiscard]] Simulation::Map::Id GetResourceCount(Simulation::Map::Hash) const;
    [[nodiscard]] Simulation::Map::Id GetLandResourceCount(Simulation::Map::Hash) const;
    [[nodiscard]] Simulation::Map::Id GetFeatureCount(Simulation::Map::Hash) const;
    [[nodiscard]] Simulation::Map::Id GetLandPlotCount() const;
    [[nodiscard]] Simulation::Map::Id GetOwnedPlotCount() const;
    [[nodiscard]] Simulation::Map::Id GetNaturalWonderCount() const;
    void ChangeResourceCount(Simulation::Map::Id, Simulation::Map::Id);
    void ChangeLandResourceCount(Simulation::Map::Id, Simulation::Map::Id);
    void ChangeLandPlotCount(Simulation::Map::Id);
    void ChangeOwnedPlots(Simulation::Map::Id);
    void ChangeNaturalWonderCount(Simulation::Map::Id);
    [[nodiscard]] GameCore::Map::Plot::Instance View(Simulation::Map::Id) const;
    // A borrowed view survives other queries until plot storage is reset or resized.
    [[nodiscard]] const GameCore::Map::Plot::Instance* BorrowPlot(Simulation::Map::Id index) const;
    [[nodiscard]] bool FindWater(const IInstance::Plot*, Simulation::Map::Id range, bool fresh) const;
    [[nodiscard]] bool FindSecondContinent(const IInstance::Plot*, Simulation::Map::Id range) const;
    [[nodiscard]] bool IsNearContinent(const IInstance::Plot*, Simulation::Map::Id continent, Simulation::Map::Id range) const;
    [[nodiscard]] bool AreSameArea(Simulation::PlotCoord, Simulation::PlotCoord) const;

public:
    void Setup();
    // XP2 declaration 0x2a48490
    bool RestoreVisualState();
    const GameCore::Game::Instance & GetParent() const;
    bool IsKindOf(unsigned int uiType) const override;
    bool IsFinalKindOf(unsigned int uiType) const override;

private:
    friend struct Simulation::Components::Map;
    Simulation::Components::Map* initializedRegistry = nullptr;
    bool ownsPlots = false;
    mutable std::unordered_map<Simulation::Map::Id, GameCore::Map::Plot::Instance> borrowedPlots;
};

} // namespace GameCore::Map
