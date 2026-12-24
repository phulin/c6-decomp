#pragma once

#include "GameCore/AI/CivKnowledge.hpp"

namespace GameCore::AI {

// Linux XP2 RVA 0x20039c0
inline const GameCore::AI::CivKnowledge::CityKnowledgeList & CivKnowledge::GetKnownCities() const {
    return m_knownCities;
}

} // namespace GameCore::AI
