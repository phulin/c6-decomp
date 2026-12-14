#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Operations/BuildRoute.hpp"

#include "GameCore/Definition/References.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Route/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace Simulation {
struct ResourceClimate;
}

namespace GameCore::Map::Terrain { struct Builder; }
namespace GameCore::City { struct Trade; }
namespace GameCore::Trade { struct Manager; }
namespace Simulation::UnitPillage { struct World; }

namespace Simulation::Builder {

struct Planting {
    GameCore::Map::Terrain::Builder& terrain;
    std::map<Id, Id> add_civic{}; // Feature to resolved civic
    std::map<Id, std::vector<std::pair<Id, Id>>> unlocks{}; // Player to (feature, civic)
    [[nodiscard]] bool HasFeaturesModifiedUnlock(Id player, Id feature) const;
    [[nodiscard]] bool CanPlayerAddFeature(Id, const Plot*, Id player, bool visible_only,
                                           Id* missing_civic = nullptr) const;
    [[nodiscard]] bool CanUnitAddFeature(Id, const Plot*, const GameCore::Unit::Instance*, bool visible_only,
                                         Id* missing_civic = nullptr) const;
    void SetFeatureHasBeenAdded(const Plot&, bool);
};

}

namespace GameCore::Definition {

struct Route {
    Simulation::Builder::Hash hash;
    Simulation::Builder::Id placement, era = -1, tech = -1;
    const Route_XP2* expansion = nullptr;
    bool requires_route = false, owned = false, bridges = false;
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

    [[nodiscard]] Simulation::Builder::Id GetPlacementValue() const;
    [[nodiscard]] bool IsPlacementRequiresRoutePresent() const;
    [[nodiscard]] bool IsPlacementRequiresOwnedTile() const;
    [[nodiscard]] bool IsSupportsBridges() const;

public:
    void SetDescription(const char* value);
    void SetName(const char* value);
    void SetPrereqEra(const char* value);
    void SetRouteType(const char* value);
    // XP2 declaration 0x226d110
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetMovementCost(float value);
    void SetIsPlacementRequiresOwnedTile(bool value);
    void SetIsPlacementRequiresRoutePresent(bool value);
    void SetPlacementValue(std::int32_t value);
    void SetIsSupportsBridges(bool value);
    // XP2 declaration 0x227ffe0
    // XP2 declaration 0x2280030
    void Destruct();
    void SetCollectionIndex(std::uint32_t value);
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    std::int32_t GetDatabaseRowId() const;
    void SetPrereqEraReference(const GameCore::Definition::Era * prereqEraReference);
    GameCore::Definition::Route_ValidBuildUnitReferenceCollection valid_build_units{};
    void SetValidBuildUnits(GameCore::Definition::Route_ValidBuildUnitReferenceCollection && validBuildUnits);
    const char* GetName() const;

    std::int32_t database_row_id{};
    std::string description{};
    std::string name{};
    std::optional<std::string> prereq_era{};
};

struct Route_XP2 {
    [[nodiscard]] bool IsBuildOnlyWithUnit() const;
    [[nodiscard]] Simulation::Builder::Id GetBuildWithUnitChargeCost() const;
    Simulation::Builder::Hash hash = 0;
    const GameCore::Definition::Technology* prerequisite_tech = nullptr;

    // Linux XP2 RVA 0x2301dd0
    [[nodiscard]] std::uint32_t GetTypeHash() const { return hash; }
    // Linux XP2 RVA 0x2189e50
    [[nodiscard]] const GameCore::Definition::Technology* GetPrereqTechReference() const { return prerequisite_tech; }

public:
    std::uint32_t GetCollectionIndex() const;
    void SetPrereqTech(const char* value);
    void SetRouteType(const char * routeType);
    // XP2 declaration 0x226d930
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetIsBuildOnlyWithUnit(bool value);
    void SetBuildWithUnitChargeCost(std::int32_t value);
    // XP2 declaration 0x2280120
    // XP2 declaration 0x2280150
    void Destruct();
    void SetCollectionIndex(std::uint32_t value);
    std::string m_RouteType{};
    std::shared_ptr<GameCore::Definition::IProperties> definition_properties{};
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    const char * GetTypeName() const;
    std::int32_t GetDatabaseRowId() const;
    void SetPrereqTechReference(const GameCore::Definition::Technology * prereqTechReference);
    const GameCore::Definition::Route* route_reference{};
    void SetRouteReference(const GameCore::Definition::Route * routeReference);

    std::int32_t database_row_id{};
    bool unit_only{};
    std::int32_t charges{};
    std::optional<std::string> prereq_tech{};
    std::uint32_t collection_index{};
};

struct Route_ResourceCost {
    Simulation::Builder::Id route, resource, cost;
    const GameCore::Definition::Resource* resource_reference = nullptr;
    const Route* route_reference = nullptr;

    // Linux XP2 RVA 0x2dc5d80
    [[nodiscard]] const GameCore::Definition::Resource* GetResourceReference() const { return resource_reference; }
    // Linux XP2 RVA 0x2dc5d70
    [[nodiscard]] const Route* GetRouteReference() const { return route_reference; }

    [[nodiscard]] Simulation::Builder::Id GetBuildWithUnitCost() const;

public:
    void SetResourceType(const char* value);
    void SetRouteType(const char* value);
    // XP2 declaration 0x226d440
    static void Construct();
    void SetDatabaseRowId(std::int32_t value);
    void SetBuildWithUnitCost(std::int32_t value);
    // XP2 declaration 0x2280080
    // XP2 declaration 0x22800b0
    void Destruct();
    void SetCollectionIndex(std::uint32_t value);
    void ResolveProperties(Database::IDatabaseQuery1 * db);
    std::int32_t GetDatabaseRowId() const;
    void SetResourceReference(const GameCore::Definition::Resource * resourceReference);
    void SetRouteReference(const GameCore::Definition::Route * routeReference);

    std::int32_t database_row_id{};
    std::string resource_type{};
    std::string route_type{};
    std::uint32_t collection_index{};
};

} // namespace GameCore::Definition

namespace GameCore::Map::Route {

struct Builder {
    Simulation::UnitPillage::World& map;
    Simulation::ResourceClimate& climate;
    std::vector<GameCore::Definition::Route> definitions{};
    std::vector<std::pair<Simulation::Builder::Id, Simulation::Builder::Id>> builders{}; // Unit and route, in definition order
    std::vector<GameCore::Definition::Route_ResourceCost> costs{};
    std::map<Simulation::Builder::Id, std::int8_t> route_era{};
    bool world_builder_active = false;
    std::function<void(Simulation::PlotCoord, Simulation::Builder::Id, Simulation::Builder::Id)> route_changed{};
    // Optional override for resolved route connections, in report order (high, low).
    std::function<std::pair<Simulation::Builder::Id, Simulation::Builder::Id>(const Simulation::Builder::Plot&, Simulation::Builder::Hash)> calculate_connectivity{};
    std::function<void(Simulation::Builder::Hash, Simulation::PlotCoord, Simulation::Builder::Id, Simulation::Builder::Id)> connection_report{};
    // Two-hash event (0x7b65ff2e, 0xa5eea1c0) for neighbor and trade path updates.
    std::function<void(Simulation::PlotCoord, Simulation::Builder::Id, Simulation::Builder::Id)> connection_update{};
    [[nodiscard]] GameCore::Map::Route::Connections CalculateRouteConnectivity(const Simulation::Builder::Plot*, Simulation::Builder::Hash mask) const;
    [[nodiscard]] Simulation::Builder::Id GetBestRoutePossibleInGame() const;
    void PlaceRoadAlongPath(const std::vector<Simulation::Builder::Id>& path, Simulation::Builder::Id player);
    void PlaceRouteForPlayer(GameCore::Trade::Manager&, const GameCore::City::Trade* from,
                             const GameCore::City::Trade* to, Simulation::Builder::Id player);
    void UpgradePlayerRoutes(Simulation::Builder::Id player);

    using CityPair = std::pair<Simulation::PlotCoord, Simulation::PlotCoord>;
    bool HasTwoCitiesConnectedByRoute(Simulation::PlotCoord, Simulation::Builder::Id type, Simulation::Builder::Id player, CityPair&) const;
    bool FindTwoCitiesConnectedByRoute(Simulation::PlotCoord, Simulation::Builder::Id type, Simulation::Builder::Id player, CityPair&,
                                       std::set<Simulation::Builder::Id>& visited, const GameCore::Map::IInstance*) const;
    void VisitRouteNeighbor(const Simulation::Builder::Plot*, bool& found, Simulation::Builder::Id type, Simulation::Builder::Id player, CityPair&,
                            std::set<Simulation::Builder::Id>& visited, const GameCore::Map::IInstance*) const;
    bool RestoreVisibility(const Simulation::Builder::Plot&) const;
    bool RestoreVisibility() const;
    bool SwapVisibility(Simulation::Builder::Id previous) const;
    bool RestoreVisualState(const Simulation::Builder::Plot&, bool all_directions);
    [[nodiscard]] Simulation::Builder::Id GetTypeIndex(Simulation::Builder::Hash) const;
    [[nodiscard]] Simulation::Builder::Id GetIndex(Simulation::Builder::Hash) const;
    [[nodiscard]] bool CanHaveRoute(const Simulation::Builder::Plot*, Simulation::Builder::Id) const;
    [[nodiscard]] bool CanHaveRoute(Simulation::PlotCoord, Simulation::Builder::Id) const;
    [[nodiscard]] Simulation::Builder::Id GetBestRouteToBuild(const Simulation::Builder::Plot*, Simulation::Builder::Id owner, Simulation::Builder::Id unit) const;
    [[nodiscard]] Simulation::Builder::Id GetBestRouteToBuild(Simulation::PlotCoord, Simulation::Builder::Id owner, Simulation::Builder::Id unit) const;
    void SetRouteType(const Simulation::Builder::Plot*, Simulation::Builder::Id type, Simulation::Builder::Id player);
    void SetRouteType(Simulation::PlotCoord, Simulation::Builder::Id type, Simulation::Builder::Id player);
    void SetRouteType(Simulation::Builder::Id x, Simulation::Builder::Id y, Simulation::Builder::Id type, Simulation::Builder::Id player);

public:
    void SetRoutePillaged(int iX, int iY, bool bPillaged);
    // XP2 declaration 0x2bce230
    bool RestoreVisualState();
};

} // namespace GameCore::Map::Route

namespace Simulation::Builder {

struct RouteParameters final : SkipTurn::Parameters {
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    const GameCore::Map::Route::Builder& routes;
    Id route = 0; // MakeParameters zeroes the payload before construction.
    explicit RouteParameters(const GameCore::Map::Route::Builder&);
    ~RouteParameters() override;
    std::string toString() const;
    bool Read(const UnitOperations::Arguments&) override;

};

struct AdjacentParameters final : SkipTurn::Parameters {
    void WriteStream(std::ostream&) const override;
    void ReadStream(std::istream&) override;
    UnitOperations::Improvements definitions;
    explicit AdjacentParameters(const GameCore::Map::Improvement::Builder&);
    bool Read(const UnitOperations::Arguments&) override;

    public:
        // XP2 declaration 0x2dc3c50
        // DWARF: virtual AutoVariableString toString() const;
        std::string toString() const;
        // XP2 declaration 0x2dc5240
        void Destruct();
    };

struct AdjacentPreview : Description {
    std::vector<Id> improvements{}, plots{};
};

}

namespace GameCore::Unit::Operations {

struct PlantForest final : BaseHandler {
    Simulation::Builder::Planting& rules;
    explicit PlantForest(Simulation::Builder::Planting&);
    static std::unique_ptr<PlantForest> Create(Simulation::Builder::Planting&);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::Builder::Planting&);
    [[nodiscard]] static Simulation::Builder::Hash GetOperationHash();
    [[nodiscard]] static Simulation::Builder::Id GetOperationType(const Simulation::SkipTurn::Context&);
    [[nodiscard]] static Simulation::SkipTurn::Request MakeRequest(const Simulation::SkipTurn::Context&);
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool visible_only) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~PlantForest() override;
};

} // namespace GameCore::Unit::Operations

namespace Simulation::Builder {

namespace Base {
struct RemoveImprovement {
    // Linux XP2 RVA 0x2da9d90
    static Id GetOperationType(const SkipTurn::Context& context) {
        return context.GetHandlerIDFromHash(GetOperationHash());
    }
    // Linux XP2 RVA 0x2daa090
    [[nodiscard]] static Hash GetOperationHash() { return 0xb1a33524; }
};
}

}

namespace GameCore::Unit::Operations::XP2 {

struct RemoveImprovement final : GameCore::Unit::Operations::BaseHandler {
    GameCore::Map::Improvement::Builder& world;
    explicit RemoveImprovement(GameCore::Map::Improvement::Builder&);
    static std::unique_ptr<RemoveImprovement> Create(GameCore::Map::Improvement::Builder&);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Map::Improvement::Builder&);
    [[nodiscard]] static Simulation::Builder::Hash GetOperationHash();
    [[nodiscard]] static Simulation::Builder::Id GetOperationType(const Simulation::SkipTurn::Context&);
    [[nodiscard]] static Simulation::SkipTurn::Request MakeRequest(const Simulation::SkipTurn::Context&);
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool visible_only) const override;
    void Start(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~RemoveImprovement() override;
};

} // namespace GameCore::Unit::Operations::XP2

namespace Simulation::Builder {

namespace Base {
using BuildRoute = GameCore::Unit::Operations::BuildRoute;
}

}

namespace GameCore::Unit::Operations::XP2 {

struct BuildRoute final : Simulation::Builder::Base::BuildRoute {
    explicit BuildRoute(Routes&);
    static std::unique_ptr<BuildRoute> Create(Routes&);
    static bool Register(Simulation::UnitOperations::Registry&, Routes&);
    [[nodiscard]] static Simulation::Builder::Hash GetOperationHash();
    [[nodiscard]] static Simulation::Builder::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static bool MakeRequest(const Simulation::UnitOperations::Registry&, Simulation::SkipTurn::Request&);
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool visible_only) const override;
    void Start(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~BuildRoute() override;
};

struct BuildImprovementAdjacent final : GameCore::Unit::Operations::BaseHandler {
    static const Simulation::Builder::AdjacentParameters* GetParameters(const Simulation::SkipTurn::Parameters*);
    static Simulation::Builder::AdjacentParameters* EditParameters(Simulation::SkipTurn::Parameters*);
    GameCore::Map::Improvement::Builder& world;
    GameCore::Map::Route::Builder* routes;
    explicit BuildImprovementAdjacent(GameCore::Map::Improvement::Builder&, GameCore::Map::Route::Builder* = nullptr);
    static std::unique_ptr<BuildImprovementAdjacent> Create(GameCore::Map::Improvement::Builder&, GameCore::Map::Route::Builder*);
    static bool Register(Simulation::UnitOperations::Registry&, GameCore::Map::Improvement::Builder&, GameCore::Map::Route::Builder*);
    [[nodiscard]] static Simulation::Builder::Hash GetOperationHash();
    [[nodiscard]] static Simulation::Builder::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static bool MakeRequest(const Simulation::UnitOperations::Registry&, Simulation::Builder::Id, Simulation::PlotCoord, Simulation::SkipTurn::Request&);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    [[nodiscard]] Simulation::Builder::Id GetImprovementReference(Simulation::Builder::Id) const;
    void CollectAdjacent(const GameCore::Unit::Instance&, const Simulation::Builder::Plot& source, const Simulation::Builder::Plot& target,
                         Simulation::Builder::Id type, Simulation::PlotCoord filter, Simulation::Builder::AdjacentPreview&) const;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool visible_only) const override;
    bool CanStart(const GameCore::Unit::Operations::Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool visible_only, Simulation::Builder::AdjacentPreview*) const;
    void Start(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~BuildImprovementAdjacent() override;
};

} // namespace GameCore::Unit::Operations::XP2
