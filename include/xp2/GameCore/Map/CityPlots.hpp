#pragma once

#include "xp2/types.hpp"

namespace xp2::GameCore::Map {

class CityPlots {
public:
    // XP2 declaration 0x2a41830
    CityPlots(GameCore::Map::IInstance * pkParent);
    // XP2 declaration 0x2a41870
    ~CityPlots();
    // XP2 declaration 0x2a41ce0
    void SetWorkingCity(GameCore::PlotCoord kLocation, const GameCore::Player::CityID & kID);
    // XP2 declaration 0x2a41da0
    GameCore::City::Instance * EditWorkingCity(GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2a41e20
    GameCore::Player::CityID GetWorkingCityID(GameCore::PlotCoord kLocation) const;
    // XP2 declaration 0x2a41f70
    void SetPurchasedByCity(GameCore::PlotCoord kLocation, const GameCore::Player::CityID & kID);
    // XP2 declaration 0x2a42040
    GameCore::City::Instance * EditPurchasedByCity(GameCore::PlotCoord kLocation);
    // XP2 declaration 0x2a42370
    void Clear(int iX, int iY);
    // XP2 declaration 0x2a423a0
    void Clear(const GameCore::Map::CityPlotArray & kPlots);
private:
    bool m_Initialized;  // 0x0
    xp2::Type<"GameCore::Player::CityID"> m_kEmpty;  // 0x8
    GameCore::Map::IInstance * m_pkParent;  // 0x10
};

} // namespace xp2::GameCore::Map
