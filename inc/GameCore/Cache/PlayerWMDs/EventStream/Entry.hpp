#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Player/WMDs.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::PlayerWMDs::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Cache::Player::WMDs::Values m_kValues;
};

} // namespace GameCore::Cache::PlayerWMDs::EventStream
