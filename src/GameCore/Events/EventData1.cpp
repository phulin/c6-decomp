#include "GameCore/Events/EventData1.hpp"
#include "GameCore/PlotCoordXY.inl"

namespace GameCore::Events {

// Linux XP2 RVA 0x2724670
EventData1::EventData1()
    : EventData(0x6447c33d), hSubType(0), kLocation{0, 0},
    iData1(0), iData2(0), fData1(0), fData2(0), pszMessage(nullptr) {
    // XP2 leaves iData3 and fData3 untouched.
}

} // namespace GameCore::Events
