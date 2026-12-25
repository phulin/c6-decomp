#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <limits>

#include "Strategy.hpp"

namespace Policies::Heuristic {

int Board::GetDistance(int from, int to) const {
    const int size = m_width * m_height;
    if (from < 0 || to < 0 || from >= size || to >= size) return std::numeric_limits<int>::max();
    const int row = to / m_width - from / m_width;
    const auto column = [&](int plot) { return plot % m_width - plot / m_width / 2; };
    const auto length = [&](int step) { return std::max({std::abs(step), std::abs(row), std::abs(step + row)}); };
    const int step = column(to) - column(from);
    if (!m_wraps) return length(step);
    return std::min({length(step), length(step - m_width), length(step + m_width)});
}

int Board::GetNeighbors(int plot, int (&out)[6]) const {
    if (plot < 0 || plot >= m_width * m_height) return 0;
    const int x = plot % m_width, y = plot / m_width, side = y & 1;
    const int places[6][2] = {{x + 1, y}, {x + side, y + 1}, {x + side - 1, y + 1}, {x - 1, y}, {x + side - 1, y - 1}, {x + side, y - 1}};
    int count = 0;
    for (const auto& place : places) {
        int i = place[0];
        if (place[1] < 0 || place[1] >= m_height) continue;
        if (m_wraps) i = (i + m_width) % m_width;
        if (i < 0 || i >= m_width) continue;
        const int next = place[1] * m_width + i;
        if (next != plot && std::find(out, out + count, next) == out + count) out[count++] = next;
    }
    return count;
}

std::vector<int> Board::GetDisk(int plot, int radius) const {
    std::vector<int> disk{plot};
    int near[6];
    for (std::size_t i = 0; i < disk.size(); ++i) {
        if (GetDistance(plot, disk[i]) == radius) continue;
        const int count = GetNeighbors(disk[i], near);
        for (int j = 0; j < count; ++j)
            if (std::find(disk.begin(), disk.end(), near[j]) == disk.end()) disk.push_back(near[j]);
    }
    return disk;
}

int CombatDamage(int difference, int base) {
    // The game's own curve: e^(10/256) for each point of strength.
    const float exponent = static_cast<float>(difference) * (10.0f / 256.0f);
    const float damage = std::floor(static_cast<float>(base) * std::exp(exponent) + 0.5f);
    if (damage < 1) return 1;
    return damage >= 2147483648.0f ? std::numeric_limits<int>::max() : static_cast<int>(damage);
}

const Tile* FindTile(const View& view, int plot) {
    const auto& tiles = view.Known().tiles;
    return plot >= 0 && plot < static_cast<int>(tiles.size()) && tiles[plot].known ? &tiles[plot] : nullptr;
}

int CountCities(const View& view) { return static_cast<int>(view.Known().cities.size()); }

Command MoveTo(int unit, int plot) {
    Command command;
    command.kind = Command::MOVE;
    command.actor = unit;
    command.plot = plot;
    return command;
}

} // namespace Policies::Heuristic
