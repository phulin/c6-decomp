#pragma once

#include "GameCore/Game/History/Manager.hpp"

namespace Simulation::History {

// XP2 uses the game's era and moment definitions when streaming individual records.
struct EraArchive {
    const Initialization::Initializer& game;

    [[nodiscard]] Hash IndexToHash(Id era) const;
    [[nodiscard]] Id HashToIndex(Hash key) const;
    void WriteIndexToHash(std::ostream&, Id era) const;
    std::ostream& WriteEra(std::ostream&, Id) const;
    std::istream& ReadEra(std::istream&, Id&) const;
};

struct Archive : EraArchive {
    Archive(const GameCore::Game::History::Manager&);
    const GameCore::Game::History::Manager& manager;

    std::ostream& WriteExtra(std::ostream&, const std::vector<std::pair<Hash, Id>>&) const;
    std::istream& ReadExtra(std::istream&, std::vector<std::pair<Hash, Id>>&) const;
    std::ostream& WriteMoment(std::ostream&, const GameCore::Game::History::Moment&) const;
    std::istream& ReadMoment(std::istream&, GameCore::Game::History::Moment&) const;
    std::ostream& WriteMoments(std::ostream&, const std::vector<GameCore::Game::History::Moment>&) const;
    std::istream& ReadMoments(std::istream&, std::vector<GameCore::Game::History::Moment>&) const;
};

} // namespace Simulation::History

namespace GameCore::Game::History {

std::ostream& operator<<(std::ostream&, const Manager&);
std::istream& operator>>(std::istream&, Manager&);

} // namespace GameCore::Game::History
