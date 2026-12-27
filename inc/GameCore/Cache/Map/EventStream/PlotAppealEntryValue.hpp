#pragma once

#include "Libraries.hpp"

namespace GameCore::Cache::Map::EventStream {

struct PlotAppealEntryValue {
    int m_iAppeal;
    // XP2 declaration 0x27be1d0
    PlotAppealEntryValue();
    // XP2 declaration 0x27bde70
    void Set(int iAppeal);
};

} // namespace GameCore::Cache::Map::EventStream
