#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player { class Instance; }

namespace GameEffects::Requirements::Victory {

using TeamScore = std::tuple<const eastl::fixed_vector<GameCore::Player::Instance *, 64, true, eastl::allocator> *, int>;

} // namespace GameEffects::Requirements::Victory

namespace GameCore::Player { class Instance; }

namespace GameEffects::Requirements::Victory {

using TeamScoreVec = std::vector<std::tuple<const eastl::fixed_vector<GameCore::Player::Instance *, 64, true, eastl::allocator> *, int>, std::allocator<std::tuple<const eastl::fixed_vector<GameCore::Player::Instance *, 64, true, eastl::allocator> *, int> > >;

} // namespace GameEffects::Requirements::Victory

namespace GameCore::Player { class Instance; }

namespace GameEffects::Requirements::Victory {

using TeamListPtrVec = eastl::vector<const eastl::fixed_vector<GameCore::Player::Instance *, 64, true, eastl::allocator> *, eastl::allocator>;

} // namespace GameEffects::Requirements::Victory

namespace GameCore::Player { class Instance; }

namespace GameEffects::Requirements::Victory {

using GetScoreFunction = std::function<unsigned int (GameCore::Player::Instance *)>;

} // namespace GameEffects::Requirements::Victory
