#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Player/Espionage.hpp"
#include "GameCore/City/Training.hpp"
#include "GameCore/Unit/Manager.hpp"

namespace Simulation::UnitUpgrade {

using Initialization::Hash;
using Initialization::Id;
using Unit = GameCore::Unit::Instance;

// Shared by unit upgrades and grants that act directly on the city training roster.
bool AddAbilityCount(Initialization::StartingGrants&, Unit&, Id index,
                     const std::function<void(Unit&, Id, bool)>& report = {});

struct Rules {
    Id base_cost = 10, net_percent = 100, gold_per_yield = 2;
    Id minimum = 15, levy_minimum = 0, divisor = 5;

    [[nodiscard]] Id GetUpgradeCost(const Initialization::StartingGrants& grants,
        const PlayerUnitProduction&, Id owner, Id from, Id to, Id discount, Id formation,
        const Unit* unit) const;
};

void SetLevel(GameCore::Unit::Experience&, Id level);
void ResetCanPromote(GameCore::Unit::Experience&, bool ready);

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2438180
struct AdjustPlayerUnitUpgradeResourceCostDiscount {
    Simulation::UnitUpgrade::Id amount = 0;
    bool Initialize(Simulation::UnitUpgrade::Id amount_q8 = 0);
    bool Apply(Simulation::Initialization::GrantPlayer&) const;
    bool Remove(Simulation::Initialization::GrantPlayer&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2608740
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::UnitUpgrade {

struct Territory {
    std::function<Id(Id)> suzerain{};
    std::function<bool(Id, Id)> allied{};
    [[nodiscard]] Id GetDiplomaticTerritory(Id owner, const GameCore::Map::Plot::CityAttributes*) const;
};

enum class Failure { gold, territory, resource };
struct Details {
    Id target = -1, resource = -1, required = 0;
    std::vector<Failure> failures{};
};

enum class Event { command, operation, embarked, levied, processed, unit_signal, upgraded };

}

namespace GameCore::Unit::Upgrade {

// Bind one player's production, formation and stats views to the same starting
// roster as the lifetime manager. Experience objects must survive delayed death.
struct Manager : public Simulation::Components::Component {
    static const Manager* Get(const Simulation::Components::Game&);
    static Manager* Edit(Simulation::Components::Game&);
    Manager(GameCore::Unit::Manager& lifetime, Simulation::UnitTraining& training, Simulation::CityTraining& live,
            Simulation::ResourceClimate& climate, Simulation::Combat::HealthEffects& health, Simulation::SkipTurn::Effects& effects,
            std::function<GameCore::Unit::Experience&(Simulation::UnitUpgrade::Unit&)> experience)
        : lifetime(lifetime), training(training), live(live), climate(climate), health(health),
          effects(effects), experience(std::move(experience)) {}

    GameCore::Unit::Manager& lifetime;
    Simulation::UnitTraining& training;
    Simulation::CityTraining& live;
    Simulation::ResourceClimate& climate;
    Simulation::Combat::HealthEffects& health;
    Simulation::SkipTurn::Effects& effects;
    std::function<GameCore::Unit::Experience&(Simulation::UnitUpgrade::Unit&)> experience;
    Simulation::UnitUpgrade::Rules rules{};
    Simulation::UnitUpgrade::Territory territory{};
    Simulation::Components::Game* game = nullptr;
    void Initialize() override { Initialize(live.grants.game.components); }
    void Initialize(Simulation::Components::Game*);
    void Uninitialize() override;
    void Reset();
    Simulation::UnitUpgrade::Id government_percent = 0;
    bool ignore_strategic = false;
    std::vector<Simulation::UnitUpgrade::Ability>& abilities = live.grants.abilities;
    std::map<Simulation::UnitUpgrade::Id, std::vector<Simulation::UnitUpgrade::Hash>>& unit_tags = live.grants.unit_tags;
    std::function<void(Simulation::UnitUpgrade::Unit&, Simulation::UnitUpgrade::Id, bool)>& ability_signal = live.grants.ability_signal;
    std::function<void(Simulation::UnitUpgrade::Unit&, Simulation::UnitUpgrade::Id, bool)> ability_report{};
    std::function<void(Simulation::UnitUpgrade::Event, Simulation::UnitUpgrade::Unit&)> notify{};
    std::function<void(Simulation::UnitUpgrade::Unit&)> base_start{};

    [[nodiscard]] Simulation::UnitUpgrade::Id GetUpgradeUnitType(const Simulation::UnitUpgrade::Unit*) const;
    [[nodiscard]] Simulation::UnitUpgrade::Id GetUpgradeCost(const Simulation::UnitUpgrade::Unit*) const;
    [[nodiscard]] Simulation::UnitUpgrade::Id ResourceForUpgrade(const Simulation::UnitUpgrade::Unit*) const;
    [[nodiscard]] Simulation::UnitUpgrade::Id GetUpgradeResourceCost(const Simulation::UnitUpgrade::Unit&) const;
    [[nodiscard]] bool CanUpgrade(const Simulation::UnitUpgrade::Unit*, bool visible_only, Simulation::UnitUpgrade::Details* = nullptr) const;
    [[nodiscard]] bool CanStart(const Simulation::UnitUpgrade::Unit*, bool visible_only, Simulation::UnitUpgrade::Details* = nullptr) const;
    [[nodiscard]] bool CanHaveAbility(const Simulation::UnitUpgrade::Unit& unit, Simulation::UnitUpgrade::Id index) const {
        return live.grants.CanHaveAbility(unit, index);
    }
    bool ChangeAbilityCount(Simulation::UnitUpgrade::Unit&, Simulation::UnitUpgrade::Id index, Simulation::UnitUpgrade::Id delta);
    bool AddAbilityCount(Simulation::UnitUpgrade::Unit&, Simulation::UnitUpgrade::Id index);
    bool RemoveAbilityCount(Simulation::UnitUpgrade::Unit&, Simulation::UnitUpgrade::Id index);
    [[nodiscard]] bool IsEmbarked(const Simulation::UnitUpgrade::Unit&) const;
    void SetEmbarked(Simulation::UnitUpgrade::Unit&, bool);
    void SetLevied(Simulation::UnitUpgrade::Unit&, bool);
    void SetOriginalOwner(Simulation::UnitUpgrade::Unit&, Simulation::UnitUpgrade::Id);
    Simulation::UnitUpgrade::Unit* Start(Simulation::UnitUpgrade::Unit&);
    Simulation::UnitUpgrade::Unit* StartXP2(Simulation::UnitUpgrade::Unit&);

private:
    friend struct GameCore::Unit::Operations::Upgrade;
    [[nodiscard]] bool Valid(Simulation::UnitUpgrade::Id owner) const;
    [[nodiscard]] const Simulation::TrainingDefinition* Definition(Simulation::UnitUpgrade::Id type) const;
    [[nodiscard]] const GameCore::Map::Plot::CityAttributes* Plot(const Simulation::UnitUpgrade::Unit&) const;
    [[nodiscard]] static const GameCore::City::BuildQueue* Queue(const GameCore::City::Placement&, const GameCore::Map::Plot::CityAttributes*);
    [[nodiscard]] GameCore::Player::Resources& Resources() const;
    void Send(Simulation::UnitUpgrade::Event, Simulation::UnitUpgrade::Unit&) const;
    struct Replacement {
        Simulation::UnitUpgrade::Unit* unit;
        bool levied;
    };
    Replacement Replace(Simulation::UnitUpgrade::Unit&, Simulation::UnitUpgrade::Id target, bool operation);
    void Record(Simulation::UnitUpgrade::Unit&);

public:
    // XP2 declaration 0x2c48a60
    static void RegisterComponent(const char * pszComponentID, GameCore::Game::CreateComponentFunc kFunc);
    // XP2 declaration 0x2c48ae0
    static GameCore::Unit::Upgrade::Manager * CreateComponent();
    // XP2 declaration 0x2c48b60
    const GameCore::Game::Instance & GetParent() const;
    // XP2 declaration 0x2c48b70
    GameCore::Game::Instance & EditParent();
    // XP2 declaration 0x2c49660
    static void Construct();
    // XP2 declaration 0x2c496c0
    void Destruct();
};

} // namespace GameCore::Unit::Upgrade

namespace GameCore::Unit::Operations {

struct Upgrade : BaseHandler {
    using Resolver = std::function<GameCore::Unit::Upgrade::Manager&(Simulation::UnitUpgrade::Id owner)>;
    static std::unique_ptr<Upgrade> Create(Resolver manager);
    static bool Register(Simulation::UnitOperations::Registry&, Resolver manager);
    Resolver resolve;
    explicit Upgrade(Resolver);
    explicit Upgrade(GameCore::Unit::Upgrade::Manager& manager) : Upgrade([&manager](Simulation::UnitUpgrade::Id) -> GameCore::Unit::Upgrade::Manager& { return manager; }) {}
    static Simulation::UnitUpgrade::Id GetOperationType(const Simulation::SkipTurn::Context&);
    [[nodiscard]] static Simulation::UnitUpgrade::Hash GetOperationHash();
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&,
                  std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

public:
    [[nodiscard]] static Simulation::SkipTurn::Request MakeRequest(const Simulation::SkipTurn::Context&);
    // XP2 declaration 0x2db9390
    void Destruct();
};

} // namespace GameCore::Unit::Operations
