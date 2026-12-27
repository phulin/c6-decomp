#pragma once

#include "Libraries.hpp"

namespace GameCore {

enum class DomainMask : int { DOMAIN_MASK_SEA = 1, DOMAIN_MASK_AIR = 2, DOMAIN_MASK_LAND = 4, DOMAIN_MASK_IMMOBILE = 8, DOMAIN_MASK_HOVER = 16, };

} // namespace GameCore
