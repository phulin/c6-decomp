#include "CivTech/Libs/Math/Common/Math_FixedPointT.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "CivTech/Libs/Types/Types_BaseMath.h"

namespace GameCore {

// (conversion instantiation removed)
template TPlotCoord2<int> TPlotCoord2<int>::operator-(TPlotCoord2<int>) const;
template TPlotCoord2<FixedPointT<8>>::TPlotCoord2(FixedPointT<8>, FixedPointT<8>);
template bool TPlotCoord2<FixedPointT<8>>::operator==(const TPlotCoord2<FixedPointT<8>>&) const;

} // namespace GameCore

template GameCore::TPlotCoord2<int>::TPlotCoord2(int, int);

template bool GameCore::TPlotCoord2<int>::operator==(const GameCore::TPlotCoord2<int>&) const;
