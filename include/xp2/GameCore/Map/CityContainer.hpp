#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map {

class CityContainer {
protected:
    CityContainer() = default;
public:
    // XP2 declaration 0x2a415f0
    CityContainer(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2a41600
    ~CityContainer();
    // XP2 declaration 0x2a41610
    void Initialize(unsigned int uiWidth, unsigned int uiHeight);
    // XP2 declaration 0x2a41620
    void Uninitialize();
    // XP2 declaration 0x2a41800
    void AddCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2a41810
    void RemoveCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation);
    // XP2 declaration 0x2a41820
    void Clear();
    // XP2 declaration 0x2c8a870
    GameCore::Player::ComponentID GetCity(int iX, int iY) const;
private:
    unsigned int m_uiWidth;  // 0x0
    unsigned int m_uiHeight;  // 0x4
    GameCore::Map::IInstance * m_pkParent;  // 0x8
};

} // namespace xp2::GameCore::Map
