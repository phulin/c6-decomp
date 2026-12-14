#pragma once

#include "Types/Vector.hpp"
#include "XP2/Types.hpp"

namespace GameCore::Unit::Movement {

struct PlotEntry {
    int index;
    explicit PlotEntry(int plot);
    bool operator==(const PlotEntry&) const = default;
};
static_assert(sizeof(PlotEntry) == 4);

} // namespace GameCore::Unit::Movement

namespace Types::LinearAlloc {
template<>
struct DefaultInlineStatic<GameCore::Unit::Movement::PlotEntry, 256, Platform::StaticHeapAllocator<51, 0>> {
private:
    // XP2 DWARF includes the allocation alignment allowance in the inline buffer.
    unsigned char m_aInlineBuffer[1040];
};
} // namespace Types::LinearAlloc

static_assert(sizeof(GameCore::Unit::Movement::PlotList) == 1064);
