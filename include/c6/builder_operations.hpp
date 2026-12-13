#pragma once

#include "c6/definition/references.hpp"

#include "c6/builder.hpp"
#include "c6/routes.hpp"
#include "c6/unit_operations.hpp"

namespace c6 {
struct ResourceClimate;
namespace terrain { struct Builder; }
namespace trade { struct CityTrade; struct Manager; }
namespace unit_pillage { struct World; }
}

namespace c6::builder {

struct Planting {
    terrain::Builder& terrain;
    std::map<Id, Id> add_civic{}; // Feature to resolved civic
    std::map<Id, std::vector<std::pair<Id, Id>>> unlocks{}; // Player to (feature, civic)
    [[nodiscard]] bool HasFeaturesModifiedUnlock(Id player, Id feature) const;
    [[nodiscard]] bool CanPlayerAddFeature(Id, const Plot*, Id player, bool visible_only,
                                           Id* missing_civic = nullptr) const;
    [[nodiscard]] bool CanUnitAddFeature(Id, const Plot*, const StartingUnit*, bool visible_only,
                                         Id* missing_civic = nullptr) const;
    void SetFeatureHasBeenAdded(const Plot&, bool);
};

struct Route {
    Hash hash;
    Id placement, era = -1, tech = -1, charges = 0;
    bool requires_route = false, owned = false, unit_only = false, bridges = false;
    std::optional<float> movement_cost{};
    std::uint32_t collection_index = 0;
    std::string type{};
    const GameCore::Definition::Era* prerequisite_era = nullptr;

    // Linux XP2 RVA 0x261fb00
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return collection_index; }
    // Linux XP2 RVA 0x2300fa0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return hash; }
    // Linux XP2 RVA 0x231e0d0
    [[nodiscard]] const char* GetTypeName() const { return type.c_str(); }
    // Linux XP2 RVA 0x2b98630
    [[nodiscard]] float GetMovementCost() const { return movement_cost.value(); }
    // Linux XP2 RVA 0x2bcead0
    [[nodiscard]] std::uint32_t GetRouteTypeHash() const { return hash; }
    // Linux XP2 RVA 0x2b98620
    [[nodiscard]] const GameCore::Definition::Era* GetPrereqEraReference() const { return prerequisite_era; }

    [[nodiscard]] Id GetPlacementValue() const;
    [[nodiscard]] bool IsPlacementRequiresRoutePresent() const;
    [[nodiscard]] bool IsPlacementRequiresOwnedTile() const;
    [[nodiscard]] bool IsBuildOnlyWithUnit() const;
    [[nodiscard]] bool IsSupportsBridges() const;
    [[nodiscard]] Id GetBuildWithUnitChargeCost() const;

#if 0 // XP2 scaffold
// GameCore::Definition::Route
public:
    // XP2 declaration 0x226d110
    Route();
    // XP2 declaration 0x227ffe0
    // XP2 declaration 0x2280030
    virtual ~Route();  // virtual slot 0
    // No separate body
    Route(const GameCore::Definition::Route &);
    // No separate body
    Route(GameCore::Definition::Route &&);
    // No separate body
    GameCore::Definition::Route & operator=(const GameCore::Definition::Route &);
    // No separate body
    GameCore::Definition::Route & operator=(GameCore::Definition::Route &&);
    // XP2 declaration 0x23205f0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226d1b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2300a70
    void SetCollectionIndex(uint32 index);
    // No separate body
    const char * GetDescription() const;
    // XP2 declaration 0x2216840
    void SetDescription(const char * description);
    // XP2 declaration 0x226d1c0
    void SetMovementCost(float movementCost);
    // XP2 declaration 0x295bdd0
    const char * GetName() const;
    // XP2 declaration 0x2216860
    void SetName(const char * name);
    // XP2 declaration 0x226d1d0
    void SetIsPlacementRequiresOwnedTile(bool placementRequiresOwnedTile);
    // XP2 declaration 0x226d1e0
    void SetIsPlacementRequiresRoutePresent(bool placementRequiresRoutePresent);
    // XP2 declaration 0x226d1f0
    void SetPlacementValue(int32 placementValue);
    // No separate body
    const char * GetPrereqEra() const;
    // XP2 declaration 0x2216880
    void SetPrereqEra(const char * prereqEra);
    // No separate body
    const char * GetRouteType() const;
    // XP2 declaration 0x22168e0
    void SetRouteType(const char * routeType);
    // XP2 declaration 0x226d200
    void SetIsSupportsBridges(bool supportsBridges);
    // XP2 declaration 0x2320610
    void SetPrereqEraReference(const GameCore::Definition::Era * prereqEraReference);
    // No separate body
    const GameCore::Definition::Route_ValidBuildUnitReferenceCollection & GetValidBuildUnits() const;
    // XP2 declaration 0x2320900
    void SetValidBuildUnits(GameCore::Definition::Route_ValidBuildUnitReferenceCollection && validBuildUnits);
    // XP2 declaration 0x231e0a0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold

};

struct RouteXP2 {
    Hash hash = 0;
    const GameCore::Definition::Technology* prerequisite_tech = nullptr;

    // Linux XP2 RVA 0x2301dd0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return hash; }
    // Linux XP2 RVA 0x2189e50
    [[nodiscard]] const GameCore::Definition::Technology* GetPrereqTechReference() const { return prerequisite_tech; }

#if 0 // XP2 scaffold
// GameCore::Definition::Route_XP2
public:
    // XP2 declaration 0x226d930
    Route();
    // XP2 declaration 0x2280120
    // XP2 declaration 0x2280150
    virtual ~Route();  // virtual slot 0
    // No separate body
    Route(const GameCore::Definition::Route_XP2 &);
    // No separate body
    Route(GameCore::Definition::Route_XP2 &&);
    // No separate body
    GameCore::Definition::Route_XP2 & operator=(const GameCore::Definition::Route_XP2 &);
    // No separate body
    GameCore::Definition::Route_XP2 & operator=(GameCore::Definition::Route_XP2 &&);
    // XP2 declaration 0x2320ad0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226d990
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2189e60
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x23018a0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x231e190
    const char * GetTypeName() const;
    // XP2 declaration 0x226d9a0
    void SetIsBuildOnlyWithUnit(bool buildOnlyWithUnit);
    // XP2 declaration 0x226d9b0
    void SetBuildWithUnitChargeCost(int32 buildWithUnitChargeCost);
    // No separate body
    const char * GetPrereqTech() const;
    // XP2 declaration 0x2216d00
    void SetPrereqTech(const char * prereqTech);
    // No separate body
    const char * GetRouteType() const;
    // No separate body
    uint32 GetRouteTypeHash() const;
    // XP2 declaration 0x2216d60
    void SetRouteType(const char * routeType);
    // XP2 declaration 0x2320af0
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    // No separate body
    const GameCore::Definition::Route * GetRouteReference() const;
    // XP2 declaration 0x2320b20
    void SetRouteReference(const GameCore::Definition::Route * routeReference);
    // XP2 declaration 0x231e160
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
#endif // XP2 scaffold
};

struct RouteCost {
    Id route, resource, cost;
    const GameCore::Definition::Resource* resource_reference = nullptr;
    const Route* route_reference = nullptr;

    // Linux XP2 RVA 0x2dc5d80
    [[nodiscard]] const GameCore::Definition::Resource* GetResourceReference() const { return resource_reference; }
    // Linux XP2 RVA 0x2dc5d70
    [[nodiscard]] const Route* GetRouteReference() const { return route_reference; }

    [[nodiscard]] Id GetBuildWithUnitCost() const;

#if 0 // XP2 scaffold
// GameCore::Definition::Route_ResourceCost
public:
    // XP2 declaration 0x226d440
    RouteCost();
    // XP2 declaration 0x2280080
    // XP2 declaration 0x22800b0
    virtual ~RouteCost();  // virtual slot 0
    // No separate body
    RouteCost(const GameCore::Definition::Route_ResourceCost &);
    // No separate body
    RouteCost(GameCore::Definition::Route_ResourceCost &&);
    // No separate body
    GameCore::Definition::Route_ResourceCost & operator=(const GameCore::Definition::Route_ResourceCost &);
    // No separate body
    GameCore::Definition::Route_ResourceCost & operator=(GameCore::Definition::Route_ResourceCost &&);
    // XP2 declaration 0x23209b0
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x226d4a0
    void SetDatabaseRowId(int32 rowId);
    // No separate body
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2301280
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x226d4b0
    void SetBuildWithUnitCost(int32 buildWithUnitCost);
    // No separate body
    const char * GetResourceType() const;
    // XP2 declaration 0x2216ae0
    void SetResourceType(const char * resourceType);
    // No separate body
    const char * GetRouteType() const;
    // XP2 declaration 0x2216b00
    void SetRouteType(const char * routeType);
    // XP2 declaration 0x23209d0
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    // XP2 declaration 0x2320a50
    void SetRouteReference(const GameCore::Definition::Route * routeReference);
    // XP2 declaration 0x231e100
    void ResolveProperties(Database::IDatabaseQuery1 * db);
#endif // XP2 scaffold
};

struct Routes {
    unit_pillage::World& map;
    ResourceClimate& climate;
    std::vector<Route> definitions{};
    std::vector<std::pair<Id, Id>> builders{}; // Unit and route, in definition order
    std::vector<RouteCost> costs{};
    std::map<Id, Id> improved_level{}; // Trade modifier by tile owner
    std::map<Id, std::int8_t> route_era{};
    bool world_builder_active = false;
    std::function<void(PlotCoord, Id, Id)> route_changed{};
    // Optional override for resolved route connections, in report order (high, low).
    std::function<std::pair<Id, Id>(const Plot&, Hash)> calculate_connectivity{};
    std::function<void(Hash, PlotCoord, Id, Id)> connection_report{};
    // Two-hash event (0x7b65ff2e, 0xa5eea1c0) for neighbor and trade path updates.
    std::function<void(PlotCoord, Id, Id)> connection_update{};
    [[nodiscard]] routes::Connections CalculateRouteConnectivity(const Plot*, Hash mask) const;
    [[nodiscard]] Id GetBestRoutePossibleInGame() const;
    void PlaceRoadAlongPath(const std::vector<Id>& path, Id player);
    void PlaceRouteForPlayer(trade::Manager&, const trade::CityTrade* from,
                             const trade::CityTrade* to, Id player);
    void UpgradePlayerRoutes(Id player);

    using CityPair = std::pair<PlotCoord, PlotCoord>;
    bool HasTwoCitiesConnectedByRoute(PlotCoord, Id type, Id player, CityPair&) const;
    bool FindTwoCitiesConnectedByRoute(PlotCoord, Id type, Id player, CityPair&,
                                       std::set<Id>& visited, const Map*) const;
    void VisitRouteNeighbor(const Plot*, bool& found, Id type, Id player, CityPair&,
                            std::set<Id>& visited, const Map*) const;
    bool RestoreVisibility(const Plot&) const;
    bool RestoreVisibility() const;
    bool SwapVisibility(Id previous) const;
    bool RestoreVisualState(const Plot&, bool all_directions);
    [[nodiscard]] Id GetTypeIndex(Hash) const;
    [[nodiscard]] Id GetIndex(Hash) const;
    [[nodiscard]] Id GetImprovedRouteLevel(Id owner) const;
    [[nodiscard]] bool CanHaveRoute(const Plot*, Id) const;
    [[nodiscard]] bool CanHaveRoute(PlotCoord, Id) const;
    [[nodiscard]] Id GetBestRouteToBuild(const Plot*, Id owner, Id unit) const;
    [[nodiscard]] Id GetBestRouteToBuild(PlotCoord, Id owner, Id unit) const;
    void SetRouteType(const Plot*, Id type, Id player);
    void SetRouteType(PlotCoord, Id type, Id player);
    void SetRouteType(Id x, Id y, Id type, Id player);

#if 0 // XP2 scaffold
// GameCore::Map::Route::Builder
public:
    // XP2 declaration 0x2bcd8d0
    void SetRoutePillaged(int iX, int iY, bool bPillaged);
    // XP2 declaration 0x2bce230
    bool RestoreVisualState();
#endif // XP2 scaffold
};

struct RouteParameters final : skip_turn::Parameters {
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    const Routes& routes;
    Id route = 0; // MakeParameters zeroes the payload before construction.
    explicit RouteParameters(const Routes&);
    bool Read(const unit_operations::Arguments&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::BuildRoute::ClassParameters
public:
    // XP2 declaration 0x2d99360
    virtual ~RouteParameters();  // virtual slot 0
    // XP2 declaration 0x2d98de0
    virtual AutoVariableString toString() const;  // virtual slot 6
#endif // XP2 scaffold
};

struct AdjacentParameters final : skip_turn::Parameters {
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    unit_operations::Improvements definitions;
    explicit AdjacentParameters(const World&);
    bool Read(const unit_operations::Arguments&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::BuildImprovementAdjacent::ClassParameters
public:
    // XP2 declaration 0x2dc5240
    virtual ~AdjacentParameters();  // virtual slot 0
    // XP2 declaration 0x2dc3c50
    virtual AutoVariableString toString() const;  // virtual slot 6
#endif // XP2 scaffold
};

struct AdjacentPreview : Description {
    std::vector<Id> improvements{}, plots{};
};

struct PlantForest final : skip_turn::BaseHandler {
    Planting& rules;
    explicit PlantForest(Planting&);
    static std::unique_ptr<PlantForest> Create(Planting&);
    static bool Register(unit_operations::Registry&, Planting&);
    [[nodiscard]] static Hash GetOperationHash();
    [[nodiscard]] static Id GetOperationType(const skip_turn::Context&);
    [[nodiscard]] static skip_turn::Request MakeRequest(const skip_turn::Context&);
    bool CanStart(const skip_turn::Manager&, const skip_turn::Operation&,
                  std::optional<PlotCoord>, bool visible_only) const override;
    void Start(skip_turn::Manager&, const skip_turn::Node&, skip_turn::StartData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::PlantForest
public:
    // XP2 declaration 0x2da6690
    virtual ~PlantForest();  // virtual slot 0
#endif // XP2 scaffold
};

namespace base {
struct RemoveImprovement {
    // Linux XP2 RVA 0x2daa090
    [[nodiscard]] static Hash GetOperationHash() { return 0xb1a33524; }
};
}

struct RemoveImprovement final : skip_turn::BaseHandler {
    World& world;
    explicit RemoveImprovement(World&);
    static std::unique_ptr<RemoveImprovement> Create(World&);
    static bool Register(unit_operations::Registry&, World&);
    [[nodiscard]] static Hash GetOperationHash();
    [[nodiscard]] static Id GetOperationType(const skip_turn::Context&);
    [[nodiscard]] static skip_turn::Request MakeRequest(const skip_turn::Context&);
    bool CanStart(const skip_turn::Manager&, const skip_turn::Operation&,
                  std::optional<PlotCoord>, bool visible_only) const override;
    void Start(skip_turn::Manager&, const skip_turn::Node&, skip_turn::StartData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::RemoveImprovement
public:
    // XP2 declaration 0x2daa0a0
    virtual ~RemoveImprovement();  // virtual slot 0
    // XP2 declaration 0x2da9d20
    static void Register();
    // XP2 declaration 0x2da9d50
    static GameCore::Unit::Operations::RemoveImprovement * Create();
    // XP2 declaration 0x2da9d90
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2da9dc0
    RemoveImprovement();
    // XP2 declaration 0x2da9df0
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;  // virtual slot 3
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::RemoveImprovement
public:
    // XP2 declaration 0x2dc7b40
    virtual ~RemoveImprovement();  // virtual slot 0
#endif // XP2 scaffold
};

namespace base {
struct BuildRoute {
    // Linux XP2 RVA 0x2d99280
    [[nodiscard]] static Hash GetOperationHash() { return 0x06e68aef; }
};
}

struct BuildRoute final : skip_turn::BaseHandler {
    Routes& routes;
    explicit BuildRoute(Routes&);
    static std::unique_ptr<BuildRoute> Create(Routes&);
    static bool Register(unit_operations::Registry&, Routes&);
    [[nodiscard]] static Hash GetOperationHash();
    [[nodiscard]] static Id GetOperationType(const skip_turn::Context&);
    static bool MakeRequest(const unit_operations::Registry&, skip_turn::Request&);
    std::shared_ptr<skip_turn::Parameters> MakeParameters() const override;
    [[nodiscard]] Id GetRequestRouteType(const std::shared_ptr<skip_turn::Parameters>&) const;
    void SetAsRequestRouteType(const std::shared_ptr<skip_turn::Parameters>&, Id) const;
    bool CanStart(const skip_turn::Manager&, const skip_turn::Operation&,
                  std::optional<PlotCoord>, bool visible_only) const override;
    void Start(skip_turn::Manager&, const skip_turn::Node&, skip_turn::StartData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::BuildRoute
public:
    // XP2 declaration 0x2d99380
    virtual ~BuildRoute();  // virtual slot 0
    // XP2 declaration 0x2d98c90
    static void Register();
    // XP2 declaration 0x2d98cc0
    static GameCore::Unit::Operations::BuildRoute * Create();
    // XP2 declaration 0x2d98d00
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d98e40
    BuildRoute();
    // XP2 declaration 0x2d98e70
    virtual bool CanStart(const GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Operation & kRequest, const GameCore::Map::Plot::Instance * pkPlot, bool bIsExclusionTest, GameCore::Unit::Operations::ResultsType * pkResults) const;  // virtual slot 3
    // XP2 declaration 0x2d98fc0
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);  // virtual slot 9
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::BuildRoute
public:
    // XP2 declaration 0x2dc5da0
    virtual ~BuildRoute();  // virtual slot 0
#endif // XP2 scaffold
};

struct BuildImprovementAdjacent final : skip_turn::BaseHandler {
    World& world;
    Routes* routes;
    explicit BuildImprovementAdjacent(World&, Routes* = nullptr);
    static std::unique_ptr<BuildImprovementAdjacent> Create(World&, Routes*);
    static bool Register(unit_operations::Registry&, World&, Routes*);
    [[nodiscard]] static Hash GetOperationHash();
    [[nodiscard]] static Id GetOperationType(const skip_turn::Context&);
    static bool MakeRequest(const unit_operations::Registry&, Id, PlotCoord, skip_turn::Request&);
    std::shared_ptr<skip_turn::Parameters> MakeParameters() const override;
    [[nodiscard]] Id GetImprovementReference(Id) const;
    void CollectAdjacent(const StartingUnit&, const Plot& source, const Plot& target,
                         Id type, PlotCoord filter, AdjacentPreview&) const;
    bool CanStart(const skip_turn::Manager&, const skip_turn::Operation&,
                  std::optional<PlotCoord>, bool visible_only) const override;
    bool CanStart(const skip_turn::Manager&, const skip_turn::Operation&,
                  std::optional<PlotCoord>, bool visible_only, AdjacentPreview*) const;
    void Start(skip_turn::Manager&, const skip_turn::Node&, skip_turn::StartData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::XP2::BuildImprovementAdjacent
public:
    // XP2 declaration 0x2dc5260
    virtual ~BuildImprovementAdjacent();  // virtual slot 0
    // XP2 declaration 0x2dc5280
    virtual c6::builder::BuildImprovementAdjacent::ClassParameters * EditParameters(GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 17
    // XP2 declaration 0x2dc5290
    virtual const c6::builder::BuildImprovementAdjacent::ClassParameters * GetParameters(const GameCore::SharedParameters::Instance * pkParameters) const;  // virtual slot 18
#endif // XP2 scaffold
};

} // namespace c6::builder
