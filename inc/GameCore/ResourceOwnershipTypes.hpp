#pragma once

#include "Libraries.hpp"

namespace GameCore {

enum class ResourceOwnershipTypes : int { NO_RESOURCE_OWNERSHIP = -1, RESOURCE_OWNERSHIP_OWNED = 0, RESOURCE_OWNERSHIP_IMPORTED = 1, RESOURCE_OWNERSHIP_EXPORTED = 2, NUM_RESOURCE_OWNERSHIP_TYPES = 3, };

} // namespace GameCore
