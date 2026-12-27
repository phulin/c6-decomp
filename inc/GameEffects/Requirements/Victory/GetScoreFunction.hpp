#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }

namespace GameEffects::Requirements::Victory {

using GetScoreFunction = std::function<unsigned int (GameCore::Player::Instance *)>;

} // namespace GameEffects::Requirements::Victory
