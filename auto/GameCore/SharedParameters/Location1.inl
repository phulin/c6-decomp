#pragma once
#include "GameCore/SharedParameters/Location1.hpp"
namespace GameCore::SharedParameters {
inline GameCore::PlotCoord Location1::AsLocation1() const {
    return kLocation1;
}
}
namespace GameCore::SharedParameters {
inline void Location1::SetAsLocation1(const GameCore::PlotCoord& kLocation) {
    kLocation1 = kLocation;
}
}
