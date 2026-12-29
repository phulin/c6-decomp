#pragma once
#include "Civ6/Src/GameCore/Shared/SharedParameters.h"
namespace GameCore::SharedParameters {
inline GameCore::PlotCoord Location0::AsLocation() const {
    return kLocation0;
}
}
namespace GameCore::SharedParameters {
inline void Location0::SetAsLocation(const GameCore::PlotCoord & kLocation) noexcept {
    kLocation0 = kLocation;
}
}
namespace GameCore::SharedParameters {
inline GameCore::PlotCoord Location0::AsLocation0() const {
    return kLocation0;
}
}
namespace GameCore::SharedParameters {
inline void Location0::SetAsLocation(int iX, int iY) {
    kLocation0.x = iX;
    kLocation0.y = iY;
}
}
namespace GameCore::SharedParameters {
inline void Location0::SetAsLocation0(const GameCore::PlotCoord & kLocation) {
    kLocation0 = kLocation;
}
}
