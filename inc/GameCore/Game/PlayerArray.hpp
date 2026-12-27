#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "Types/LinearAlloc/DefaultInline.hpp"
#include "Types/Vector.hpp"

namespace GameCore::Game {

using PlayerArray = ::Types::Vector<GameCore::PlayerTypes, ::Types::LinearAlloc::DefaultInline<GameCore::PlayerTypes, 64, 51, 0> >;

} // namespace GameCore::Game
