#pragma once

#include "c6/plot_views.hpp"
#include "c6/map/territory_builder.hpp"
#include "c6/regions.hpp"
#include "c6/start_regions.hpp"
#include "c6/variant_keys.hpp"

namespace c6::world { struct Fallout; }
namespace c6::culture_operations { struct NationalParks; }

namespace c6::map {

using builder::Id;
using builder::Hash;
using terrain::Boundaries;
using initialization::MapParameters;
struct Instance;

// The caller supplies a read-only map and player view for cached core queries.
struct CityManager {
    Instance& live;
    const Instance* cache = nullptr;
    enum class Core { live, cached };
    [[nodiscard]] const found_city::Record* GetCityAt(Hash index) const;
    [[nodiscard]] const found_city::Record* GetCity(Core, NotificationTarget) const;
    [[nodiscard]] const found_city::Record* GetCityAt(Core, Hash index) const;
    [[nodiscard]] const found_city::Record* GetCityAt(Core, PlotCoord) const;
    [[nodiscard]] found_city::Record* EditCityAt(Hash index) const;
    [[nodiscard]] found_city::Record* EditCityAt(PlotCoord) const;

#if 0 // XP2 scaffold
// GameCore::City::CManager
// Native base: public GameCore::City::IManager
public:
    // XP2 declaration 0x286e4d0
    static const char * GetTypeName(const GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x286e520
    static const char * GetTypeName(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x286e550
    static const char * GetOwnerName(const GameCore::District::Instance * pkDistrict);
    // XP2 declaration 0x286e650
    static const char * GetName(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x286e680
    static const char * GetOwnerName(const GameCore::City::Instance * pkCity);
    // XP2 declaration 0x286e6c0
    static const char * GetOwnerName(const GameCore::Player::ComponentID & kID);
    // XP2 declaration 0x286e5d0
    static const char * GetOwnerCivilizationAdjective(const GameCore::Player::ComponentID & kID);
#endif // XP2 scaffold
};

struct CityPlots {
    found_city::World& world;
    void RestorePlotYieldData();
    [[nodiscard]] const plot_yield::PlotYieldData* GetPlotYieldData(Id) const;
    [[nodiscard]] WorkerCityID GetPurchasedByCityID(PlotCoord) const;
    [[nodiscard]] found_city::Plot& EditAttributes(found_city::Plot&);
    bool initialized = false;
    bool Initialize();
    void Uninitialize();

#if 0 // XP2 scaffold
// GameCore::Map::CityPlots
// Native 0x0: bool m_Initialized;
// Native 0x8: GameCore::Player::CityID m_kEmpty;
// Native 0x10: GameCore::Map::IInstance * m_pkParent;
public:
    // XP2 declaration 0x2a41830
    CityPlots(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2a41870
    ~CityPlots();
    // No separate body
    bool IsInitialized() const;
    // No separate body
    const GameCore::Map::Plot::CityAttributes & GetCityAttributes(int, int) const;
    // XP2 declaration 0x2a41ce0
    void SetWorkingCity(GameCore::PlotCoord kLocation, const GameCore::Player::CityID & kID);
    // XP2 declaration 0x2a41da0
    GameCore::City::Instance * EditWorkingCity(GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2a41e20
    GameCore::Player::CityID GetWorkingCityID(GameCore::PlotCoord kLocation) const;
    // No separate body
    void SetWorkingCityOverride(GameCore::PlotCoord, GameCore::PlayerTypes, int);
    // No separate body
    void SetWorkingCityOverride(GameCore::PlotCoord, const GameCore::Player::CityID &);
    // No separate body
    const GameCore::City::Instance * GetWorkingCityOverride(GameCore::PlotCoord) const;
    // No separate body
    GameCore::City::Instance * EditWorkingCityOverride(GameCore::PlotCoord);
    // No separate body
    GameCore::Player::CityID GetWorkingCityOverrideID(GameCore::PlotCoord);
    // No separate body
    void SetResourceCityLink(GameCore::PlotCoord, GameCore::PlayerTypes, int);
    // No separate body
    void SetResourceCityLink(GameCore::PlotCoord, const GameCore::Player::CityID &);
    // No separate body
    const GameCore::City::Instance * GetResourceCityLink(GameCore::PlotCoord) const;
    // No separate body
    GameCore::City::Instance * EditResourceCityLink(GameCore::PlotCoord);
    // No separate body
    GameCore::Player::CityID GetResourceCityLinkID(GameCore::PlotCoord) const;
    // No separate body
    void Purchase(GameCore::PlotCoord, GameCore::PlayerTypes, int);
    // No separate body
    void Purchase(GameCore::PlotCoord, const GameCore::Player::CityID &);
    // XP2 declaration 0x2a41f70
    void SetPurchasedByCity(GameCore::PlotCoord kLocation, const GameCore::Player::CityID & kID);
    // XP2 declaration 0x2a42040
    GameCore::City::Instance * EditPurchasedByCity(GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2a42370
    void Clear(int iX, int iY);
    // No separate body
    void Clear(GameCore::PlotCoord);
    // XP2 declaration 0x2a423a0
    void Clear(const GameCore::Map::CityPlotArray & kPlots);
#endif // XP2 scaffold
};

struct FeatureLayout {
    plot_views::Layout& plots;
    std::uint16_t lowest = 0;
    void Add(Hash);
    void Clear();
    [[nodiscard]] const plot_views::Layout& GetPlots() const;

#if 0 // XP2 scaffold
// GameCore::Map::FeatureLayout
public:
    // XP2 declaration 0x2a44120
    ~FeatureLayout();
    // XP2 declaration 0x2a44220
    FeatureLayout();
#endif // XP2 scaffold
};

struct FeaturePlots {
    harvest::World& world;
    std::vector<std::uint16_t> recycled{};
    plot_views::Layout reserved{};
    std::uint16_t AllocateLayout();
    void DeallocateLayout(Hash);
    [[nodiscard]] plot_views::Layout* EditLayout(Hash);
    bool initialized = false;
    bool Initialize();
    void Uninitialize();

#if 0 // XP2 scaffold
// GameCore::Map::FeaturePlots
public:
    // XP2 declaration 0x2a428c0
    FeaturePlots(GameCore::Map::Instance * pkParent);
    // XP2 declaration 0x2a428e0
    ~FeaturePlots();
    // No separate body
    bool IsInitialized() const;
    // No separate body
    const GameCore::Map::FeatureLayout * GetLayout(const GameCore::PlotCoord &) const;
    // XP2 declaration 0x2a429b0
    void Clear(int iX, int iY);
    // No separate body
    void Clear(GameCore::PlotCoord);
    // XP2 declaration 0x2a42aa0
    static const GameCore::Map::FeatureLayout * GetLayout(uint uiIndex);
protected:
    // XP2 declaration 0x2a427c0
    void Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2a42810
    void Read(Serialization::IStream & loadFrom);
#endif // XP2 scaffold
};

[[nodiscard]] Id GetLowestPlotIndex(const plot_views::Layout&);
void InitializeUtilities(const plot_yield::Definitions&, std::vector<Id>& classes);

struct Area {
    // Resources, improvements, rivers and wonders live on the existing world
    // tables, which are also updated by harvest and construction.
    terrain::Builder* terrain = nullptr;
    Id id = -1;
    Id plots = 0, coastal = 0, coastal_rough = 0;
    Id owned = 0, units = 0, cities = 0, population = 0, starts = 0;
    std::array<Id, 64> player_units{}, player_cities{}, player_population{}, free_specialists{}, revealed{};
    bool water = false, mountains = false, canyons = false;
    Boundaries boundaries{};
    std::array<std::vector<Id>, 64> player_yields{};
    void Initialize(Id, bool);
    void Reset();
    void ResetPlayerYields(std::vector<Id>&) const;
    void Uninitialize();
    [[nodiscard]] Id GetID() const;
    [[nodiscard]] Id GetPlotCount() const;
    [[nodiscard]] Id GetCoastalPlotCount() const;
    [[nodiscard]] Id GetCoastalHillMountainCount() const;
    [[nodiscard]] Id GetRiverEdgeCount() const;
    [[nodiscard]] Id GetTotalNaturalWonders() const;
    [[nodiscard]] Id GetResourceCount(Id) const;
    [[nodiscard]] Id GetImprovementCount(Id) const;
    [[nodiscard]] Id GetTotalImprovements() const;
    [[nodiscard]] Id GetTotalResources() const;
    [[nodiscard]] bool IsWater() const;
    [[nodiscard]] bool IsMountains() const;
    [[nodiscard]] bool IsCanyons() const;
    [[nodiscard]] bool HasNoFlatCoast() const;
    void ChangePlotCount(Id);
    void ChangeCoastalPlotCount(Id);
    void ChangeCoastalHillMountainCount(Id);
    void ChangeRiverEdgeCount(Id);
    void ChangeNaturalWonderCount(Id);
    void ChangeResourceCount(Id, Id);
    void SetMountains(bool);
    void SetCanyons(bool);
    [[nodiscard]] const Boundaries& GetBoundaries() const;
    void SetBoundaries(const Boundaries&);
    void GetTopAndBottomLatitudes(Id* top, Id* bottom) const;
    [[nodiscard]] Id GetAreaMaxLatitude() const;
    [[nodiscard]] Id GetAreaMinLatitude() const;

#if 0 // XP2 scaffold
// GameCore::Map::Area::Instance
public:
    // XP2 declaration 0x2ced6d0  stock constructor
    Area(const GameCore::Map::Area::Instance &);
    // XP2 declaration 0x2d01350  stock constructor
    Area();
    // XP2 declaration 0x2d01420
    ~Area();
    // No separate body
    void SetID(int);
    // No separate body
    int GetNaturalWonderCount() const;
#endif // XP2 scaffold
};

struct Areas {
    explicit Areas(Instance&);
    Instance& parent;
    regions::Slots<Area> slots{};
    void Initialize();
    [[nodiscard]] const regions::Slots<Area>& GetAreas() const;
    [[nodiscard]] Hash GetCount() const;
    [[nodiscard]] Id GetLandCount() const;
    [[nodiscard]] Id GetImprovementCount(Id) const;
    [[nodiscard]] const Area* FindBiggestArea(bool water) const;
    [[nodiscard]] Area* Get(Id);
    [[nodiscard]] const Area* Get(Id) const;
    [[nodiscard]] Area* First(Id& cursor, bool reverse = false);
    [[nodiscard]] const Area* First(Id& cursor, bool reverse = false) const;
    [[nodiscard]] Area* Next(Id& cursor, bool reverse = false);
    [[nodiscard]] const Area* Next(Id& cursor, bool reverse = false) const;
    Area* Add();
    void Remove(Id);
    void Clear();
    void Publish();

#if 0 // XP2 scaffold
// GameCore::Map::Area::Container
public:
    // XP2 declaration 0x2cec5b0
    ~Areas();
#endif // XP2 scaffold
};

struct Landmass {
    Id id, plots;
    bool water;
    PlotCoord sum, centroid;
    Landmass();
    void Initialize(Id, bool);
    void SetID(Id);
    [[nodiscard]] Id GetID() const;
    [[nodiscard]] Id GetPlotCount() const;
    [[nodiscard]] bool IsWater() const;
    void ChangePlotCount(Id);
    void ChangeCentroid(PlotCoord);
    [[nodiscard]] const PlotCoord& GetCentroid() const;

#if 0 // XP2 scaffold
// GameCore::Map::Landmass::Instance
public:
    // XP2 declaration 0x2cefaa0
    Landmass(const GameCore::Map::Landmass::Instance &);
    // XP2 declaration 0x2d026c0
    ~Landmass();
#endif // XP2 scaffold
};

struct Landmasses {
    explicit Landmasses(Instance&);
    Instance& parent;
    regions::Slots<Landmass> slots{};
    [[nodiscard]] const regions::Slots<Landmass>& GetLandmasses() const;
    [[nodiscard]] const Landmass* Get(Id) const;
    [[nodiscard]] Landmass* Get(Id);
    Landmass* Add();
    void Remove(Id);
    void Clear();
    void Publish();

#if 0 // XP2 scaffold
// GameCore::Map::Landmass::Container
public:
    // XP2 declaration 0x2a48f50
    ~Landmasses();
    // No separate body
    int GetCount() const;
    // XP2 declaration 0x2ceebd0
    int GetCountOfSize(int iPlotCount, bool bMustBeLand) const;
    // XP2 declaration 0x2ceecb0
    int GetSizeNthSmallest(int n, bool bMustBeLand) const;
    // XP2 declaration 0x2ceee70
    const GameCore::Map::Landmass::Instance * First(int * pIterIdx, bool bRev) const;
    // XP2 declaration 0x2ceee90
    GameCore::Map::Landmass::Instance * First(int * pIterIdx, bool bRev);
    // XP2 declaration 0x2ceeeb0
    const GameCore::Map::Landmass::Instance * Next(int * pIterIdx, bool bRev) const;
    // XP2 declaration 0x2ceeed0
    GameCore::Map::Landmass::Instance * Next(int * pIterIdx, bool bRev);
#endif // XP2 scaffold
};

struct LandmassBuilder {
    explicit LandmassBuilder(Instance&);
    Instance& parent;
    Landmass* current = nullptr;
    void Initialize();
    void Recalculate();
    void Calculate();
    bool LandmassValid(movement::PathNode*, movement::PathNode&);
    bool JoinLandmass(movement::PathNode&, Id event);
};

struct AreaBuilder : movement::PathCallbacks {
    explicit AreaBuilder(Instance&);
    Instance& parent;
    std::unique_ptr<movement::TwoLayer> finder{};
    Area* current = nullptr;
    // Both flood fills reuse the same search with different delegates.
    LandmassBuilder* landmass = nullptr;
    void Initialize();
    [[nodiscard]] movement::TwoLayer* GetPathfinder();
    void Recalculate();
    void Calculate();
    bool PathDest(PlotCoord) const override;
    bool AreaValid(movement::PathNode*, movement::PathNode&);
    bool JoinArea(movement::PathNode&, Id event);
    bool PathValid(movement::PathNode*, movement::PathNode&) override;
    bool PathNodeAdd(movement::PathNode&, Id event) override;

#if 0 // XP2 scaffold
// GameCore::Map::Area::Builder
public:
    // XP2 declaration 0x2cebd50
    ~AreaBuilder();
#endif // XP2 scaffold
};

// Bind to the same mutable geometry used by all of the plot views. The
// initializer and referenced managers outlive this instance.
struct Instance {
    Map& grid;
    terrain::Builder& terrain;
    harvest::World& resources;
    builder::World& build;
    initialization::Initializer& game;
    CityPlots cities;
    FeaturePlots features;
    terrain::Territories territories{grid};
    TerritoryBuilder territory_builder{*this};
    world::Fallout* fallout = nullptr;
    culture_operations::NationalParks* parks = nullptr;
    Areas areas;
    AreaBuilder area_builder;
    Landmasses landmasses;
    LandmassBuilder landmass_builder;
    regions::Builder regions;
    initialization::StartRegions starts;
    Id owned_plots = 0;
    std::vector<Id> terrain_classes{};
    std::function<void(std::string_view)> register_key{};
    std::function<void(Instance&)> formation_movement{}, trade_movement{}, initialized{};
    Instance(Map&, terrain::Builder&);
    ~Instance();
    Instance(const Instance&) = delete;
    Instance& operator=(const Instance&) = delete;
    void Initialize();
    void Initialize(const MapParameters&);
    void Uninitialize();
    void Reset(const MapParameters&);
    void InitPlots();
    void RestoreMapSize(Hash size) { grid.map_size_ = size; }
    [[nodiscard]] NotificationTarget GetCity(Hash plot) const;
    [[nodiscard]] const found_city::Plot& GetCityAttributes(PlotCoord) const;
    [[nodiscard]] const plot_yield::Rules& GetImprovementYields() const;
    [[nodiscard]] bool CanAccessResourceForProjectProduction(const found_city::Record&, Id resource) const;
    [[nodiscard]] terrain::Territories& EditTerritories();
    bool RestoreVisibility(Hash mask);
    bool SwapVisibility(Id previous);
    bool GameRestoreVisibility();
    bool GameSwapVisibility(Id previous);
    void BindVisibility(AutoplayEffects&);
    void InitializeComponents();
    void UninitializeComponents();
    [[nodiscard]] CityPlots& GetCityPlots();
    [[nodiscard]] const CityPlots& GetCityPlots() const;
    [[nodiscard]] FeaturePlots& EditFeaturePlots();
    [[nodiscard]] const FeaturePlots& GetFeaturePlots() const;
    [[nodiscard]] visibility::Manager& EditPlayerVisibility();
    [[nodiscard]] visibility::Manager& GetPlayerVisibility();
    [[nodiscard]] const visibility::Manager& GetPlayerVisibility() const;
    [[nodiscard]] const visibility::Instance& GetPlayerVisibility(Id player) const;
    [[nodiscard]] initialization::UnitContainer& EditUnits();
    [[nodiscard]] const initialization::UnitContainer& GetUnits() const;
    [[nodiscard]] found_city::World& EditCities();
    [[nodiscard]] const found_city::World& GetCities() const;
    [[nodiscard]] Areas& EditAreas();
    [[nodiscard]] const Areas& GetAreas() const;
    [[nodiscard]] Landmasses& EditLandmasses();
    [[nodiscard]] const Landmasses& GetLandmasses() const;
    [[nodiscard]] regions::Container& EditRegions();
    [[nodiscard]] const regions::Container& GetRegions() const;
    [[nodiscard]] std::vector<terrain::Continent>& EditContinents();
    [[nodiscard]] const std::vector<terrain::Continent>& GetContinents() const;
    [[nodiscard]] AreaBuilder& GetAreaBuilder();
    [[nodiscard]] const AreaBuilder& GetAreaBuilder() const;
    [[nodiscard]] LandmassBuilder& GetLandmassBuilder();
    [[nodiscard]] const LandmassBuilder& GetLandmassBuilder() const;
    [[nodiscard]] regions::Builder& GetRegionBuilder();
    [[nodiscard]] const regions::Builder& GetRegionBuilder() const;
    [[nodiscard]] initialization::StartRegions& GetStartPositioner();
    [[nodiscard]] const initialization::StartRegions& GetStartPositioner() const;
    [[nodiscard]] terrain::Builder& GetTerrainBuilder();
    [[nodiscard]] const terrain::Builder& GetTerrainBuilder() const;
    [[nodiscard]] builder::World& GetImprovementBuilder();
    [[nodiscard]] const builder::World& GetImprovementBuilder() const;
    [[nodiscard]] harvest::World& GetResourceBuilder();
    [[nodiscard]] const harvest::World& GetResourceBuilder() const;
    [[nodiscard]] builder::Routes* GetRouteBuilder();
    [[nodiscard]] const builder::Routes* GetRouteBuilder() const;
    [[nodiscard]] Id GetResourceCount(Hash) const;
    [[nodiscard]] Id GetLandResourceCount(Hash) const;
    [[nodiscard]] Id GetFeatureCount(Hash) const;
    [[nodiscard]] Id GetLandPlotCount() const;
    [[nodiscard]] Id GetOwnedPlotCount() const;
    [[nodiscard]] Id GetNaturalWonderCount() const;
    void ChangeResourceCount(Id, Id);
    void ChangeLandResourceCount(Id, Id);
    void ChangeLandPlotCount(Id);
    void ChangeOwnedPlots(Id);
    void ChangeNaturalWonderCount(Id);
    [[nodiscard]] plot_views::Instance View(Id) const;
    [[nodiscard]] bool FindWater(const Map::Plot*, Id range, bool fresh) const;
    [[nodiscard]] bool FindSecondContinent(const Map::Plot*, Id range) const;
    [[nodiscard]] bool IsNearContinent(const Map::Plot*, Id continent, Id range) const;
    [[nodiscard]] bool AreSameArea(PlotCoord, PlotCoord) const;
    // Bind the shared game registry when available. Standalone maps own their declarations.
    mutable VariantKeys local_property_keys{};
    VariantKeys* variants = nullptr;
    [[nodiscard]] VariantKeys& GetPropertyValueManager() const;

#if 0 // XP2 scaffold
// GameCore::Map::Instance
public:
    // XP2 declaration 0x2a47590  stock constructor
    Instance(GameCore::Game::Instance * pkParent);
    // XP2 declaration 0x2a47950
    // XP2 declaration 0x2a47b20
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2a496d0
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2a496e0
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2a496f0  stock game-access
    virtual GameCore::Map::Plot::Instance * EditPlot(int iIndex);  // virtual slot 8
    // XP2 declaration 0x2a49760  stock game-access
    virtual GameCore::Map::Plot::Instance * EditPlotUnchecked(int iIndex);  // virtual slot 10
    // XP2 declaration 0x2a48980  stock game-access
    virtual GameCore::Map::Plot::Instance * EditPlot(int iX, int iY);  // virtual slot 12
    // XP2 declaration 0x2a48c50
    virtual GameCore::Map::Plot::Instance * EditPlotCheckInvalid(int iX, int iY);  // virtual slot 16
    // XP2 declaration 0x2a48cd0
    virtual GameCore::Map::Plot::Instance * EditPlotCheckInvalid(const GameCore::PlotCoord & kLocation);  // virtual slot 18
    // XP2 declaration 0x2a48d60
    virtual GameCore::Map::Plot::Instance * EditPlotUnchecked(int iX, int iY);  // virtual slot 20
    // XP2 declaration 0x2a48dd0
    virtual GameCore::Map::Plot::Instance * EditPlotUnchecked(const GameCore::PlotCoord & kLocation);  // virtual slot 22
    // XP2 declaration 0x2a48960  stock game-access
    GameCore::Game::Instance * GetGame() const;
    // XP2 declaration 0x2a488a0
    GameCore::Map::Improvement::Yields & GetImprovementYields();
    // XP2 declaration 0x2a48490
    bool RestoreVisualState();
    // XP2 declaration 0x2a48970
    const GameCore::Game::Instance & GetParent() const;
    // XP2 declaration 0x2a48950
    GameCore::Game::Instance & EditParent();
protected:
    // XP2 declaration 0x2a47f30
    void Setup();
#endif // XP2 scaffold
};

} // namespace c6::map

#if 0 // XP2 scaffold
// GameCore::Map::CityContainer
namespace GameCore::Map {
class CityContainer {
public:
    // XP2 declaration 0x2a415f0
    CityContainer(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2a41600
    ~CityContainer();
    // XP2 declaration 0x2a41610
    void Initialize(uint uiWidth, uint uiHeight);
    // XP2 declaration 0x2a41620
    void Uninitialize();
    // XP2 declaration 0x2a41820
    void Clear();
    // XP2 declaration 0x2c8a870
    GameCore::Player::ComponentID GetCity(int iX, int iY) const;
    // No separate body
    const GameCore::Map::Plot::CityAttributes & GetCityAttributes(int, int) const;
    // XP2 declaration 0x2a41800
    void AddCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation);
    // No separate body
    void AddCity(const GameCore::Player::ComponentID &, int, int);
    // XP2 declaration 0x2a41810
    void RemoveCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation);
    // No separate body
    void RemoveCity(const GameCore::Player::ComponentID &, int, int);
protected:
    uint m_uiWidth;  // offset 0x0
    uint m_uiHeight;  // offset 0x4
    GameCore::Map::IInstance * m_pkParent;  // offset 0x8
};
}
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// Free functions and template instantiations
    // XP2 declaration 0x2a474e0  stock game-access
    // DWARF Map_Instance.cpp:149
    const GameCore::Map::Instance & GameCore::Map::Get();
    // XP2 declaration 0x2a47570  stock game-access
    // DWARF Map_Instance.cpp:193
    GameCore::Map::Instance & GameCore::Map::EditInstance();
    // XP2 declaration 0x2a47580  stock game-access
    // DWARF Map_Instance.cpp:201
    GameCore::Map::Instance & GameCore::Map::Edit();
#endif // XP2 scaffold
