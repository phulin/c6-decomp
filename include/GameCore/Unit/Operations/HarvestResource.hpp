#pragma once

#include "XP2/Types.hpp"
#include <memory>
#include "GameCore/Unit/Operations/RemoveFeature.hpp"

#include "GameCore/Map/FeatureLayout.hpp"
#include "RecycledIDContainer.hpp"
#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Map/Resource/Builder.hpp"

namespace Simulation::Initialization { struct Initializer; struct StartingGrants; }
namespace GameCore::Map::Route { struct Builder; }
namespace GameCore::Game { struct NationalParks; }
namespace GameCore::Unit { struct Manager; }

namespace Simulation { struct PopulationEffects; struct BuildingCompletion; }
namespace Simulation::Harvest {

using BaseRemoveFeature = GameCore::Unit::Operations::RemoveFeature;
using Builder::Hash;
using Builder::Id;
using Builder::Plot;

struct ResourceYield {
    Hash yield;
    Id amount, tech = -1;
};

struct Feature {
    Id tech = -1;
    std::vector<PlotYield::Change> yields{};
};

struct ChopBehavior {
    Id feature;
    bool banned;
    Id yield = -1, amount = 0;
};

struct Player {
    Id prevent_harvest = 0;
    std::vector<ChopBehavior> behavior{};
    const GameCore::Player::Instance* live = nullptr;
    [[nodiscard]] bool IsPreventHarvestResource() const;
    [[nodiscard]] bool IsChopBanned(Id feature) const;
    [[nodiscard]] Id GetChopExtraYield(Id feature, Id yield) const;
};

struct FeaturePlot {
    bool added = false;
    std::uint16_t layout = 0;
    std::optional<Id> direction{};
    void SetDirection(Id direction);
    [[nodiscard]] Id GetFeatureLayoutIndex() const;
    void SetFeatureLayoutIndex(Id);
};

struct Preview {
    Id feature = -1, missing_tech = -1;
    bool banned = false, added = false;
    std::vector<PlotYield::Change> yields{};
};

void GetConstructionsAtLocation(const GameCore::City::BuildQueue&, Id plot, std::vector<Id>& out);
[[nodiscard]] bool IsCityCenter(const GameCore::City::Instance*, const DistrictWork&, const GameCore::Map::IInstance&);

// These fields belong to the live map. Standalone harvest simulations
// provide the same counters without constructing a map instance.
struct MapCounts {
    Id m_iLandPlots = 0;
    Id m_iNaturalWonderCount = 0;
    std::vector<Id> m_aiResourceCount, m_aiLandResourceCount;
};

struct World {
    World(GameCore::Map::Improvement::Builder&, GameCore::Map::Player::Visibility::Manager&,
          MapCounts* = nullptr);
    GameCore::Map::Improvement::Builder& build;
    GameCore::Map::Player::Visibility::Manager& visibility;
    std::map<Id, Player> players{};
    std::map<Id, std::vector<ResourceYield>> resources{};
    std::map<Id, Feature> features{};
    Id escalation = 1000, improved_degradation = 50, pillaged_degradation = 30;
    // Counts are by deposit, independent of the quantity on the tile.
private:
    std::unique_ptr<MapCounts> standaloneCounts;
public:
    MapCounts& counts;
    std::vector<Id>& resource_count = counts.m_aiResourceCount;
    std::vector<Id>& land_resource_count = counts.m_aiLandResourceCount;
    std::map<Id, std::vector<Id>> area_resources{};
    std::map<Id, FeaturePlot> feature_plots{};
    RecycledIDContainer<GameCore::Map::FeatureLayout, 8, 16> layouts{};
    Id& natural_wonders = counts.m_iNaturalWonderCount;
    std::map<Id, Id> area_wonders{};
    std::set<Id> impassable_terrain{}, impassable_features{};
    std::function<void(const Plot&)> became_impassable{}, update_appeal{};
    std::function<void(Hash, PlotCoord, Id)> terrain_report{};
    std::function<void(const Plot&, Id)> feature_changed{}, feature_removed{}, resource_removed{};
    GameCore::Map::Resource::Builder reveal{Game(), visibility, build.yields};
    std::function<const PopulationEffects*(GameCore::City::Instance&)> population_effects{};
    std::function<const BuildingCompletion*(GameCore::City::Instance&)> completion{};

    GameCore::Game::NationalParks* parks = nullptr;
    GameCore::Map::Route::Builder* routes = nullptr;
    GameCore::Unit::Manager* lifetime = nullptr;
    std::function<void(PlotCoord)> remove_portals{};
    // Destruction marks delayed death. The city record survives this call.
    std::function<void(GameCore::City::Instance&, bool)> destroy_city_and_move_capital{};
    std::function<void(GameCore::City::Instance&, DistrictWork&)> remove_district{};
    std::function<void(GameCore::City::Instance&, Id)> dequeue_district{}, remove_building{};
    std::function<Id(const GameCore::City::Buildings&, Id)> wonder_at{};

    [[nodiscard]] Id GetDistrictZonedAtLocation(const GameCore::City::BuildQueue&, Id plot) const;
    [[nodiscard]] GameCore::City::Instance* Find(Id player, Hash city) const;
    [[nodiscard]] GameCore::City::Instance* FindClosest(Id player, const Plot&, bool prefer_owner, Id owner) const;
    [[nodiscard]] bool IsPreventHarvestResource(Id player) const;
    [[nodiscard]] Id CalculateHarvestYield(Id amount, Id player, const Plot&) const;
    [[nodiscard]] bool CanPlayerHarvestResource(const Plot*, Id player, bool visible_only,
                                              bool allow_improved, Preview* = nullptr) const;
    [[nodiscard]] bool CanUnitHarvestResource(const Plot*, const GameCore::Unit::Instance*, bool visible_only,
                                            Preview* = nullptr) const;
    [[nodiscard]] bool CanPlayerRemoveFeature(const Plot*, Id player, bool visible_only,
                                            Preview* = nullptr) const;
    [[nodiscard]] bool CanUnitRemoveFeature(const Plot*, const GameCore::Unit::Instance*, bool visible_only,
                                          Preview* = nullptr) const;
    bool SetResourceCount(const Plot&, Id count);
    bool ChangeResourceCount(const Plot&, Id delta);
    bool SetResourceType(const Plot&, Id resource, Id count);
    void OnTerrainOrFeatureChanged(const Plot&);
    void RemoveFeature(const Plot&, Hash depth);
    bool ClearFeature(const Plot&);

private:
    [[nodiscard]] Initialization::Initializer& Game() const;
    friend struct GameCore::Unit::Operations::HarvestResource;
    friend BaseRemoveFeature;
    friend struct GameCore::Unit::Operations::XP2::RemoveFeature;
    [[nodiscard]] const Player& State(Id player) const;
    [[nodiscard]] Id Escalate(Id amount, Id player) const;
    [[nodiscard]] Id ApplyBonus(Id amount, const GameCore::City::Instance* city) const;
    [[nodiscard]] bool Permitted(Id player, const Plot&) const;
    [[nodiscard]] GameCore::Unit::Instance& Actor(const GameCore::Unit::Operations::Manager&) const;
    [[nodiscard]] const Plot& Location(const GameCore::Unit::Instance&) const;
    void Award(Id player, GameCore::City::Instance* city, Id yield, Id amount) const;
    void BonusFaith(Id player, Id amount) const;
    void Consume(GameCore::Unit::Operations::Manager&, GameCore::Unit::Instance&, bool retain_combat) const;
};

[[nodiscard]] Id NameToFormationClassType(Hash);
[[nodiscard]] Id GetFormationClass(const Initialization::StartingGrants&, const GameCore::Unit::Instance&);

}

namespace GameCore::Unit::Operations {

struct HarvestResource : BaseHandler {
    static std::unique_ptr<HarvestResource> Create(Simulation::Harvest::World& world);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::Harvest::World& world);
    Simulation::Harvest::World& world;
    explicit HarvestResource(Simulation::Harvest::World&);
    [[nodiscard]] static Simulation::Harvest::Hash GetOperationHash();
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool visible_only) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

    static Simulation::Harvest::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static Simulation::SkipTurn::Request MakeRequest(const Simulation::SkipTurn::Context&);
    ~HarvestResource() override;
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Operations::XP2 {

struct RemoveFeature : Simulation::Harvest::BaseRemoveFeature {
    static std::unique_ptr<RemoveFeature> Create(World& world);
    static bool Register(Simulation::UnitOperations::Registry&, World& world);
    explicit RemoveFeature(World&);
    [[nodiscard]] static Simulation::Harvest::Hash GetOperationHash();
    static Simulation::Harvest::Id GetOperationType(const Simulation::SkipTurn::Context&);
    void Start(GameCore::Unit::Operations::Manager&, const GameCore::Unit::Operations::Node&, Simulation::SkipTurn::StartData&) const override;
    ~RemoveFeature() override;
};

} // namespace GameCore::Unit::Operations::XP2
