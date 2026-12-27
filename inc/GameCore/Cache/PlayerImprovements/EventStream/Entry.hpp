#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Player/Improvements.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::PlayerImprovements::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Cache::Player::Improvements::Values m_kValues;
};

} // namespace GameCore::Cache::PlayerImprovements::EventStream
