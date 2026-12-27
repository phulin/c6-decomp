#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Game/Climate/DroughtUpdateData.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/Command.hpp"

namespace GameCore::Cache::Game::Climate::EventStream {

class DroughtEntry {
public:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;
    GameCore::Cache::Game::Climate::DroughtUpdateData m_kValues;
};

} // namespace GameCore::Cache::Game::Climate::EventStream
