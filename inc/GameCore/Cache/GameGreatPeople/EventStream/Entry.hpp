#pragma once

#include "Libraries.hpp"

#include "GameCore/Cache/Game/GreatPeople.hpp"

namespace GameCore::Cache::GameGreatPeople::EventStream {

class Entry {
public:
    GameCore::Cache::Game::GreatPeople::Values m_kValues;
};

} // namespace GameCore::Cache::GameGreatPeople::EventStream
