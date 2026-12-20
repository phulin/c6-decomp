#include "GameCore/Barbarian/CampLocation.hpp"

// Linux XP2 RVA 0x2831cf0
void GameCore::Barbarian::CampLocation::SetPlotIndex(int value) { this->m_iPlotIndex = value; }

// Linux XP2 RVA 0x2831ce0
int GameCore::Barbarian::CampLocation::GetPlotIndex() const { return m_iPlotIndex; }
