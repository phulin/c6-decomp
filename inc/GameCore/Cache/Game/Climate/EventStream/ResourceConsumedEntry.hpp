#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Game/Climate/EventStream/Command.hpp"
#include "GameCore/Cache/Game/Climate/ResourceConsumedUpdateData.hpp"
#include "GameCore/Game/Climate/ResourceConsumed.hpp"

namespace GameCore::Cache::Game::Climate::EventStream {

class ResourceConsumedEntry {
public:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;
    GameCore::Cache::Game::Climate::ResourceConsumedUpdateData m_kValues;
};

} // namespace GameCore::Cache::Game::Climate::EventStream
