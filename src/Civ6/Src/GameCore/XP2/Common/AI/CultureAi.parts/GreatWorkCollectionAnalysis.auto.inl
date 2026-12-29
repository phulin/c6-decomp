#pragma once
#include "Civ6/Src/GameCore/XP2/Common/AI/CultureAi.h"
namespace GameCore::AI {
inline GreatWorkCollectionAnalysis::GreatWorkCollectionAnalysis()
    : m_building(static_cast<decltype(m_building)>(-1)), m_collectionType(static_cast<decltype(m_collectionType)>(-1)), m_collectionComplete(false), m_moveToBuilding(static_cast<decltype(m_moveToBuilding)>(-1)),
      m_neededGreatWork(static_cast<decltype(m_neededGreatWork)>(-1)), m_destinationSlot(-1), m_isInvalid(false) {}
}
