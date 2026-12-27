#pragma once

#include "Libraries.hpp"

namespace GameCore::Player { class Instance; }

#include "fastdelegate/FastDelegate1.hpp"

namespace GameEffects::Requirements {

using GetCompStompScoreFunction = fastdelegate::FastDelegate1<const GameCore::Player::Instance *, int>;

} // namespace GameEffects::Requirements
