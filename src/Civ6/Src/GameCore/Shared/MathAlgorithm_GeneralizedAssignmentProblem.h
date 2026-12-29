#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM {

using IntVector = eastl::vector<int, eastl::allocator>;

} // namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM

namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM {

using ProfitFunction = std::function<unsigned int (unsigned int, unsigned int, int)>;

} // namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM

namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM {

using LookupFunction = std::function<unsigned int (unsigned int, unsigned int)>;

} // namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM

namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM {

using CapacityFunction = std::function<unsigned int (unsigned int)>;

} // namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM

namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM {

using AssignFunction = std::function<int (unsigned int, int, int, int)>;

} // namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM

namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM {

using SetupFunction = std::function<void (eastl::vector<int, eastl::allocator> &)>;

} // namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM

namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM {

using KnapsackFunction = std::function<eastl::vector<int, eastl::allocator> (eastl::vector<int, eastl::allocator>, eastl::vector<int, eastl::allocator>, unsigned int)>;

} // namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM
