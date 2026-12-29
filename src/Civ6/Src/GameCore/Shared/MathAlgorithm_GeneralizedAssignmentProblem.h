#pragma once

#include <functional>
#include <EASTL/vector.h>

namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM {

using IntVector = eastl::vector<int, eastl::allocator>;

using ProfitFunction = std::function<unsigned int (unsigned int, unsigned int, int)>;

using LookupFunction = std::function<unsigned int (unsigned int, unsigned int)>;

using CapacityFunction = std::function<unsigned int (unsigned int)>;

using AssignFunction = std::function<int (unsigned int, int, int, int)>;

using SetupFunction = std::function<void (eastl::vector<int, eastl::allocator> &)>;

using KnapsackFunction = std::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>;

} // namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.h"

namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM {

// XP2 declaration 0x2d48310
GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector generalized_assignment(uint N, uint M, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::SetupFunction setup, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::ProfitFunction profit, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::LookupFunction weight, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::CapacityFunction capacity, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::AssignFunction assign, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::KnapsackFunction singleKnapsack, uint maxPasses);

} // namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM
