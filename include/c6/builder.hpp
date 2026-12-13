#pragma once

#include "c6/found_city.hpp"
#include "c6/plot_yield.hpp"
#include "c6/stockpile.hpp"

namespace c6::world { struct Fallout; }

namespace c6::builder {

using initialization::Hash;
using initialization::Id;
using initialization::StartingUnit;
using Plot = Map::Plot;

struct BuildUnit {
    Id unit;
    bool consumes_charge = true;
};

struct Prerequisite {
    Id type;
    Id tech = -1, civic = -1;
};

struct Resource {
    Id type;
    bool must_remove_feature = false;
};

enum class Domain { land, sea, any };
enum class Mode { ordinary, industry, corporation };

// Resolved rows in definition order. Indices are shared with plot_yield and StartingGrants.
struct Improvement {
    Id tech = -1, civic = -1, trait = -1, fortification = 0;
    Domain domain = Domain::land;
    Mode mode = Mode::ordinary;
    bool buildable = true, adjacent_plot = false, same_adjacent = true;
    bool outside = false, only_open_borders = false, frontier = false, in_line = false;
    bool river = false, coast = false, no_specialty = false, adjacent_land = false;
    bool one_per_city = false, enforce_terrain = false;
    std::optional<Id> minimum_appeal{};
    std::vector<BuildUnit> units{};
    std::vector<Resource> resources{};
    std::vector<Prerequisite> terrains{}, features{};
    std::vector<Id> adjacent_terrains{}, invalid_adjacent_features{};
    Id terrain_amount = 0;
    std::vector<Id> adjacent_resource_rows{}; // Row indices, not ResourceType references.
    bool sea_resource = false, bonus_or_luxury = false, luxury = false;
    // Resolved values of properties 0x7d27db83, 0x8634aa0f and 0x1f3a39fa.
    Id damage = 0, adjacent_damage = 0, track_visibility = 0;
    bool camp = false, remove_on_entry = false;
    Id dispersal_gold = 0;
    Hash on_remove = 0;
    bool removable = false, allow_impassable_movement = false;
    [[nodiscard]] bool IsRemovable() const;
    [[nodiscard]] bool IsBuildOnAdjacentPlot() const;
    [[nodiscard]] bool IsAllowImpassableMovement() const;
    [[nodiscard]] bool IsBarbarianCamp() const;
    [[nodiscard]] bool IsRemoveOnEntry() const;
    [[nodiscard]] Id GetDispersalGold() const;
    [[nodiscard]] Hash GetImprovementOnRemoveHash() const;
};

struct Parameters {
    Id type, owner, direction;
    bool flag;
    Parameters(Id type, Id owner, Id direction, bool flag);
};

struct Tile {
    Id area = -1;
    std::uint16_t resource_count = 0;
    std::optional<Hash> directions{};
    bool fallout = false, national_park = false, flooded = false;
    bool mountain = false, canyon = false, coastal_land = false;
    std::optional<Id> visibility_count{}; // Improvement property 0xd4c291d2
    void SetDirection(Id direction, bool replace);
};

struct Area {
    std::vector<Id> counts{};
    void ChangeImprovementCount(Id type, Id delta);
};

struct Player {
    std::vector<Id> improved{};
    std::set<Id> allowed{}, open_borders_from{}, trainable{};
    std::map<Hash, std::set<Id>> city_allowed{};
    std::map<Hash, std::set<std::pair<Id, Id>>> city_terrains{}; // Improvement, terrain
    std::map<Id, bool> culture_bombs{};
    bool economic_mode = false;
    PlayerResources* stock = nullptr;
    ResourceEffects effects{};

    void AddImprovement(Id index);
    void RemoveImprovement(Id index);
};

struct Boost {
    Id kind, improvement, count;
    Id resource = -1;
    bool requires_resource = false;
    Id technology = -1, civic = -1;
};

struct Preview {
    std::vector<Id> candidates{};
    Id best = -1;
    std::vector<plot_yield::Change> yields{};
    std::optional<Id> extraction{};
};

struct World {
    found_city::World& game;
    plot_yield::Rules& yields;
    std::vector<Improvement> definitions{};
    std::vector<Tile> tiles;
    std::map<Id, Area> areas{};
    std::map<Id, Player> players{};
    std::set<Id> specialty_districts{}, harvestable{};
    std::map<Id, std::vector<Id>> drought_improvements{};
    std::vector<std::optional<ResourceConsumption>> consumption{};
    std::vector<Boost> boosts{};
    // The host resolves external manager queries and signal subscribers in the same world.
    // A bound manager takes precedence over the supplied tile snapshot.
    const world::Fallout* fallout = nullptr;
    [[nodiscard]] bool HasFallout(Id plot) const;
    std::function<bool(Id, Id)> can_work_fallout{};
    std::function<bool(Id, Id, const Plot&, Mode)> economic_allowed{};
    std::function<Id(const Plot&, const StartingUnit&, bool)> city_build_ai{};
    std::function<bool(const StartingUnit&)> used_great_person_charges{};
    std::function<void(Id, Id, Id)> visibility{}; // Player, index, delta
    std::function<void(const Plot&, Id, Id, bool)> destroyed{};
    std::function<void(const Plot&, const Parameters&)> constructed{};
    std::function<void()> calculate_monopolies{};
    std::function<void(Id, const Boost&)> trigger_boost{};
    std::function<void(PlotCoord, bool)> culture_bomb{};

    World(found_city::World&, plot_yield::Rules&);
    [[nodiscard]] Id GetBarbarianCampImprovement() const;
    [[nodiscard]] Id GetImprovementReference(Id key) const;
    [[nodiscard]] bool IsDroughtRelatedImprovement(Id event, Id type) const;
    [[nodiscard]] bool CanEverHave(Id type, Id player) const;
    [[nodiscard]] bool CanBuildImprovement(Id type, Id player, Id unit, bool check_unit) const;
    [[nodiscard]] Id GetCountImprovementsAdjacent(const Plot&, Id type) const;
    [[nodiscard]] bool IsAdjacentNotOwnedByPlayer(const Plot&, Id player) const;
    [[nodiscard]] bool ValidAdjacentTerrain(const Plot&, Id type) const;
    [[nodiscard]] bool InvalidAdjacentFeature(const Plot&, Id type) const;
    [[nodiscard]] bool ValidAdjacentResource(const Plot&, Id type, Id player) const;
    [[nodiscard]] bool ValidFeature(Id player, Id type, Id feature) const;
    [[nodiscard]] bool CanHaveImprovement(const Plot&, Id type, Id player, bool potential) const;

    [[nodiscard]] Id GetResourceExtractableAt(Id player, const Plot*) const;
    [[nodiscard]] Id GetResourceExtractableAt(Id player, const Plot*, Id improvement) const;
    [[nodiscard]] Id GetResourceExtractableAt(Id player, const Plot*, Id improvement, Id district) const;
    [[nodiscard]] ResourcePlot StockpilePlot(Id player, const Plot&) const;
    void HandleResourceChangeOnTile(Id player, const Plot*, Id before, Id after);
    void OnImprovementConstructed(Id player, const Plot*, const Parameters&);
    void OnImprovementDestroyed(Id player, const Plot*, Id old_owner, Id old_type, bool pillaged);
    [[nodiscard]] Id GetNumImprovementsOfType(Id player, Id type) const;
    void OnImprovementConstructed(const Plot&, Id type, const Boost&);

    void SetImprovementOwner(const Plot&, Id owner);
    void SetImprovementType(const Plot*, const Parameters&);
    void SetImprovementType(const Plot*, Id type, Id owner, Id direction, bool flag);
    void SetImprovementType(Id x, Id y, Id type, Id owner, Id direction, bool flag);

private:
    friend struct BuildImprovement;
    friend struct BuildImprovementAdjacent;
    [[nodiscard]] bool Prerequisites(Id player, Id tech, Id civic) const;
    [[nodiscard]] bool MatchesUnit(const BuildUnit&, Id unit) const;
    [[nodiscard]] bool Compatible(Id type, Id resource) const;
    [[nodiscard]] found_city::Record* CityAt(const Plot&) const;
    [[nodiscard]] const Player& State(Id player) const;
};

[[nodiscard]] Id GetBuildCharges(const StartingUnit&);
void SetBuildCharges(StartingUnit&, Id value);
void ChangeBuildCharges(StartingUnit&, Id delta, skip_turn::Effects&);

struct BuildImprovement : skip_turn::BaseHandler {
    static std::unique_ptr<BuildImprovement> Create(World& world);
    static bool Register(unit_operations::Registry&, World& world);
    World& world;
    explicit BuildImprovement(World&);
    std::shared_ptr<skip_turn::Parameters> MakeParameters() const override;
    [[nodiscard]] static Hash GetOperationHash();
    [[nodiscard]] static Id GetRequestImprovementType(const skip_turn::Request&);
    void SetAsRequestImprovementType(skip_turn::Request*, Id type) const;
    static bool MakeRequest(const skip_turn::Context&, Id type, skip_turn::Request&);
    [[nodiscard]] Id GetBestValidImprovement(const Plot&, const StartingUnit&, Id player) const;
    bool CanStart(const skip_turn::Manager&, const skip_turn::Operation&,
                  std::optional<PlotCoord>, bool visible_only) const override;
    bool CanStart(const skip_turn::Manager&, const skip_turn::Operation&,
                  std::optional<PlotCoord>, bool visible_only, Preview*) const;
    void Start(skip_turn::Manager&, const skip_turn::Node&, skip_turn::StartData&) const override;
};

} // namespace c6::builder
