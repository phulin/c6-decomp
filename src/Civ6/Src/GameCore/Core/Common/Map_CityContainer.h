#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace GameCore::Map { class IInstance; }
namespace GameCore::Map::Plot { class CityAttributes; }
namespace GameCore::Player { class ComponentID; }
namespace GameCore { struct PlotCoord; }

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint.hpp"

namespace GameCore::Map {

class CityContainer {
protected:
    uint m_uiWidth;
    uint m_uiHeight;
    GameCore::Map::IInstance * m_pkParent;
public:
    // XP2 declaration 0x2a415f0
    CityContainer(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2a41600
    ~CityContainer();
    // XP2 declaration 0x2a41610
    void Initialize(uint uiWidth, uint uiHeight);
    // XP2 declaration 0x2a41620
    void Uninitialize();
    // XP2 declaration 0x2a41820
    void Clear();
    // XP2 declaration 0x2a41630
    GameCore::Player::ComponentID GetCity(uint uiPlotIndex) const;
    // XP2 declaration 0x2a416a0
    GameCore::Player::ComponentID GetCity(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2c8a870
    GameCore::Player::ComponentID GetCity(int iX, int iY) const;
    // XP2 declaration 0x2a41710
    GameCore::Player::ComponentID GetDistrict(uint uiPlotIndex) const;
    // XP2 declaration 0x2a41770
    GameCore::Player::ComponentID GetDistrict(const GameCore::PlotCoord & kLocation) const;
    // XP2 declaration 0x2c8a8b0
    GameCore::Player::ComponentID GetDistrict(int iX, int iY) const;
    // XP2 declaration 0x2a417d0
    const GameCore::Map::Plot::CityAttributes & GetCityAttributes(const GameCore::PlotCoord & kLocation) const;
    const GameCore::Map::Plot::CityAttributes & GetCityAttributes(int, int) const;
    // XP2 declaration 0x2a41800
    void AddCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation);
    void AddCity(const GameCore::Player::ComponentID &, int, int);
    // XP2 declaration 0x2a41810
    void RemoveCity(const GameCore::Player::ComponentID & kInfo, const GameCore::PlotCoord & kLocation);
    void RemoveCity(const GameCore::Player::ComponentID &, int, int);
};

} // namespace GameCore::Map

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"

namespace GameCore::Map {
inline GameCore::Player::ComponentID CityContainer::GetCity(int x, int y) const {
    return GetCity(PlotCoord(x, y));
}
}
namespace GameCore::Map {
inline GameCore::Player::ComponentID CityContainer::GetDistrict(int x, int y) const {
    return GetDistrict(PlotCoord(x, y));
}
}
