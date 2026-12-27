#include "GameCore/SharedParameters/Location0.hpp"

namespace GameCore::SharedParameters {

// Linux XP2 RVA 0x2705c50
GameCore::PlotCoord Location0::AsLocation() const {
    return kLocation0;
}

// Linux XP2 RVA 0x281acb0
void Location0::SetAsLocation(const GameCore::PlotCoord & kLocation) noexcept {
    kLocation0 = kLocation;
}

// Linux XP2 RVA 0x281fc00
GameCore::PlotCoord Location0::AsLocation0() const {
    return kLocation0;
}

// Linux XP2 RVA 0x2d9c9c0
void Location0::SetAsLocation(int iX, int iY) {
    kLocation0.x = iX;
    kLocation0.y = iY;
}

// Linux XP2 RVA 0x2da10a0
void Location0::SetAsLocation0(const GameCore::PlotCoord & kLocation) {
    kLocation0 = kLocation;
}

} // namespace GameCore::SharedParameters
