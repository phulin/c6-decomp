#pragma once
#include "Civ6/Src/GameCore/Shared/XP2/XP2_Map_Feature_Manager.h"
namespace GameCore::Map::Feature {
inline Ice::Ice()
    : m_iPlotIndex(-1), m_eIceLossEvent(static_cast<decltype(m_eIceLossEvent)>(-1)) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Map::Feature {
inline AutoVariableString Ice::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iPlotIndex=%i, m_eIceLossEvent=%i", m_iPlotIndex, m_eIceLossEvent);
    return text;
}
}
