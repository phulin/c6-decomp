#include "AutoVariableString.hpp"
#include "GameCore/Player/TourismLocation.hpp"
#include "au/GameCore/Player/TourismLocation.cpp.h"

namespace GameCore::Player {

// Linux XP2 RVA 0x2a81b20
AutoVariableString TourismLocation::toString() const {
    AutoVariableString text;
    text.reserve(0x20);
    text.sprintf("Plot Index: %d, Lifetime Tourism: %d", m_iPlotIndex, m_iLifetimeTourism);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2a7cf80
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::TourismLocation & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
