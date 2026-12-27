#pragma once

#include "Libraries.hpp"

#include "uint.hpp"

namespace GameCore {

enum class WarTypes : uint { NO_WAR = static_cast<uint>(-1), SURPRISE_WAR = 1133958949, FORMAL_WAR = 1941490022, HOLY_WAR = 166064814, RECONQUEST_WAR = 1970445516, LIBERATION_WAR = static_cast<uint>(-566258), DEFENSIVE_PACT = static_cast<uint>(-82274681), JOINT_WAR = 490727785, SUZERAIN_WAR = 1348783716, PROTECTORATE_WAR = 290135188, COLONIAL_WAR = 567508968, TERRITORIAL_WAR = 1167699519, GOLDEN_AGE_WAR = static_cast<uint>(-682098451), EMERGENCY_WAR = 32824901, WAR_OF_RETRIBUTION = 954940652, IDEOLOGICAL_WAR = static_cast<uint>(-1420171028), };

} // namespace GameCore
