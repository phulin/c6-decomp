#pragma once

#include "Reconstruction/inc/Libraries.hpp"

#include "Civ6/Src/GameCore/Interfaces/GameCore_PlayerComponentID.h"

namespace GameCore::UnitTrade::Reflection {

struct Variants1 {
    GameCore::Player::CityID m_kOriginTradeCity;
    GameCore::Player::CityID m_kDestinationTradeCity;
    bool operator==(const GameCore::UnitTrade::Reflection::Variants1 &) const;
};

} // namespace GameCore::UnitTrade::Reflection
