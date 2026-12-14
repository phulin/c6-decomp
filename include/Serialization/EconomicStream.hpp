#pragma once

#include "GameCore/Game/Economic/Manager.hpp"

namespace Simulation::TradeOperations { struct Resources; }

namespace Simulation::Monopolies {

struct Archive {
    const TradeOperations::Resources& resources;
    std::ostream& WriteSummary(std::ostream&, const GameCore::Game::Economic::ResourceMonopolySummary&) const;
    std::istream& ReadSummary(std::istream&, GameCore::Game::Economic::ResourceMonopolySummary&) const;
    std::ostream& WriteIndustry(std::ostream&, const GameCore::Game::Economic::PlayerIndustry&) const;
    std::istream& ReadIndustry(std::istream&, GameCore::Game::Economic::PlayerIndustry&) const;
    std::ostream& WriteCorporation(std::ostream&, const GameCore::Game::Economic::PlayerCorporation&) const;
    std::istream& ReadCorporation(std::istream&, GameCore::Game::Economic::PlayerCorporation&) const;

    using Counts = std::vector<std::vector<Int>>;
    std::ostream& WriteCounts(std::ostream&, const Counts&) const;
    std::istream& ReadCounts(std::istream&, Counts&) const;
    std::ostream& WriteSummaries(std::ostream&, const std::vector<GameCore::Game::Economic::ResourceMonopolySummary>&) const;
    std::istream& ReadSummaries(std::istream&, std::vector<GameCore::Game::Economic::ResourceMonopolySummary>&) const;
    std::ostream& WriteIndustries(std::ostream&, const std::vector<GameCore::Game::Economic::PlayerIndustry>&) const;
    std::istream& ReadIndustries(std::istream&, std::vector<GameCore::Game::Economic::PlayerIndustry>&) const;
    std::ostream& WriteCorporations(std::ostream&, const std::vector<GameCore::Game::Economic::PlayerCorporation>&) const;
    std::istream& ReadCorporations(std::istream&, std::vector<GameCore::Game::Economic::PlayerCorporation>&) const;
    std::ostream& WriteManager(std::ostream&, const GameCore::Game::Economic::Manager&) const;
    std::istream& ReadManager(std::istream&, GameCore::Game::Economic::Manager&) const;
};

} // namespace Simulation::Monopolies
