#pragma once

#include "c6/influence.hpp"
#include "c6/player_operations.hpp"
#include "c6/unit_commands.hpp"
#include "c6/unit_owner.hpp"

namespace c6::dismissal_commands {

using unit_commands::Actor;
using unit_commands::BaseHandler;
using unit_commands::Command;
using unit_commands::Hash;
using unit_commands::Int;
using unit_commands::Manager;
using unit_commands::Request;
using unit_commands::Values;
using Unit = initialization::StartingUnit;

inline constexpr Hash delete_unit = 0x73cd1698, unlevy = 0xa366b090;

[[nodiscard]] bool IsLevied(const Unit&);
[[nodiscard]] bool CanBeLevied(const initialization::StartingGrants&, const Unit&, Int original);

struct Player {
    std::optional<influence::CivilizationLevel> level{};
    Int suzerain = -1, counter = -1, capital_sight = 0;
    std::vector<Int> discounts{};
    const PlayerUnitProduction* production = nullptr;
    stats::Stats* stats = nullptr;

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
    unit_owner::Manager& owners;
    std::span<const bool> can_found; // Same unit definition column as FoundingRules.
    std::array<Player, 64> players{};
    Int military_duration = 0, purchase_percent = 0;
    std::function<void(const Unit&)> log_great_person{};
    std::function<void(unit_lifetime::Component, Int)> report_unit{}; // 0xbba42db5
    std::function<void(Int)> report_player{}; // 0xf2f69b23
    std::function<void(Int, Int)> levied{}; // game signal +0x1218

    void Register(Manager&);
    void Bind(player_operations::Manager&);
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
    void DoTurn(influence::PlayerInfluence&, const influence::Context&, const influence::Observer& = {});

private:
    bool Receives(Int id) const;
    void ReturnUnit(Unit&, Int target);
    void TransferSight(Int id);
};

struct CityLevyUnitsInTerritory {
    Int type = -1, duration = 0;
    bool Initialize(std::optional<Int> definition, std::optional<Int> duration_q8);
    bool Apply(State&, const found_city::Record&) const;
    bool Remove(const found_city::Record&) const;
    [[nodiscard]] bool SupportsRemove() const;

#if 0 // XP2 scaffold
// GameEffects::Effects::CityLevyUnitsInTerritory
public:
    // XP2 declaration 0x2433be0
    virtual ~CityLevyUnitsInTerritory();  // virtual slot 0
    // XP2 declaration 0x24d2a70
    CityLevyUnitsInTerritory();
    // XP2 declaration 0x235eec0
    static const char * GetTypeName();
    // XP2 declaration 0x235eed0
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct Delete final : BaseHandler {
    State& state;
    explicit Delete(State&);
    static std::unique_ptr<Delete> Create(State&);
    static void Register(Manager&, State&);
    static Int GetCommandType(const Manager&);
    static Request MakeRequest(const Manager&);
    using BaseHandler::MakeRequest;
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    void Start(Actor&, const Command&) override;
    void Start(Unit*);

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Delete
public:
    // XP2 declaration 0x2d7fc80
    virtual ~Delete();  // virtual slot 0
#endif // XP2 scaffold
};

struct Unlevy final : BaseHandler {
    State& state;
    explicit Unlevy(State&);
    static std::unique_ptr<Unlevy> Create(State&);
    static void Register(Manager&, State&);
    static Int GetCommandType(const Manager&);
    static Request MakeRequest(const Manager&);
    using BaseHandler::MakeRequest;
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    bool CanStart(const Unit*) const;
    void Start(Actor&, const Command&) override;
    void Start(Actor*, const Command&);

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Unlevy
public:
    // XP2 declaration 0x2d91790
    virtual ~Unlevy();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace c6::dismissal_commands
