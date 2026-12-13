#pragma once

#include "c6/builder.hpp"
#include "c6/resource_reveal.hpp"

namespace c6::builder { struct Routes; }
namespace c6::culture_operations { struct NationalParks; }
namespace c6::unit_lifetime { struct Manager; }

namespace c6::harvest {

using builder::Hash;
using builder::Id;
using builder::Plot;
using builder::StartingUnit;
using found_city::Record;

struct ResourceYield {
    Hash yield;
    Id amount, tech = -1;
};

struct Feature {
    Id tech = -1;
    std::vector<plot_yield::Change> yields{};
};

struct ChopBehavior {
    Id feature;
    bool banned;
    Id yield = -1, amount = 0;
};

struct Player {
    Id prevent_harvest = 0;
    std::vector<ChopBehavior> behavior{};
    const initialization::Player* live = nullptr;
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
    std::vector<plot_yield::Change> yields{};
};

void GetConstructionsAtLocation(const CityBuildQueue&, Id plot, std::vector<Id>& out);
[[nodiscard]] bool IsCityCenter(const Record*, const DistrictWork&, const Map&);

struct World {
    builder::World& build;
    visibility::Manager& visibility;
    std::map<Id, Player> players{};
    std::map<Id, std::vector<ResourceYield>> resources{};
    std::map<Id, Feature> features{};
    Id escalation = 1000, improved_degradation = 50, pillaged_degradation = 30;
    // Counts are by deposit, independent of the quantity on the tile.
    std::vector<Id> resource_count{}, land_resource_count{};
    std::map<Id, std::vector<Id>> area_resources{};
    std::map<Id, FeaturePlot> feature_plots{};
    std::map<std::uint16_t, std::vector<std::uint16_t>> layouts{};
    Id natural_wonders = 0;
    std::map<Id, Id> area_wonders{};
    std::set<Id> impassable_terrain{}, impassable_features{};
    std::function<void(const Plot&)> became_impassable{}, update_appeal{};
    std::function<void(Hash, PlotCoord, Id)> terrain_report{};
    std::function<void(const Plot&, Id)> feature_changed{}, feature_removed{}, resource_removed{};
    resource_reveal::Builder reveal{build.game.grants.game, visibility, build.yields};
    std::function<const PopulationEffects*(Record&)> population_effects{};
    std::function<const BuildingCompletion*(Record&)> completion{};

    culture_operations::NationalParks* parks = nullptr;
    builder::Routes* routes = nullptr;
    unit_lifetime::Manager* lifetime = nullptr;
    std::function<void(PlotCoord)> remove_portals{};
    // Destruction marks delayed death. The city record survives this call.
    std::function<void(Record&, bool)> destroy_city_and_move_capital{};
    std::function<void(Record&, DistrictWork&)> remove_district{};
    std::function<void(Record&, Id)> dequeue_district{}, remove_building{};
    std::function<Id(const CityBuildings&, Id)> wonder_at{};

    [[nodiscard]] Id GetDistrictZonedAtLocation(const CityBuildQueue&, Id plot) const;
    [[nodiscard]] Record* Find(Id player, Hash city) const;
    [[nodiscard]] Record* FindClosest(Id player, const Plot&, bool prefer_owner, Id owner) const;
    [[nodiscard]] bool IsPreventHarvestResource(Id player) const;
    [[nodiscard]] Id CalculateHarvestYield(Id amount, Id player, const Plot&) const;
    [[nodiscard]] bool CanPlayerHarvestResource(const Plot*, Id player, bool visible_only,
                                              bool allow_improved, Preview* = nullptr) const;
    [[nodiscard]] bool CanUnitHarvestResource(const Plot*, const StartingUnit*, bool visible_only,
                                            Preview* = nullptr) const;
    [[nodiscard]] bool CanPlayerRemoveFeature(const Plot*, Id player, bool visible_only,
                                            Preview* = nullptr) const;
    [[nodiscard]] bool CanUnitRemoveFeature(const Plot*, const StartingUnit*, bool visible_only,
                                          Preview* = nullptr) const;
    bool SetResourceCount(const Plot&, Id count);
    bool ChangeResourceCount(const Plot&, Id delta);
    bool SetResourceType(const Plot&, Id resource, Id count);
    void OnTerrainOrFeatureChanged(const Plot&);
    void RemoveFeature(const Plot&, Hash depth);
    bool ClearFeature(const Plot&);

private:
    friend struct HarvestResource;
    friend struct RemoveFeature;
    [[nodiscard]] const Player& State(Id player) const;
    [[nodiscard]] Id Escalate(Id amount, Id player) const;
    [[nodiscard]] Id ApplyBonus(Id amount, const Record* city) const;
    [[nodiscard]] bool Permitted(Id player, const Plot&) const;
    [[nodiscard]] StartingUnit& Actor(const skip_turn::Manager&) const;
    [[nodiscard]] const Plot& Location(const StartingUnit&) const;
    void Award(Id player, Record* city, Id yield, Id amount) const;
    void BonusFaith(Id player, Id amount) const;
    void Consume(skip_turn::Manager&, StartingUnit&, bool retain_combat) const;
};

[[nodiscard]] Id NameToFormationClassType(Hash);
[[nodiscard]] Id GetFormationClass(const initialization::StartingGrants&, const StartingUnit&);

struct HarvestResource : skip_turn::BaseHandler {
    static std::unique_ptr<HarvestResource> Create(World& world);
    static bool Register(unit_operations::Registry&, World& world);
    World& world;
    explicit HarvestResource(World&);
    [[nodiscard]] static Hash GetOperationHash();
    bool CanStart(const skip_turn::Manager&, const skip_turn::Operation&,
                  std::optional<PlotCoord>, bool visible_only) const override;
    void Start(skip_turn::Manager&, const skip_turn::Node&, skip_turn::StartData&) const override;

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::HarvestResource
public:
    // XP2 declaration 0x2d9fb80
    virtual ~HarvestResource();  // virtual slot 0
    // XP2 declaration 0x2d9f0a0
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2d9fb40
    static GameCore::Unit::Operations::Request MakeRequest();
#endif // XP2 scaffold
};

struct RemoveFeature : skip_turn::BaseHandler {
    static std::unique_ptr<RemoveFeature> Create(World& world);
    static bool Register(unit_operations::Registry&, World& world);
    World& world;
    explicit RemoveFeature(World&);
    [[nodiscard]] static Hash GetOperationHash();
    bool CanStart(const skip_turn::Manager&, const skip_turn::Operation&,
                  std::optional<PlotCoord>, bool visible_only) const override;
    Id ObtainYield(Id player, Id feature, const StartingUnit&) const;
    void Start(skip_turn::Manager&, const skip_turn::Node&, skip_turn::StartData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::RemoveFeature
public:
    // XP2 declaration 0x2da9730
    virtual ~RemoveFeature();  // virtual slot 0
    // XP2 declaration 0x2da8ad0
    static void Register();
    // XP2 declaration 0x2da8b00
    static GameCore::Unit::Operations::RemoveFeature * Create();
    // XP2 declaration 0x2da9720  stock game-access
    static GameCore::Unit::Operations::Types::TypeHash GetOperationHash();
    // XP2 declaration 0x2da8b40
    static GameCore::UnitOperationTypes GetOperationType();
    // XP2 declaration 0x2da8b70
    RemoveFeature();
    // XP2 declaration 0x2da8c30
    virtual void Start(GameCore::Unit::Instance * pkUnit, const GameCore::Unit::Operations::Node & kNode, GameCore::Unit::Operations::StartData & kCallerData);  // virtual slot 9
    // XP2 declaration 0x2da9030
    static GameCore::Unit::Operations::Request MakeRequest();
#endif // XP2 scaffold

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Unit::Operations::XP2::RemoveFeature
public:
    // XP2 declaration 0x2dc78c0
    virtual ~RemoveFeature();  // virtual slot 0
    // XP2 declaration 0x2dc7350
    static GameCore::UnitOperationTypes GetOperationType();
#endif // XP2 scaffold
};

} // namespace c6::harvest

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::Map::Resource::Manager
namespace GameCore::Map::Resource {
class Manager {
public:
    // XP2 declaration 0x2bcb9e0
    static bool IsResourceVisible(GameCore::PlayerTypes ePlayer, GameCore::ResourceTypes eResource);
    // XP2 declaration 0x2bcba00
    static bool IsResourceVisible(const GameCore::Player::Instance & kPlayer, GameCore::ResourceTypes eResource);
    // XP2 declaration 0x2bcbed0
    static bool MoveHiddenResource(GameCore::Map::Plot::Instance * pkPlot);
    // XP2 declaration 0x2bcc040
    static int ScorePlotForResourceMove(GameCore::Map::Plot::Instance * pkOriginPlot, const GameCore::Map::Plot::Instance * pkTargetPlot, uint uiIndex);
    // XP2 declaration 0x2bcc1d0
    static bool CanAccessResourceForUnitProduction(const GameCore::City::Instance & kProductionCity, GameCore::DomainTypes eProductionDomain, GameCore::ResourceTypes eResource, GameCore::City::Operations::ResultsType * pkResults);
    // XP2 declaration 0x2bcc6d0
    static bool CanAccessResourceForUnitUpgrade(const GameCore::PlayerTypes eUnitOwner, GameCore::DomainTypes eUpgradeDomain, GameCore::ResourceTypes eResource);
    // XP2 declaration 0x2bcc860
    static bool HasResourceInTerritory(const GameCore::Player::Instance & kPlayer, GameCore::ResourceTypes eResource);
};
}
#endif // XP2 scaffold
