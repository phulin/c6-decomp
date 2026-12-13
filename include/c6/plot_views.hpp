#pragma once

#include "c6/river_info.hpp"
#include "c6/terrain.hpp"
#include "c6/unit_pillage.hpp"

namespace c6 { struct CaptureDistrict; }
namespace c6::regions { struct Instance; }
namespace c6::teleport_operations { struct World; }

namespace c6::plot_views {

using builder::Id;
using builder::Hash;
using Area = std::pair<const Id, builder::Area>;
using Landmass = std::pair<const Id, Id>;
using Layout = std::vector<std::uint16_t>;

// Sparse city slots are stored on their owning plots. The handle remains
// visible through destruction callbacks until the caller clears it.
[[nodiscard]] const found_city::Plot& GetAttributes(const found_city::World&, const found_city::Plot&);
[[nodiscard]] std::uint16_t AllocateAttributes(found_city::World&);
void DeallocateAttributes(found_city::World&, const found_city::Plot&);

[[nodiscard]] NotificationTarget DistrictID(Id owner, Hash id);
[[nodiscard]] const found_city::Record* FindCity(const teleport_operations::World&, NotificationTarget);
[[nodiscard]] const CaptureDistrict* FindDistrict(const teleport_operations::World&, NotificationTarget);
[[nodiscard]] const found_city::Record* GetCity(const teleport_operations::World&, NotificationTarget);
[[nodiscard]] const CaptureDistrict* GetDistrict(const teleport_operations::World&, NotificationTarget);

[[nodiscard]] Id GetTerrainClassType(std::span<const Id> by_terrain, Id terrain);
[[nodiscard]] const Layout* GetLayoutIndex(const harvest::World&, Hash slot);
[[nodiscard]] const Layout* GetLayout(const harvest::World&, Id x, Id y);
[[nodiscard]] bool IsRouteBridged(const unit_pillage::Route&);
void SetStartingPlot(initialization::StartPositioner&, Id index, bool);

// XP2 stores these values directly on a plot. Live views read the component
// tables. A copied plot retains its own values and the same referenced objects.
struct PlotCopy {
    Area* area = nullptr;
    const Landmass* landmass = nullptr;
    regions::Instance* region = nullptr;
    plot_yield::Plot tile{};
    terrain::Edges edges{};
    harvest::FeaturePlot feature{};
    std::uint16_t resources = 0, attributes = 0;
    std::int8_t units = 0, improvement_owner = -1, route = -1, route_era = -1;
    bool route_pillaged = false, bridged = false, starting = false;
};

struct Feature {
    explicit Feature(const harvest::World* world, const Map::Plot* plot);
    [[nodiscard]] bool IsValid() const;
    [[nodiscard]] Id GetType() const;
    [[nodiscard]] const Layout* GetLayout() const;
    [[nodiscard]] const plot_yield::PropertyMap& GetProperties() const;
    [[nodiscard]] plot_yield::PropertyMap* EditProperties();
    [[nodiscard]] Id GetDirection() const;

private:
    friend struct Instance;
    const harvest::World* world;
    const Map::Plot* plot;
    harvest::World* editable = nullptr;
    std::shared_ptr<PlotCopy> copy{};

#if 0 // XP2 scaffold
// GameCore::Map::Feature::Instance
public:
    // No separate body
    Feature();
#endif // XP2 scaffold
};

struct Instance {
    terrain::Builder& terrain;
    const Map::Plot& plot;
    std::span<regions::Instance* const> regions{};

    Instance(terrain::Builder& builder, const Map::Plot& tile,
             std::span<regions::Instance* const> owners = {})
        : terrain(builder), plot(tile), regions(owners) {}
    Instance(const Instance&);
    [[nodiscard]] const PlotCopy* CopiedFields() const { return copy.get(); }
    [[nodiscard]] map::Instance& EditMap();
    [[nodiscard]] static Id GetSerializationVersion();
    [[nodiscard]] static Map::Plot Default(terrain::Builder&, Id index,
                                           std::span<regions::Instance*> owners = {});
    // The caller supplies the dense index. Geometry itself remains immutable.
    [[nodiscard]] static Map::Plot Initialize(terrain::Builder&, Id index, Id x, Id y,
                                            std::span<regions::Instance*> owners = {});

    [[nodiscard]] const Map& GetMap() const;
    [[nodiscard]] bool IsAt(Id x, Id y) const;
    [[nodiscard]] bool IsUnit() const;
    [[nodiscard]] Id GetDistrictType() const;
    [[nodiscard]] bool IsDistrict() const;
    [[nodiscard]] Id GetTerrainClassType(std::span<const Id> by_terrain) const;

    [[nodiscard]] const Area* GetArea() const;
    [[nodiscard]] Area* GetArea();
    [[nodiscard]] Id GetAreaID() const;
    [[nodiscard]] const Landmass* GetLandmass() const;
    [[nodiscard]] const regions::Instance* GetRegion() const;
    [[nodiscard]] regions::Instance* GetRegion();
    [[nodiscard]] bool IsAdjacentToArea(Id area) const;
    [[nodiscard]] bool SharesAdjacentArea(const Instance&) const;
    [[nodiscard]] const Map::Plot* GetNearestLandPlot(Id distance) const;
    [[nodiscard]] const Map::Plot* GetNearestLandPlot() const;
    [[nodiscard]] const Area* GetNearestLandArea() const;
    [[nodiscard]] bool IsAdjacentOwned() const;
    [[nodiscard]] bool IsAdjacentPlayer(Id player, bool land_only) const;
    [[nodiscard]] bool IsAdjacentOwnedByOtherPlayer(Id player) const;
    [[nodiscard]] bool IsFreshWater() const;

    [[nodiscard]] const Layout* GetFeatureLayout() const;
    [[nodiscard]] Feature GetFeature() const;
    [[nodiscard]] Feature EditFeature();

    [[nodiscard]] bool IsRiver() const;
    [[nodiscard]] Id GetRiverCrossingCount() const;
    void ChangeRiverCrossingCount(Id delta);
    [[nodiscard]] Id GetRiverEFlowDirection() const;
    [[nodiscard]] Id GetRiverSEFlowDirection() const;
    [[nodiscard]] Id GetRiverSWFlowDirection() const;
    [[nodiscard]] bool IsNEOfRiver() const;
    [[nodiscard]] bool IsWOfRiver() const;
    [[nodiscard]] bool IsNWOfRiver() const;
    [[nodiscard]] bool IsNEOfCliff() const;
    [[nodiscard]] bool IsWOfCliff() const;
    [[nodiscard]] bool IsNWOfCliff() const;
    [[nodiscard]] bool IsRiverCrossingFlowClockwise(Id direction) const;
    [[nodiscard]] bool IsRiverConnection(Id direction) const;
    void GetRiverInfo(RiverInfo*) const;

private:
    std::shared_ptr<PlotCopy> copy{};
    [[nodiscard]] const plot_yield::Plot& tile() const;
    [[nodiscard]] const terrain::Edges& edges() const;

#if 0 // XP2 scaffold
// GameCore::Map::Plot::Instance
// Native base: public GameCore::Map::Plot::IInstance
// Native 0x8: GameCore::Map::Area::Instance * m_pkArea;
// Native 0x10: GameCore::Map::Landmass::Instance * m_pkLandmass;
// Native 0x18: GameCore::Map::Region::Instance * m_pkRegion;
// Native 0x20: GameCore::Map::Plot::Instance::PropertyMapType * m_pkProperties;
// Native 0x28: GameCore::Map::Plot::Reflection::Constants1 m_kConstants;
// Native 0x3c: GameCore::Map::Plot::Reflection::Variants1 m_kVariants;
// Native 0x4e: uint16 m_iCityAttributeIndex;
public:
    // XP2 declaration 0x2a4a020
    GameCore::Map::Plot::Instance & operator=(const GameCore::Map::Plot::Instance &);
    // XP2 declaration 0x2bc8d20
    // XP2 declaration 0x2bc8d50
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2cc9890
    GameCore::Map::Plot::PlotID GetComponentID() const;
    // No separate body
    bool IsFeatureVolatile() const;
    // XP2 declaration 0x2d66fb0
    GameCore::EraTypes GetRouteEra() const;
    // XP2 declaration 0x2bcaa50
    const GameCore::Map::Route::Instance GetRoute() const;
    // XP2 declaration 0x2bcaa70
    GameCore::Map::Route::Instance EditRoute();
    // XP2 declaration 0x2bcaa90
    int GetAdjacencyYield(GameCore::PlayerTypes ePlayer, GameCore::IDType cityID, GameCore::DistrictTypes eDistrict, GameCore::YieldTypes eYield) const;
    // XP2 declaration 0x2bc84a0
    AutoVariableString toString() const;
protected:
    // No separate body
    GameCore::Map::Landmass::Instance * GetLandmass();
#endif // XP2 scaffold
};

} // namespace c6::plot_views
