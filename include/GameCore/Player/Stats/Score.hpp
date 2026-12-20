#pragma once

#include "Simulation/Score/Category.hpp"

#include <cstddef>

namespace GameCore::Player {

struct Scoring {
    const Simulation::Score::Player& player;
    Simulation::Score::Int cached_turn;
    Simulation::Score::Int cached_score;

    explicit Scoring(const Simulation::Score::Player& owner);
    ~Scoring();
    Simulation::Score::Int CalculateScore(Simulation::Score::Int turn, bool force);
    [[nodiscard]] Simulation::Score::Int GetScore(Simulation::Score::Int turn) const;
    [[nodiscard]] Simulation::Score::Int GetCategoryScore(std::size_t index) const;
    [[nodiscard]] Simulation::Score::Int GetRawScore(const Simulation::Score::LineItem& item) const;
};

} // namespace GameCore::Player
