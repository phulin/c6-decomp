#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Game/Climate/ClimateEventUpdateData.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/Command.hpp"

namespace GameCore::Cache::Game::Climate::EventStream {

class ClimateEventEntry {
public:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;
    GameCore::Cache::Game::Climate::ClimateEventUpdateData m_kValues;
};

} // namespace GameCore::Cache::Game::Climate::EventStream
