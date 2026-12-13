#pragma once

#include "c6/improvement_capture.hpp"
#include "c6/unit_commands.hpp"
#include "c6/unit_upgrade.hpp"

namespace c6::relocation_commands {

using unit_commands::Actor;
using unit_commands::BaseHandler;
using unit_commands::Command;
using unit_commands::Hash;
using unit_commands::Int;
using unit_commands::Manager;
using unit_commands::Parameters;
using unit_commands::Request;
using unit_commands::Values;
using Unit = initialization::StartingUnit;
using Location = unit_commands::Upgrade::Location;
using Targets = std::vector<Int>;

inline constexpr Hash airlift = 0x2a50a9d8, jump = 0x9ff82652, paradrop = 0xd854f833;
inline constexpr Hash targets = 0x7341ab55, failures = 0x87150719;
inline constexpr Hash jump_activity = 0xbc050f9a;

struct AdjustUnitParadropAbility {
    bool enabled = false;
    bool Initialize(std::optional<bool> can_drop);
    bool Apply(movement::Unit&) const;
    bool Remove(movement::Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitParadropAbility
public:
    // XP2 declaration 0x2436580
    virtual ~AdjustUnitParadropAbility();  // virtual slot 0
    // XP2 declaration 0x25958a0
    AdjustUnitParadropAbility();
    // XP2 declaration 0x23a95f0
    static const char * GetTypeName();
    // XP2 declaration 0x23a9600
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

struct AdjustUnitJumpAbility {
    Int range = 0;
    bool Initialize(std::optional<Int> range_q8);
    bool Apply(movement::Unit&) const;
    bool Remove(movement::Unit&) const;

#if 0 // XP2 scaffold
// GameEffects::Effects::AdjustUnitJumpAbility
public:
    // XP2 declaration 0x2438610
    virtual ~AdjustUnitJumpAbility();  // virtual slot 0
    // XP2 declaration 0x2614360
    AdjustUnitJumpAbility();
    // XP2 declaration 0x23d8210
    static const char * GetTypeName();
    // XP2 declaration 0x23d8220
    static void GetTypeInfo(GameEffects::TypeInfo & info);
#endif // XP2 scaffold
};

// Register after Manager::Initialize. Keep this state and the manager alive
// while handlers are installed. The queries resolve the current owner's views.
struct State {
    unit_lifetime::Manager& lifetime;
    Manager& registry;
    Int short_range, long_range;
    unit_upgrade::Territory territory{};
    std::function<const ImprovementCapture&(Int owner)> fields{};
    std::function<const movement::Placement&(const Actor&)> placement{};
    // Rebind the manager's formation and path cache after a split.
    std::function<void(skip_turn::Manager&)> refresh{};
    std::function<void(Hash command, Unit&, PlotCoord)> signal{};
    std::vector<std::string_view> building_prereqs{};
    std::map<Int, Int> improvement_property{}; // plot -> property 0x65eb5c0d

    void Register();
    [[nodiscard]] bool CanDropOnLocation(const Actor&, PlotCoord) const;
    // Optional MoveServices::placement binding for deployed land units.
    Int SetLandUnit(skip_turn::Manager&, PlotCoord, Hash options, Hash validate);
};

struct Airlift final : BaseHandler {
    State& state;
    explicit Airlift(State&);
    static void Register(Manager&, State&);
    static std::unique_ptr<Airlift> Create(State&);
    static Int GetCommandType(const Manager&);
    static bool MakeRequests(const Manager&, PlotCoord, Request&);
    std::shared_ptr<Parameters> MakeParameters() const override;
    void InspectSite(const Actor&, Int building, const Map::Plot&, bool& found) const;
    bool IsValidAirliftLocation(const Actor&, PlotCoord, Int building) const;
    void InspectDistrictTarget(const Actor&, const Map::Plot&, Targets&) const;
    void InspectImprovementTarget(const Actor&, const Map::Plot&, Targets&) const;
    bool CanStart(const Actor&, const Command&, bool preview, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Airlift
public:
    // XP2 declaration 0x2d7e620
    virtual ~Airlift();  // virtual slot 0
    // XP2 declaration 0x2d7e570
    static c6::relocation_commands::Airlift::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d7e4c0  stock game-access
    static const c6::relocation_commands::Airlift::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
#endif // XP2 scaffold
};

struct Paradrop final : BaseHandler {
    State& state;
    explicit Paradrop(State&);
    static void Register(Manager&, State&);
    static std::unique_ptr<Paradrop> Create(State&);
    static Int GetCommandType(const Manager&);
    static bool MakeRequests(const Manager&, PlotCoord, Request&);
    std::shared_ptr<Parameters> MakeParameters() const override;
    void InspectAirfield(const Actor&, const Map::Plot&, bool& found) const;
    bool IsDepartingFromAirfield(const Actor&, PlotCoord) const;
    void InspectTarget(const Actor&, const Map::Plot&, Targets&) const;
    bool CanStart(const Actor&, const Command&, bool preview, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Paradrop
public:
    // XP2 declaration 0x2d8de70
    virtual ~Paradrop();  // virtual slot 0
    // XP2 declaration 0x2d8de60
    static c6::relocation_commands::Paradrop::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d8de30  stock game-access
    static const c6::relocation_commands::Paradrop::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
#endif // XP2 scaffold
};

struct Jump final : BaseHandler {
    State& state;
    explicit Jump(State&);
    static void Register(Manager&, State&);
    static std::unique_ptr<Jump> Create(State&);
    static Int GetCommandType(const Manager&);
    static bool MakeRequests(const Manager&, PlotCoord, Request&);
    std::shared_ptr<Parameters> MakeParameters() const override;
    void InspectTarget(const Actor&, const Map::Plot&, Targets&) const;
    bool CanStart(const Actor&, const Command&, bool preview, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::Jump
public:
    // XP2 declaration 0x2d8b3a0
    virtual ~Jump();  // virtual slot 0
    // XP2 declaration 0x2d8b390
    static c6::relocation_commands::Jump::ClassParameters * EditParameters(GameCore::SharedParameters::InstanceRef pkParameters);
    // XP2 declaration 0x2d8b380  stock game-access
    static const c6::relocation_commands::Jump::ClassParameters * GetParameters(const GameCore::SharedParameters::InstanceRef pkParameters);
#endif // XP2 scaffold
};

} // namespace c6::relocation_commands
