#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class ProposedPromotion; }

namespace GameCore::Player {

using ProposedPromotionList = eastl::vector<GameCore::Player::ProposedPromotion, eastl::allocator>;

} // namespace GameCore::Player
