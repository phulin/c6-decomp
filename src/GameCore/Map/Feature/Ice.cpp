#include "GameCore/Map/Feature/Ice.hpp"
#include "AutoVariableString.hpp"
#include "au/GameCore/Map/Feature/Ice.cpp.h"

namespace GameCore::Map::Feature {



// Linux XP2 RVA 0x2dd98e0
AutoVariableString Ice::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iPlotIndex=%i, m_eIceLossEvent=%i", m_iPlotIndex, m_eIceLossEvent);
    return text;
}

} // namespace GameCore::Map::Feature

// Linux XP2 RVA 0x2dd84e0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Map::Feature::Ice & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
