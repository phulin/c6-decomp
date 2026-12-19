#pragma once

#include "XP2/Types.hpp"

#include <cstdint>

namespace Simulation::DealMessages { struct Requests; }

namespace GameCore::Diplomacy::Deal {

class Manager;

void Test(Manager&, const Simulation::DealMessages::Requests&, std::int32_t local_player);
} // namespace GameCore::Diplomacy::Deal
