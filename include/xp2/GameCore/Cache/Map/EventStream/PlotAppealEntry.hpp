#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Map::EventStream {

class PlotAppealEntry {
public:
    // XP2 declaration 0x27bde60
    PlotAppealEntry();
private:
    GameCore::Cache::Map::EventStream::Command m_eCommand;  // 0x0
    unsigned int m_uiPlotIndex;  // 0x4
    xp2::Type<"GameCore::Cache::Map::EventStream::PlotAppealEntryValue"> m_kAppeal;  // 0x8
};

} // namespace xp2::GameCore::Cache::Map::EventStream
