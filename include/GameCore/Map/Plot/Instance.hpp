#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Map/Plot/RiverInfo.hpp"
#include "GameCore/Map/Route/Instance.hpp"
#include "GameCore/Map/Improvement/Instance.hpp"
#include "GameCore/Map/Terrain/Builder.hpp"
#include "GameCore/Unit/Operations/Pillage.hpp"

namespace Simulation { struct CaptureDistrict; }
namespace GameCore::Map::Region { struct Instance; }
namespace Simulation::TeleportOperations { struct World; }

namespace Simulation::PlotViews {

using Builder::Id;
using Builder::Hash;
using Area = std::pair<const Id, Builder::Area>;
using Landmass = GameCore::Map::Landmass::Instance;
using Layout = std::vector<std::uint16_t>;

// Sparse city slots are stored on their owning plots. The handle remains
// visible through destruction callbacks until the caller clears it.
[[nodiscard]] const GameCore::Map::Plot::CityAttributes& GetAttributes(const GameCore::City::Placement&, const GameCore::Map::Plot::CityAttributes&);
[[nodiscard]] std::uint16_t AllocateAttributes(GameCore::City::Placement&);
void DeallocateAttributes(GameCore::City::Placement&, const GameCore::Map::Plot::CityAttributes&);

[[nodiscard]] GameCore::Player::ComponentID DistrictID(Id owner, Hash id);
[[nodiscard]] const GameCore::City::Instance* FindCity(const TeleportOperations::World&, GameCore::Player::ComponentID);
[[nodiscard]] const CaptureDistrict* FindDistrict(const TeleportOperations::World&, GameCore::Player::ComponentID);
[[nodiscard]] const GameCore::City::Instance* GetCity(const TeleportOperations::World&, GameCore::Player::ComponentID);
[[nodiscard]] const CaptureDistrict* GetDistrict(const TeleportOperations::World&, GameCore::Player::ComponentID);

[[nodiscard]] Id GetTerrainClassType(std::span<const Id> by_terrain, Id terrain);
[[nodiscard]] const Layout* GetLayoutIndex(const Harvest::World&, Hash slot);
[[nodiscard]] const Layout* GetLayout(const Harvest::World&, Id x, Id y);
[[nodiscard]] bool IsRouteBridged(const UnitPillage::Route&);
void SetStartingPlot(Initialization::StartPositioner&, Id index, bool);

// XP2 stores these values directly on a plot. Live views read the component
// tables. A copied plot retains its own values and the same referenced objects.
struct PlotCopy {
    Area* area = nullptr;
    const Landmass* landmass = nullptr;
    GameCore::Map::Region::Instance* region = nullptr;
    PlotYield::Plot tile{};
    Terrain::Edges edges{};
    Harvest::FeaturePlot feature{};
    std::uint16_t resources = 0, attributes = 0;
    std::int8_t units = 0, improvement_owner = -1, route = -1, route_era = -1;
    bool route_pillaged = false, bridged = false, starting = false;
};

struct Feature {
    explicit Feature(const Harvest::World* world, const GameCore::Map::IInstance::Plot* plot);
    [[nodiscard]] bool IsValid() const;
    [[nodiscard]] Id GetType() const;
    [[nodiscard]] const Layout* GetLayout() const;
    [[nodiscard]] const PlotYield::PropertyMap& GetProperties() const;
    [[nodiscard]] PlotYield::PropertyMap* EditProperties();
    [[nodiscard]] Id GetDirection() const;

private:
    friend struct GameCore::Map::Plot::Instance;
    const Harvest::World* world;
    const GameCore::Map::IInstance::Plot* plot;
    Harvest::World* editable = nullptr;
    std::shared_ptr<PlotCopy> copy{};

};

}

namespace GameCore::Map::Properties {
enum class Types : int {
    Feature = 798339845, Improvement = -643609483, Resource = -1172805185,
    Terrain = -130771502, Yield = -2021943824, Route = 0x3cfaf082,
    Area = -2007405143, Landmass = -635073608, Region = -147780673,
    Dynamic = 2078919895, Airlift = 1709923341, Artifact = 823993360,
};
}

namespace GameCore::Map::Plot {

struct Instance {
    GameCore::Map::Terrain::Builder& terrain;
    const GameCore::Map::IInstance::Plot& plot;
    std::span<GameCore::Map::Region::Instance* const> regions{};

    Instance(GameCore::Map::Terrain::Builder& builder, const GameCore::Map::IInstance::Plot& tile,
             std::span<GameCore::Map::Region::Instance* const> owners = {})
        : terrain(builder), plot(tile), regions(owners) {}
    Instance(const Instance&);
    [[nodiscard]] const Simulation::PlotYield::PropertyMap& GetDynamicProperties() const {
        return tile().GetDynamicProperties();
    }
    [[nodiscard]] Simulation::PlotYield::PropertyMap& EditDynamicProperties() {
        auto& owner = copy ? copy->tile : terrain.world.build.yields.plots.at(plot.index);
        return owner.EditDynamicProperties();
    }
    [[nodiscard]] const Data::TypedVariantKeyedContainer& GetDynamicProperties(Properties::Types) const;
    [[nodiscard]] Data::TypedVariantKeyedContainer& EditDynamicProperties(Properties::Types);
    [[nodiscard]] const Simulation::PlotViews::PlotCopy* CopiedFields() const { return copy.get(); }
    [[nodiscard]] GameCore::Map::Instance& EditMap();
    [[nodiscard]] static Simulation::PlotViews::Id GetSerializationVersion();
    [[nodiscard]] static GameCore::Map::IInstance::Plot Default(GameCore::Map::Terrain::Builder&, Simulation::PlotViews::Id index,
                                           std::span<GameCore::Map::Region::Instance*> owners = {});
    // The caller supplies the dense index. Geometry itself remains immutable.
    [[nodiscard]] static GameCore::Map::IInstance::Plot Initialize(GameCore::Map::Terrain::Builder&, Simulation::PlotViews::Id index, Simulation::PlotViews::Id x, Simulation::PlotViews::Id y,
                                            std::span<GameCore::Map::Region::Instance*> owners = {});

    [[nodiscard]] const GameCore::Map::IInstance& GetMap() const;
    [[nodiscard]] bool IsAt(Simulation::PlotViews::Id x, Simulation::PlotViews::Id y) const;
    [[nodiscard]] bool IsUnit() const;
    [[nodiscard]] Simulation::PlotViews::Id GetDistrictType() const;
    [[nodiscard]] bool IsDistrict() const;
    [[nodiscard]] Simulation::PlotViews::Id GetTerrainClassType(std::span<const Simulation::PlotViews::Id> by_terrain) const;

    [[nodiscard]] const Simulation::PlotViews::Area* GetArea() const;
    [[nodiscard]] Simulation::PlotViews::Area* GetArea();
    [[nodiscard]] Simulation::PlotViews::Id GetAreaID() const;
    [[nodiscard]] const Simulation::PlotViews::Landmass* GetLandmass() const;
    [[nodiscard]] const GameCore::Map::Region::Instance* GetRegion() const;
    [[nodiscard]] GameCore::Map::Region::Instance* GetRegion();
    [[nodiscard]] bool IsAdjacentToArea(Simulation::PlotViews::Id area) const;
    [[nodiscard]] bool SharesAdjacentArea(const Instance&) const;
    [[nodiscard]] const GameCore::Map::IInstance::Plot* GetNearestLandPlot(Simulation::PlotViews::Id distance) const;
    [[nodiscard]] const GameCore::Map::IInstance::Plot* GetNearestLandPlot() const;
    [[nodiscard]] const Simulation::PlotViews::Area* GetNearestLandArea() const;
    [[nodiscard]] bool IsAdjacentOwned() const;
    [[nodiscard]] bool IsAdjacentPlayer(Simulation::PlotViews::Id player, bool land_only) const;
    [[nodiscard]] bool IsAdjacentOwnedByOtherPlayer(Simulation::PlotViews::Id player) const;
    [[nodiscard]] bool IsFreshWater() const;

    [[nodiscard]] const Simulation::PlotViews::Layout* GetFeatureLayout() const;
    [[nodiscard]] Simulation::PlotViews::Feature GetFeature() const;
    [[nodiscard]] Simulation::PlotViews::Feature EditFeature();

    [[nodiscard]] bool IsRiver() const;
    [[nodiscard]] Simulation::PlotViews::Id GetRiverCrossingCount() const;
    void ChangeRiverCrossingCount(Simulation::PlotViews::Id delta);
    [[nodiscard]] Simulation::PlotViews::Id GetRiverEFlowDirection() const;
    [[nodiscard]] Simulation::PlotViews::Id GetRiverSEFlowDirection() const;
    [[nodiscard]] Simulation::PlotViews::Id GetRiverSWFlowDirection() const;
    [[nodiscard]] bool IsNEOfRiver() const;
    [[nodiscard]] bool IsWOfRiver() const;
    [[nodiscard]] bool IsNWOfRiver() const;
    [[nodiscard]] bool IsNEOfCliff() const;
    [[nodiscard]] bool IsWOfCliff() const;
    [[nodiscard]] bool IsNWOfCliff() const;
    [[nodiscard]] bool IsRiverCrossingFlowClockwise(Simulation::PlotViews::Id direction) const;
    [[nodiscard]] bool IsRiverConnection(Simulation::PlotViews::Id direction) const;
    void GetRiverInfo(Simulation::PlotViews::RiverInfo*) const;

    [[nodiscard]] const Simulation::PlotYield::Plot& tile() const;
    [[nodiscard]] const Simulation::Terrain::Edges& edges() const;

private:
    std::shared_ptr<Simulation::PlotViews::PlotCopy> copy{};

public:
    // XP2 declaration 0x2a4a020
    GameCore::Map::Plot::Instance & Assign(const GameCore::Map::Plot::Instance &);
    // XP2 declaration 0x2bc84a0
    // DWARF: AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2bc8d20
    // XP2 declaration 0x2bc8d50
    void Destruct();
    [[nodiscard]] const Improvement::Instance GetImprovement() const;
    [[nodiscard]] Improvement::Instance EditImprovement();
    [[nodiscard]] ImprovementTypes GetImprovementType() const;
    [[nodiscard]] PlayerTypes GetImprovementOwner() const;
    [[nodiscard]] GameCore::Player::ComponentID GetImprovementID() const;
    [[nodiscard]] bool IsImprovementPillaged() const;
    [[nodiscard]] const GameCore::Map::Route::Instance GetRoute() const;
    [[nodiscard]] GameCore::Map::Route::Instance EditRoute();
    [[nodiscard]] Simulation::PlotViews::Id GetAdjacencyYield(Simulation::PlotViews::Id player, Simulation::PlotViews::Hash city, Simulation::PlotViews::Id district, Simulation::PlotViews::Id yield) const;
    GameCore::Map::Plot::PlotID GetComponentID() const;
    [[nodiscard]] GameCore::EraTypes GetRouteEra() const;
};

} // namespace GameCore::Map::Plot
