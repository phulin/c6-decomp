#pragma once

#include "Libraries.hpp"

#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::Player::EventStream {

class PlayerInitializationEntry {
public:
    GameCore::PlayerTypes m_ePlayer;
    bool m_bState;
};

} // namespace GameCore::Cache::Player::EventStream
