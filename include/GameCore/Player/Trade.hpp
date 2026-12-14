#pragma once

#include "FAutoArchive.hpp"
#include "FAutoVariable.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Map/IInstance.hpp"
#include "GameCore/City/Growth.hpp"
#include "GameCore/Trade/Movement.hpp"
#include "GameCore/Unit/Trade.hpp"
#include "GameEffects/Requirements/SimpleRequirement.hpp"

#include <array>
#include <cstdint>
#include <deque>
#include <functional>
#include <map>
#include <optional>
#include <set>
#include <vector>

namespace Simulation {
struct CityYields;
}

namespace GameCore { class Random; }
namespace Simulation::Research { struct BoostWorld; }
namespace GameCore::Game { struct Signals; }
namespace GameCore::City { struct Resources; }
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
    Simulation::Trade::Amounts origin_bonus{}, destination_bonus{};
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
    void Destruct();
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
    void Destruct();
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
    [[nodiscard]] std::uint32_t GetHash() const;
    [[nodiscard]] Simulation::Trade::Int GetPlayer(const Manager* game = nullptr) const;
    [[nodiscard]] Simulation::Trade::CityID AsCityID() const;
    [[nodiscard]] Simulation::Trade::UnitID AsUnitID() const;
    [[nodiscard]] Simulation::PlotCoord AsPlotCoord() const;
    [[nodiscard]] bool HasActiveTradingPost(Simulation::Trade::Int owner, const Manager&) const;
    bool operator==(const Vertex&) const;
    bool operator<(Vertex other) const {
        if (kind != other.kind) return kind < other.kind;
        return city.owner == other.city.owner ? city.id < other.city.id : city.owner < other.city.owner;
    }

public:
    // XP2 declaration 0x2bf7f10
    void Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2bf7f90
    void Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2bf8580
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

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
    std::optional<std::uint64_t> archive_id{};

    Edge();
    Edge(const Edge&);
    Edge(Edge&&) = default;
    Edge& operator=(Edge&&) = default;
    Edge& operator=(const Edge&);
    Edge& Assign(const Edge&);
    void Initialize(Simulation::Trade::Int number, const Vertex& from, const Vertex& to);
    void AttachAutoArchive();
    [[nodiscard]] std::optional<std::uint64_t>& GetAutoArchive();
    [[nodiscard]] Simulation::Trade::Int GetID() const;
    [[nodiscard]] bool IsValid() const;
    void AddNewPath(const Simulation::Trade::Path&);
    void AddNewRoute(const Route& value);
    void RemoveCurrentRoute();
    void AddNewPathFromCacheResult(const GameCore::Map::IInstance& map, const std::vector<Simulation::PlotCoord>& nodes);
    Simulation::Trade::Int AdvancePathToNextPlot();

public:
    // XP2 declaration 0x2bf8150
    void Write(Serialization::OStream & saveTo) const;
    // XP2 declaration 0x2bf83c0
    void Read(Serialization::IStream & loadFrom);
    // XP2 declaration 0x2bf8c30
    void Destruct();
};

struct Graph {
    using Adjacency = std::map<Vertex, std::map<Vertex, std::size_t>>;
    Graph();
    std::deque<Edge> edges{};
    Simulation::Trade::Int next_id = 0;

    // Index values are positions in edges. RemoveEdgeByID updates shifted positions.
    std::map<Simulation::Trade::Int, std::size_t> by_id{};
    Adjacency outgoing{}, incoming{};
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

public:
    // XP2 declaration 0x2bf9940
    void Destruct();
    // XP2 declaration 0x2bfbc80
    // DWARF: FAutoArchive * CreateEdge(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    FAutoArchive * CreateEdge(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x2bfbdc0
    // DWARF: bool DestroyEdge(FAutoArchiveHeader & destroyArchive);
    bool DestroyEdge(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x2bfbec0
    // DWARF: void EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase);
    void EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase);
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
    Simulation::Trade::Int foreign_posts = 0, own_posts = 0;
    Simulation::Trade::Int domains = 0, portals = 0, best_route = 0, water = 0;

    Simulation::Trade::Int CalculateTransportationEfficiencyScore(const Simulation::Trade::Efficiency* parameters) const;

public:
    // XP2 declaration 0x2c0d710
    static void Construct();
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

}

namespace GameCore::City {

struct Trade {
    Simulation::Trade::CityID key;
    Simulation::Trade::Int plot = -1;
    bool delayed_death = false;
    Simulation::Trade::Int continent = -1, foreign_routes = 0;
    std::vector<bool> posts{};
    std::map<Simulation::Trade::Int, Simulation::Trade::Int> districts{}; // GetNumDistrictsOfType(type, true, false)
    Simulation::Trade::Int specialties = 0, bonus = 0, strategic = 0, luxury = 0;
    std::map<Simulation::Trade::Int, Simulation::Trade::Int> followers{};
    std::vector<Simulation::Trade::LocalPlot> hexspace{};
    std::vector<Simulation::Trade::CityRates> rates{}; // One row per yield, all amounts in signed Q8.

    const Religion* religion = nullptr;
    const Resources* resources = nullptr;

    Trade();
    Trade(Simulation::Trade::CityID parent, Simulation::Trade::Int plot = -1, Simulation::Trade::Int yields = 6);
    void InitializeLists(Simulation::Trade::Int yields);
    void Initialize(Simulation::Trade::CityID parent, Simulation::Trade::Int yields);
    Simulation::Trade::CityID GetCity() const;
    Simulation::Trade::Int CountOutgoingRoutes(const GameCore::Trade::Manager* game) const;
    Simulation::Trade::Int CountIncomingRoutes(const GameCore::Trade::Manager* game) const;
    void IterateIncomingRoutes(const GameCore::Trade::Manager* game, const std::function<void(const GameCore::Trade::Route&)>& visit) const;
    Simulation::Trade::Int GetFlatYieldBonusToOthersForDomestic(Simulation::Trade::Int yield) const;
    void ChangeFlatYieldBonusToOthersForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetFlatYieldBonusToOthers(Simulation::Trade::Int yield) const;
    void ChangeFlatYieldBonusToOthers(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetFlatYieldBonusFromOthers(Simulation::Trade::Int yield) const;
    void ChangeFlatYieldBonusFromOthers(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetFlatYieldBonusForDomestic(Simulation::Trade::Int yield) const;
    void ChangeFlatYieldBonusForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetFlatYieldBonusForInternational(Simulation::Trade::Int yield) const;
    void ChangeFlatYieldBonusForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetYieldPerLocalBonusResourceForDomestic(Simulation::Trade::Int yield) const;
    void ChangeYieldPerLocalBonusResourceForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetYieldPerLocalBonusResourceForInternational(Simulation::Trade::Int yield) const;
    void ChangeYieldPerLocalBonusResourceForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetYieldPerDestinationLuxuryResourceForInternational(Simulation::Trade::Int yield) const;
    void ChangeYieldPerDestinationLuxuryResourceForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetYieldPerLocalLuxuryResourceForInternational(Simulation::Trade::Int yield) const;
    void ChangeYieldPerLocalLuxuryResourceForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetYieldPerDestinationStrategicResourceForDomestic(Simulation::Trade::Int yield) const;
    void ChangeYieldPerDestinationStrategicResourceForDomestic(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetYieldPerDestinationStrategicResourceForInternational(Simulation::Trade::Int yield) const;
    void ChangeYieldPerDestinationStrategicResourceForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetYieldPerLocalStrategicResourceForInternational(Simulation::Trade::Int yield) const;
    void ChangeYieldPerLocalStrategicResourceForInternational(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetYieldPerMajorTradePartner(Simulation::Trade::Int yield) const;
    void ChangeYieldPerMajorTradePartner(Simulation::Trade::Int yield, Simulation::Trade::Int delta);
    Simulation::Trade::Int GetNumForeignRoutesPassingThrough() const;
    void ChangeYieldFromForeignRoutesPassingThrough(Simulation::Trade::Int yield, Simulation::Trade::Int delta);

    void IterateOutgoingRoutes(const GameCore::Trade::Manager* game, const std::function<void(const GameCore::Trade::Route&)>& visit) const;
    bool HasActiveTradingPost(Simulation::Trade::Int owner, const GameCore::Trade::Manager& game) const;
    bool HasInactiveTradingPost(Simulation::Trade::Int owner, const GameCore::Trade::Manager& game) const;
    void SetHasConstructedTradingPost(Simulation::Trade::Int owner, bool value, GameCore::Trade::Manager* game);
    void ChangeNumForeignRoutesPassingThrough(Simulation::Trade::Int delta);

public:
    // XP2 declaration 0x20e0370
    static void Construct(const GameCore::City::Trade &);
    // XP2 declaration 0x28b3840
    GameCore::City::Trade & Assign(const GameCore::City::Trade &);
    // XP2 declaration 0x28c7c20
    void Destruct();
    // XP2 declaration 0x28c8850
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
};

} // namespace GameCore::City

namespace Simulation::Trade {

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

}

namespace GameCore::Player {

struct Trade {
    Simulation::Trade::Int civics = 0, technologies = 0, progress_divisor = 0; // Excluding repeats.
    Simulation::Trade::Int capacity = 0, last_capacity = 0, suzerain = -1, follower_religion = -1;
    bool alive = true, major = true, city_state = false;
    Simulation::Trade::Int immediate_post = 0, gain_radius = 0, improved_level = 0;
    Simulation::Trade::Int domestic_disabled = 0, majors_disabled = 0, minors_disabled = 0;
    std::optional<Simulation::Trade::Int> minor_bonus{};
    std::map<Simulation::Trade::Int, Simulation::Trade::Int> congress_percent{};
    std::set<Simulation::Trade::Int> met{}, war{}, allied{}, dominant{}, revealed{};
    std::map<Simulation::Trade::Int, Simulation::Trade::PlayerRates> rates{};
    std::vector<GameCore::Unit::Trade> units{};
    // Bind the grant roster when units are owned by the gameplay world.
    Simulation::Initialization::GrantPlayer* roster = nullptr;
    GameCore::Unit::Trade* FindUnit(Simulation::Trade::UnitID);
    void ForEachUnit(const std::function<void(GameCore::Unit::Trade&)>&);
    bool AnyUnit(const std::function<bool(const GameCore::Unit::Trade&)>&) const;
    bool barbarian = false, scratch = false, observer = false;
    Simulation::Trade::Int pressure_origin_modifier = 0, pressure_destination_modifier = 0;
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
    std::array<bool, 64> granted_tech{}, granted_civic{};

    Trade();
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
    void ChangeCapacity(const GameCore::Trade::Manager& game, Simulation::Trade::Int delta);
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
    void Destruct();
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

namespace GameCore::Trade {

struct Manager {
    explicit Manager(const GameCore::Map::IInstance& world);
    ~Manager();
    Manager(const Manager&) = delete;
    Manager& operator=(const Manager&) = delete;
    const GameCore::Map::IInstance& map;
    Simulation::Economic economic{100};
    Simulation::Trade::Int turn = 1, base_duration = 0, next_id = 0, yield_count = 6;
    std::optional<Simulation::Trade::Int> era_change{};
    Simulation::Trade::Int science = -1, culture = -1;
    Simulation::Trade::Int gold = -1, dominance_gold = 0, foreign_post_gold = 0, own_post_gold = 0;
    Simulation::Trade::Int best_road = -1, gold_equivalent_other_yields = 0;
    GameCore::Game::Signals* game_signals = nullptr;
    bool place_roads = false;
    Simulation::Trade::Efficiency efficiency{};
    std::map<Simulation::Trade::Int, GameCore::Player::Trade> players{};
    std::vector<GameCore::City::Trade> cities{}; // Alive player and city list order for cache work.
    std::map<Simulation::Trade::Int, Simulation::Trade::Plot> plots{};
    std::vector<Simulation::Trade::DistrictRow> district_rows{};
    Graph graph{};
    std::deque<Route> temporary{};
    Simulation::Trade::Effects effects{};
    Simulation::Trade::Int base_range = 0, land_refuel = 0, water_refuel = 0;
    std::optional<Simulation::Trade::Int> trader_type{};
    mutable Movement movement{};
    // GetWasEverAlive order for route cancellations, defaulting to the player map.
    std::optional<std::vector<Simulation::Trade::Int>> ever_alive{};
    std::vector<Simulation::Trade::Int> route_prereq_eras{}; // -1 for missing routes and missing prerequisites.
    const Simulation::Research::BoostWorld* boosts = nullptr;
    GameCore::Random* gameplay = nullptr;

    Simulation::Trade::Signals* signals = nullptr;
    std::array<Simulation::Requirements::Unsubscribe, 4> subscriptions{};
    std::map<Simulation::Trade::Int, Simulation::Trade::Int> road_placement{};
    float pressure_origin = 0, pressure_destination = 0;

    void Initialize(Simulation::Trade::Signals* game);
    void Uninitialize();
    void Reset();
    void SubscribeToSignals();
    void UnsubscribeFromSignals();
    void OnUnitDestroyed(const GameCore::Unit::Trade* unit);
    void OnCityDestroyed(const GameCore::City::Trade* city);
    void OnPlayerDestroyed(const GameCore::Player::Trade* player);
    void OnWarDeclared(const GameCore::Player::Trade* first, const GameCore::Player::Trade* second, Simulation::Trade::Int war_type, bool joint);
    bool IsInstantRoadPlacement(Simulation::Trade::Int player) const;
    Simulation::Trade::Int BestPathConnectingValue(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    Simulation::Trade::Int CheckRoadAlongPath(const Simulation::Trade::Path& path) const;
    Simulation::Trade::Int CalculateOriginReligiousPressureFromPotentialRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int type) const;
    Simulation::Trade::Int CalculateDestinationReligiousPressureFromPotentialRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int type) const;
    // Adapter for religion::Effects::TradePressure.
    Simulation::Trade::Int TradePressure(const GameCore::City::Religion& source, const GameCore::City::Religion& target,
                      Simulation::Trade::Int type, bool reverse) const;
    Movement& PathFinders() const;
    const Simulation::Trade::Plot* Tile(Simulation::PlotCoord location) const;
    Simulation::Trade::Int GetTraderUnitType() const;
    bool IsWaterRouteAllowed(Simulation::Trade::Int owner) const;
    bool IsLandRouteAllowed(Simulation::Trade::Int owner, Simulation::PlotCoord destination) const;
    Simulation::Trade::Int GetLandTileRange(Simulation::Trade::Int owner) const;
    Simulation::Trade::Int GetWaterTileRange(Simulation::Trade::Int owner) const;
    const Simulation::Trade::Path* GetExistingPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    bool HasExistingPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    bool HasNewPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    bool FindNewPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Path& path) const;

    void DoTurnActivate(Simulation::Trade::Int owner);
    void UpdatePathsForIdleTrader(const GameCore::Unit::Trade& unit);
    void CheckCapacityNotification(Simulation::Trade::Int owner);
    void IterateRoutes(const std::function<void(const Route&)>& visit) const;
    bool HasActiveRoute(Simulation::Trade::Int index) const;
    void IterateIncomingRoutes(Simulation::Trade::CityID city, const std::function<void(const Route&)>& visit) const;
    void IterateOutgoingRoutes(Simulation::Trade::CityID city, const std::function<void(const Route&)>& visit) const;
    void IterateTempRoutes(const std::function<void(const Route&)>& visit) const;
    [[nodiscard]] Simulation::Trade::Int CountTempRoutes() const;
    Simulation::Trade::Int CountOutgoingRoutes(Simulation::Trade::Int owner) const;
    Simulation::Trade::Int CountOutgoingRoutes(Simulation::Trade::CityID city) const;
    Simulation::Trade::Int CountIncomingRoutes(Simulation::Trade::CityID city) const;
    Simulation::Trade::Int CountOutgoingRoutesTo(Simulation::Trade::CityID from, Simulation::Trade::Int other) const;
    Simulation::Trade::Int CountOutgoingMajorTradingPartners(Simulation::Trade::CityID city) const;
    Simulation::Trade::Int CountOutgoingMajorTradingPartners(Simulation::Trade::Int owner) const;
    void DisableInternationalMajorsRoutesForPlayer(Simulation::Trade::Int owner);
    void DisableInternationalMinorsRoutesForPlayer(Simulation::Trade::Int owner);
    void DisableDomesticRoutesForPlayer(Simulation::Trade::Int owner);
    void CleanupRemovedRoutes(const std::vector<CityRouteInfo>& routes, bool relocate, Simulation::Trade::Int reason);
    bool HasOutgoingRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    bool HasOutgoingRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::UnitID unit) const;
    bool IsRouteAllowed(Simulation::Trade::CityID from, Simulation::Trade::CityID to, bool ignore_capacity) const;
    bool HasAnyPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    bool CanStartRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, bool ignore_capacity) const;
    bool FindPotentialRouteDestinations(const GameCore::Unit::Trade&, std::vector<std::uint32_t>* plots) const;
    bool CanStartRouteWithResource(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int resource) const;
    // Return indicates that the native start body ran, even if a second path query failed.
    bool StartRoute(GameCore::Unit::Trade& unit, Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int resource);
    void UpdateCitiesAlongPath(const Simulation::Trade::Path& path, Simulation::Trade::Int owner, Simulation::Trade::Int delta);
    void ExpireRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to);
    void CancelRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to);
    void PlunderTrader(Simulation::Trade::UnitID actor, GameCore::Unit::Trade& trader, Simulation::Trade::Int recipient);
    void CleanupRemovedRoute(const CityRouteInfo& info, bool relocate, Simulation::Trade::Int reason);
    void RelocateTrader(GameCore::Unit::Trade* unit, Simulation::Trade::Int preferred);
    Simulation::Trade::Int GetEarliestEndTurnForRoute(Simulation::Trade::Int start) const;
    GameCore::City::Trade* GetNearestPlayerCity(Simulation::Trade::Int owner, Simulation::Trade::Int plot, Simulation::Trade::Int radius);
    void MoveTo(GameCore::Unit::Trade& unit, Simulation::Trade::Int destination, const std::function<void()>& finish_formation = {});

    bool HasActiveRoute(const GameCore::Map::IInstance::Plot& plot) const;
    bool HasActiveRoute(Simulation::PlotCoord plot) const;
    std::uint64_t GetPlotRouteConnectivity(Simulation::PlotCoord plot) const;
    Route* EditRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to);
    const Route* GetRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    const Route* GetTempRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    Route* EditTempRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to);
    Route& CreateTempRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int resource);
    void DestroyTempRoute(const Route& route);
    void CountTransportationFeaturesAlongPath(const Simulation::Trade::Path& path, Simulation::Trade::Int owner,
                                              PathTransportationFeatures& counts, bool include_start) const;
    Simulation::Trade::Int GetYieldBonusForProgressDifference(Simulation::Trade::Int owner, Simulation::Trade::Int yield, Simulation::Trade::Int other) const;
    Simulation::Trade::Amounts CalculateOriginYieldsFromPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    Simulation::Trade::Amounts CalculateDestinationYieldsFromPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    Simulation::Trade::Amounts CalculateOriginYieldsFromPotentialRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    Simulation::Trade::Amounts CalculateDestinationYieldsFromPotentialRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to) const;
    Simulation::Trade::Amounts CalculateOriginYieldsFromAttachingResource(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int resource) const;
    Simulation::Trade::Amounts CalculateDestinationYieldsFromAttachingResource(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int resource) const;
    Simulation::Trade::Amounts CalculateTradeRouteOriginYields(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int resource, bool skip_path);
    Simulation::Trade::Amounts CalculateTradeRouteDestinationYields(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int resource, bool skip_path);
    Simulation::Trade::Int CalculateOriginYieldFromPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yield) const;
    Simulation::Trade::Int CalculateDestinationYieldFromPath(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yield) const;
    Simulation::Trade::Int CalculateOriginYieldFromPotentialRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yield) const;
    Simulation::Trade::Int CalculateDestinationYieldFromPotentialRoute(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yield) const;
    Simulation::Trade::Int CalculateOriginYieldFromAttachingResource(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yield, Simulation::Trade::Int resource) const;
    Simulation::Trade::Int CalculateDestinationYieldFromAttachingResource(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yield, Simulation::Trade::Int resource) const;
    Simulation::Trade::Amounts CalculateOriginYieldsFromModifiers(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int resource, bool use_route, Simulation::Trade::Int filter);
    Simulation::Trade::Amounts CalculateDestinationYieldsFromModifiers(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int resource, bool use_route, Simulation::Trade::Int filter);
    Simulation::Trade::Int CalculateOriginYieldFromModifiers(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yield, Simulation::Trade::Int resource, bool use_route);
    Simulation::Trade::Int CalculateDestinationYieldFromModifiers(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yield, Simulation::Trade::Int resource, bool use_route);
    Simulation::Trade::Int CalculateTradeRouteOriginYield(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yield, Simulation::Trade::Int resource, bool skip_path);
    Simulation::Trade::Int CalculateTradeRouteDestinationYield(Simulation::Trade::CityID from, Simulation::Trade::CityID to, Simulation::Trade::Int yield, Simulation::Trade::Int resource, bool skip_path);
    Simulation::Trade::Int CalculateYieldFromOutgoingRoutes(Simulation::Trade::CityID city, Simulation::Trade::Int yield);
    Simulation::Trade::Int CalculateYieldFromIncomingRoutes(Simulation::Trade::CityID city, Simulation::Trade::Int yield);

    // Borrow this manager while city yields query its live routes.
    void Bind(Simulation::CityYields& yields);

public:
    // XP2 declaration 0x2c05290
    static GameCore::Trade::Manager * CreateComponent();
    // XP2 declaration 0x2c05570
    void Destruct();
    // XP2 declaration 0x2c055e0
    void InitializeLogging() const;
    // XP2 declaration 0x2c06420
    void LogRouteStarted(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const GameCore::Trade::Route & route) const;
    // XP2 declaration 0x2c0bf20
    // DWARF: static FAutoArchive * CreateEdge(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    static FAutoArchive * CreateEdge(FAutoArchiveHeader & archiveHeader, Serialization::IStream & archiveData);
    // XP2 declaration 0x2c0bf50
    // DWARF: static bool DestroyEdge(FAutoArchiveHeader & destroyArchive);
    static bool DestroyEdge(FAutoArchiveHeader & destroyArchive);
    // XP2 declaration 0x2c0bf70
    // DWARF: static void EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase);
    static void EdgeVertexesChanged(FAutoVariableBase * desyncedVariableBase);
    // XP2 declaration 0x2c0bf90
    void LogRouteEnded(GameCore::Trade::RouteEndedReason reason, GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const GameCore::Trade::Route & route) const;
    // XP2 declaration 0x2c0c740
    void LogEvent(const char * sEvent, GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const char * sOtherInfo) const;
};

} // namespace GameCore::Trade

namespace Simulation::Trade {

struct MakeTradeRoute {
    Int origin_plot = -1, destination_plot = -1, start_turn = -1;
    Int Update(GameCore::Trade::Manager& game, GameCore::Unit::Trade& unit, const std::function<void()>& finish_formation = {}) const;
    Int CheckComplete(GameCore::Trade::Manager& game, const GameCore::Unit::Trade& unit, bool& complete) const;
};

} // namespace Simulation::Trade
