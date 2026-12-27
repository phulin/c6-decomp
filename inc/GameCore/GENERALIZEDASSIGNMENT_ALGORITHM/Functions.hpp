#pragma once

#include "Libraries.hpp"

#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/AssignFunction.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/CapacityFunction.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/IntVector.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/KnapsackFunction.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/LookupFunction.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/ProfitFunction.hpp"
#include "GameCore/GENERALIZEDASSIGNMENT_ALGORITHM/SetupFunction.hpp"
#include "uint.hpp"

namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM {

// XP2 declaration 0x2d48310
GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector generalized_assignment(uint N, uint M, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::SetupFunction setup, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::ProfitFunction profit, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::LookupFunction weight, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::CapacityFunction capacity, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::AssignFunction assign, GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::KnapsackFunction singleKnapsack, uint maxPasses);

} // namespace GameCore::GENERALIZEDASSIGNMENT_ALGORITHM
