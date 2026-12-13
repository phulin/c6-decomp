#pragma once

#include "c6/builder.hpp"
#include "c6/influence.hpp"

namespace c6 {
struct ImprovementCapture;
namespace climate { struct Manager; }
namespace stats { struct Stats; }
namespace harvest { struct World; }
namespace world { struct Fallout; }
}

namespace c6::wonders {

using builder::Id;
using builder::Hash;
using Plot = Map::Plot;
using CityRecord = found_city::Record;

struct Definition {
    bool river = false, coast = false, lake = false, adjacent_land = false, not_lake = false;
    bool adjacent_mountain = false, adjacent_capital = false;
    Id adjacent_improvement = -1, adjacent_district = -1, adjacent_resource = -1;
    std::set<Id> required_features{}, valid_features{}, valid_terrains{};
    bool bridge = false, canal = false;
};

struct Permissions {
    bool potential = false, remove_feature = false, harvest = false;
    bool skip_district = false, valid_feature = false;
};

enum class WonderNotice { own, met, unmet, salvage };

struct World {
    builder::World& builder;
    std::map<Id, Definition> definitions{}; // Building collection indices
    std::set<Id> removable_improvements{}, valid_wonder_placement{}, shallow_terrains{};
    Id lake_max_size = 9;
    world::Fallout* fallout = nullptr;
    climate::Manager* climate = nullptr;
    std::map<Id, const ImprovementCapture*> improvements{};
    std::function<bool(const Plot&)> can_have_canal{};
    std::function<Id(const Plot&)> canal_wonder_direction{};
    std::map<Id, Id> feature_remove_tech{}, first_harvest_tech{};
    std::map<Id, std::vector<std::pair<Id, bool>>> chop_rules{}; // Player to ordered (feature, banned)
    std::map<Id, Id> prevent_harvest{}; // Player to modifier count
    harvest::World* harvest = nullptr; // Shared harvest rows, modifiers, previews and terrain updates.
    unit_pillage::World* pillage = nullptr;
    bool shutting_down = false;
    std::function<void(CityRecord&, DistrictWork&)> report_destroy{}, player_destroy{}, game_destroy{};
    std::function<void(CityRecord&, Id plot)> destroy_district{}; // Release externally allocated district.
    void DestroyDistrict(CityRecord&, DistrictWork*);

    std::map<Id, stats::Stats*> statistics{};
    std::function<bool(Id recipient, Id owner)> has_met{};
    std::function<void(WonderNotice, Id recipient, WorkerCityID city, Id building, Id plot, Id amount)> notify{};
    std::function<bool(const Plot&, const Plot& connection, bool)> can_connect_canal{};
    void MarkAdjacentCitiesNavigable(const Plot& site);
    void RemoveWonderFromCities(Id building, WorkerCityID winner);
    void VisitCanalConnections(CityBuildQueue&, const Plot& site,
        const std::function<void(DistrictProduction&, Id, const Plot&)>& visit) const;

    [[nodiscard]] bool IsChopBanned(Id player, Id feature) const;
    [[nodiscard]] bool IsPreventHarvestResource(Id player) const;
    [[nodiscard]] bool LandmassIsLake(bool water, Id size) const;
    [[nodiscard]] bool CanPlayerRemoveFeature(const Plot*, Id player, bool visible_only = false,
                                              ProductionDiagnostics* = nullptr) const;
    [[nodiscard]] bool CanPlayerHarvestResource(const Plot*, Id player, bool ignore_tech,
                                               bool allow_improvement, ProductionDiagnostics* = nullptr) const;
    [[nodiscard]] bool IsLake(const Plot&) const;
    [[nodiscard]] bool CanCityRemoveFeature(const Plot*, const CityRecord&, bool potential) const;
    [[nodiscard]] bool CanCityAutoHarvestResource(const Plot*, const CityRecord&, bool potential) const;
    [[nodiscard]] bool CanHaveWonder(const Plot*, Id building, Id player, Permissions,
                                     const CityRecord* city) const;
    [[nodiscard]] bool CanHaveWonder(const Plot*, Id building, Id player, Hash city) const;
    bool SetWonderType(const Plot*, Id building, Id player);
    bool SetWonderType(Id x, Id y, Id building, Id player);
};

void SetWonderType(plot_yield::Plot& plot, Id building);

struct AdjacentImprovement {
    const World& world;
    Id required;
    bool found = false;
    void operator()(const Plot* plot);
};

struct AdjacentFeature {
    const plot_yield::Rules& world;
    std::vector<Id> multipliers_q8;
    Id result_q8 = 256;
    void operator()(const Plot* plot);
};

struct Construction {
    World& world;
    CityRecord& city;
    [[nodiscard]] const Plot* GetBestWonderLocation(Id building) const;
    std::function<void(Id building, Id plot)> pre_create{};
    std::function<void(Id building)> started{};
    std::function<void()> reallocate_citizens{};
    Id free_tiles = 2;
    std::function<void(Id count, bool)> acquire_plots{};
    std::vector<Id> yield_percent{};
    [[nodiscard]] Id GetYieldPerWonderComplete(Id yield) const;
    void ChangeYieldPerWonderComplete(Id yield, Id delta);

    Id grant_envoys = 0;
    influence::PlayerInfluence* influence = nullptr;
    influence::Observer observe_influence{};
    [[nodiscard]] Id GetWonderGrantEnvoys() const;
    void ChangeWonderGrantEnvoys(Id delta);
    bool OnPreCreateWonder(Id building, const Plot& site);
    void WonderConstructionComplete(Id building, Id plot, bool transfer);
    void PostWonderConstructionComplete(Id building, bool transfer);

    // Placement portions of CanConstruct and PreCreateBuilding.
    [[nodiscard]] bool Allows(Id building, Id plot, ProductionDiagnostics* = nullptr) const;
    bool Start(Id building, Id plot, const BuildingWork& work);
};

} // namespace c6::wonders

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Rules::Cities::Instance
namespace GameCore::Rules::Cities {
class Instance : public GameCore::Rules::Cities::Shared::Instance, public GameCore::Rules::IInstance {
public:
    // XP2 declaration 0x2bd7be0
    // XP2 declaration 0x2bd7c10
    virtual ~Instance();  // virtual slot 0
    // XP2 declaration 0x2bd4110
    Instance();
    // XP2 declaration 0x2bd40e0
    virtual bool IsKindOf(uint uiType) const;  // virtual slot 2
    // XP2 declaration 0x2bd4100
    virtual bool IsFinalKindOf(uint uiType) const;  // virtual slot 3
    // XP2 declaration 0x2bd7c30
    virtual uint GetID() const;  // virtual slot 4
    // XP2 declaration 0x2bd41a0  stock wiring
    virtual void Initialize();  // virtual slot 5
    // XP2 declaration 0x2bd4320
    virtual void InitializePostLoad();  // virtual slot 6
    // XP2 declaration 0x2bd4330
    virtual void Uninitialize();  // virtual slot 7
    // XP2 declaration 0x2bd5f10  stock behavior
    virtual GameCore::DirectionTypes GetCanalWonderDirection(const GameCore::Map::Plot::Instance * pkPlot);  // virtual slot 15
    // XP2 declaration 0x2bd68e0  stock other-body
    virtual void OnPlotSubmergedStateChanged(const GameCore::PlotCoord & kLocation, bool bState);  // virtual slot 25
    // XP2 declaration 0x2bd4180
    virtual void Read(Serialization::IStream & stream);  // virtual slot 8
    // XP2 declaration 0x2bd4190
    virtual void Write(Serialization::OStream & stream);  // virtual slot 9
private:
    // XP2 declaration 0x2bd41b0  stock wiring
    void SubscribeToSignals();
    // XP2 declaration 0x2bd4360
    void UnsubscribeFromSignals();
    uint m_uiLastReadVersion;  // offset 0x8
    GameCore::Message::Handle m_plotCityOwnershipChanged;  // offset 0x10
    GameCore::Message::Handle m_plotSubmergedStateChanged;  // offset 0x20
};
}
#endif // XP2 scaffold
