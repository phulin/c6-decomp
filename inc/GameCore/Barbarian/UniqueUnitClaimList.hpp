#pragma once

#include "Libraries.hpp"

namespace GameCore::Barbarian { class UniqueUnitClaimData; }

namespace GameCore::Barbarian {

using UniqueUnitClaimList = eastl::vector<GameCore::Barbarian::UniqueUnitClaimData, eastl::allocator>;

} // namespace GameCore::Barbarian
