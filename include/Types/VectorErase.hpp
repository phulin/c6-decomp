#pragma once

#include <vector>

namespace Simulation::Types {
template<class T>
struct Vector {
    static auto Erase(std::vector<T>& rows, std::size_t index) {
        return index < rows.size() ? rows.erase(rows.begin() + index) : rows.end();
    }
};
} // namespace Simulation::Types
