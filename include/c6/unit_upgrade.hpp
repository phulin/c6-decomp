#pragma once

#include "c6/espionage.hpp"
#include "c6/training.hpp"
#include "c6/unit_lifetime.hpp"

namespace c6::unit_upgrade {

using initialization::Hash;
using initialization::Id;
using Unit = initialization::StartingUnit;

// Shared by unit upgrades and grants that act directly on the city training roster.
bool AddAbilityCount(initialization::StartingGrants&, Unit&, Id index,
                     const std::function<void(Unit&, Id, bool)>& report = {});

struct Rules {
    Id base_cost = 10, net_percent = 100, gold_per_yield = 2;
    Id minimum = 15, levy_minimum = 0, divisor = 5;

    [[nodiscard]] Id GetUpgradeCost(const initialization::StartingGrants& grants,
        const PlayerUnitProduction&, Id owner, Id from, Id to, Id discount, Id formation,
        const Unit* unit) const;
};

void SetLevel(UnitExperience&, Id level);
void ResetCanPromote(UnitExperience&, bool ready);

struct AdjustPlayerUnitUpgradeResourceCostDiscount {
    Id amount = 0;
    bool Initialize(Id amount_q8 = 0);
    bool Apply(initialization::GrantPlayer&) const;
    bool Remove(initialization::GrantPlayer&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustPlayerUnitUpgradeResourceCostDiscount
public:
    // XP2 declaration 0x2438180
    virtual ~AdjustPlayerUnitUpgradeResourceCostDiscount();  // virtual slot 0
    // XP2 declaration 0x2608740
    AdjustPlayerUnitUpgradeResourceCostDiscount();
    // XP2 declaration 0x23d5ea0
    static const char * GetTypeName();
    // XP2 declaration 0x23d5eb0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct Territory {
    std::function<Id(Id)> suzerain{};
    std::function<bool(Id, Id)> allied{};
    [[nodiscard]] Id GetDiplomaticTerritory(Id owner, const found_city::Plot*) const;
};

enum class Failure { gold, territory, resource };
struct Details {
    Id target = -1, resource = -1, required = 0;
    std::vector<Failure> failures{};
};

enum class Event { command, operation, embarked, levied, processed, unit_signal, upgraded };

// Bind one player's production, formation and stats views to the same starting
// roster as the lifetime manager. Experience objects must survive delayed death.
struct Manager : public components::Component {
    static const Manager* Get(const components::Game&);
    static Manager* Edit(components::Game&);
    Manager(unit_lifetime::Manager& lifetime, UnitTraining& training, CityTraining& live,
            ResourceClimate& climate, combat::HealthEffects& health, skip_turn::Effects& effects,
            std::function<UnitExperience&(Unit&)> experience)
        : lifetime(lifetime), training(training), live(live), climate(climate), health(health),
          effects(effects), experience(std::move(experience)) {}

    unit_lifetime::Manager& lifetime;
    UnitTraining& training;
    CityTraining& live;
    ResourceClimate& climate;
    combat::HealthEffects& health;
    skip_turn::Effects& effects;
    std::function<UnitExperience&(Unit&)> experience;
    Rules rules{};
    Territory territory{};
    components::Game* game = nullptr;
    void Initialize() override { Initialize(live.grants.game.components); }
    void Initialize(components::Game*);
    void Uninitialize() override;
    void Reset();
    Id government_percent = 0;
    bool ignore_strategic = false, ignore_levied = false;
    std::vector<Ability>& abilities = live.grants.abilities;
    std::map<Id, std::vector<Hash>>& unit_tags = live.grants.unit_tags;
    std::function<void(Unit&, Id, bool)>& ability_signal = live.grants.ability_signal;
    std::function<void(Unit&, Id, bool)> ability_report{};
    std::function<void(Event, Unit&)> notify{};
    std::function<void(Unit&)> base_start{};

    [[nodiscard]] Id GetUpgradeUnitType(const Unit*) const;
    [[nodiscard]] Id GetUpgradeCost(const Unit*) const;
    [[nodiscard]] Id ResourceForUpgrade(const Unit*) const;
    [[nodiscard]] Id GetUpgradeResourceCost(const Unit&) const;
    [[nodiscard]] bool CanUpgrade(const Unit*, bool visible_only, Details* = nullptr) const;
    [[nodiscard]] bool CanStart(const Unit*, bool visible_only, Details* = nullptr) const;
    [[nodiscard]] bool CanHaveAbility(const Unit& unit, Id index) const {
        return live.grants.CanHaveAbility(unit, index);
    }
    bool ChangeAbilityCount(Unit&, Id index, Id delta);
    bool AddAbilityCount(Unit&, Id index);
    bool RemoveAbilityCount(Unit&, Id index);
    [[nodiscard]] bool IsEmbarked(const Unit&) const;
    void SetEmbarked(Unit&, bool);
    void SetLevied(Unit&, bool);
    void SetOriginalOwner(Unit&, Id);
    Unit* Start(Unit&);
    Unit* StartXP2(Unit&);

private:
    friend struct Operation;
    [[nodiscard]] bool Valid(Id owner) const;
    [[nodiscard]] const TrainingDefinition* Definition(Id type) const;
    [[nodiscard]] const found_city::Plot* Plot(const Unit&) const;
    [[nodiscard]] static const CityBuildQueue* Queue(const found_city::World&, const found_city::Plot*);
    [[nodiscard]] PlayerResources& Resources() const;
    void Send(Event, Unit&) const;
    struct Replacement {
        Unit* unit;
        bool levied;
    };
    Replacement Replace(Unit&, Id target, bool operation);
    void Record(Unit&);

#if 0 // XP2 scaffold
// GameCore::Unit::Upgrade::Manager
public:
    // XP2 declaration 0x2c49660
    Manager();
    // XP2 declaration 0x2c496c0
    virtual ~Manager();  // virtual slot 0
    // XP2 declaration 0x2c48a60
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2c48ae0
    static GameCore::Unit::Upgrade::Manager * CreateComponent();
    // XP2 declaration 0x2c48b60
    const GameCore::Game::Instance & GetParent() const;
    // XP2 declaration 0x2c48b70
    GameCore::Game::Instance & EditParent();
#endif // XP2 scaffold
};

struct Operation : skip_turn::BaseHandler {
    using Resolver = std::function<Manager&(Id owner)>;
    static std::unique_ptr<Operation> Create(Resolver manager);
    static bool Register(unit_operations::Registry&, Resolver manager);
    Resolver resolve;
    explicit Operation(Resolver);
    explicit Operation(Manager& manager) : Operation([&manager](Id) -> Manager& { return manager; }) {}
    static Id GetOperationType(const skip_turn::Context&);
    [[nodiscard]] static Hash GetOperationHash();
    bool CanStart(const skip_turn::Manager&, const skip_turn::Operation&,
                  std::optional<PlotCoord>, bool) const override;
    void Start(skip_turn::Manager&, const skip_turn::Node&, skip_turn::StartData&) const override;

#if 0 // XP2 scaffold
// GameCore::Unit::Operations::Upgrade
public:
    // XP2 declaration 0x2db9390
    virtual ~Operation();  // virtual slot 0
    // XP2 declaration 0x2db9360
    static GameCore::Unit::Operations::Request MakeRequest();
#endif // XP2 scaffold
};

} // namespace c6::unit_upgrade
