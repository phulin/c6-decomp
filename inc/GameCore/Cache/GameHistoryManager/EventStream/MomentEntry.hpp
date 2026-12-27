#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Game/History/Manager.hpp"
#include "GameCore/GameHistoryManager/Reflection/Moment1.hpp"

namespace GameCore::Cache::GameHistoryManager::EventStream {

class MomentEntry {
public:
    GameCore::Cache::Game::History::Manager::Moment m_kValues;
};

} // namespace GameCore::Cache::GameHistoryManager::EventStream
