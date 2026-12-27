#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Game/Eras.hpp"

namespace GameCore::Cache::GameEras::EventStream {

struct Entry {
    GameCore::Cache::Game::Eras::Values m_kValues;
};

} // namespace GameCore::Cache::GameEras::EventStream
