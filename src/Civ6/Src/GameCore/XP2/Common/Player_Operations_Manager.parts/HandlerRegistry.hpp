#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Player::Operations { struct HandlerEntry; }

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerOperations.h"

namespace GameCore::Player::Operations {

using HandlerRegistry = eastl::map<GameCore::Player::Operations::Types::TypeHash, GameCore::Player::Operations::HandlerEntry, eastl::less<GameCore::Player::Operations::Types::TypeHash>, eastl::allocator>;

} // namespace GameCore::Player::Operations
