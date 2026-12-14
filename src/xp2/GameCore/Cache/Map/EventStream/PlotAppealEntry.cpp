#include "xp2/GameCore/Cache/Map/EventStream/PlotAppealEntry.hpp"

namespace xp2::GameCore::Cache::Map::EventStream {

// XP2 pending 0x27bde60
PlotAppealEntry::PlotAppealEntry() {
    /* XP2 assembly
    0x27bde60: add    rdi,0x8
    0x27bde64: jmp    1e17870 <GameCore::Cache::Map::EventStream::PlotAppealEntryValue::PlotAppealEntryValue()@plt>
    */
    xp2::unimplemented(0x27bde60);
}

} // namespace xp2::GameCore::Cache::Map::EventStream
