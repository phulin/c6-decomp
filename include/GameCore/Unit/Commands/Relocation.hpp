#pragma once

#include "XP2/Types.hpp"

#include "GameCore/ObjectPairing/Manager.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/Upgrade/Manager.hpp"

namespace Simulation::RelocationCommands {

using UnitCommands::Actor;

using UnitCommands::Hash;
using UnitCommands::Int;

using UnitCommands::Parameters;

using UnitCommands::Values;
using Unit = GameCore::Unit::Instance;
using Location = GameCore::Unit::Commands::Upgrade::Location;
using Targets = std::vector<Int>;

inline constexpr Hash airlift = 0x2a50a9d8, jump = 0x9ff82652, paradrop = 0xd854f833;
inline constexpr Hash targets = 0x7341ab55, failures = 0x87150719;
inline constexpr Hash jump_activity = 0xbc050f9a;

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2436580
struct AdjustUnitParadropAbility {
    bool enabled = false;
    bool Initialize(std::optional<bool> can_drop);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25958a0
    static void Construct();
};

// Linux XP2 RVA 0x2438610
struct AdjustUnitJumpAbility {
    Simulation::RelocationCommands::Int range = 0;
    bool Initialize(std::optional<Simulation::RelocationCommands::Int> range_q8);
    bool Apply(Simulation::Movement::Unit&) const;
    bool Remove(Simulation::Movement::Unit&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2614360
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::RelocationCommands {

// Register after Manager::Initialize. Keep this state and the manager alive
// while handlers are installed. The queries resolve the current owner's views.
struct State {
    GameCore::Unit::Manager& lifetime;
    GameCore::XP2::Unit::Commands::Manager& registry;
    Int short_range, long_range;
    UnitUpgrade::Territory territory{};
    std::function<const ImprovementCapture&(Int owner)> fields{};
    std::function<const GameCore::Rules::Players::Shared::Instance&(const Actor&)> placement{};
    // Rebind the manager's formation and path cache after a split.
    std::function<void(GameCore::Unit::Operations::Manager&)> refresh{};
    std::function<void(Hash command, Unit&, PlotCoord)> signal{};
    std::vector<std::string_view> building_prereqs{};
    std::map<Int, Int> improvement_property{}; // plot -> property 0x65eb5c0d

    void Register();
    [[nodiscard]] bool CanDropOnLocation(const Actor&, PlotCoord) const;
    // Optional MoveServices::placement binding for deployed land units.
    Int SetLandUnit(GameCore::Unit::Operations::Manager&, PlotCoord, Hash options, Hash validate);
};

}

namespace GameCore::Unit::Commands {

struct Airlift final : BaseHandler {
    static Simulation::RelocationCommands::Location* EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>&);
    static const Simulation::RelocationCommands::Location* GetParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>&);
    Simulation::RelocationCommands::State& state;
    explicit Airlift(Simulation::RelocationCommands::State&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::RelocationCommands::State&);
    static std::unique_ptr<Airlift> Create(Simulation::RelocationCommands::State&);
    static Simulation::RelocationCommands::Int GetCommandType(const GameCore::XP2::Unit::Commands::Manager&);
    static bool MakeRequests(const GameCore::XP2::Unit::Commands::Manager&, Simulation::PlotCoord, Request&);
    std::shared_ptr<Simulation::UnitCommands::Parameters> MakeParameters() const override;
    void InspectSite(const Simulation::UnitCommands::Actor&, Simulation::RelocationCommands::Int building, const GameCore::Map::IInstance::Plot&, bool& found) const;
    bool IsValidAirliftLocation(const Simulation::UnitCommands::Actor&, Simulation::PlotCoord, Simulation::RelocationCommands::Int building) const;
    void InspectDistrictTarget(const Simulation::UnitCommands::Actor&, const GameCore::Map::IInstance::Plot&, Simulation::RelocationCommands::Targets&) const;
    void InspectImprovementTarget(const Simulation::UnitCommands::Actor&, const GameCore::Map::IInstance::Plot&, Simulation::RelocationCommands::Targets&) const;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool preview, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    ~Airlift() override;
};

struct Paradrop final : BaseHandler {
    static Simulation::RelocationCommands::Location* EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>&);
    static const Simulation::RelocationCommands::Location* GetParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>&);
    Simulation::RelocationCommands::State& state;
    explicit Paradrop(Simulation::RelocationCommands::State&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::RelocationCommands::State&);
    static std::unique_ptr<Paradrop> Create(Simulation::RelocationCommands::State&);
    static Simulation::RelocationCommands::Int GetCommandType(const GameCore::XP2::Unit::Commands::Manager&);
    static bool MakeRequests(const GameCore::XP2::Unit::Commands::Manager&, Simulation::PlotCoord, Request&);
    std::shared_ptr<Simulation::UnitCommands::Parameters> MakeParameters() const override;
    void InspectAirfield(const Simulation::UnitCommands::Actor&, const GameCore::Map::IInstance::Plot&, bool& found) const;
    bool IsDepartingFromAirfield(const Simulation::UnitCommands::Actor&, Simulation::PlotCoord) const;
    void InspectTarget(const Simulation::UnitCommands::Actor&, const GameCore::Map::IInstance::Plot&, Simulation::RelocationCommands::Targets&) const;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool preview, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    ~Paradrop() override;
};

struct Jump final : BaseHandler {
    static Simulation::RelocationCommands::Location* EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>&);
    static const Simulation::RelocationCommands::Location* GetParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>&);
    Simulation::RelocationCommands::State& state;
    explicit Jump(Simulation::RelocationCommands::State&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::RelocationCommands::State&);
    static std::unique_ptr<Jump> Create(Simulation::RelocationCommands::State&);
    static Simulation::RelocationCommands::Int GetCommandType(const GameCore::XP2::Unit::Commands::Manager&);
    static bool MakeRequests(const GameCore::XP2::Unit::Commands::Manager&, Simulation::PlotCoord, Request&);
    std::shared_ptr<Simulation::UnitCommands::Parameters> MakeParameters() const override;
    void InspectTarget(const Simulation::UnitCommands::Actor&, const GameCore::Map::IInstance::Plot&, Simulation::RelocationCommands::Targets&) const;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool preview, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    ~Jump() override;
};

} // namespace GameCore::Unit::Commands
