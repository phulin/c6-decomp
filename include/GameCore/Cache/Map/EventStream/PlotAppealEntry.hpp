#pragma once

#include "GameCore/Cache/Map/EventStream/PlotAppealEntryValue.hpp"

namespace GameCore::Cache::Map::EventStream {

class PlotAppealEntry {
public:
    // XP2 declaration 0x27bde60
    PlotAppealEntry();
private:
    GameCore::Cache::Map::EventStream::Command m_eCommand;  // 0x0
    unsigned int m_uiPlotIndex;  // 0x4
    PlotAppealEntryValue m_kAppeal;  // 0x8
};

} // namespace GameCore::Cache::Map::EventStream
