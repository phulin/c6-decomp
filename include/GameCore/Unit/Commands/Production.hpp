#pragma once

#include "XP2/Types.hpp"

#include "GameCore/Map/Improvement/Builder.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"

namespace GameCore::Map::Player::Visibility { struct Instance; }

namespace Simulation::ProductionCommands {

using UnitCommands::Actor;

using UnitCommands::Hash;
using UnitCommands::Int;

using UnitCommands::Values;

inline constexpr Hash building = 0xfd1bd244, district = 0xb8e60f7f, project = 0xb3ec17d3,
                      wonder = 0x666d2d87, harvest_wonder = 0x0f423544;

struct Player {
    Int district_percent = 0, project_percent = 0, wonder_percent = 0;
    void EditUnitModifiedDistrictPercent(Int);
    void EditUnitModifiedProjectPercent(Int);
    void EditUnitModifiedWonderPercent(Int);
    [[nodiscard]] Int GetUnitModifiedDistrictPercent() const;
    [[nodiscard]] Int GetUnitModifiedProjectPercent() const;
    [[nodiscard]] Int GetUnitModifiedWonderPercent() const;
};

// Resolved Building_BuildChargeProduction or District_BuildChargeProduction row.
// An unresolved building, district or unit reference has index -1.
struct Charge {
    Int target, unit, percent;
};

struct World {
    GameCore::Map::Improvement::Builder& build;
    std::map<Int, Player> players{};
    std::vector<Charge> buildings{}, districts{};
    Int wonder_max_era = 0;
    std::function<bool(Int)> observer_can_see{};
    const GameCore::Map::Player::Visibility::Instance* local_visibility = nullptr;

    // Replace the initialized command slots. This binding outlives the handlers.
    void Register(GameCore::XP2::Unit::Commands::Manager&);
};

}

namespace GameCore::Unit::Commands {

struct BuildingProduction final : BaseHandler {
    Simulation::ProductionCommands::World& world;
    explicit BuildingProduction(Simulation::ProductionCommands::World&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::ProductionCommands::World&);
    static std::unique_ptr<BuildingProduction> Create(Simulation::ProductionCommands::World&);
    bool CanAddProduction(const GameCore::Unit::Instance&, Simulation::ProductionCommands::Int building, Simulation::ProductionCommands::Int& percent) const;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    // XP2 declaration 0x2d7ea10
    static GameCore::UnitCommandTypes GetCommandType();
    ~BuildingProduction() override;
};

struct DistrictProduction : BaseHandler {
    Simulation::ProductionCommands::World& world;
    explicit DistrictProduction(Simulation::ProductionCommands::World&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::ProductionCommands::World&);
    static std::unique_ptr<DistrictProduction> Create(Simulation::ProductionCommands::World&);
    static Request MakeRequest(const GameCore::XP2::Unit::Commands::Manager&);
    using BaseHandler::MakeRequest;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    ~DistrictProduction() override;
};

} // namespace GameCore::Unit::Commands

namespace GameCore::Unit::Commands::XP2 {

struct DistrictProduction final : GameCore::Unit::Commands::DistrictProduction {
    explicit DistrictProduction(Simulation::ProductionCommands::World&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::ProductionCommands::World&);
    static std::unique_ptr<DistrictProduction> Create(Simulation::ProductionCommands::World&);
    bool CanAddProduction(const GameCore::Unit::Instance&, Simulation::ProductionCommands::Int district, Simulation::ProductionCommands::Int& percent) const;
    bool CanStart(const Simulation::UnitCommands::Actor&, const GameCore::Unit::Commands::Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const GameCore::Unit::Commands::Command&) override;

public:
    ~DistrictProduction() override;
};

} // namespace GameCore::Unit::Commands::XP2

namespace GameCore::Unit::Commands {

struct ProjectProduction final : BaseHandler {
    Simulation::ProductionCommands::World& world;
    explicit ProjectProduction(Simulation::ProductionCommands::World&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::ProductionCommands::World&);
    static std::unique_ptr<ProjectProduction> Create(Simulation::ProductionCommands::World&);
    static Request MakeRequest(const GameCore::XP2::Unit::Commands::Manager&);
    using BaseHandler::MakeRequest;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    ~ProjectProduction() override;
};

struct WonderProduction final : BaseHandler {
    Simulation::ProductionCommands::World& world;
    explicit WonderProduction(Simulation::ProductionCommands::World&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::ProductionCommands::World&);
    static std::unique_ptr<WonderProduction> Create(Simulation::ProductionCommands::World&);
    static Request MakeRequest(const GameCore::XP2::Unit::Commands::Manager&);
    using BaseHandler::MakeRequest;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    ~WonderProduction() override;
};

struct HarvestWonder final : BaseHandler {
    Simulation::ProductionCommands::World& world;
    explicit HarvestWonder(Simulation::ProductionCommands::World&);
    static void Register(GameCore::XP2::Unit::Commands::Manager&, Simulation::ProductionCommands::World&);
    static std::unique_ptr<HarvestWonder> Create(Simulation::ProductionCommands::World&);
    static Request MakeRequest(const GameCore::XP2::Unit::Commands::Manager&);
    using BaseHandler::MakeRequest;
    bool CanStart(const Simulation::UnitCommands::Actor&, const Command&, bool, Simulation::UnitCommands::Values*) override;
    void Start(Simulation::UnitCommands::Actor&, const Command&) override;

public:
    ~HarvestWonder() override;
};

} // namespace GameCore::Unit::Commands
