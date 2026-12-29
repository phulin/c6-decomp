#pragma once

#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"

namespace GameCore::AI {

// Linux XP2 RVA 0x20039c0
inline const GameCore::AI::CivKnowledge::CityKnowledgeList & CivKnowledge::GetKnownCities() const {
    return m_knownCities;
}

} // namespace GameCore::AI
