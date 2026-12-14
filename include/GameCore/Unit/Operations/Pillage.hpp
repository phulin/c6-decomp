#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Stats.hpp"

namespace c6::unit_operations { struct PillageParameters; }
namespace c6::unit_operations { struct RepairParameters; }

namespace c6::coastal_raid { struct World; }

namespace c6::unit_pillage {

using builder::Hash;
using builder::Id;
using builder::Plot;
using builder::StartingUnit;
using found_city::Record;
using skip_turn::Manager;

enum class Plunder : Id { none = -1, science, gold, culture, faith, heal };

struct Preview {
    std::vector<std::pair<Plunder, Id>> amounts{};
    bool insufficient_moves = false, drought = false;
};

struct Reward {
    Hash type = 0;
    Id amount = 0;
};

struct Extra {
    Plunder kind;
    Id improvement, district, amount;
};

struct Partners {
    std::vector<Id> players{};
    Id percent = 0;
};

struct Modifiers {
    bool advanced = false;
    Id heal = 0; // Converted dynamic property 0x2c0247e5
    [[nodiscard]] bool GetAdvancedPillaging() const;
};

struct Player {
    stats::Stats* stats = nullptr;
    Id improvement_percent = 0, district_percent = 0;
    Id local_loyalty = 0, foreign_loyalty = 0;
    std::vector<Extra> additional{};
    std::map<Hash, Modifiers> units{};
    const initialization::Player* live = nullptr;

    [[nodiscard]] std::vector<Id> GetAdditionalPillagingAmountImprovement(Id, Plunder) const;
    [[nodiscard]] std::vector<Id> GetAdditionalPillagingAmountDistrict(Id, Plunder) const;
};

struct Route {
    std::int8_t type = -1;
    movement::Route movement{};
    [[nodiscard]] bool IsRoute() const;
    [[nodiscard]] Id GetRouteType() const;
    [[nodiscard]] bool IsRoutePillaged() const;
};

struct World {
    builder::World& build;
    combat::HealthEffects& health;
    std::map<Id, Player> players{};
    std::vector<Route> routes = std::vector<Route>(build.yields.plots.size());
    std::map<Id, Reward> improvements{}, districts{};
    // Indices of ValidBuildUnit rows marked ValidRepairOnly, per improvement.
    std::map<Id, std::set<Id>> repair_only{};
    std::function<Id(const Record&, const DistrictWork&)> first_pillagable_building{};
    std::function<Id(const Record&, Id)> production_cost{};
    Id movement_cost = 3, advanced_cost = 1, escalation = 1000;
    bool clans_active = false, messages_disabled = false;
    std::set<Id> clan_exclusions{};
    std::map<std::pair<Id, Id>, Id> bribe_turns{}; // Tribe, player
    std::function<bool(Id, Id)> at_war{};
    std::function<Partners(Id, Id)> joint_war{};
    std::function<void(const Plot&, Id, bool)> improvement_changed{};
    std::function<void(const Plot&, Id)> notify_owner{};
    std::function<void(const Plot&)> update_appeal{};
    std::function<void(const Plot&, Hash)> connectivity{};
    std::function<void(StartingUnit&, Id, Id, Id, Id)> on_pillage{};

    void OnImprovementPillaged(Id player, const Plot*, Id type);
    void OnImprovementRepaired(Id player, const Plot*, Id type);
    void SetImprovementPillaged(const Plot*, bool, Id actor);
    void SetRoutePillaged(const Plot&, bool);
    void SetRoutePillaged(PlotCoord, bool);

    [[nodiscard]] Plunder GetPlunderType(const Plot&) const;
    [[nodiscard]] Id CalculateImprovementPlunder(const StartingUnit*, Id type) const;
    [[nodiscard]] Id CalculateDistrictPlunder(const StartingUnit*, Id type) const;
    Id CalculateAdditionalDistrictPlunder(const StartingUnit* unit, Id district, Id amount) const;
    [[nodiscard]] Id CalculateAdditionalPlunder(const StartingUnit*, Id improvement, Id amount) const;
    [[nodiscard]] Id GetPlunderAmount(const StartingUnit&, const Plot&, bool scaled) const;
    [[nodiscard]] Id GetAdditionalPlunderAmounts(const StartingUnit*, const Plot&, bool scaled,
                                                 Plunder kind) const;
    void ExecutePostPillageEffects(StartingUnit*, PlotCoord);
    void AwardPlunder(StartingUnit&, const Plot&);

private:
    friend struct Pillage;
    friend class GameCore::Unit::Operations::XP2::Pillage;
    friend struct coastal_raid::World;
    friend struct Repair;
    friend class GameCore::Unit::Operations::XP2::Repair;
    friend class GameCore::Unit::Operations::BuildRoute;
    friend struct PillageRoute;
    friend struct RepairRoute;
    [[nodiscard]] StartingUnit& Actor(const Manager&) const;
    [[nodiscard]] Record* Owner(const Plot&) const;
    [[nodiscard]] const Plot* Resolve(std::optional<PlotCoord>) const;
    [[nodiscard]] const Modifiers& Effects(const StartingUnit&) const;
    [[nodiscard]] Id Scale(const StartingUnit*, Id amount) const;
    [[nodiscard]] bool IsActiveCamp(Id improvement) const;
    [[nodiscard]] bool Hostile(const Manager&, const Plot&) const;
    [[nodiscard]] bool Target(const Manager&, const Plot*, bool xp2) const;
    [[nodiscard]] bool PillageCheck(const Manager&, const Plot*, bool xp2, bool visible_only,
                                    Preview*) const;
    [[nodiscard]] bool Repairable(const Manager&, const Plot*, bool xp2) const;
    [[nodiscard]] Id Cost(const StartingUnit&) const;
    void Spend(const StartingUnit&);
    void Finish(const StartingUnit&);
};

[[nodiscard]] bool CanPillage(const movement::Unit&);
[[nodiscard]] Plunder NameToPlunderType(Hash);

namespace base {
using Pillage = c6::unit_pillage::Pillage;
using Repair = c6::unit_pillage::Repair;
}  // namespace base

struct Pillage : skip_turn::BaseHandler {
    static unit_operations::PillageParameters* EditParameters(skip_turn::Parameters*);
    static const unit_operations::PillageParameters* GetParameters(const skip_turn::Parameters*);
    static std::unique_ptr<Pillage> Create(World& world);
    static bool Register(unit_operations::Registry&, World& world);
    World& world;
    explicit Pillage(World&);
    std::shared_ptr<skip_turn::Parameters> MakeParameters() const override;
    [[nodiscard]] static Hash GetOperationHash();
    [[nodiscard]] bool BaseCanStart(const Manager&, std::optional<PlotCoord>, bool visible_only,
                                    Preview* = nullptr) const;
    bool CanStart(const Manager&, const skip_turn::Operation&, std::optional<PlotCoord>,
                  bool visible_only) const override;
    void Start(Manager&, const skip_turn::Node&, skip_turn::StartData&) const override;
    using ClassParameters = unit_operations::PillageParameters;
    static Id GetOperationType(const skip_turn::Context&);
    static Id GetRequestImprovementType(std::shared_ptr<skip_turn::Parameters>);
    static void SetAsRequestImprovementType(std::shared_ptr<skip_turn::Parameters>, Id);
    static skip_turn::Request MakeRequest(const skip_turn::Context&);
    ~Pillage() override;
};

struct Repair : skip_turn::BaseHandler {
    static unit_operations::RepairParameters* EditParameters(skip_turn::Parameters*);
    static const unit_operations::RepairParameters* GetParameters(const skip_turn::Parameters*);
    static std::unique_ptr<Repair> Create(World& world);
    static bool Register(unit_operations::Registry&, World& world);
    World& world;
    explicit Repair(World&);
    std::shared_ptr<skip_turn::Parameters> MakeParameters() const override;
    using ClassParameters = unit_operations::RepairParameters;
    static Hash GetOperationHash();
    static Id GetOperationType(const skip_turn::Context&);
    static bool MakeRequest(const unit_operations::Registry&, Id, skip_turn::Request&);
    [[nodiscard]] bool BaseCanStart(const Manager&, std::optional<PlotCoord>) const;
    bool CanStart(const Manager&, const skip_turn::Operation&, std::optional<PlotCoord>,
                  bool visible_only) const override;
    void Start(Manager&, const skip_turn::Node&, skip_turn::StartData&) const override;
    ~Repair() override;
};

struct PillageRoute : skip_turn::BaseHandler {
    static std::unique_ptr<PillageRoute> Create(World& world);
    static bool Register(unit_operations::Registry&, World& world);
    World& world;
    explicit PillageRoute(World&);
    [[nodiscard]] static Hash GetOperationHash();
    bool CanStart(const Manager&, const skip_turn::Operation&, std::optional<PlotCoord>,
                  bool visible_only) const override;
    void Start(Manager&, const skip_turn::Node&, skip_turn::StartData&) const override;

public:
    static Id GetOperationType(const skip_turn::Context&);
    ~PillageRoute() override;
};

struct RepairRoute : skip_turn::BaseHandler {
    static std::unique_ptr<RepairRoute> Create(World& world);
    static bool Register(unit_operations::Registry&, World& world);
    World& world;
    explicit RepairRoute(World&);
    [[nodiscard]] static Hash GetOperationHash();
    bool CanStart(const Manager&, const skip_turn::Operation&, std::optional<PlotCoord>,
                  bool visible_only) const override;
    void Start(Manager&, const skip_turn::Node&, skip_turn::StartData&) const override;

public:
    static Id GetOperationType(const skip_turn::Context&);
    ~RepairRoute() override;
};

} // namespace c6::unit_pillage
