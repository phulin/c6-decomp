#pragma once

#include "Libraries.hpp"

#include "Data/TypedVariantMap.hpp"
#include "GameCore/Cache/Game/Instance.hpp"

namespace GameCore::Cache::Game::EventStream {

class GameEntry {
public:
    GameCore::Cache::Game::Instance::Values m_kValues;
    ::Data::TypedVariantMap m_kProperties;
};

} // namespace GameCore::Cache::Game::EventStream
