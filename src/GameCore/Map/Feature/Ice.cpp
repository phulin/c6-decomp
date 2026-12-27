#include "GameCore/Map/Feature/Ice.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Map::Feature {

// Linux XP2 RVA 0x2dd9840
Ice::Ice()
    : m_iPlotIndex(-1), m_eIceLossEvent(static_cast<decltype(m_eIceLossEvent)>(-1)) {}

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
