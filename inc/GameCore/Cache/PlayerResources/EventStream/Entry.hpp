#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Player/Resources.hpp"
#include "GameCore/PlayerTypes.hpp"

namespace GameCore::Cache::PlayerResources::EventStream {

class Entry {
public:
    GameCore::PlayerTypes m_ePlayer;
    GameCore::Cache::Player::Resources::Values m_kValues;
};

} // namespace GameCore::Cache::PlayerResources::EventStream
