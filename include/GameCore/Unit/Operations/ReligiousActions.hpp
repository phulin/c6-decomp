#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Unit/Commands/Handlers.hpp"
#include "GameCore/Unit/Manager.hpp"
#include "GameCore/Unit/Operations/Manager.hpp"

namespace GameCore::Player { struct Congress; }
namespace Simulation::Relics { struct Player; }

namespace Simulation::ReligiousActions {

namespace ops = SkipTurn;
namespace cmd = UnitCommands;
using Initialization::Occupant;

using Initialization::Id;
using Initialization::Hash;
using Location = GameCore::Unit::Commands::Upgrade::Location;
inline constexpr Hash condemn = 0xdc60e164, dissent = 0xb45e3413, failures = 0x87150719;

}

namespace GameEffects::Effects {

// Linux XP2 RVA 0x2437430
struct AdjustAnyoneCondemnsFavor {
    Simulation::ReligiousActions::Id amount = 1, type = -1;
    bool Initialize(std::optional<Simulation::ReligiousActions::Id> amount_q8 = {}, Simulation::ReligiousActions::Id religion = -1);
    bool Apply(GameCore::Game::Religion&) const;
    bool Remove(GameCore::Game::Religion&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25e5430
    static void Construct();
};

// Linux XP2 RVA 0x2437810
struct AdjustCondemnProhibited {
    bool prohibited = true;
    Simulation::ReligiousActions::Id type = -1;
    bool Initialize(std::optional<Simulation::ReligiousActions::Id> prohibited_q8 = {}, Simulation::ReligiousActions::Id religion = -1);
    bool Apply(GameCore::Game::Religion&) const;
    bool Remove(GameCore::Game::Religion&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x25efaa0
    static void Construct();
};

// Linux XP2 RVA 0x24328e0
struct AdjustReligiousCombatLoss {
    Simulation::ReligiousActions::Id reduction = 0;
    bool Initialize(std::optional<Simulation::ReligiousActions::Id> reduction_q8 = {});
    bool Apply(GameCore::Player::Religion&) const;
    bool Remove(GameCore::Player::Religion&) const;
    [[nodiscard]] bool SupportsRemove() const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x24a99a0
    static void Construct();
};

// Linux XP2 RVA 0x2435bf0
struct AdjustCityReligiousCombatBonus {
    Simulation::ReligiousActions::Id amount = 0;
    bool Initialize(std::optional<Simulation::ReligiousActions::Id> amount_q8 = {});
    bool Apply(GameCore::City::Religion&) const;
    bool Remove(GameCore::City::Religion&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257d2f0
    static void Construct();
};

// Linux XP2 RVA 0x24386c0
struct AdjustUnitsReligiousStrengthByRelionType {
    Simulation::ReligiousActions::Id index = -1, amount = 0;
    bool Initialize(std::optional<Simulation::ReligiousActions::Id> amount_q8 = {}, Simulation::ReligiousActions::Id religion_index = -1);
    bool Apply(GameCore::Player::Religion&) const;
    bool Remove(GameCore::Player::Religion&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2615900
    static void Construct();
};

// Linux XP2 RVA 0x2435b90
struct AdjustCityReligionIgnoreCombat {
    bool enable = false;
    bool Initialize(std::optional<bool> enabled = {});
    bool Apply(GameCore::City::Religion&) const;
    bool Remove(GameCore::City::Religion&) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x257c2d0
    static void Construct();
};

// Linux XP2 RVA 0x2436520
struct AdjustUnitDirectLoyaltyDamage {
    Simulation::ReligiousActions::Id amount = 0;
    bool Initialize(std::optional<Simulation::ReligiousActions::Id> amount_q8 = {});
    bool Apply(Simulation::Movement::Unit&, Simulation::ReligiousActions::Id maximum = 30) const;
    bool Remove(Simulation::Movement::Unit&, Simulation::ReligiousActions::Id maximum = 30) const;

public:
    static const char * GetTypeName();
    static void GetTypeInfo(GameEffects::TypeInfo & info);
    // XP2 declaration 0x2594880
    static void Construct();
};

} // namespace GameEffects::Effects

namespace Simulation::ReligiousActions {

struct Notice {
    static constexpr Hash type = 0x3f11d594;
    Occupant victim, actor;
    PlotCoord location;
};

struct Rules {
    GameCore::Unit::Manager& lifetime;
    Combat::HealthEffects& health;
    GameCore::XP2::Unit::Commands::Manager& commands;
    Id heal_amount = 40, victory_pressure = 250, capture_pressure = 125;
    Id victory_range = 6, capture_range = 6;
    std::function<bool(Id owner)> observer_can_see{};
    std::function<bool(PlotCoord)> local_visibility{};
    std::function<void(Notice)> notify{};
    std::function<GameCore::Player::Congress&(Id)> congress{};
    std::function<bool(const GameCore::Unit::Instance&)> has_spread_dissent{};
    std::function<const Relics::Player&(Id)> relics{};

    void SpreadReligiousPressure(Id winner, Id loser, PlotCoord, Id responsible,
                                 Id gain, Id loss_q8, Id radius) const;
    void ApplyReligiousCombatImpact(Id winner, Id loser, PlotCoord, Id responsible, bool capture) const;
};

}

namespace GameCore::Unit::Operations {

struct ReligiousHeal final : BaseHandler {
    Simulation::ReligiousActions::Rules& rules;
    explicit ReligiousHeal(Simulation::ReligiousActions::Rules&);
    static Simulation::ReligiousActions::Hash GetOperationHash();
    static Simulation::ReligiousActions::Id GetOperationType(const Simulation::SkipTurn::Context&);
    static Simulation::SkipTurn::Request MakeRequest(const Simulation::SkipTurn::Context&);
    static std::unique_ptr<ReligiousHeal> Create(Simulation::ReligiousActions::Rules&);
    static bool Register(Simulation::UnitOperations::Registry&, Simulation::ReligiousActions::Rules&);
    [[nodiscard]] std::vector<Simulation::Initialization::Occupant> GetHealTargets(const Manager&) const;
    bool CanStart(const Manager&, const Simulation::SkipTurn::Operation&, std::optional<Simulation::PlotCoord>, bool) const override;
    void Start(Manager&, const Node&, Simulation::SkipTurn::StartData&) const override;

public:
    ~ReligiousHeal() override;
};

} // namespace GameCore::Unit::Operations

namespace GameCore::Unit::Commands {

struct CondemnHeretic : BaseHandler {
    Simulation::ReligiousActions::Rules& rules;
    explicit CondemnHeretic(Simulation::ReligiousActions::Rules&);
    static std::unique_ptr<CondemnHeretic> Create(Simulation::ReligiousActions::Rules&);
    static void Register(Simulation::ReligiousActions::Rules&);
    using BaseHandler::MakeRequest;
    static Request MakeRequest(const GameCore::XP2::Unit::Commands::Manager&);
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

protected:
    bool CheckTargets(const Simulation::UnitCommands::Actor&, bool preview, Simulation::UnitCommands::Values*, bool expansion) const;
    void Execute(Simulation::UnitCommands::Actor&, const Command&, bool expansion);

public:
    ~CondemnHeretic() override;
};

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands::XP2 {

struct CondemnHeretic final : GameCore::Unit::Commands::CondemnHeretic {
    explicit CondemnHeretic(Simulation::ReligiousActions::Rules&);
    static std::unique_ptr<CondemnHeretic> Create(Simulation::ReligiousActions::Rules&);
    static void Register(Simulation::ReligiousActions::Rules&);
    bool CanStart(const Simulation::UnitCommands::Actor&, const GameCore::Unit::Commands::Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const GameCore::Unit::Commands::Command&) override;

public:
    ~CondemnHeretic() override;
};

} // namespace GameCore::Unit::Commands::XP2

namespace Simulation::ReligiousActions {

void ChangeActionCharges(GameCore::Unit::Instance&, Id delta, ops::Effects&);

}

namespace GameCore::Unit::Commands {

struct SpreadDissent final : BaseHandler {
    Simulation::ReligiousActions::Rules& rules;
    explicit SpreadDissent(Simulation::ReligiousActions::Rules&);
    static std::unique_ptr<SpreadDissent> Create(Simulation::ReligiousActions::Rules&);
    static void Register(Simulation::ReligiousActions::Rules&);
    static Simulation::ReligiousActions::Id GetCommandType(const GameCore::XP2::Unit::Commands::Manager&);
    static bool MakeRequests(const GameCore::XP2::Unit::Commands::Manager&, Simulation::PlotCoord, Request&);
    static Simulation::ReligiousActions::Location& EditParameters(const std::shared_ptr<Simulation::UnitCommands::Parameters>&);
    std::shared_ptr<Simulation::UnitCommands::Parameters> MakeParameters() const override;
    void InspectTarget(const GameCore::Unit::Instance&, const GameCore::Map::IInstance::Plot&, bool& found) const;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    ~SpreadDissent() override;
};

} // namespace GameCore::Unit::Commands
