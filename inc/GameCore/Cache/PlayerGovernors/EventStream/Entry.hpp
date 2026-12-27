#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Player/Governors.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::PlayerGovernors::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Cache::Player::Governors::Values m_kValues;
};

} // namespace GameCore::Cache::PlayerGovernors::EventStream
