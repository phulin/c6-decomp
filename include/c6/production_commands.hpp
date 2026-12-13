#pragma once

#include "c6/builder.hpp"
#include "c6/unit_commands.hpp"

namespace c6::visibility { struct Instance; }

namespace c6::production_commands {

using unit_commands::Actor;
using unit_commands::BaseHandler;
using unit_commands::Command;
using unit_commands::Hash;
using unit_commands::Int;
using unit_commands::Manager;
using unit_commands::Request;
using unit_commands::Values;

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
    builder::World& build;
    std::map<Int, Player> players{};
    std::vector<Charge> buildings{}, districts{};
    Int wonder_max_era = 0;
    std::function<bool(Int)> observer_can_see{};
    const visibility::Instance* local_visibility = nullptr;

    // Replace the initialized command slots. This binding outlives the handlers.
    void Register(Manager&);
};

struct BuildingProduction final : BaseHandler {
    World& world;
    explicit BuildingProduction(World&);
    static void Register(Manager&, World&);
    static std::unique_ptr<BuildingProduction> Create(World&);
    bool CanAddProduction(const initialization::StartingUnit&, Int building, Int& percent) const;
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::BuildingProduction
public:
    // XP2 declaration 0x2d7ef50
    virtual ~BuildingProduction();  // virtual slot 0
    // XP2 declaration 0x2d7ea10
    static GameCore::UnitCommandTypes GetCommandType();
#endif // XP2 scaffold
};

struct DistrictProduction : BaseHandler {
    World& world;
    explicit DistrictProduction(World&);
    static void Register(Manager&, World&);
    static std::unique_ptr<DistrictProduction> Create(World&);
    static Request MakeRequest(const Manager&);
    using BaseHandler::MakeRequest;
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::DistrictProduction
public:
    // XP2 declaration 0x2d805f0
    virtual ~DistrictProduction();  // virtual slot 0
#endif // XP2 scaffold
};

struct XP2DistrictProduction final : DistrictProduction {
    explicit XP2DistrictProduction(World&);
    static void Register(Manager&, World&);
    static std::unique_ptr<XP2DistrictProduction> Create(World&);
    bool CanAddProduction(const initialization::StartingUnit&, Int district, Int& percent) const;
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::XP2::DistrictProduction
public:
    // XP2 declaration 0x2d93750
    virtual ~XP2DistrictProduction();  // virtual slot 0
#endif // XP2 scaffold
};

struct ProjectProduction final : BaseHandler {
    World& world;
    explicit ProjectProduction(World&);
    static void Register(Manager&, World&);
    static std::unique_ptr<ProjectProduction> Create(World&);
    static Request MakeRequest(const Manager&);
    using BaseHandler::MakeRequest;
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::ProjectProduction
public:
    // XP2 declaration 0x2d8f8f0
    virtual ~ProjectProduction();  // virtual slot 0
#endif // XP2 scaffold
};

struct WonderProduction final : BaseHandler {
    World& world;
    explicit WonderProduction(World&);
    static void Register(Manager&, World&);
    static std::unique_ptr<WonderProduction> Create(World&);
    static Request MakeRequest(const Manager&);
    using BaseHandler::MakeRequest;
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::WonderProduction
public:
    // XP2 declaration 0x2d92750
    virtual ~WonderProduction();  // virtual slot 0
#endif // XP2 scaffold
};

struct HarvestWonder final : BaseHandler {
    World& world;
    explicit HarvestWonder(World&);
    static void Register(Manager&, World&);
    static std::unique_ptr<HarvestWonder> Create(World&);
    static Request MakeRequest(const Manager&);
    using BaseHandler::MakeRequest;
    bool CanStart(const Actor&, const Command&, bool, Values*) override;
    void Start(Actor&, const Command&) override;

#if 0 // XP2 scaffold
// GameCore::Unit::Commands::HarvestWonder
public:
    // XP2 declaration 0x2d83920
    virtual ~HarvestWonder();  // virtual slot 0
#endif // XP2 scaffold
};

} // namespace c6::production_commands
