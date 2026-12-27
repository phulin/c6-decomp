#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"
#include "uint.hpp"

namespace GameCore::Map::Player::Visibility {

struct PlayerTypeCount {
    GameCore::PlayerTypes ePlayer;
    uint uCount;
};

} // namespace GameCore::Map::Player::Visibility
