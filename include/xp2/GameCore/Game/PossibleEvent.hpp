#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Game {

class PossibleEvent {
public:
    // XP2 declaration 0x2974690
    PossibleEvent();
private:
    GameCore::RandomEventTypes m_eRandomEvent;  // 0x0
    GameCore::RandomEventSeverityTypes m_eSeverity;  // 0x4
    GameCore::NamedRiverTypes m_eRiver;  // 0x8
    GameCore::NamedVolcanoTypes m_eVolcano;  // 0xc
    GameCore::FeatureTypes m_eNaturalWonderVolcano;  // 0x10
    int m_iLocationPlotIndex;  // 0x14
};

} // namespace xp2::GameCore::Game
