#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Game/Climate/EventStream/Command.hpp"
#include "GameCore/Cache/Game/Climate/StormUpdateData.hpp"

namespace GameCore::Cache::Game::Climate::EventStream {

class StormEntry {
public:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;
    GameCore::Cache::Game::Climate::StormUpdateData m_kValues;
};

} // namespace GameCore::Cache::Game::Climate::EventStream
