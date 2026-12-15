#pragma once

#include "GameCore/Congress/Manager.hpp"

namespace Simulation::Congress {

// Native integer instructions discard the high bits before any division.
inline Int add(Int a, Int b) { return static_cast<Int>(static_cast<Hash>(a) + b); }
inline Int sub(Int a, Int b) { return static_cast<Int>(static_cast<Hash>(a) - b); }
inline Int mul(Int a, Int b) { return static_cast<Int>(static_cast<Hash>(a) * b); }

template<class T>
const T* find_definition(const std::vector<T>& definitions, Int id) {
    for (const auto& d : definitions) if (d.id == id) return &d;
    for (const auto& d : definitions) if (d.hash == static_cast<Hash>(id)) return &d;
    return nullptr;
}

} // namespace Simulation::Congress
