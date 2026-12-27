#pragma once
#include "GameCore/Barbarian/CampLocation.hpp"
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
