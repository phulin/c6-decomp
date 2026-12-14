#pragma once

#include "GameCore/Definition/references.hpp"

#include "c6/builder/builder.hpp"
#include "c6/routes/routes.hpp"
#include "c6/unit_operations/unit_operations.hpp"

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

};

struct RouteXP2 {
    Hash hash = 0;
    const GameCore::Definition::Technology* prerequisite_tech = nullptr;

    // Linux XP2 RVA 0x2301dd0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return hash; }
    // Linux XP2 RVA 0x2189e50
    [[nodiscard]] const GameCore::Definition::Technology* GetPrereqTechReference() const { return prerequisite_tech; }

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

};

struct RouteParameters final : skip_turn::Parameters {
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    const Routes& routes;
    Id route = 0; // MakeParameters zeroes the payload before construction.
    explicit RouteParameters(const Routes&);
    bool Read(const unit_operations::Arguments&) override;

};

struct AdjacentParameters final : skip_turn::Parameters {
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    unit_operations::Improvements definitions;
    explicit AdjacentParameters(const World&);
    bool Read(const unit_operations::Arguments&) override;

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

};

namespace base {
struct RemoveImprovement {
    // Linux XP2 RVA 0x2da9d90
    static Id GetOperationType(const skip_turn::Context& context) {
        return context.GetHandlerIDFromHash(GetOperationHash());
    }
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

};

struct BuildImprovementAdjacent final : skip_turn::BaseHandler {
    static const builder::AdjacentParameters* GetParameters(const skip_turn::Parameters*);
    static builder::AdjacentParameters* EditParameters(skip_turn::Parameters*);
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

};

} // namespace c6::builder
