#pragma once

#include "Libraries.hpp"

#include "GameCore/ImprovementTypes.hpp"

namespace GameCore::Cache::Game::Economic::EventStream {

struct Entry {
    int m_iPlotID;
    GameCore::ImprovementTypes eImprovement;
};

} // namespace GameCore::Cache::Game::Economic::EventStream
