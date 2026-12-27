#pragma once

#include "Libraries.hpp"

namespace GameCore::Player::Operations { struct HandlerEntry; }

#include "GameCore/Player/Operations/Types/TypeHash.hpp"

namespace GameCore::Player::Operations {

using HandlerRegistry = eastl::map<GameCore::Player::Operations::Types::TypeHash, GameCore::Player::Operations::HandlerEntry, eastl::less<GameCore::Player::Operations::Types::TypeHash>, eastl::allocator>;

} // namespace GameCore::Player::Operations
