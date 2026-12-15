#pragma once

#include "GameCore/Player/Trade.hpp"

namespace GameCore::Map::Route { struct Builder; }

namespace GameCore::Trade {

struct Manager final : GameCore::Game::Component::IInstance {
    static void RegisterComponent(Simulation::Components::Game&, const char*, GameCore::Game::CreateComponentFunc);
    static Manager* Edit(Simulation::Components::Game&);
    void Initialize(GameCore::Game::IInstance*) override;
    explicit Manager(const GameCore::Map::IInstance& world);
    ~Manager() override;
    static const Manager* Get(const Simulation::Components::Game&);
    static std::unique_ptr<Manager> CreateComponent(const GameCore::Map::IInstance&);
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
    // A bound game resolves components through the city roster, including after transfers.
    // Standalone graph scenarios supply their own endpoints.
    std::vector<GameCore::City::Trade> cities{};
    GameCore::City::Placement* city_roster = nullptr;
    void Bind(GameCore::City::Placement&);
    void Bind(const GameCore::Game::GlobalParameters&);
    const GameCore::City::Trade* FindCityTrade(Simulation::Trade::CityID) const;
    const GameCore::City::Trade* CityTradeAt(int plot) const;
    std::vector<const GameCore::City::Trade*> CityTrades() const;
    GameCore::City::Trade* EditCityTrade(Simulation::Trade::CityID);
    std::map<Simulation::Trade::Int, Simulation::Trade::Plot> plots{};
    std::vector<Simulation::Trade::DistrictRow> district_rows{};
    FAutoArchiveClassContainer<Manager> m_syncArchive{*this, "Trade::Manager"};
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

    std::uint32_t ClearTempRoutes();
    void DoTurn() override;

    Simulation::Trade::Signals* signals = nullptr;
    std::array<Simulation::Requirements::Unsubscribe, 4> subscriptions{};
    std::map<Simulation::Trade::Int, Simulation::Trade::Int> road_placement{};
    float pressure_origin = 0, pressure_destination = 0;

    void Initialize(Simulation::Trade::Signals* game);
    void Uninitialize() override;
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
    GameCore::Map::Route::Builder* RouteBuilder() const;
    Simulation::Trade::Plot PathPlot(Simulation::PlotCoord) const;
    void PlaceTraderRoad(int destination, int owner);
    void ReportRoadConnections(int index) const;
    int BestRoad() const;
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
    const GameCore::City::Trade* GetNearestPlayerCity(Simulation::Trade::Int owner, Simulation::Trade::Int plot, Simulation::Trade::Int radius);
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
    // XP2 declaration 0x2c055e0
    void InitializeLogging() const;
    // XP2 declaration 0x2c06420
    void LogRouteStarted(GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const GameCore::Trade::Route & route) const;
    FAutoArchive* CreateEdge(FAutoArchiveHeader& archiveHeader, Serialization::IStream& archiveData);
    bool DestroyEdge(FAutoArchiveHeader& destroyArchive);
    static void EdgeVertexesChanged(FAutoVariableBase* desyncedVariableBase);
    // XP2 declaration 0x2c0bf90
    void LogRouteEnded(GameCore::Trade::RouteEndedReason reason, GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const GameCore::Trade::Route & route) const;
    // XP2 declaration 0x2c0c740
    void LogEvent(const char * sEvent, GameCore::Player::CityID originCity, GameCore::Player::CityID destinationCity, const char * sOtherInfo) const;
};

} // namespace GameCore::Trade
