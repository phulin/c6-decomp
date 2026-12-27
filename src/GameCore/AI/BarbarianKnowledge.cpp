#include "GameCore/AI/BarbarianKnowledge.inl"
#include "AutoVariableString.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Combat/Manager.hpp"
#include "GameCore/Interfaces/ILogFile1.hpp"
#include "GameCore/Unit/Instance.hpp"
#include "au/GameCore/AI/BarbarianKnowledge.cpp.h"

namespace GameCore::AI {



// Linux XP2 RVA 0x1fff4b0
void BarbarianKnowledge::IncrementTurn() {
    m_turnsSinceObservation = int(unsigned(m_turnsSinceObservation) + 1);
}





} // namespace GameCore::AI

namespace GameCore::AI {





} // namespace GameCore::AI
