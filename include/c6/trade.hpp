#pragma once

#include "c6/geometry.hpp"
#include "c6/growth.hpp"
#include "c6/trade_paths.hpp"
#include "c6/trade_unit.hpp"
#include "c6/requirements.hpp"

#include <array>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <vector>

namespace c6 {
struct CityYields;
class Random;
namespace research { struct BoostWorld; }
namespace initialization { struct GameSignals; }
namespace found_city { struct CityResources; }
namespace religion { struct ReligionStats; struct CityReligion; }
}

namespace c6::trade {

using Path = std::vector<Int>;
using Amounts = std::vector<Int>; // Raw signed Q8 by yield index.

struct Route {
    Route(Int yield_count = 6);
    Route(const Route&);
    Route& operator=(const Route&);
    Int id = -1, turn = -1;
    UnitID trader{};
    CityID origin = no_city, destination = no_city;
    Int resource = -1, resource_amount = 0;
    Amounts origin_bonus{}, destination_bonus{};
    bool finalizing = false;

    void Initialize(Int number, Int start, UnitID unit, CityID from, CityID to, Int yields);
    [[nodiscard]] Int GetID() const;
    [[nodiscard]] UnitID GetTraderUnit() const;
    [[nodiscard]] Int GetResourceTypeAttached() const;
    [[nodiscard]] Int GetResourceAmountAttached() const;
    void SetResourceAttached(Int type, Int amount);
    void SetFinalizing();
    [[nodiscard]] CityID GetOriginCity() const;
    [[nodiscard]] CityID GetDestinationCity() const;
    void AdjustOriginYieldAmount(Int yield, Int delta);
    void AdjustDestinationYieldAmount(Int yield, Int delta);
    Int GetOriginYieldBonus(Int yield) const;
    Int GetDestinationYieldBonus(Int yield) const;
    Int GetOriginYieldAmount(Manager& game, Int yield) const;
    Int GetDestinationYieldAmount(Manager& game, Int yield) const;

#if 0 // XP2 scaffold
// GameCore::Trade::Route
public:
    // XP2 declaration 0x2c117a0
    ~Route();
    // No separate body
    bool operator==(const GameCore::Trade::Route &) const;
    // No separate body
    bool operator!=(const GameCore::Trade::Route &) const;
    // No separate body
    int GetStartTurn() const;
    // XP2 declaration 0x2c11a50
    AutoVariableString toString() const;
    // XP2 declaration 0x2c11b40
    String::Basic toLogString() const;
    // No separate body
    bool IsFinalizing() const;
#endif // XP2 scaffold
};

// Removal records retain graph endpoints independently of the route payload.
struct CityRouteInfo {
    Route route;
    CityID origin = no_city, destination = no_city;

    CityRouteInfo();
    CityRouteInfo(const CityRouteInfo&);
    CityRouteInfo(CityRouteInfo&&);
    CityRouteInfo& operator=(const CityRouteInfo&);
    CityRouteInfo& operator=(CityRouteInfo&&);
};

// Vertex payloads are two 32-bit words. Only the tag determines their meaning.
struct Vertex {
    enum class Kind : std::uint16_t { city, unit, plot, invalid = UINT16_MAX };
    Kind kind = Kind::invalid;
    CityID city = no_city;

    Vertex();
    explicit Vertex(Kind type);
    explicit Vertex(CityID key);
    explicit Vertex(UnitID key);
    explicit Vertex(PlotCoord location);
    Vertex(Kind type, Int first, Int second);
    [[nodiscard]] bool IsValid() const;
    [[nodiscard]] std::uint32_t GetHash() const;
    [[nodiscard]] Int GetPlayer(const Manager* game = nullptr) const;
    [[nodiscard]] CityID AsCityID() const;
    [[nodiscard]] UnitID AsUnitID() const;
    [[nodiscard]] PlotCoord AsPlotCoord() const;
    [[nodiscard]] bool HasActiveTradingPost(Int owner, const Manager&) const;
    bool operator==(const Vertex&) const;
    bool operator<(Vertex other) const {
        if (kind != other.kind) return kind < other.kind;
        return city.owner == other.city.owner ? city.id < other.city.id : city.owner < other.city.owner;
    }

#if 0 // XP2 scaffold
// GameCore::Trade::Vertex
public:
    // No separate body
    bool operator!=(const GameCore::Trade::Vertex &) const;
    // XP2 declaration 0x2bf7f10
    void Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2bf7f90
    void Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2bf8580
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

// Reverse directions have separate edges and separate cached paths.
struct Edge {
    Int id = -1;
    Vertex origin{}, destination{};
    Route route{};
    bool active = false;
    Int starts = 0, ends = 0;
    Path path{};
    Int cursor = 0;
    bool forward = false;
    std::optional<std::uint64_t> archive_id{};

    Edge();
    Edge(const Edge&);
    Edge(Edge&&) = default;
    Edge& operator=(Edge&&) = default;
    Edge& operator=(const Edge&);
    Edge& Assign(const Edge&);
    void Initialize(Int number, const Vertex& from, const Vertex& to);
    void AttachAutoArchive();
    [[nodiscard]] std::optional<std::uint64_t>& GetAutoArchive();
    [[nodiscard]] Int GetID() const;
    [[nodiscard]] bool IsValid() const;
    void AddNewPath(const Path&);
    void AddNewRoute(const Route& value);
    void RemoveCurrentRoute();
    void AddNewPathFromCacheResult(const Map& map, const std::vector<PlotCoord>& nodes);
    Int AdvancePathToNextPlot();

#if 0 // XP2 scaffold
// GameCore::Trade::Edge
public:
    // XP2 declaration 0x2bf8c30
    ~Edge();
    // XP2 declaration 0x2bf8150
    void Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2bf83c0
    void Read(Serialization::IStream & loadFrom);
#endif // XP2 scaffold
};

struct Graph {
    using Adjacency = std::map<Vertex, std::map<Vertex, std::size_t>>;
    Graph();
    std::deque<Edge> edges{};
    Int next_id = 0;

    // Index values are positions in edges. RemoveEdgeByID updates shifted positions.
    std::map<Int, std::size_t> by_id{};
    Adjacency outgoing{}, incoming{};
    std::optional<JobSet> jobs{};

    void Initialize();
    void Clear();
    void Uninitialize();
    bool Validate() const;
    Edge* EditEdge(Int id);
    Edge* EditEdge(Vertex from, Vertex to);
    const Edge* GetEdge(Vertex from, Vertex to) const;
    Edge* AddEdge(Vertex from, Vertex to);
    bool RemoveEdgeByID(Int id);
    Edge* EditEdge(CityID from, CityID to);
    Edge* AddEdge(CityID from, CityID to);
    void AddPath(CityID from, CityID to, const Path& path);
    void AddRoute(CityID from, CityID to, const Route& route);
    void AddRouteToCity(CityID from, CityID to, const Route& route);
    bool HasRouteToCity(CityID from, CityID to) const;
    bool HasRouteToCity(CityID from, CityID to, UnitID trader) const;
    Route* EditRoute(Vertex from, Vertex to);
    const Route* GetRoute(Vertex from, Vertex to) const;
    Int CountRouteStarts(Vertex from, Vertex to) const;
    Int CountRouteCompletions(Vertex from, Vertex to) const;
    Int CountRouteToCityStarts(CityID from, CityID to) const;
    Int CountRouteToCityCompletions(CityID from, CityID to) const;
    bool HasPath(CityID from, CityID to) const;
    Route* EditRoute(CityID from, CityID to);
    const Edge* GetEdge(CityID from, CityID to) const;
    const Route* GetRoute(CityID from, CityID to) const;
    const Path* GetPath(CityID from, CityID to) const;
    bool HasRoute(CityID from, CityID to) const;
    bool HasRoute(CityID from, CityID to, UnitID trader) const;
    bool RemoveRouteByCityPair(CityID from, CityID to, CityRouteInfo& removed);
    void RemoveRouteByUnit(UnitID unit, CityRouteInfo& removed);
    void RemoveRoutesByCity(CityID city, std::vector<CityRouteInfo>& removed);
    void RemoveRoutesByPlayer(Int player, std::vector<CityRouteInfo>& removed);
    void RemoveRoutesByPlayerPair(Int from, Int to, std::vector<CityRouteInfo>& removed);
    void IterateRoutes(const std::function<void(const Route&)>& visit) const;
    bool HasActiveRoute(Int index) const;
    std::uint64_t GetPlotRouteConnectivity(const Manager& game, PlotCoord plot) const;
    void IterateIncomingRoutes(CityID city, const std::function<void(const Route&)>& visit) const;
    void IterateOutgoingRoutes(CityID city, const std::function<void(const Route&)>& visit) const;
    Int CountOutgoingRoutes(Vertex v) const;
    Int CountIncomingRoutes(Vertex v) const;
    Int CountOutgoingRoutesYield(Manager& game, Vertex v, Int yield) const;
    Int CountIncomingRoutesYield(Manager& game, Vertex v, Int yield) const;
    Int CountOutgoingRoutes(CityID city) const;
    Int CountIncomingRoutes(CityID city) const;
    Int CountOutgoingRoutesYield(Manager& game, CityID city, Int yield) const;
    Int CountIncomingRoutesYield(Manager& game, CityID city, Int yield) const;
    void SubmitJob(JobSet&, PathfinderCachingJob&);
    void RunJobs(JobSet&);
    void WaitForJobs(JobSet&);
    void AddPathToCity(CityID from, CityID to, const Path& path);
    const Path* GetPathToCity(CityID from, CityID to) const;
    void UpdatePaths(Manager& game, CityID from, Int owner);
    void UpdatePathsFromCity(Manager& game, CityID city);

#if 0 // XP2 scaffold
// GameCore::Trade::Graph
public:
    // XP2 declaration 0x2bf9940
    ~Graph();
    // No separate body
    Graph(const GameCore::Trade::Graph &);
    // No separate body
    GameCore::Trade::Graph & operator=(const GameCore::Trade::Graph &);
    // XP2 declaration 0x2bfbc80
    FAutoArchive * CreateEdge(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x2bfbdc0
    bool DestroyEdge(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x2bfbec0
    void EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase);
#endif // XP2 scaffold
};

struct DistrictRow {
    Int district, yield;
    float origin, domestic_destination, international_destination;
};

struct Efficiency {
    Int domains = 0, portals = 0, best_route = 0, water = 0;
    Int max_ratio_q8 = 0;
};

struct Features {
    Int foreign_posts = 0, own_posts = 0;
    Int domains = 0, portals = 0, best_route = 0, water = 0;

    Int CalculateTransportationEfficiencyScore(const Efficiency* parameters) const;

#if 0 // XP2 scaffold
// GameCore::Trade::PathTransportationFeatures
public:
    // XP2 declaration 0x2c0d710
    Features();
#endif // XP2 scaffold
};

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

struct LocalPlot {
    CityID owner = no_city;
    Int terrain = -1, improvement = -1;
};

struct CityRates {
    Int domestic = 0, international = 0;
    Int give_domestic = 0, give_foreign = 0, receive_foreign = 0;
    Int domestic_bonus = 0, domestic_destination_strategic = 0;
    Int foreign_bonus = 0, foreign_luxury = 0, foreign_strategic = 0;
    Int foreign_destination_luxury = 0, foreign_destination_strategic = 0;
    Int per_foreign_route = 0, per_major_partner = 0;
};

struct CityTrade {
    CityID key;
    Int plot = -1;
    bool delayed_death = false;
    Int continent = -1, foreign_routes = 0;
    std::vector<bool> posts{};
    std::map<Int, Int> districts{}; // GetNumDistrictsOfType(type, true, false)
    Int specialties = 0, bonus = 0, strategic = 0, luxury = 0;
    std::map<Int, Int> followers{};
    std::vector<LocalPlot> hexspace{};
    std::vector<CityRates> rates{}; // One row per yield, all amounts in signed Q8.

    const religion::CityReligion* religion = nullptr;
    const found_city::CityResources* resources = nullptr;

    CityTrade();
    CityTrade(CityID parent, Int plot = -1, Int yields = 6);
    void InitializeLists(Int yields);
    void Initialize(CityID parent, Int yields);
    CityID GetCity() const;
    Int CountOutgoingRoutes(const Manager* game) const;
    Int CountIncomingRoutes(const Manager* game) const;
    void IterateIncomingRoutes(const Manager* game, const std::function<void(const Route&)>& visit) const;
    Int GetFlatYieldBonusToOthersForDomestic(Int yield) const;
    void ChangeFlatYieldBonusToOthersForDomestic(Int yield, Int delta);
    Int GetFlatYieldBonusToOthers(Int yield) const;
    void ChangeFlatYieldBonusToOthers(Int yield, Int delta);
    Int GetFlatYieldBonusFromOthers(Int yield) const;
    void ChangeFlatYieldBonusFromOthers(Int yield, Int delta);
    Int GetFlatYieldBonusForDomestic(Int yield) const;
    void ChangeFlatYieldBonusForDomestic(Int yield, Int delta);
    Int GetFlatYieldBonusForInternational(Int yield) const;
    void ChangeFlatYieldBonusForInternational(Int yield, Int delta);
    Int GetYieldPerLocalBonusResourceForDomestic(Int yield) const;
    void ChangeYieldPerLocalBonusResourceForDomestic(Int yield, Int delta);
    Int GetYieldPerLocalBonusResourceForInternational(Int yield) const;
    void ChangeYieldPerLocalBonusResourceForInternational(Int yield, Int delta);
    Int GetYieldPerDestinationLuxuryResourceForInternational(Int yield) const;
    void ChangeYieldPerDestinationLuxuryResourceForInternational(Int yield, Int delta);
    Int GetYieldPerLocalLuxuryResourceForInternational(Int yield) const;
    void ChangeYieldPerLocalLuxuryResourceForInternational(Int yield, Int delta);
    Int GetYieldPerDestinationStrategicResourceForDomestic(Int yield) const;
    void ChangeYieldPerDestinationStrategicResourceForDomestic(Int yield, Int delta);
    Int GetYieldPerDestinationStrategicResourceForInternational(Int yield) const;
    void ChangeYieldPerDestinationStrategicResourceForInternational(Int yield, Int delta);
    Int GetYieldPerLocalStrategicResourceForInternational(Int yield) const;
    void ChangeYieldPerLocalStrategicResourceForInternational(Int yield, Int delta);
    Int GetYieldPerMajorTradePartner(Int yield) const;
    void ChangeYieldPerMajorTradePartner(Int yield, Int delta);
    Int GetNumForeignRoutesPassingThrough() const;
    void ChangeYieldFromForeignRoutesPassingThrough(Int yield, Int delta);

    void IterateOutgoingRoutes(const Manager* game, const std::function<void(const Route&)>& visit) const;
    bool HasActiveTradingPost(Int owner, const Manager& game) const;
    bool HasInactiveTradingPost(Int owner, const Manager& game) const;
    void SetHasConstructedTradingPost(Int owner, bool value, Manager* game);
    void ChangeNumForeignRoutesPassingThrough(Int delta);

#if 0 // XP2 scaffold
// GameCore::City::Trade
public:
    // XP2 declaration 0x20e0370
    CityTrade(const GameCore::City::Trade &);
    // XP2 declaration 0x28b3840
    GameCore::City::Trade & operator=(const GameCore::City::Trade &);
    // XP2 declaration 0x28c7c20
    ~CityTrade();
    // No separate body
    GameCore::City::Instance & EditCity();
    // XP2 declaration 0x28c8850
    AutoVariableString toString() const;
#endif // XP2 scaffold
};

struct DefinitionCounts {
    Int yields = 6, improvements = 0, terrains = 0;
};

struct PlayerRates {
    Int flat = 0, domestic = 0, international = 0;
    Int domestic_specialty = 0, international_specialty = 0;
    Int domestic_overseas = 0, international_overseas = 0;
    Int give_foreign = 0, cultural = 0, city_state = 0, city_state_district = 0;
    Int per_follower = 0;
    Int ally_origin = 0, ally_destination = 0, suzerain_origin = 0, suzerain_destination = 0;
    Int foreign_post = 0, own_post = 0, path_tile = 0;
    Int origin_multiplier = 256, destination_multiplier = 256, international_multiplier = 256;
    std::map<Int, Int> per_player{};
    std::map<Int, Int> origin_improvement{}, destination_improvement{}, local_improvement{};
    std::map<Int, Int> origin_domestic_terrain{}, destination_domestic_terrain{};
    std::map<Int, Int> origin_international_terrain{}, destination_international_terrain{};
};

struct Player {
    Int civics = 0, technologies = 0, progress_divisor = 0; // Excluding repeats.
    Int capacity = 0, last_capacity = 0, suzerain = -1, follower_religion = -1;
    bool alive = true, major = true, city_state = false;
    Int immediate_post = 0, gain_radius = 0, improved_level = 0;
    Int domestic_disabled = 0, majors_disabled = 0, minors_disabled = 0;
    std::optional<Int> minor_bonus{};
    std::map<Int, Int> congress_percent{};
    std::set<Int> met{}, war{}, allied{}, dominant{}, revealed{};
    std::map<Int, PlayerRates> rates{};
    std::vector<Unit> units{};
    // Bind the grant roster when units are owned by the gameplay world.
    initialization::GrantPlayer* roster = nullptr;
    Unit* FindUnit(UnitID);
    void ForEachUnit(const std::function<void(Unit&)>&);
    bool AnyUnit(const std::function<bool(const Unit&)>&) const;
    bool barbarian = false, scratch = false, observer = false;
    Int pressure_origin_modifier = 0, pressure_destination_modifier = 0;
    Int anyone_trade_to_favor = 0, anyone_plunder_favor = 0;

    bool human = false;
    Int extra_range = 0, extra_land = 0, extra_water = 0;
    Int forbid_domestic_land = 0, forbid_international_land = 0;
    const movement::Placement* embark_rules = nullptr;
    std::set<Int> embarkable_units{}; // Resolved eligibility when movement rules are unbound.
    std::function<void()> range_changed{};

    Int owner = -1;
    std::uint32_t archive_id = UINT32_MAX;
    DefinitionCounts definitions{};
    Int founded_religion = -1;
    const religion::ReligionStats* religion = nullptr;
    Int free_tech = 0, free_civic = 0, meeting_capacity = 0;
    std::array<bool, 64> granted_tech{}, granted_civic{};

    Player();
    void Initialize(Int id, bool participant, DefinitionCounts counts);
    void Reset(DefinitionCounts counts);
    void Uninitialize();
    Int GetPlayer() const;
    Int CountOutgoingRoutes(const Manager* game) const;
    void ChangeImprovedRouteLevel(Int delta);
    bool IsInternationalMajorsTradeDisabled() const;
    void ChangeInternationalMajorsTradeDisabledCount(Manager& game, Int delta);
    bool IsInternationalMinorsTradeDisabled() const;
    void ChangeInternationalMinorsTradeDisabledCount(Manager& game, Int delta);
    bool IsDomesticTradeDisabled() const;
    void ChangeDomesticTradeDisabledCount(Manager& game, Int delta);
    Int CalcFavorPerTurnFromTradePartners(const Manager& game, Int rate) const;
    void AddForbidLandRouteDomestic();
    void RemoveForbidLandRouteDomestic();
    void AddForbidLandRouteInternational();
    void RemoveForbidLandRouteInternational();
    void SetGainTilesEnRouteRadius(Int radius);
    Int GetGainTilesEnRouteRadius() const;
    bool IsGainTilesEnRoute() const;
    void ChangeImmediateTradingPost(Int delta);
    bool IsImmediateTradingPost() const;

    Int GetFreeTechBoostFirstTradingPostEachCiv() const;
    void ChangeFreeTechBoostFirstTradingPostEachCiv(Int delta);
    Int GetFreeCivicBoostFirstTradingPostEachCiv() const;
    void ChangeFreeCivicBoostFirstTradingPostEachCiv(Int delta);
    Int GetTradeRouteCapacityIncreaseOnMeeting() const;
    void ChangeTradeRouteCapacityIncreaseOnMeeting(Int delta);
    void OnTradePostToBeCreated(const Manager&, const CityTrade* city, Int builder);
    void OnPlayersMet(const Manager&, const Player* first, const Player* second);
    void ChangeCapacity(const Manager& game, Int delta);
    void OnPlayerEraChanged(const Manager&, const Player* player, Int era) const;

    Int GetYieldPerFollowerReligion() const;
    void ChangeYieldBonusForProgressDifference(Int divisor);
    Int GetFlatYieldBonus(Int yield) const;
    void ChangeFlatYieldBonus(Int yield, Int delta);
    Int GetFlatYieldBonusForDomestic(Int yield, bool overseas) const;
    void ChangeFlatYieldBonusForDomestic(Int yield, bool overseas, Int delta);
    Int GetPerSpecialtyDistrictYieldBonusForDomestic(Int yield) const;
    void ChangePerSpecialtyDistrictYieldBonusForDomestic(Int yield, Int delta);
    Int GetPerSpecialtyDistrictYieldBonusForInternational(Int yield) const;
    void ChangePerSpecialtyDistrictYieldBonusForInternational(Int yield, Int delta);
    Int GetFlatYieldBonusForCulturalDominance(Int yield) const;
    void ChangeFlatYieldBonusForCulturalDominance(Int yield, Int delta);
    Int GetFlatYieldBonusForInternational(Int yield, bool overseas) const;
    void ChangeFlatYieldBonusForInternational(Int yield, bool overseas, Int delta);
    Int GetCityStateDistrictTradeRouteBonus(Int yield) const;
    void ChangeCityStateDistrictTradeRouteBonus(Int yield, Int delta);
    Int GetOriginYieldForAllyRoute(Int yield) const;
    void ChangeOriginYieldForAllyRoute(Int yield, Int delta);
    Int GetDestinationYieldForAllyRoute(Int yield) const;
    void ChangeDestinationYieldForAllyRoute(Int yield, Int delta);
    Int GetOriginYieldForSuzerainRoute(Int yield) const;
    void ChangeOriginYieldForSuzerainRoute(Int yield, Int delta);
    Int GetDestinationYieldForSuzerainRoute(Int yield) const;
    void ChangeDestinationYieldForSuzerainRoute(Int yield, Int delta);
    Int GetFlatYieldBonusToOthers(Int yield) const;
    void ChangeFlatYieldBonusToOthers(Int yield, Int delta);
    Int GetYieldPerTradingPostInForeignCity(Int yield, const Manager& game) const;
    void ChangeYieldPerTradingPostInForeignCity(Int yield, Int delta);
    Int GetYieldPerTradingPostInOwnCity(Int yield, const Manager& game) const;
    void ChangeYieldPerTradingPostInOwnCity(Int yield, Int delta);
    Int GetInternationalYieldModifier(Int yield) const;
    void ChangeInternationalYieldModifier(Int yield, Int delta);
    Int GetOriginYieldModifier(Int yield) const;
    void ChangeOriginYieldModifier(Int yield, Int delta);
    Int GetDestinationYieldModifier(Int yield) const;
    void ChangeDestinationYieldModifier(Int yield, Int delta);
    Int GetYieldForPlayer(Int yield, Int player) const;
    void ChangeYieldForPlayer(Int yield, Int player, Int delta);
    Int GetOriginYieldPerImprovementAtDestination(Int yield, Int improvement) const;
    void ChangeOriginYieldPerImprovementAtDestination(Int yield, Int improvement, Int delta);
    Int GetDestinationYieldPerImprovementAtDestination(Int yield, Int improvement) const;
    void ChangeDestinationYieldPerImprovementAtDestination(Int yield, Int improvement, Int delta);
    Int GetInternationalYieldPerImprovementAtOrigin(Int yield, Int improvement) const;
    void ChangeInternationalYieldPerImprovementAtOrigin(Int yield, Int improvement, Int delta);
    Int GetYieldPerPathTile(Int yield) const;
    void ChangeYieldPerPathTile(Int yield, Int delta);
    Int GetYieldPerFollower(Int yield) const;
    void ChangeYieldPerFollower(Int yield, Int delta);
    Int GetOriginYieldPerTerrainForDomestic(Int yield, Int terrain) const;
    void ChangeOriginYieldPerTerrainForDomestic(Int yield, Int terrain, Int delta);
    Int GetDestinationYieldPerTerrainForDomestic(Int yield, Int terrain) const;
    void ChangeDestinationYieldPerTerrainForDomestic(Int yield, Int terrain, Int delta);
    Int GetOriginYieldPerTerrainForInternational(Int yield, Int terrain) const;
    void ChangeOriginYieldPerTerrainForInternational(Int yield, Int terrain, Int delta);
    Int GetDestinationYieldPerTerrainForInternational(Int yield, Int terrain) const;
    void ChangeDestinationYieldPerTerrainForInternational(Int yield, Int terrain, Int delta);
    Int GetFlatYieldBonusForCityState(Int yield) const;
    void ChangeFlatYieldBonusForCityState(Int yield, Int delta);

    Int GetRouteRange(Int base) const;
    Int GetLandRangeRefuel(Int base) const;
    Int GetWaterRangeRefuel(Int base) const;
    void ChangeExtraRouteRange(Int delta);
    void ChangeExtraLandRangeRefuel(Int delta);
    void ChangeExtraWaterRangeRefuel(Int delta);
    bool IsForbidLandRouteDomestic() const;
    bool IsForbidLandRouteInternational() const;
    void ChangeAnyoneTradeToFavor(Int delta);
    Int GetAnyoneTradeToFavor() const;
    void ChangeAnyonePlunderFavor(Int delta);
    Int GetAnyonePlunderFavor() const;
    bool IsAnyonePlunder() const;

#if 0 // XP2 scaffold
// GameCore::Player::Trade
public:
    // XP2 declaration 0x2b33cd0
    ~Player();
    // No separate body
    GameCore::Player::Instance & EditPlayer();
#endif // XP2 scaffold
};

struct Effects {
    // The cache query supplies destination-first pathfinder nodes. The direct
    // search supplies origin-first map indices, including the endpoints.
    std::function<std::optional<std::vector<PlotCoord>>(CityID, CityID)> test_path{};
    std::function<bool(CityID, CityID)> has_new_path{};
    std::function<Path(CityID, CityID)> find_path{};
    std::function<void(Int)> available_capacity{}, report_capacity{}, upgrade_routes{};
    std::function<bool(std::uint32_t)> has_capability{};
    std::function<void(Int owner, Int route)> notify_upgrade{};
    std::function<void(UnitID)> active_route{}, reset_operations{};
    std::function<void(Unit&, Int, Int)> placement{};
    std::function<void(Int, Int, Int)> set_road{};
    std::function<void(Int)> connectivity{};
    // First portal's source plot in the pair's shared area, if one exists.
    std::function<std::optional<Int>(Int first, Int second)> portal_source{};
    std::function<void(CityID, Int)> annex{}, creating_post{}, notify_post{};
    std::function<void(CityID, Int, bool)> post_changed{};
    std::function<void(Route&)> preview{}, finalizing{};
    std::function<void(Int, CityID, CityID)> resource{};
    std::function<void(const Route&)> started{};
    std::function<void(const Route&, bool)> ended{};
    std::function<void(UnitID trader, Int plot, const Route&)> notify_plunder{};
    std::function<void(UnitID actor, UnitID trader, Int plot)> plundered{};
    std::function<Int(UnitID)> plunder_modifier{};
    std::function<void(Int player, Int yield, Int amount_q8)> grant_yield{};
};

struct Signals {
    bool uninitializing = false;
    requirements::Signal<const Unit*> unit_destroyed{};
    requirements::Signal<const CityTrade*> city_destroyed{};
    requirements::Signal<const Player*> player_destroyed{};
    requirements::Signal<const Player*, const Player*, Int, bool> war_declared{};
};

// Queries captured by CalculateOriginYieldsFromModifiers.
struct ModifierCounts {
    const CityTrade& origin;
    const CityTrade& destination;
    Int DestinationSpecialties() const;
    Int DestinationStrategic() const;
    Int DestinationLuxury() const;
    Int OriginSpecialties() const;
    Int OriginBonus() const;
    Int OriginLuxury() const;
    Int OriginStrategic() const;
};

void Add(Amounts& total, const Amounts& other);

struct Manager {
    explicit Manager(const Map& world);
    ~Manager();
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    const Map& map;
    Economic economic{100};
    Int turn = 1, base_duration = 0, next_id = 0, yield_count = 6;
    std::optional<Int> era_change{};
    Int science = -1, culture = -1;
    Int gold = -1, dominance_gold = 0, foreign_post_gold = 0, own_post_gold = 0;
    Int best_road = -1, gold_equivalent_other_yields = 0;
    initialization::GameSignals* game_signals = nullptr;
    bool place_roads = false;
    Efficiency efficiency{};
    std::map<Int, Player> players{};
    std::vector<CityTrade> cities{}; // Alive player and city list order for cache work.
    std::map<Int, Plot> plots{};
    std::vector<DistrictRow> district_rows{};
    Graph graph{};
    std::deque<Route> temporary{};
    Effects effects{};
    Int base_range = 0, land_refuel = 0, water_refuel = 0;
    std::optional<Int> trader_type{};
    mutable Movement movement{};
    // GetWasEverAlive order for route cancellations, defaulting to the player map.
    std::optional<std::vector<Int>> ever_alive{};
    std::vector<Int> route_prereq_eras{}; // -1 for missing routes and missing prerequisites.
    const research::BoostWorld* boosts = nullptr;
    Random* gameplay = nullptr;

    Signals* signals = nullptr;
    std::array<requirements::Unsubscribe, 4> subscriptions{};
    std::map<Int, Int> road_placement{};
    float pressure_origin = 0, pressure_destination = 0;

    void Initialize(Signals* game);
    void Uninitialize();
    void Reset();
    void SubscribeToSignals();
    void UnsubscribeFromSignals();
    void OnUnitDestroyed(const Unit* unit);
    void OnCityDestroyed(const CityTrade* city);
    void OnPlayerDestroyed(const Player* player);
    void OnWarDeclared(const Player* first, const Player* second, Int war_type, bool joint);
    bool IsInstantRoadPlacement(Int player) const;
    Int BestPathConnectingValue(CityID from, CityID to) const;
    Int CheckRoadAlongPath(const Path& path) const;
    Int CalculateOriginReligiousPressureFromPotentialRoute(CityID from, CityID to, Int type) const;
    Int CalculateDestinationReligiousPressureFromPotentialRoute(CityID from, CityID to, Int type) const;
    // Adapter for religion::Effects::TradePressure.
    Int TradePressure(const religion::CityReligion& source, const religion::CityReligion& target,
                      Int type, bool reverse) const;
    Movement& PathFinders() const;
    const Plot* Tile(PlotCoord location) const;
    Int GetTraderUnitType() const;
    bool IsWaterRouteAllowed(Int owner) const;
    bool IsLandRouteAllowed(Int owner, PlotCoord destination) const;
    Int GetLandTileRange(Int owner) const;
    Int GetWaterTileRange(Int owner) const;
    const Path* GetExistingPath(CityID from, CityID to) const;
    bool HasExistingPath(CityID from, CityID to) const;
    bool HasNewPath(CityID from, CityID to) const;
    bool FindNewPath(CityID from, CityID to, Path& path) const;

    void DoTurnActivate(Int owner);
    void UpdatePathsForIdleTrader(const Unit& unit);
    void CheckCapacityNotification(Int owner);
    void IterateRoutes(const std::function<void(const Route&)>& visit) const;
    bool HasActiveRoute(Int index) const;
    void IterateIncomingRoutes(CityID city, const std::function<void(const Route&)>& visit) const;
    void IterateOutgoingRoutes(CityID city, const std::function<void(const Route&)>& visit) const;
    void IterateTempRoutes(const std::function<void(const Route&)>& visit) const;
    [[nodiscard]] Int CountTempRoutes() const;
    Int CountOutgoingRoutes(Int owner) const;
    Int CountOutgoingRoutes(CityID city) const;
    Int CountIncomingRoutes(CityID city) const;
    Int CountOutgoingRoutesTo(CityID from, Int other) const;
    Int CountOutgoingMajorTradingPartners(CityID city) const;
    Int CountOutgoingMajorTradingPartners(Int owner) const;
    void DisableInternationalMajorsRoutesForPlayer(Int owner);
    void DisableInternationalMinorsRoutesForPlayer(Int owner);
    void DisableDomesticRoutesForPlayer(Int owner);
    void CleanupRemovedRoutes(const std::vector<CityRouteInfo>& routes, bool relocate, Int reason);
    bool HasOutgoingRoute(CityID from, CityID to) const;
    bool HasOutgoingRoute(CityID from, CityID to, UnitID unit) const;
    bool IsRouteAllowed(CityID from, CityID to, bool ignore_capacity) const;
    bool HasAnyPath(CityID from, CityID to) const;
    bool CanStartRoute(CityID from, CityID to, bool ignore_capacity) const;
    bool FindPotentialRouteDestinations(const Unit&, std::vector<std::uint32_t>* plots) const;
    bool CanStartRouteWithResource(CityID from, CityID to, Int resource) const;
    // Return indicates that the native start body ran, even if a second path query failed.
    bool StartRoute(Unit& unit, CityID from, CityID to, Int resource);
    void UpdateCitiesAlongPath(const Path& path, Int owner, Int delta);
    void ExpireRoute(CityID from, CityID to);
    void CancelRoute(CityID from, CityID to);
    void PlunderTrader(UnitID actor, Unit& trader, Int recipient);
    void CleanupRemovedRoute(const CityRouteInfo& info, bool relocate, Int reason);
    void RelocateTrader(Unit* unit, Int preferred);
    Int GetEarliestEndTurnForRoute(Int start) const;
    CityTrade* GetNearestPlayerCity(Int owner, Int plot, Int radius);
    void MoveTo(Unit& unit, Int destination, const std::function<void()>& finish_formation = {});

    bool HasActiveRoute(const Map::Plot& plot) const;
    bool HasActiveRoute(PlotCoord plot) const;
    std::uint64_t GetPlotRouteConnectivity(PlotCoord plot) const;
    Route* EditRoute(CityID from, CityID to);
    const Route* GetRoute(CityID from, CityID to) const;
    const Route* GetTempRoute(CityID from, CityID to) const;
    Route* EditTempRoute(CityID from, CityID to);
    Route& CreateTempRoute(CityID from, CityID to, Int resource);
    void DestroyTempRoute(const Route& route);
    void CountTransportationFeaturesAlongPath(const Path& path, Int owner,
                                              Features& counts, bool include_start) const;
    Int GetYieldBonusForProgressDifference(Int owner, Int yield, Int other) const;
    Amounts CalculateOriginYieldsFromPath(CityID from, CityID to) const;
    Amounts CalculateDestinationYieldsFromPath(CityID from, CityID to) const;
    Amounts CalculateOriginYieldsFromPotentialRoute(CityID from, CityID to) const;
    Amounts CalculateDestinationYieldsFromPotentialRoute(CityID from, CityID to) const;
    Amounts CalculateOriginYieldsFromAttachingResource(CityID from, CityID to, Int resource) const;
    Amounts CalculateDestinationYieldsFromAttachingResource(CityID from, CityID to, Int resource) const;
    Amounts CalculateTradeRouteOriginYields(CityID from, CityID to, Int resource, bool skip_path);
    Amounts CalculateTradeRouteDestinationYields(CityID from, CityID to, Int resource, bool skip_path);
    Int CalculateOriginYieldFromPath(CityID from, CityID to, Int yield) const;
    Int CalculateDestinationYieldFromPath(CityID from, CityID to, Int yield) const;
    Int CalculateOriginYieldFromPotentialRoute(CityID from, CityID to, Int yield) const;
    Int CalculateDestinationYieldFromPotentialRoute(CityID from, CityID to, Int yield) const;
    Int CalculateOriginYieldFromAttachingResource(CityID from, CityID to, Int yield, Int resource) const;
    Int CalculateDestinationYieldFromAttachingResource(CityID from, CityID to, Int yield, Int resource) const;
    Amounts CalculateOriginYieldsFromModifiers(CityID from, CityID to, Int resource, bool use_route, Int filter);
    Amounts CalculateDestinationYieldsFromModifiers(CityID from, CityID to, Int resource, bool use_route, Int filter);
    Int CalculateOriginYieldFromModifiers(CityID from, CityID to, Int yield, Int resource, bool use_route);
    Int CalculateDestinationYieldFromModifiers(CityID from, CityID to, Int yield, Int resource, bool use_route);
    Int CalculateTradeRouteOriginYield(CityID from, CityID to, Int yield, Int resource, bool skip_path);
    Int CalculateTradeRouteDestinationYield(CityID from, CityID to, Int yield, Int resource, bool skip_path);
    Int CalculateYieldFromOutgoingRoutes(CityID city, Int yield);
    Int CalculateYieldFromIncomingRoutes(CityID city, Int yield);

    // Local adapter. Keep this manager alive while the callbacks are installed.
    void Bind(CityYields& yields);

#if 0 // XP2 scaffold
// GameCore::Trade::Manager
public:
    // XP2 declaration 0x2c05290
    static GameCore::Trade::Manager * CreateComponent();
    // XP2 declaration 0x2c05570
    virtual ~Manager();  // virtual slot 0
    // No separate body
    Manager(const GameCore::Trade::Manager &);
    // No separate body
    GameCore::Trade::Manager & operator=(const GameCore::Trade::Manager &);
    // XP2 declaration 0x2c0bf20
    static FAutoArchive * CreateEdge(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x2c0bf50
    static bool DestroyEdge(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x2c0bf70
    static void EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase);
private:
    // XP2 declaration 0x2c055e0
    void InitializeLogging() const;
    // XP2 declaration 0x2c06420
    void LogRouteStarted(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const GameCore::Trade::Route & route) const;
    // XP2 declaration 0x2c0bf90
    void LogRouteEnded(GameCore::Trade::RouteEndedReason reason, GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const GameCore::Trade::Route & route) const;
    // XP2 declaration 0x2c0c740
    void LogEvent(const char * sEvent, GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const char * sOtherInfo) const;
#endif // XP2 scaffold
};

struct MakeTradeRoute {
    Int origin_plot = -1, destination_plot = -1, start_turn = -1;
    Int Update(Manager& game, Unit& unit, const std::function<void()>& finish_formation = {}) const;
    Int CheckComplete(Manager& game, const Unit& unit, bool& complete) const;
};

} // namespace c6::trade
