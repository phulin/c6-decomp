#pragma once

#include "GameCore/Player/Goody_Hut.hpp"
#include "GameCore/Map/Improvement/Yields.hpp"
#include "GameCore/Utilities/MakeHash.hpp"

#include <stdexcept>

namespace Simulation::Village {

template<class T>
T& required(T* manager) {
    if (!manager) throw std::logic_error("unbound goody hut manager");
    return *manager;
}

bool available(const GameCore::Player::Goody_Hut& hut, Int player,
               const GameCore::Map::Improvement::Yields& rules, Int id);

} // namespace Simulation::Village
