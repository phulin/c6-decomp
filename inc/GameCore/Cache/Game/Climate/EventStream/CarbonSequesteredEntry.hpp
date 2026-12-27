#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Game/Climate/CarbonSequesteredUpdateData.hpp"
#include "GameCore/Cache/Game/Climate/EventStream/Command.hpp"
#include "GameCore/Game/Climate/CarbonSequestered.hpp"

namespace GameCore::Cache::Game::Climate::EventStream {

class CarbonSequesteredEntry {
public:
    GameCore::Cache::Game::Climate::EventStream::Command m_eCommand;
    GameCore::Cache::Game::Climate::CarbonSequesteredUpdateData m_kValues;
};

} // namespace GameCore::Cache::Game::Climate::EventStream
