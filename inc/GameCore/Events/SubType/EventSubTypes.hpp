#pragma once

#include "Libraries.hpp"

namespace GameCore::Events::SubType {

enum class EventSubTypes : unsigned int { VISIBILITY = static_cast<unsigned int>(-1511087680), PILLAGED = 1362298481, COMPLETION = static_cast<unsigned int>(-860432962), COMBAT = static_cast<unsigned int>(-2108236831), DAMAGE = 516910101, UNIT = 366026264, BUILDING = static_cast<unsigned int>(-660405657), DISTRICT = 135083828, PROJECT = static_cast<unsigned int>(-284569333), PLOT = 2010226114, ADD = static_cast<unsigned int>(-1807561070), REMOVE = 1736910153, WORKED = 1684091466, UNWORKED = static_cast<unsigned int>(-1183596794), TRANSFER = 2046345331, CAPTURED = 1912258862, KILLED = 716976931, COMPLETED = static_cast<unsigned int>(-2117747330), ABORTED = static_cast<unsigned int>(-288209601), FAILED = static_cast<unsigned int>(-1853056242), WRITE = 1975535376, READ = 1362973484, };

} // namespace GameCore::Events::SubType
