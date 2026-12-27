#pragma once

#include "Libraries.hpp"

#include "GameCore/FeatureTypes.hpp"
#include "GameCore/NamedRiverTypes.hpp"
#include "GameCore/NamedVolcanoTypes.hpp"
#include "GameCore/RandomEventSeverityTypes.hpp"
#include "GameCore/RandomEventTypes.hpp"

namespace GameCore::Game {

struct PossibleEvent {
    GameCore::RandomEventTypes m_eRandomEvent;
    GameCore::RandomEventSeverityTypes m_eSeverity;
    GameCore::NamedRiverTypes m_eRiver;
    GameCore::NamedVolcanoTypes m_eVolcano;
    GameCore::FeatureTypes m_eNaturalWonderVolcano;
    int m_iLocationPlotIndex;
    // XP2 declaration 0x2974690
    PossibleEvent();
};

} // namespace GameCore::Game
