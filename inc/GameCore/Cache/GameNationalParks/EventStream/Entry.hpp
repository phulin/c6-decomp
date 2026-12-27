#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Game/NationalParks.hpp"

namespace GameCore::Cache::GameNationalParks::EventStream {

class Entry {
public:
    GameCore::Cache::Game::NationalParks::Values m_kValues;
};

} // namespace GameCore::Cache::GameNationalParks::EventStream
