#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::GENERALIZEDASSIGNMENT_ALGORITHM {

// XP2 declaration 0x2d48310
xp2::Type<"GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::IntVector"> generalized_assignment(unsigned int N, unsigned int M, xp2::Type<"GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::SetupFunction"> setup, xp2::Type<"GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::ProfitFunction"> profit, xp2::Type<"GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::LookupFunction"> weight, xp2::Type<"GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::CapacityFunction"> capacity, xp2::Type<"GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::AssignFunction"> assign, xp2::Type<"GameCore::GENERALIZEDASSIGNMENT_ALGORITHM::KnapsackFunction"> singleKnapsack, unsigned int maxPasses);
} // namespace xp2::GameCore::GENERALIZEDASSIGNMENT_ALGORITHM
