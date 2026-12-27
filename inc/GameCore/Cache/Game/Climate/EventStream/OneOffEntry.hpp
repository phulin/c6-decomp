#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Game/Climate/EventStream/Command.hpp"
#include "GameCore/Cache/Game/Climate/OneOffUpdateData.hpp"
#include "GameCore/Game/Climate/OneOff.hpp"

namespace GameCore::Cache::Game::Climate::EventStream {

class OneOffEntry {
public:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;
    GameCore::Cache::Game::Climate::OneOffUpdateData m_kValues;
};

} // namespace GameCore::Cache::Game::Climate::EventStream
