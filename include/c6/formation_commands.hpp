#pragma once

#include "c6/unit_commands.hpp"
#include "c6/unit_upgrade.hpp"

namespace c6::formation_commands {

using unit_commands::Actor;
using unit_commands::BaseHandler;
using unit_commands::Command;
using unit_commands::Hash;
using unit_commands::Int;
using unit_commands::Manager;
using unit_commands::Request;
using unit_commands::Values;
using unit_commands::Parameters;
using Unit = initialization::StartingUnit;
using unit_lifetime::Component;

inline constexpr Hash enter = 0xc9903c80, exit_formation = 0xfcfe4c4d,
    form_corps = 0x1d13421d, form_army = 0xae2337d1, candidates = 0x1525901c;
inline constexpr Component no_unit{-1, 1, UINT32_MAX};

struct Unit0 {
    Component target;
    Unit0();
    [[nodiscard]] Component AsUnitID() const;
    void SetAsUnitID(Component);
    void SetAsUnitID(Int owner, Hash id);
};

struct SingleUnit final : Parameters, Unit0 {
    SingleUnit();
    static bool Read(const Values&, Hash player_key, Hash id_key, Component&);
    bool Read(const Values&) override;
    void WritePayload(std::ostream& out, const unit_commands::Codec& codec) const override {
        codec.WriteUnit(out, target, modifiers);
    }
    void ReadPayload(std::istream& in, const unit_commands::Codec& codec) override {
        codec.ReadUnit(in, target, modifiers);
    }

#if 0 // XP2 scaffold
// XP2 review ownership before enabling these methods.
// GameCore::SharedParameters::SingleUnit
public:
    // XP2 declaration 0x2d52040
    virtual ~SingleUnit();  // virtual slot 0
    // XP2 declaration 0x2d51f40
    virtual AutoVariableString toString() const;  // virtual slot 6
#endif // XP2 scaffold
};

[[nodiscard]] Hash GetUnitCount(const movement::Formation&);
[[nodiscard]] Hash GetUnitID(const movement::Formation&, Hash index);
void SetFormation(movement::Unit&, std::optional<Hash> group);
[[nodiscard]] Int GetParkCharges(const Unit&);
void SetParkCharges(Unit&, Int);

// Use the upgrade manager for the owner's existing training, health, ability
// and experience stores. Resolve operation managers against current membership.
struct State {
    unit_lifetime::Manager& lifetime;
    std::function<unit_upgrade::Manager&(Int owner)> military;
    std::function<skip_turn::Manager&(Unit&)> operations;
    std::function<Int(const Unit&)> air_slots;
    std::function<skip_turn::FormationState*(Unit&)> formation_view{};
    std::function<void(Hash, Component, Component)> report{};

    [[nodiscard]] bool CanAddUnit(Int owner, Hash group, Hash candidate) const;
    [[nodiscard]] bool CanAddUnit(Int owner, Hash group, const Unit* candidate) const;
    void AddUnit(Int owner, Hash group, Hash candidate);
    void Register(Manager&);
};

struct FormArmy final : BaseHandler {
    State& state;
    explicit FormArmy(State&);
    static void Register(Manager&, State&);
    static std::unique_ptr<FormArmy> Create(State&);
    static Int GetCommandType(const Manager&);
    static bool MakeRequests(const Manager&, Component, Request&);
    static bool MakeRequests(const Manager&, Int owner, Hash id, Request&);
    std::shared_ptr<Parameters> MakeParameters() const override;
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::FormArmy
public:
    // XP2 declaration 0x2d81a70
    virtual ~FormArmy();  // virtual slot 0
    // XP2 declaration 0x2d81990
    static c6::formation_commands::FormArmy::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d81810  stock game-access
    static const c6::formation_commands::FormArmy::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
#endif // XP2 scaffold
};

struct FormCorps final : BaseHandler {
    State& state;
    explicit FormCorps(State&);
    static void Register(Manager&, State&);
    static std::unique_ptr<FormCorps> Create(State&);
    static Int GetCommandType(const Manager&);
    static bool MakeRequests(const Manager&, Component, Request&);
    static bool MakeRequests(const Manager&, Int owner, Hash id, Request&);
    std::shared_ptr<Parameters> MakeParameters() const override;
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::FormCorps
public:
    // XP2 declaration 0x2d82890
    virtual ~FormCorps();  // virtual slot 0
    // XP2 declaration 0x2d82880
    static c6::formation_commands::FormCorps::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d82870  stock game-access
    static const c6::formation_commands::FormCorps::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
#endif // XP2 scaffold
};

struct EnterFormation final : BaseHandler {
    State& state;
    explicit EnterFormation(State&);
    static void Register(Manager&, State&);
    static std::unique_ptr<EnterFormation> Create(State&);
    static Int GetCommandType(const Manager&);
    static bool MakeRequests(const Manager&, Component, Request&);
    static bool MakeRequests(const Manager&, Int owner, Hash id, Request&);
    std::shared_ptr<Parameters> MakeParameters() const override;
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::EnterFormation
public:
    // XP2 declaration 0x2d833e0
    virtual ~EnterFormation();  // virtual slot 0
    // XP2 declaration 0x2d833d0
    static c6::formation_commands::EnterFormation::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d833c0  stock game-access
    static const c6::formation_commands::EnterFormation::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
#endif // XP2 scaffold
};

struct ExitFormation final : BaseHandler {
    State& state;
    explicit ExitFormation(State&);
    static void Register(Manager&, State&);
    static std::unique_ptr<ExitFormation> Create(State&);
    static Int GetCommandType(const Manager&);
    static bool MakeRequests(const Manager&, Request&);
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::ExitFormation
public:
    // XP2 declaration 0x2d83400
    virtual ~ExitFormation();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace c6::formation_commands
