#include "GameCore/Game/HistoricalEvent.hpp"
#include "String/BasicT.inl"
#include "au/GameCore/Game/HistoricalEvent.cpp.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x2a13760
HistoricalEvent::HistoricalEvent()
    : m_eRandomEvent(RandomEventTypes::NO_RANDOM_EVENT),
      m_eRiver(NamedRiverTypes::NO_NAMED_RIVER),
      m_eVolcano(NamedVolcanoTypes::NO_NAMED_VOLCANO),
      m_eNaturalWonderVolcano(FeatureTypes::NO_FEATURE),
      m_iStartPlot(-1), m_iCurrentPlot(-1), m_eCurrentDirection(DirectionTypes::NO_DIRECTION),
      m_iStartTurn(-1), m_iEndTurn(-1), m_iTilesDamaged(0), m_iPopLost(0),
      m_iUnitsLost(0), m_iFertilityAdded(0), m_bSpread(false) {}

} // namespace GameCore::Game
