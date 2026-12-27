#include "GameCore/SharedParameters/Location1.hpp"

namespace GameCore::SharedParameters {

// Linux XP2 RVA 0x281fc10
GameCore::PlotCoord Location1::AsLocation1() const {
    return kLocation1;
}

// Linux XP2 RVA 0x2da10b0
void Location1::SetAsLocation1(const GameCore::PlotCoord& kLocation) {
    kLocation1 = kLocation;
}

} // namespace GameCore::SharedParameters
