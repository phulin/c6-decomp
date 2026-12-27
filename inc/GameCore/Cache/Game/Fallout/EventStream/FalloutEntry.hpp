#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Game::Fallout::EventStream {

struct FalloutEntry {
    int m_iPlotID;
    int m_iFalloutTurnsRemaining;
    bool m_bPreventWork;
};

} // namespace GameCore::Cache::Game::Fallout::EventStream
