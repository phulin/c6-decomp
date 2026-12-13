#pragma once

#if 0 // XP2 scaffold
// GameCore::Reporting::Event::UnitMoved
namespace GameCore::Reporting::Event {
class UnitMoved {
public:
    // XP2 declaration 0x2c439e0
    ~UnitMoved();
    // XP2 declaration 0x2d4b2d0  stock constructor
    UnitMoved(const GameCore::Player::UnitID & kID, const GameCore::PlotCoord & kLocation, bool bFromPlotVisible, bool bToPlotVisible, uint uiStateChange, const GameCore::Player::ComponentID kParent);
    // XP2 declaration 0x2c439d0  stock game-access
    const GameCore::Reporting::Event::ParameterMap & Get();
private:
    GameCore::Reporting::Event::ParameterMap m_kParameters;  // offset 0x0
};
}
#endif // XP2 scaffold
