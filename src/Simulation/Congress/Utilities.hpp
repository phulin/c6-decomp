#pragma once

#include "GameCore/Congress/Manager.hpp"

namespace Simulation::Congress {

// Native integer instructions discard the high bits before any division.
Int add(Int a, Int b);
Int sub(Int a, Int b);
Int mul(Int a, Int b);

template<class T>
const T* find_definition(const std::vector<T>& definitions, Int id) {
    for (const auto& d : definitions) if (d.id == id) return &d;
    for (const auto& d : definitions) if (d.hash == static_cast<Hash>(id)) return &d;
    return nullptr;
}

} // namespace Simulation::Congress
