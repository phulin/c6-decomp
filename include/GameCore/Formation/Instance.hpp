#pragma once

#include "AutoVariableString.hpp"
#include "XP2/Types.hpp"

#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

namespace Simulation::FormationCommands {

using UnitCommands::Actor;

using UnitCommands::Hash;
using UnitCommands::Int;

using UnitCommands::Values;
using UnitCommands::Parameters;
using Unit = GameCore::Unit::Instance;
using UnitLifetime::Component;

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

}

namespace GameCore::SharedParameters {

struct SingleUnit final : Simulation::UnitCommands::Parameters, Simulation::FormationCommands::Unit0 {
    SingleUnit();
    static bool Read(const Simulation::UnitCommands::Values&, Simulation::FormationCommands::Hash player_key, Simulation::FormationCommands::Hash id_key, Simulation::FormationCommands::Component&);
    bool Read(const Simulation::UnitCommands::Values&) override;
    void WritePayload(std::ostream& out, const Simulation::UnitCommands::Codec& codec) const override {
        codec.WriteUnit(out, target, modifiers);
    }
    void ReadPayload(std::istream& in, const Simulation::UnitCommands::Codec& codec) override {
        codec.ReadUnit(in, target, modifiers);
    }

public:
    // XP2 declaration 0x2d51f40
    // DWARF: virtual AutoVariableString toString() const;
    AutoVariableString toString() const;
    // XP2 declaration 0x2d52040
    void Destruct();
};

} // namespace GameCore::SharedParameters

namespace Simulation::FormationCommands {

[[nodiscard]] Hash GetUnitCount(const GameCore::Formation::Instance&);
[[nodiscard]] Hash GetUnitID(const GameCore::Formation::Instance&, Hash index);
void SetFormation(Simulation::Movement::Unit&, std::optional<Hash> group);
[[nodiscard]] Int GetParkCharges(const Unit&);
void SetParkCharges(Unit&, Int);

// Use the upgrade manager for the owner's existing training, health, ability
// and experience stores. Resolve operation managers against current membership.
struct State {
    GameCore::Unit::Manager& lifetime;
    std::function<GameCore::Unit::Upgrade::Manager&(Int owner)> military;
    std::function<GameCore::Unit::Operations::Manager&(Unit&)> operations;
    std::function<Int(const Unit&)> air_slots;
    std::function<SkipTurn::FormationState*(Unit&)> formation_view{};
    std::function<void(Hash, Component, Component)> report{};

    [[nodiscard]] bool CanAddUnit(Int owner, Hash group, Hash candidate) const;
    [[nodiscard]] bool CanAddUnit(Int owner, Hash group, const Unit* candidate) const;
    void AddUnit(Int owner, Hash group, Hash candidate);
    void Register(GameCore::XP2::Unit::Commands::Manager&);
};

}

namespace GameCore::Unit::Commands {

struct FormArmy final : BaseHandler {
    static GameCore::SharedParameters::SingleUnit* EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>&);
    static const GameCore::SharedParameters::SingleUnit* GetParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>&);
    Simulation::FormationCommands::State& state;
    explicit FormArmy(Simulation::FormationCommands::State&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::FormationCommands::State&);
    static std::unique_ptr<FormArmy> Create(Simulation::FormationCommands::State&);
    static Simulation::FormationCommands::Int GetCommandType(const GameCore::XP2::Unit::Commands::Manager&);
    static bool MakeRequests(const GameCore::XP2::Unit::Commands::Manager&, Simulation::FormationCommands::Component, Request&);
    static bool MakeRequests(const GameCore::XP2::Unit::Commands::Manager&, Simulation::FormationCommands::Int owner, Simulation::FormationCommands::Hash id, Request&);
    std::shared_ptr<Simulation::UnitCommands::Parameters> MakeParameters() const override;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    ~FormArmy() override;
};

struct FormCorps final : BaseHandler {
    static GameCore::SharedParameters::SingleUnit* EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>&);
    static const GameCore::SharedParameters::SingleUnit* GetParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>&);
    Simulation::FormationCommands::State& state;
    explicit FormCorps(Simulation::FormationCommands::State&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::FormationCommands::State&);
    static std::unique_ptr<FormCorps> Create(Simulation::FormationCommands::State&);
    static Simulation::FormationCommands::Int GetCommandType(const GameCore::XP2::Unit::Commands::Manager&);
    static bool MakeRequests(const GameCore::XP2::Unit::Commands::Manager&, Simulation::FormationCommands::Component, Request&);
    static bool MakeRequests(const GameCore::XP2::Unit::Commands::Manager&, Simulation::FormationCommands::Int owner, Simulation::FormationCommands::Hash id, Request&);
    std::shared_ptr<Simulation::UnitCommands::Parameters> MakeParameters() const override;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    ~FormCorps() override;
};

struct EnterFormation final : BaseHandler {
    static GameCore::SharedParameters::SingleUnit* EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>&);
    static const GameCore::SharedParameters::SingleUnit* GetParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>&);
    Simulation::FormationCommands::State& state;
    explicit EnterFormation(Simulation::FormationCommands::State&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::FormationCommands::State&);
    static std::unique_ptr<EnterFormation> Create(Simulation::FormationCommands::State&);
    static Simulation::FormationCommands::Int GetCommandType(const GameCore::XP2::Unit::Commands::Manager&);
    static bool MakeRequests(const GameCore::XP2::Unit::Commands::Manager&, Simulation::FormationCommands::Component, Request&);
    static bool MakeRequests(const GameCore::XP2::Unit::Commands::Manager&, Simulation::FormationCommands::Int owner, Simulation::FormationCommands::Hash id, Request&);
    std::shared_ptr<Simulation::UnitCommands::Parameters> MakeParameters() const override;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    ~EnterFormation() override;
};

struct ExitFormation final : BaseHandler {
    Simulation::FormationCommands::State& state;
    explicit ExitFormation(Simulation::FormationCommands::State&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::FormationCommands::State&);
    static std::unique_ptr<ExitFormation> Create(Simulation::FormationCommands::State&);
    static Simulation::FormationCommands::Int GetCommandType(const GameCore::XP2::Unit::Commands::Manager&);
    static bool MakeRequests(const GameCore::XP2::Unit::Commands::Manager&, Request&);
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    ~ExitFormation() override;
};

} // namespace GameCore::Unit::Commands
