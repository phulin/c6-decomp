#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Player/Stats.hpp"

namespace Simulation::UnitOperations { struct PillageParameters; }
namespace Simulation::UnitOperations { struct RepairParameters; }
namespace Simulation::CoastalRaid { struct World; }

namespace Simulation::UnitPillage {

using Builder::Hash;
using Builder::Id;
using Builder::Plot;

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
    GameCore::Player::Stats* stats = nullptr;
    Id improvement_percent = 0, district_percent = 0;
    Id local_loyalty = 0, foreign_loyalty = 0;
    std::vector<Extra> additional{};
    std::map<Hash, Modifiers> units{};
    const GameCore::Player::Instance* live = nullptr;

    [[nodiscard]] std::vector<Id> GetAdditionalPillagingAmountImprovement(Id, Plunder) const;
    [[nodiscard]] std::vector<Id> GetAdditionalPillagingAmountDistrict(Id, Plunder) const;
};

struct Route {
    std::int8_t type = -1;
    Simulation::Movement::Route movement{};
    [[nodiscard]] bool IsRoute() const;
    [[nodiscard]] Id GetRouteType() const;
    [[nodiscard]] bool IsRoutePillaged() const;
};

struct World {
    GameCore::Map::Improvement::Builder& build;
    Combat::HealthEffects& health;
    std::map<Id, Player> players{};
    std::vector<Route> routes = std::vector<Route>(build.yields.plots.size());
    std::map<Id, Reward> improvements{}, districts{};
    // Indices of ValidBuildUnit rows marked ValidRepairOnly, per improvement.
    std::map<Id, std::set<Id>> repair_only{};
    std::function<Id(const GameCore::City::Instance&, const DistrictWork&)> first_pillagable_building{};
    std::function<Id(const GameCore::City::Instance&, Id)> production_cost{};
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
    std::function<void(GameCore::Unit::Instance&, Id, Id, Id, Id)> on_pillage{};

    void OnImprovementPillaged(Id player, const Plot*, Id type);
    void OnImprovementRepaired(Id player, const Plot*, Id type);
    void SetImprovementPillaged(const Plot*, bool, Id actor);
    void SetRoutePillaged(const Plot&, bool);
    void SetRoutePillaged(PlotCoord, bool);

    [[nodiscard]] Plunder GetPlunderType(const Plot&) const;
    [[nodiscard]] Id CalculateImprovementPlunder(const GameCore::Unit::Instance*, Id type) const;
    [[nodiscard]] Id CalculateDistrictPlunder(const GameCore::Unit::Instance*, Id type) const;
    Id CalculateAdditionalDistrictPlunder(const GameCore::Unit::Instance* unit, Id district, Id amount) const;
    [[nodiscard]] Id CalculateAdditionalPlunder(const GameCore::Unit::Instance*, Id improvement, Id amount) const;
    [[nodiscard]] Id GetPlunderAmount(const GameCore::Unit::Instance&, const Plot&, bool scaled) const;
    [[nodiscard]] Id GetAdditionalPlunderAmounts(const GameCore::Unit::Instance*, const Plot&, bool scaled,
                                                 Plunder kind) const;
    void ExecutePostPillageEffects(GameCore::Unit::Instance*, PlotCoord);
    void AwardPlunder(GameCore::Unit::Instance&, const Plot&);

private:
    friend struct GameCore::Unit::Operations::Pillage;
    friend class GameCore::Unit::Operations::XP2::Pillage;
    friend struct CoastalRaid::World;
    friend struct GameCore::Unit::Operations::Repair;
    friend class GameCore::Unit::Operations::XP2::Repair;
    friend class GameCore::Unit::Operations::BuildRoute;
    friend struct GameCore::Unit::Operations::PillageRoute;
    friend struct GameCore::Unit::Operations::RepairRoute;
    [[nodiscard]] GameCore::Unit::Instance& Actor(const GameCore::Unit::Operations::Manager&) const;
    [[nodiscard]] GameCore::City::Instance* Owner(const Plot&) const;
    [[nodiscard]] const Plot* Resolve(std::optional<PlotCoord>) const;
    [[nodiscard]] const Modifiers& Effects(const GameCore::Unit::Instance&) const;
    [[nodiscard]] Id Scale(const GameCore::Unit::Instance*, Id amount) const;
    [[nodiscard]] bool IsActiveCamp(Id improvement) const;
    [[nodiscard]] bool Hostile(const GameCore::Unit::Operations::Manager&, const Plot&) const;
    [[nodiscard]] bool Target(const GameCore::Unit::Operations::Manager&, const Plot*, bool xp2) const;
    [[nodiscard]] bool PillageCheck(const GameCore::Unit::Operations::Manager&, const Plot*, bool xp2, bool visible_only,
                                    Preview*) const;
    [[nodiscard]] bool Repairable(const GameCore::Unit::Operations::Manager&, const Plot*, bool xp2) const;
    [[nodiscard]] Id Cost(const GameCore::Unit::Instance&) const;
    void Spend(const GameCore::Unit::Instance&);
    void Finish(const GameCore::Unit::Instance&);
};

[[nodiscard]] bool CanPillage(const Simulation::Movement::Unit&);
[[nodiscard]] Plunder NameToPlunderType(Hash);

namespace Base {
using Pillage = GameCore::Unit::Operations::Pillage;
using Repair = GameCore::Unit::Operations::Repair;
}  // namespace Base

}

namespace GameCore::Unit::Operations {

struct Pillage : BaseHandler {
    static Simulation::UnitOperations::PillageParameters* EditParameters(Simulation::SkipTurn::Parameters*);
    static const Simulation::UnitOperations::PillageParameters* GetParameters(const Simulation::SkipTurn::Parameters*);
    static std::unique_ptr<Pillage> Create(Simulation::UnitPillage::World& world);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::UnitPillage::World& world);
    Simulation::UnitPillage::World& world;
    explicit Pillage(Simulation::UnitPillage::World&);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    [[nodiscard]] static Simulation::UnitPillage::Hash GetOperationHash();
    [[nodiscard]] bool BaseCanStart(const Manager&, std::optional<Simulation::PlotCoord>, bool visible_only,
                                    Simulation::UnitPillage::Preview* = nullptr) const;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>,
                  bool visible_only) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    using ClassParameters = Simulation::UnitOperations::PillageParameters;
    static Simulation::UnitPillage::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static Simulation::UnitPillage::Id GetRequestImprovementType(std::shared_ptr<Simulation::SkipTurn::Parameters>);
    static void SetAsRequestImprovementType(std::shared_ptr<Simulation::SkipTurn::Parameters>, Simulation::UnitPillage::Id);
    static Simulation::SkipTurn::Request MakeRequest(const Simulation::SkipTurn::Context&);
    ~Pillage() override;
};

struct Repair : BaseHandler {
    static Simulation::UnitOperations::RepairParameters* EditParameters(Simulation::SkipTurn::Parameters*);
    static const Simulation::UnitOperations::RepairParameters* GetParameters(const Simulation::SkipTurn::Parameters*);
    static std::unique_ptr<Repair> Create(Simulation::UnitPillage::World& world);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::UnitPillage::World& world);
    Simulation::UnitPillage::World& world;
    explicit Repair(Simulation::UnitPillage::World&);
    std::shared_ptr<Simulation::SkipTurn::Parameters> MakeParameters() const override;
    using ClassParameters = Simulation::UnitOperations::RepairParameters;
    static Simulation::UnitPillage::Hash GetOperationHash();
    static Simulation::UnitPillage::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static bool MakeRequest(const Simulation::UnitOperations::Registry&, Simulation::UnitPillage::Id, Simulation::SkipTurn::Request&);
    [[nodiscard]] bool BaseCanStart(const Manager&, std::optional<Simulation::PlotCoord>) const;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>,
                  bool visible_only) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;
    ~Repair() override;
};

struct PillageRoute : BaseHandler {
    static std::unique_ptr<PillageRoute> Create(Simulation::UnitPillage::World& world);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::UnitPillage::World& world);
    Simulation::UnitPillage::World& world;
    explicit PillageRoute(Simulation::UnitPillage::World&);
    [[nodiscard]] static Simulation::UnitPillage::Hash GetOperationHash();
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>,
                  bool visible_only) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

public:
    static Simulation::UnitPillage::Id GetOperationType(const Simulation::SkipTurn::Context&);
    ~PillageRoute() override;
};

struct RepairRoute : BaseHandler {
    static std::unique_ptr<RepairRoute> Create(Simulation::UnitPillage::World& world);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::UnitPillage::World& world);
    Simulation::UnitPillage::World& world;
    explicit RepairRoute(Simulation::UnitPillage::World&);
    [[nodiscard]] static Simulation::UnitPillage::Hash GetOperationHash();
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>,
                  bool visible_only) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

public:
    static Simulation::UnitPillage::Id GetOperationType(const Simulation::SkipTurn::Context&);
    ~RepairRoute() override;
};

} // namespace GameCore::Unit::Operations
