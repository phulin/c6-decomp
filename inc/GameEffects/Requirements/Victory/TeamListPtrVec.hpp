#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }

namespace GameEffects::Requirements::Victory {

using TeamListPtrVec = eastl::vector<const eastl::fixed_vector<GameCore::Player::Instance *, 64, true, eastl::allocator> *, eastl::allocator>;

} // namespace GameEffects::Requirements::Victory
