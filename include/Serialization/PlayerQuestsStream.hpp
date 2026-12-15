#pragma once

#include "Simulation/Initialization/Types.hpp"
#include <iosfwd>
#include "Types/Vector.hpp"
#include <span>

namespace Simulation::Initialization { struct Initializer; }
namespace GameCore::Player { struct Quests; struct Instance; }
namespace GameCore::Player { struct Improvements; }
namespace Simulation::Influence { struct Player; }

namespace Simulation::Initialization {

struct PlayerQuestsStream {
    GameCore::Player::Quests& state;
    Initializer& game;
    const Influence::Player& owner;

    [[nodiscard]] GameCore::Player::Instance* GetPlayer(Id) const;
    std::ostream& WriteQuests(std::ostream&) const;
    std::istream& ReadQuests(std::istream&) const;
};

struct PlayerImprovementsStream {
    GameCore::Player::Improvements& state;

    static std::ostream& WritePlots(std::ostream&, std::span<const Id>);
    static void ReadPlots(std::istream&, ::Types::Vector<int, ::Types::LinearAlloc::Default<1, 0>>&);
    std::ostream& WriteImprovements(std::ostream&) const;
    std::istream& ReadImprovements(std::istream&) const;
};

} // namespace Simulation::Initialization
