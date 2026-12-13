#pragma once

#if 0 // XP2 scaffold
// GameCore::Game::PossibleEvent
namespace GameCore::Game {
struct PossibleEvent {
public:
    GameCore::RandomEventTypes m_eRandomEvent;  // offset 0x0
    GameCore::RandomEventSeverityTypes m_eSeverity;  // offset 0x4
    GameCore::NamedRiverTypes m_eRiver;  // offset 0x8
    GameCore::NamedVolcanoTypes m_eVolcano;  // offset 0xc
    GameCore::FeatureTypes m_eNaturalWonderVolcano;  // offset 0x10
    int m_iLocationPlotIndex;  // offset 0x14
    // XP2 declaration 0x2974690
    PossibleEvent();
};
}
#endif // XP2 scaffold
