#pragma once

#include "FAutoArchive.hpp"
#include "GameCore/YieldIndexList.hpp"
#include "FAutoVariable.hpp"
#include "XP2/Types.hpp"
#include "GameCore/Game/Component/IInstance.hpp"

#include "GameCore/Map/IInstance.hpp"
#include "Simulation/Economic.hpp"
#include "GameCore/City/Trade.hpp"
#include "GameCore/Trade/Movement.hpp"
#include "GameCore/Unit/Trade.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

#include <EASTL/hash_map.h>

#include <array>
#include <cstdint>
#include <deque>
#include <functional>
#include <list>
#include <map>
#include <optional>
#include <set>
#include <vector>

namespace Simulation {
struct CityYields;
}

namespace GameCore { class Random; }
namespace Simulation::Research { struct BoostWorld; }
namespace Simulation::Initialization { struct GrantPlayer; }
namespace GameCore::Game { struct Signals; }
namespace GameCore::City { struct Resources; struct Placement; }
namespace Simulation::Religion { struct ReligionStats; }
namespace GameCore::City { struct Religion; }

namespace Simulation::Trade {

using Path = std::vector<Int>;
using Amounts = std::vector<Int>; // Raw signed Q8 by yield index.

}

namespace GameCore::Trade {

struct Route {
    Route(Simulation::Trade::Int yield_count = 6);
    Route(const Route&);
    Route& operator=(const Route&);
    Simulation::Trade::Int id = -1, turn = -1;
    Simulation::Trade::UnitID trader{};
    Simulation::Trade::CityID origin = Simulation::Trade::no_city, destination = Simulation::Trade::no_city;
    Simulation::Trade::Int resource = -1, resource_amount = 0;
    eastl::vector<FixedPointT<8>> origin_bonus{}, destination_bonus{};
    bool finalizing = false;

    void Initialize(Simulation::Trade::Int number, Simulation::Trade::Int start, Simulation::Trade::UnitID unit, Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yields);
    [[nodiscard]] Simulation::Trade::Int GetID() const;
    [[nodiscard]] Simulation::Trade::UnitID GetTraderUnit() const;
    [[nodiscard]] Simulation::Trade::Int GetResourceTypeAttached() const;
    [[nodiscard]] Simulation::Trade::Int GetResourceAmountAttached() const;
    void SetResourceAttached(Simulation::Trade::Int type, Simulation::Trade::Int amount);
    void SetFinalizing();
    [[nodiscard]] Simulation::Trade::CityID GetOriginCity() const;
    [[nodiscard]] Simulation::Trade::CityID GetDestinationCity() const;
    void AdjustOriginYieldAmount(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    void AdjustDestinationYieldAmount(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetOriginYieldBonus(Simulation::Trade::Int yield) const;
    Simulation::Trade::Int GetDestinationYieldBonus(Simulation::Trade::Int yield) const;
    Simulation::Trade::Int GetOriginYieldAmount(Manager& game, Simulation::Trade::Int yield) const;
    Simulation::Trade::Int GetDestinationYieldAmount(Manager& game, Simulation::Trade::Int yield) const;

public:
    // XP2 declaration 0x2c117a0
    ~Route();
    // XP2 declaration 0x2c11a50
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2c11b40
    String::Basic toLogString() const;
};

// Removal records retain graph endpoints independently of the route payload.
struct CityRouteInfo {
    Route route;
    Simulation::Trade::CityID origin = Simulation::Trade::no_city, destination = Simulation::Trade::no_city;

    CityRouteInfo();
    CityRouteInfo(const CityRouteInfo&);
    CityRouteInfo(CityRouteInfo&&);
    CityRouteInfo& operator=(const CityRouteInfo&);
    CityRouteInfo& operator=(CityRouteInfo&&);

public:
    // XP2 declaration 0x2bfd7c0
    ~CityRouteInfo();
};

// Vertex payloads are two 32-bit words. Only the tag determines their meaning.
struct Vertex {
    enum class Kind : std::uint16_t { city, unit, plot, invalid = UINT16_MAX };
    Kind kind = Kind::invalid;
    Simulation::Trade::CityID city = Simulation::Trade::no_city;

    Vertex();
    explicit Vertex(Kind type);
    explicit Vertex(Simulation::Trade::CityID key);
    explicit Vertex(Simulation::Trade::UnitID key);
    explicit Vertex(Simulation::PlotCoord location);
    Vertex(Kind type, Simulation::Trade::Int first, Simulation::Trade::Int second);
    [[nodiscard]] bool IsValid() const;
    [[nodiscard]] std::size_t GetHash() const;
    [[nodiscard]] Simulation::Trade::Int GetPlayer(const Manager* game = nullptr) const;
    [[nodiscard]] Simulation::Trade::CityID AsCityID() const;
    [[nodiscard]] Simulation::Trade::UnitID AsUnitID() const;
    [[nodiscard]] Simulation::PlotCoord AsPlotCoord() const;
    [[nodiscard]] bool HasActiveTradingPost(Simulation::Trade::Int owner, const Manager&) const;
    bool operator==(const Vertex&) const;
    bool operator<(Vertex other) const;

    void Write(Serialization::OStream& saveTo) const;
    void Read(Serialization::IStream& loadFrom);
    // XP2 declaration 0x2bf8580
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

struct Graph;

// Reverse directions have separate edges and separate cached paths.
struct Edge {
    Simulation::Trade::Int id = -1;
    Vertex origin{}, destination{};
    Route route{};
    bool active = false;
    Simulation::Trade::Int starts = 0, ends = 0;
    Simulation::Trade::Path path{};
    Simulation::Trade::Int cursor = 0;
    bool forward = false;
    Graph* graph = nullptr;
    FAutoArchiveClassContainer<Edge> m_syncArchive{*this, "Trade::Edge"};

    Edge();
    Edge(const Edge&);
    ~Edge();
    Edge& operator=(const Edge&);
    Edge& Assign(const Edge&);
    void Initialize(Simulation::Trade::Int number, const Vertex& from, const Vertex& to);
    void AttachAutoArchive();
    [[nodiscard]] FAutoArchive& GetAutoArchive();
    [[nodiscard]] Simulation::Trade::Int GetID() const;
    [[nodiscard]] bool IsValid() const;
    void AddNewPath(const Simulation::Trade::Path&);
    void AddNewRoute(const Route& value);
    void RemoveCurrentRoute();
    void AddNewPathFromCacheResult(const GameCore::Map::IInstance& map, const std::vector<Simulation::PlotCoord>& nodes);
    Simulation::Trade::Int AdvancePathToNextPlot();

    void Write(Serialization::OStream& saveTo) const;
    void Read(Serialization::IStream& loadFrom);
};

struct Graph {
    struct VertexHash {
        std::size_t operator()(const Vertex&) const;
    };
    struct InnerMap {
        using Entry = std::pair<Vertex, Edge*>;
        std::vector<Entry> slots{};
        std::size_t count = 0;
        Edge* Find(Vertex) const;
        void Set(Vertex, Edge*);
        void Erase(Vertex);

    private:
        std::size_t home(Vertex) const;
        std::size_t locate(Vertex) const;
    };
    using Adjacency = eastl::hash_map<Vertex, InnerMap, VertexHash>;
    Graph();
    ~Graph();
    Simulation::Trade::Int next_id = 0;
    FAutoArchiveClassContainer<Graph> m_syncArchive{*this, "Trade::Graph"};
    // Keep edge addresses stable across unrelated allocations and frees.
    std::list<Edge> edges{};
    std::map<Simulation::Trade::Int, Edge*> by_id{};
    Adjacency outgoing{51}, incoming{51};
    std::optional<Simulation::Trade::JobSet> jobs{};

    void Initialize();
    void Clear();
    void Uninitialize();
    bool Validate() const;
    Edge* EditEdge(Simulation::Trade::Int id);
    Edge* EditEdge(Vertex from, Vertex to);
    const Edge* GetEdge(Vertex from, Vertex to) const;
    Edge* AddEdge(Vertex from, Vertex to);
    bool RemoveEdgeByID(Simulation::Trade::Int id);
    Edge* EditEdge(Simulation::Trade::CityID from, Simulation::Trade::CityID to);
    Edge* AddEdge(Simulation::Trade::CityID from, Simulation::Trade::CityID to);
    void AddPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to, const Simulation::Trade::Path& path);
    void AddRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, const Route& route);
    void AddRouteToCity(Simulation::Trade::CityID from, Simulation::Trade::CityID to, const Route& route);
    bool HasRouteToCity(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    bool HasRouteToCity(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::UnitID trader) const;
    Route* EditRoute(Vertex from, Vertex to);
    const Route* GetRoute(Vertex from, Vertex to) const;
    Simulation::Trade::Int CountRouteStarts(Vertex from, Vertex to) const;
    Simulation::Trade::Int CountRouteCompletions(Vertex from, Vertex to) const;
    Simulation::Trade::Int CountRouteToCityStarts(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    Simulation::Trade::Int CountRouteToCityCompletions(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    bool HasPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    Route* EditRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to);
    const Edge* GetEdge(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    const Route* GetRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    const Simulation::Trade::Path* GetPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    bool HasRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    bool HasRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::UnitID trader) const;
    bool RemoveRouteByCityPair(Simulation::Trade::CityID from, Simulation::Trade::CityID to, CityRouteInfo& removed);
    void RemoveRouteByUnit(Simulation::Trade::UnitID unit, CityRouteInfo& removed);
    void RemoveRoutesByCity(Simulation::Trade::CityID city, std::vector<CityRouteInfo>& removed);
    void RemoveRoutesByPlayer(Simulation::Trade::Int player, std::vector<CityRouteInfo>& removed);
    void RemoveRoutesByPlayerPair(Simulation::Trade::Int from, Simulation::Trade::Int to, std::vector<CityRouteInfo>& removed);
    void IterateRoutes(const std::function<void(const Route&)>& visit) const;
    bool HasActiveRoute(Simulation::Trade::Int index) const;
    std::uint64_t GetPlotRouteConnectivity(const Manager& game, Simulation::PlotCoord plot) const;
    void IterateIncomingRoutes(Simulation::Trade::CityID city, const std::function<void(const Route&)>& visit) const;
    void IterateOutgoingRoutes(Simulation::Trade::CityID city, const std::function<void(const Route&)>& visit) const;
    Simulation::Trade::Int CountOutgoingRoutes(Vertex v) const;
    Simulation::Trade::Int CountIncomingRoutes(Vertex v) const;
    Simulation::Trade::Int CountOutgoingRoutesYield(Manager& game, Vertex v, Simulation::Trade::Int yield) const;
    Simulation::Trade::Int CountIncomingRoutesYield(Manager& game, Vertex v, Simulation::Trade::Int yield) const;
    Simulation::Trade::Int CountOutgoingRoutes(Simulation::Trade::CityID city) const;
    Simulation::Trade::Int CountIncomingRoutes(Simulation::Trade::CityID city) const;
    Simulation::Trade::Int CountOutgoingRoutesYield(Manager& game, Simulation::Trade::CityID city, Simulation::Trade::Int yield) const;
    Simulation::Trade::Int CountIncomingRoutesYield(Manager& game, Simulation::Trade::CityID city, Simulation::Trade::Int yield) const;
    void SubmitJob(Simulation::Trade::JobSet&, PathfinderCachingJob&);
    void RunJobs(Simulation::Trade::JobSet&);
    void WaitForJobs(Simulation::Trade::JobSet&);
    void AddPathToCity(Simulation::Trade::CityID from, Simulation::Trade::CityID to, const Simulation::Trade::Path& path);
    const Simulation::Trade::Path* GetPathToCity(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    void UpdatePaths(Manager& game, Simulation::Trade::CityID from, Simulation::Trade::Int owner);
    void UpdatePathsFromCity(Manager& game, Simulation::Trade::CityID city);

    FAutoArchive* CreateEdge(FAutoArchiveHeader& archiveHeader, Serialization::IStream& archiveData);
    bool DestroyEdge(FAutoArchiveHeader& destroyArchive);
    void EdgeVertexesChanged(FAutoVariableBase* desyncedVariableBase);
};

} // namespace GameCore::Trade

namespace Simulation::Trade {

struct DistrictRow {
    Int district, yield;
    float origin, domestic_destination, international_destination;
};

struct Efficiency {
    Int domains = 0, portals = 0, best_route = 0, water = 0;
    Int max_ratio_q8 = 0;
};

}

namespace GameCore::Trade {

struct PathTransportationFeatures {
    PathTransportationFeatures();
    Simulation::Trade::Int foreign_posts = 0, own_posts = 0;
    Simulation::Trade::Int domains = 0, portals = 0, best_route = 0, water = 0;

    Simulation::Trade::Int CalculateTransportationEfficiencyScore(const Simulation::Trade::Efficiency* parameters) const;
};

} // namespace GameCore::Trade

namespace Simulation::Trade {

struct Plot {
    Int owner = -1, road = -1, buildable_road = -1;
    bool pillaged = false, water = false, multiple_domains = false;
    bool mountain = false, impassable = false, trade_embark = false;
    Int danger = 0, movement_cost = 0;
    CityID district_city = no_city;
    // Domain mask when plot city attributes supply domains, sea 1 and land 4.
    std::optional<unsigned> domains{};
    std::optional<Nodes> portal{};
};

}

namespace Simulation::Trade {

struct DefinitionCounts {
    Int yields = 6, improvements = 0, terrains = 0;
};

struct PlayerRates {
    using Column = eastl::vector<FixedPointT<8>>;
    using Table = eastl::vector<GameCore::YieldIndexList<FixedPointT<8>>>;
    Column flat;
    Column domestic;
    Column city_state;
    Column domestic_specialty;
    Column international_specialty;
    Column international;
    Column domestic_overseas;
    Column international_overseas;
    Column cultural;
    Column city_state_district;
    Column ally_origin;
    Column ally_destination;
    Column suzerain_origin;
    Column suzerain_destination;
    Column give_foreign;
    Column foreign_post;
    Column own_post;
    Column path_tile;
    Column per_follower;
    Column international_multiplier;
    Column origin_multiplier;
    Column destination_multiplier;
    Table per_player;
    Table origin_improvement;
    Table destination_improvement;
    Table local_improvement;
    Table origin_domestic_terrain;
    Table destination_domestic_terrain;
    Table origin_international_terrain;
    Table destination_international_terrain;

    void Reset(DefinitionCounts);
};

}

namespace GameCore::Player {

struct Instance;

struct Trade {
    Simulation::Trade::Int civics = 0, technologies = 0, progress_divisor = 0; // Excluding repeats.
    Simulation::Trade::Int capacity = 0, last_capacity = 0, suzerain = -1, follower_religion = -1;
    bool alive = true, major = true, city_state = false;
    Simulation::Trade::Int immediate_post = 0, gain_radius = 0, improved_level = 0;
    Simulation::Trade::Int domestic_disabled = 0, majors_disabled = 0, minors_disabled = 0;
    std::optional<Simulation::Trade::Int> minor_bonus{};
    std::map<Simulation::Trade::Int, Simulation::Trade::Int> congress_percent{};
    std::set<Simulation::Trade::Int> met{}, war{}, allied{}, dominant{}, revealed{};
    std::vector<GameCore::Unit::Trade> units{};
    // Bind the grant roster when units are owned by the gameplay world.
    Simulation::Initialization::GrantPlayer* roster = nullptr;
    GameCore::Unit::Trade* FindUnit(Simulation::Trade::UnitID);
    void ForEachUnit(const std::function<void(GameCore::Unit::Trade&)>&);
    bool AnyUnit(const std::function<bool(const GameCore::Unit::Trade&)>&) const;
    bool barbarian = false, scratch = false, observer = false;
    Simulation::Trade::Int anyone_trade_to_favor = 0, anyone_plunder_favor = 0;

    bool human = false;
    Simulation::Trade::Int extra_range = 0, extra_land = 0, extra_water = 0;
    Simulation::Trade::Int forbid_domestic_land = 0, forbid_international_land = 0;
    const GameCore::Rules::Players::Shared::Instance* embark_rules = nullptr;
    std::set<Simulation::Trade::Int> embarkable_units{}; // Resolved eligibility when movement rules are unbound.
    std::function<void()> range_changed{};

    Simulation::Trade::Int owner = -1;
    std::uint32_t archive_id = UINT32_MAX;
    Simulation::Trade::DefinitionCounts definitions{};
    Simulation::Trade::Int founded_religion = -1;
    const Simulation::Religion::ReligionStats* religion = nullptr;
    Simulation::Trade::Int free_tech = 0, free_civic = 0, meeting_capacity = 0;
    eastl::vector<bool> granted_civic, granted_tech;
    Simulation::Trade::PlayerRates rates;

    Trade(Simulation::ArchiveSync* sync = nullptr);
    void Initialize(const Instance&, Simulation::Trade::DefinitionCounts counts);
    void Initialize(Simulation::Trade::Int id, bool participant, Simulation::Trade::DefinitionCounts counts);
    void Reset(Simulation::Trade::DefinitionCounts counts);
    void Uninitialize();
    Simulation::Trade::Int GetPlayer() const;
    Simulation::Trade::Int CountOutgoingRoutes(const GameCore::Trade::Manager* game) const;
    [[nodiscard]] Simulation::Trade::Int GetImprovedRouteLevel() const;
    void ChangeImprovedRouteLevel(Simulation::Trade::Int delta);
    bool IsInternationalMajorsTradeDisabled() const;
    void ChangeInternationalMajorsTradeDisabledCount(GameCore::Trade::Manager& game, Simulation::Trade::Int delta);
    bool IsInternationalMinorsTradeDisabled() const;
    void ChangeInternationalMinorsTradeDisabledCount(GameCore::Trade::Manager& game, Simulation::Trade::Int delta);
    bool IsDomesticTradeDisabled() const;
    void ChangeDomesticTradeDisabledCount(GameCore::Trade::Manager& game, Simulation::Trade::Int delta);
    Simulation::Trade::Int CalcFavorPerTurnFromTradePartners(const GameCore::Trade::Manager& game, Simulation::Trade::Int rate) const;
    void AddForbidLandRouteDomestic();
    void RemoveForbidLandRouteDomestic();
    void AddForbidLandRouteInternational();
    void RemoveForbidLandRouteInternational();
    void SetGainTilesEnRouteRadius(Simulation::Trade::Int radius);
    Simulation::Trade::Int GetGainTilesEnRouteRadius() const;
    bool IsGainTilesEnRoute() const;
    void ChangeImmediateTradingPost(Simulation::Trade::Int delta);
    bool IsImmediateTradingPost() const;

    Simulation::Trade::Int GetFreeTechBoostFirstTradingPostEachCiv() const;
    void ChangeFreeTechBoostFirstTradingPostEachCiv(Simulation::Trade::Int delta);
    Simulation::Trade::Int GetFreeCivicBoostFirstTradingPostEachCiv() const;
    void ChangeFreeCivicBoostFirstTradingPostEachCiv(Simulation::Trade::Int delta);
    Simulation::Trade::Int GetTradeRouteCapacityIncreaseOnMeeting() const;
    void ChangeTradeRouteCapacityIncreaseOnMeeting(Simulation::Trade::Int delta);
    void OnTradePostToBeCreated(const GameCore::Trade::Manager&, const GameCore::City::Trade* city, Simulation::Trade::Int builder);
    void OnPlayersMet(const GameCore::Trade::Manager&, const Trade* first, const Trade* second);
    const GameCore::Trade::Manager* manager = nullptr;
    [[nodiscard]] int GetOutgoingRouteCapacity() const;
    void ChangeOutgoingRouteCapacity(int delta);
    void OnPlayerEraChanged(const GameCore::Trade::Manager&, const Trade* player, Simulation::Trade::Int era) const;

    Simulation::Trade::Int GetYieldPerFollowerReligion() const;
    void ChangeYieldBonusForProgressDifference(Simulation::Trade::Int divisor);
    Simulation::Trade::Int GetFlatYieldBonus(Simulation::Trade::Int yield) const;
    void ChangeFlatYieldBonus(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetFlatYieldBonusForDomestic(Simulation::Trade::Int yield, bool overseas) const;
    void ChangeFlatYieldBonusForDomestic(Simulation::Trade::Int yield, bool overseas, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetPerSpecialtyDistrictYieldBonusForDomestic(Simulation::Trade::Int yield) const;
    void ChangePerSpecialtyDistrictYieldBonusForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetPerSpecialtyDistrictYieldBonusForInternational(Simulation::Trade::Int yield) const;
    void ChangePerSpecialtyDistrictYieldBonusForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetFlatYieldBonusForCulturalDominance(Simulation::Trade::Int yield) const;
    void ChangeFlatYieldBonusForCulturalDominance(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetFlatYieldBonusForInternational(Simulation::Trade::Int yield, bool overseas) const;
    void ChangeFlatYieldBonusForInternational(Simulation::Trade::Int yield, bool overseas, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetCityStateDistrictTradeRouteBonus(Simulation::Trade::Int yield) const;
    void ChangeCityStateDistrictTradeRouteBonus(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetOriginYieldForAllyRoute(Simulation::Trade::Int yield) const;
    void ChangeOriginYieldForAllyRoute(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetDestinationYieldForAllyRoute(Simulation::Trade::Int yield) const;
    void ChangeDestinationYieldForAllyRoute(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetOriginYieldForSuzerainRoute(Simulation::Trade::Int yield) const;
    void ChangeOriginYieldForSuzerainRoute(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetDestinationYieldForSuzerainRoute(Simulation::Trade::Int yield) const;
    void ChangeDestinationYieldForSuzerainRoute(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetFlatYieldBonusToOthers(Simulation::Trade::Int yield) const;
    void ChangeFlatYieldBonusToOthers(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetYieldPerTradingPostInForeignCity(Simulation::Trade::Int yield, const GameCore::Trade::Manager& game) const;
    void ChangeYieldPerTradingPostInForeignCity(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetYieldPerTradingPostInOwnCity(Simulation::Trade::Int yield, const GameCore::Trade::Manager& game) const;
    void ChangeYieldPerTradingPostInOwnCity(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetInternationalYieldModifier(Simulation::Trade::Int yield) const;
    void ChangeInternationalYieldModifier(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetOriginYieldModifier(Simulation::Trade::Int yield) const;
    void ChangeOriginYieldModifier(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetDestinationYieldModifier(Simulation::Trade::Int yield) const;
    void ChangeDestinationYieldModifier(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetYieldForPlayer(Simulation::Trade::Int yield, Simulation::Trade::Int player) const;
    void ChangeYieldForPlayer(Simulation::Trade::Int yield, Simulation::Trade::Int player, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetOriginYieldPerImprovementAtDestination(Simulation::Trade::Int yield, Simulation::Trade::Int improvement) const;
    void ChangeOriginYieldPerImprovementAtDestination(Simulation::Trade::Int yield, Simulation::Trade::Int improvement, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetDestinationYieldPerImprovementAtDestination(Simulation::Trade::Int yield, Simulation::Trade::Int improvement) const;
    void ChangeDestinationYieldPerImprovementAtDestination(Simulation::Trade::Int yield, Simulation::Trade::Int improvement, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetInternationalYieldPerImprovementAtOrigin(Simulation::Trade::Int yield, Simulation::Trade::Int improvement) const;
    void ChangeInternationalYieldPerImprovementAtOrigin(Simulation::Trade::Int yield, Simulation::Trade::Int improvement, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetYieldPerPathTile(Simulation::Trade::Int yield) const;
    void ChangeYieldPerPathTile(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetYieldPerFollower(Simulation::Trade::Int yield) const;
    void ChangeYieldPerFollower(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetOriginYieldPerTerrainForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int terrain) const;
    void ChangeOriginYieldPerTerrainForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int terrain, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetDestinationYieldPerTerrainForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int terrain) const;
    void ChangeDestinationYieldPerTerrainForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int terrain, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetOriginYieldPerTerrainForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int terrain) const;
    void ChangeOriginYieldPerTerrainForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int terrain, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetDestinationYieldPerTerrainForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int terrain) const;
    void ChangeDestinationYieldPerTerrainForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int terrain, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetFlatYieldBonusForCityState(Simulation::Trade::Int yield) const;
    void ChangeFlatYieldBonusForCityState(Simulation::Trade::Int yield, Simulation::Trade::Int delta);

    Simulation::Trade::Int GetRouteRange(Simulation::Trade::Int base) const;
    Simulation::Trade::Int GetLandRangeRefuel(Simulation::Trade::Int base) const;
    Simulation::Trade::Int GetWaterRangeRefuel(Simulation::Trade::Int base) const;
    void ChangeExtraRouteRange(Simulation::Trade::Int delta);
    void ChangeExtraLandRangeRefuel(Simulation::Trade::Int delta);
    void ChangeExtraWaterRangeRefuel(Simulation::Trade::Int delta);
    bool IsForbidLandRouteDomestic() const;
    bool IsForbidLandRouteInternational() const;
    void ChangeAnyoneTradeToFavor(Simulation::Trade::Int delta);
    Simulation::Trade::Int GetAnyoneTradeToFavor() const;
    void ChangeAnyonePlunderFavor(Simulation::Trade::Int delta);
    Simulation::Trade::Int GetAnyonePlunderFavor() const;
    bool IsAnyonePlunder() const;

public:
    // XP2 declaration 0x2b33cd0
    ~Trade();

private:
    // Release all registrations while the gameplay values are still alive.
    FAutoArchiveClassContainer<Trade> m_syncArchive;
    ParentPtr<const Instance> m_pPlayer;
};

} // namespace GameCore::Player

namespace Simulation::Trade {

struct Effects {
    std::function<void(Int)> available_capacity{}, report_capacity{}, upgrade_routes{};
    std::function<bool(std::uint32_t)> has_capability{};
    std::function<void(Int owner, Int route)> notify_upgrade{};
    std::function<void(UnitID)> active_route{}, reset_operations{};
    std::function<void(GameCore::Unit::Trade&, Int, Int)> placement{};
    std::function<void(Int, Int, Int)> set_road{};
    std::function<void(Int)> connectivity{};
    // First portal's source plot in the pair's shared area, if one exists.
    std::function<std::optional<Int>(Int first, Int second)> portal_source{};
    std::function<void(CityID, Int)> annex{}, creating_post{}, notify_post{};
    std::function<void(CityID, Int, bool)> post_changed{};
    std::function<void(GameCore::Trade::Route&)> preview{}, finalizing{};
    std::function<void(Int, CityID, CityID)> resource{};
    std::function<void(const GameCore::Trade::Route&)> started{};
    std::function<void(const GameCore::Trade::Route&, bool)> ended{};
    std::function<void(UnitID trader, Int plot, const GameCore::Trade::Route&)> notify_plunder{};
    std::function<void(UnitID actor, UnitID trader, Int plot)> plundered{};
    std::function<Int(UnitID)> plunder_modifier{};
    std::function<void(Int player, Int yield, Int amount_q8)> grant_yield{};
};

struct Signals {
    bool uninitializing = false;
    Requirements::Signal<const GameCore::Unit::Trade*> unit_destroyed{};
    Requirements::Signal<const GameCore::City::Trade*> city_destroyed{};
    Requirements::Signal<const GameCore::Player::Trade*> player_destroyed{};
    Requirements::Signal<const GameCore::Player::Trade*, const GameCore::Player::Trade*, Int, bool> war_declared{};
};

// Queries captured by CalculateOriginYieldsFromModifiers.
struct ModifierCounts {
    const GameCore::City::Trade& origin;
    const GameCore::City::Trade& destination;
    Int DestinationSpecialties() const;
    Int DestinationStrategic() const;
    Int DestinationLuxury() const;
    Int OriginSpecialties() const;
    Int OriginBonus() const;
    Int OriginLuxury() const;
    Int OriginStrategic() const;
};

void Add(Amounts& total, const Amounts& other);

}

namespace Simulation::Trade {

struct MakeTradeRoute {
    Int origin_plot = -1, destination_plot = -1, start_turn = -1;
    Int Update(GameCore::Trade::Manager& game, GameCore::Unit::Trade& unit, const std::function<void()>& finish_formation = {}) const;
    Int CheckComplete(GameCore::Trade::Manager& game, const GameCore::Unit::Trade& unit, bool& complete) const;
};

} // namespace Simulation::Trade

// Existing trade clients also use the game component through this header.
#include "GameCore/Trade/Manager.hpp"
