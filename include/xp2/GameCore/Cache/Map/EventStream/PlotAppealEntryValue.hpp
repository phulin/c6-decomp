#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Cache::Map::EventStream {

class PlotAppealEntryValue {
public:
    // XP2 declaration 0x27bde70
    void Set(int iAppeal);
    // XP2 declaration 0x27be1d0
    PlotAppealEntryValue();
private:
    int m_iAppeal;  // 0x0
};

} // namespace xp2::GameCore::Cache::Map::EventStream
