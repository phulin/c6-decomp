#pragma once

#include "FixedPointT.hpp"

#include <initializer_list>

namespace Simulation::Test {

struct ResearchRow {
    int id;
    bool active = true;
    int cost_q8 = -256;
    std::initializer_list<int> prerequisites{};
};

// Keep the supplied order and duplicates for tests of pre-validation graph state.
template<class Game>
void SetResearchNodes(Game& game, std::initializer_list<ResearchRow> rows) {
    using Type = typename decltype(game.iteration)::value_type;
    game.nodes.clear();
    for (const auto& row : rows) {
        auto& node = game.nodes.emplace_back(Type{row.id}, row.active, FixedPointT<8>::FromRaw(row.cost_q8));
        for (int id : row.prerequisites) node.m_vPrereqs.push_back(Type{id});
    }
}

} // namespace Simulation::Test
