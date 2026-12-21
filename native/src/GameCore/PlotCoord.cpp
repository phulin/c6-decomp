#include "GameCore/PlotCoord.hpp"
#include "GameCore/TPlotCoord2.inl"

namespace GameCore {

// Linux XP2 RVA 0x1fcce90
PlotCoord::PlotCoord() noexcept : TPlotCoord2(INVALID_COORD, INVALID_COORD) {}

// Linux XP2 RVA 0x1fe6b30
PlotCoord::PlotCoord(int iX, int iY) : TPlotCoord2(iX, iY) {}

// Linux XP2 RVA 0x1fe4d10
PlotCoord::PlotCoord(const PlotCoord& rhs) : TPlotCoord2(rhs.x, rhs.y) {}

// Linux XP2 RVA 0x1fe2340
bool PlotCoord::IsValid() const { return x > INVALID_COORD && y > INVALID_COORD; }

// Linux XP2 RVA 0x1fe5510
void PlotCoord::SetInvalid() { x = y = INVALID_COORD; }

} // namespace GameCore
