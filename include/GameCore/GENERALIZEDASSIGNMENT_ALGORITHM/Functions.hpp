#pragma once

#include "XP2/Types.hpp"

#include <EASTL/vector.h>
#include <functional>

namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM {

using IntVector = eastl::vector<int>;
using ProfitFunction = std::function<unsigned int(unsigned int, unsigned int, int)>;
using LookupFunction = std::function<unsigned int(unsigned int, unsigned int)>;
using CapacityFunction = std::function<unsigned int(unsigned int)>;
using AssignFunction = std::function<int(unsigned int, int, int, int)>;
using SetupFunction = std::function<void(IntVector&)>;
using KnapsackFunction = std::function<IntVector(IntVector, IntVector, unsigned int)>;

// XP2 declaration 0x2d48310
IntVector generalized_assignment(unsigned int N, unsigned int M, SetupFunction setup,
    ProfitFunction profit, LookupFunction weight, CapacityFunction capacity,
    AssignFunction assign, KnapsackFunction singleKnapsack, unsigned int maxPasses);
} // namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM
