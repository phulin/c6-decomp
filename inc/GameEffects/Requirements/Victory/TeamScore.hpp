#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }

namespace GameEffects::Requirements::Victory {

using TeamScore = std::tuple<const eastl::fixed_vector<GameCore::Player::Instance *, 64, true, eastl::allocator> *, int>;

} // namespace GameEffects::Requirements::Victory
