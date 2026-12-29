#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordOperations.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/PlotCoordXY.inl"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.parts/TPlotCoord2.inl"
#include "au/GameCore/PlotCoord.cpp.h"

namespace GameCore {

// (conversion instantiation removed)
template TPlotCoord2<int> TPlotCoord2<int>::operator-(TPlotCoord2<int>) const;
template TPlotCoord2<FixedPointT<8>>::TPlotCoord2(FixedPointT<8>, FixedPointT<8>);
template bool TPlotCoord2<FixedPointT<8>>::operator==(const TPlotCoord2<FixedPointT<8>>&) const;

} // namespace GameCore
