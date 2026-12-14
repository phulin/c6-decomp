#pragma once

#include "XP2/Types.hpp"
#include "GameCore/Unit/Commands/Handlers.hpp"

namespace GameCore::Player { struct TurnManager; }

namespace GameCore::Game {

struct HeroesManager;

struct DiplomaticRelations;

} // namespace GameCore::Game

namespace Simulation::Influence { struct EnvoyOrders; }
namespace Simulation::Harvest { struct World; }
namespace Simulation::Wonders { struct World; }
namespace Simulation::Initialization { struct StartingGrants; struct Occupant; }
namespace GameCore::City { struct Instance; }

namespace Simulation {

namespace UnitCommands {
// The hero manager's world owns the live units, plots, cities and gameplay RNG.
// Bind the other managers used by enabled class commands before registration.
struct HeroCommands {
    GameCore::Game::HeroesManager& manager;
    GameCore::Game::DiplomaticRelations& relations;
    Influence::EnvoyOrders* envoys = nullptr;
    Harvest::World* resources = nullptr;
    const Wonders::World* land = nullptr;
    Combat::HealthEffects* health = nullptr;
    std::map<Int, GameCore::Player::TurnManager*> turns{};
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
} // namespace UnitCommands
} // namespace Simulation

namespace GameCore::Unit::Commands {
using Simulation::UnitCommands::HeroCommands;
using Simulation::UnitCommands::Actor;
using Simulation::UnitCommands::Values;
using HeroUnit = GameCore::Unit::Instance;
using HeroPlot = GameCore::Map::IInstance::Plot;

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
    Simulation::Initialization::StartingGrants& units() const;
    HeroUnit* find(Simulation::Initialization::Occupant) const;
    Simulation::Movement::Player& movement(const HeroUnit&) const;
    GameCore::City::Instance* city(const HeroPlot&) const;
    bool visible(const Actor&, const HeroPlot&) const;
    static bool failure(Values*, std::string_view);
    static Simulation::PlotCoord target(const Command&);
    template<class Handler>
    bool targets(const Handler&, const Actor&, const Command&, bool, Values*, int range) const;
    void restore(HeroUnit&) const;
    static void report(const Actor&, std::uint32_t, const HeroUnit&, Simulation::PlotCoord);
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
