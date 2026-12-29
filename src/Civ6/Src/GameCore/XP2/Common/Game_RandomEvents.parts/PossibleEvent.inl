#pragma once

#include "Civ6/Src/GameCore/XP2/Common/Game_RandomEvents.h"

namespace GameCore::Game {

// Linux XP2 RVA 0x2974690
inline PossibleEvent::PossibleEvent()
    : m_eRandomEvent(RandomEventTypes(-1)), m_eSeverity(RandomEventSeverityTypes(-1)),
      m_eRiver(NamedRiverTypes(-1)), m_eVolcano(NamedVolcanoTypes(-1)),
      m_eNaturalWonderVolcano(FeatureTypes(-1)), m_iLocationPlotIndex(-1) {}

} // namespace GameCore::Game
