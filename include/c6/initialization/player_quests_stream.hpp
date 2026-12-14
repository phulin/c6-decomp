#pragma once

#include "c6/initialization/initialization.hpp"

namespace c6::builder { struct Player; }
namespace c6::influence { struct Player; }

namespace c6::initialization {

struct PlayerQuestsStream {
    quests::PlayerQuests& state;
    const Initializer& game;
    const influence::Player& owner;

    [[nodiscard]] const Player* GetPlayer(Id) const;
    std::ostream& WriteQuests(std::ostream&) const;
    std::istream& ReadQuests(std::istream&) const;
};

struct PlayerImprovementsStream {
    builder::Player& state;

    static std::ostream& WritePlots(std::ostream&, const std::vector<Id>&);
    static void ReadPlots(std::istream&, std::vector<Id>&);
    std::ostream& WriteImprovements(std::ostream&) const;
    std::istream& ReadImprovements(std::istream&) const;
};

} // namespace c6::initialization
