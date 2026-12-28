#pragma once
#include "GameCore/Map/Feature/Ice.hpp"
namespace GameCore::Map::Feature {
inline Ice::Ice()
    : m_iPlotIndex(-1), m_eIceLossEvent(static_cast<decltype(m_eIceLossEvent)>(-1)) {}
}
#include "AutoVariableString.hpp"
namespace GameCore::Map::Feature {
inline AutoVariableString Ice::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iPlotIndex=%i, m_eIceLossEvent=%i", m_iPlotIndex, m_eIceLossEvent);
    return text;
}
}
