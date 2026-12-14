#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Player/Influence.hpp"
#include "GameCore/Player/Operations/Manager.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/Owner.hpp"

namespace Simulation::DismissalCommands {

using UnitCommands::Actor;

using UnitCommands::Hash;
using UnitCommands::Int;

using UnitCommands::Values;
using Unit = GameCore::Unit::Instance;

inline constexpr Hash delete_unit = 0x73cd1698, unlevy = 0xa366b090;

[[nodiscard]] bool IsLevied(const Unit&);
[[nodiscard]] bool CanBeLevied(const Initialization::StartingGrants&, const Unit&, Int original);

struct Player {
    std::optional<Influence::CivilizationLevel> level{};
    Int suzerain = -1, counter = -1, capital_sight = 0;
    std::vector<Int> discounts{};
    const PlayerUnitProduction* production = nullptr;
    GameCore::Player::Stats* stats = nullptr;

    [[nodiscard]] Int GetSuzerain() const;
    [[nodiscard]] bool HasSuzerain() const;
    [[nodiscard]] Int GetLevyTurnCounter() const;
    [[nodiscard]] bool HasLevyActive() const;
    void AddLevyDiscountPercent(Int);
    void RemoveLevyDiscountPercent(Int);
    [[nodiscard]] Int GetLevyDiscountPercent(Int percent_q8) const;
};

// One game. The owner manager and its lifetime, training and placement
// dependencies must use the same rosters. Bind initialize for incoming levies.
struct State {
    UnitOwner::Manager& owners;
    std::span<const bool> can_found; // Same unit definition column as FoundingRules.
    std::array<Player, 64> players{};
    Int military_duration = 0, purchase_percent = 0;
    std::function<void(const Unit&)> log_great_person{};
    std::function<void(UnitLifetime::Component, Int)> report_unit{}; // 0xbba42db5
    std::function<void(Int)> report_player{}; // 0xf2f69b23
    std::function<void(Int, Int)> levied{}; // game signal +0x1218

    void Register(GameCore::XP2::Unit::Commands::Manager&);
    void Bind(PlayerOperations::Manager&);
    [[nodiscard]] bool IsFoundReligion(Int type) const;
    [[nodiscard]] bool IsPlayerAlive(Int id) const;
    void ManageIndividualLevies(Int owner);
    [[nodiscard]] Int GetLevyTurnLimit() const;
    void IncrementLevyTurnCounter(Int target);
    void ResetLevyTurnCounter(Int target);
    [[nodiscard]] Int GetLevyMilitaryCost(Int owner, Int target) const;
    [[nodiscard]] bool CanLevyMilitary(Int owner, Int target) const;
    void LevyMilitary(Int owner, Int target);
    void ReturnLeviedMilitary(Int owner, Int target);
    void DoTurn(GameCore::Player::Influence&, const Influence::Context&, const Influence::Observer& = {});

private:
    bool Receives(Int id) const;
    void ReturnUnit(Unit&, Int target);
    void TransferSight(Int id);
};

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2433be0
struct CityLevyUnitsInTerritory {
    Simulation::DismissalCommands::Int type = -1, duration = 0;
    bool Initialize(std::optional<Simulation::DismissalCommands::Int> definition, std::optional<Simulation::DismissalCommands::Int> duration_q8);
    bool Apply(Simulation::DismissalCommands::State&, const GameCore::City::Instance&) const;
    bool Remove(const GameCore::City::Instance&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24d2a70
    static void Construct();
};

} // namespace GameEffects::Effects

namespace GameCore::Unit::Commands {

struct Delete final : BaseHandler {
    Simulation::DismissalCommands::State& state;
    explicit Delete(Simulation::DismissalCommands::State&);
    static std::unique_ptr<Delete> Create(Simulation::DismissalCommands::State&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::DismissalCommands::State&);
    static Simulation::DismissalCommands::Int GetCommandType(const GameCore::XP2::Unit::Commands::Manager&);
    static Request MakeRequest(const GameCore::XP2::Unit::Commands::Manager&);
    using BaseHandler::MakeRequest;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;
    void Start(Simulation::DismissalCommands::Unit*);

public:
    ~Delete() override;
};

struct Unlevy final : BaseHandler {
    Simulation::DismissalCommands::State& state;
    explicit Unlevy(Simulation::DismissalCommands::State&);
    static std::unique_ptr<Unlevy> Create(Simulation::DismissalCommands::State&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::DismissalCommands::State&);
    static Simulation::DismissalCommands::Int GetCommandType(const GameCore::XP2::Unit::Commands::Manager&);
    static Request MakeRequest(const GameCore::XP2::Unit::Commands::Manager&);
    using BaseHandler::MakeRequest;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    bool CanStart(const Simulation::DismissalCommands::Unit*) const;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;
    void Start(Simulation::UnitCommands::Actor*, const Command&);

public:
    ~Unlevy() override;
};

} // namespace GameCore::Unit::Commands
