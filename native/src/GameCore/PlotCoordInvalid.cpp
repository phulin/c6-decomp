#include "GameCore/PlotCoordOperations.inl"

namespace GameCore {

// Linux XP2 RVA 0x1fcce90
PlotCoord::PlotCoord() : TPlotCoord2(INVALID_COORD, INVALID_COORD) {}

// Linux XP2 RVA 0x1fe5510
void PlotCoord::SetInvalid() { x = y = INVALID_COORD; }

} // namespace GameCore
