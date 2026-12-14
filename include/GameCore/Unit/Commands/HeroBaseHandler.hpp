#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"

namespace c6 {
struct PlayerTurnManager;
namespace heroes { struct Manager; }
namespace diplomacy { struct DiplomaticRelations; }
namespace influence { struct EnvoyOrders; }
namespace harvest { struct World; }
namespace wonders { struct World; }
namespace initialization { struct StartingGrants; struct Occupant; }
namespace found_city { struct Record; }

namespace unit_commands {
// The hero manager's world owns the live units, plots, cities and gameplay RNG.
// Bind the other managers used by enabled class commands before registration.
struct HeroCommands {
    heroes::Manager& manager;
    diplomacy::DiplomaticRelations& relations;
    influence::EnvoyOrders* envoys = nullptr;
    harvest::World* resources = nullptr;
    const wonders::World* land = nullptr;
    combat::HealthEffects* health = nullptr;
    std::map<Int, PlayerTurnManager*> turns{};
    ClanDispersal* clans = nullptr;

    // Resolved Babylon TypeProperties in collection index space.
    Int strength = 40, kill_range = 1, restore_range = 1;
    Int faith = 50, gold = 200, science = 60, culture = 50;
    struct Scaling {
        Int model = -1, parameter = 0, grievances = 0;
    };
    std::map<Hash, Scaling> properties{
        {0xbd267d77, {7, 25}}, {0x9b988476, {7, 100}}, {0x5ea3895f, {7, 30}}};
};
} // namespace unit_commands
} // namespace c6

namespace GameCore::Unit::Commands {
using c6::unit_commands::HeroCommands;
using c6::unit_commands::Actor;
using c6::unit_commands::Values;
using HeroUnit = c6::initialization::StartingUnit;
using HeroPlot = c6::Map::Plot;


class HeroBaseHandler : public GameCore::Unit::Commands::BaseHandler {
public:
    HeroBaseHandler(HeroCommands& state, std::uint32_t type);
    void Initialize();
    bool CanStart(const Actor& actor, const Command&, bool preview, Values* results) override;
    void Start(Actor& actor, const Command& command) override;
    virtual int GetCurrentScaledValue(int player, int value, bool speed) const;
    ~HeroBaseHandler() override;
protected:
    HeroCommands& state;
    c6::initialization::StartingGrants& units() const;
    HeroUnit* find(c6::initialization::Occupant) const;
    c6::movement::Player& movement(const HeroUnit&) const;
    c6::found_city::Record* city(const HeroPlot&) const;
    bool visible(const Actor&, const HeroPlot&) const;
    static bool failure(Values*, std::string_view);
    static c6::PlotCoord target(const Command&);
    template<class Handler>
    bool targets(const Handler&, const Actor&, const Command&, bool, Values*, int range) const;
    void restore(HeroUnit&) const;
    static void report(const Actor&, std::uint32_t, const HeroUnit&, c6::PlotCoord);
    void finish(Actor&, const Command&, std::uint32_t event = 0x81748a58);
    void grant(const Actor&, int yield, int amount) const;
    const HeroPlot* current(const Actor&) const;

    bool m_bRequiresFullMovement;  // 0x10
    bool m_bRequiresAnyMovement;  // 0x11
    bool m_bEndsTurn;  // 0x12
    bool m_bOneUsePerTurn;  // 0x13
    int m_iChargesRequired;  // 0x14
    int m_iMovesCost;  // 0x18
    int m_iGrievances;  // 0x1c
    int m_eProgressionModel;  // 0x20
};

} // namespace GameCore::Unit::Commands
