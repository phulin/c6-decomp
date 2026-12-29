#pragma once
#include "Civ6/Src/GameCore/XP2/Common/BarbarianTribe_Manager.h"
inline void GameCore::Barbarian::CampLocation::SetPlotIndex(int value) { this->m_iPlotIndex = value; }
inline int GameCore::Barbarian::CampLocation::GetPlotIndex() const { return m_iPlotIndex; }
namespace GameCore::Barbarian {
inline CampLocation::CampLocation() : m_iPlotIndex(-1) {}
}
namespace GameCore::Barbarian {
inline CampLocation::CampLocation(const CampLocation& rhs) : m_iPlotIndex(rhs.m_iPlotIndex) {}
}
namespace GameCore::Barbarian {
inline CampLocation::CampLocation(CampLocation&& rhs) : m_iPlotIndex(rhs.m_iPlotIndex) {}
}
namespace GameCore::Barbarian {
inline CampLocation& CampLocation::operator=(const CampLocation&) = default;
}
namespace GameCore::Barbarian {
inline CampLocation& CampLocation::operator=(CampLocation&&) = default;
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::Barbarian {
inline AutoVariableString CampLocation::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_iPlotIndex=%i", m_iPlotIndex);
    return text;
}
}
