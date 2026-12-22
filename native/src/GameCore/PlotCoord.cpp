#include "FixedPointT.inl"
#include "GameCore/PlotCoord.hpp"
#include "GameCore/TPlotCoord2.inl"

namespace GameCore {

// Linux XP2 RVA 0x1fcce90
PlotCoord::PlotCoord() : TPlotCoord2(INVALID_COORD, INVALID_COORD) {}

// Linux XP2 RVA 0x1fe6b30
PlotCoord::PlotCoord(int iX, int iY) : TPlotCoord2(iX, iY) {}

// Linux XP2 RVA 0x1fe4d10
PlotCoord::PlotCoord(const PlotCoord& rhs) : TPlotCoord2(rhs.x, rhs.y) {}

// Linux XP2 RVA 0x1fe2340
bool PlotCoord::IsValid() const { return x > INVALID_COORD && y > INVALID_COORD; }

// Linux XP2 RVA 0x1fe5510
void PlotCoord::SetInvalid() { x = y = INVALID_COORD; }

template TPlotCoord2<int>::operator int*();
template TPlotCoord2<int> TPlotCoord2<int>::operator-(TPlotCoord2<int>) const;
template TPlotCoord2<FixedPointT<8>>::TPlotCoord2(FixedPointT<8>, FixedPointT<8>);
template bool TPlotCoord2<FixedPointT<8>>::operator==(const TPlotCoord2<FixedPointT<8>>&) const;

} // namespace GameCore
