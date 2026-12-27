#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::Player::EventStream {

class PlayerManagerEntry {
public:
    GameCore::PlayerTypes m_eLocalPlayer;
    GameCore::PlayerTypes m_eLocalObserver;
};

} // namespace GameCore::Cache::Player::EventStream
