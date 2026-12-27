#pragma once
#include "GameCore/Unit/Trade.hpp"
#include "GameCore/Player/CityID.hpp"
#include "GameCore/Player/Trade.hpp"
namespace GameCore::Unit {
inline Player::CityID Trade::GetLastDestinationTradeCity() const {
    return m_kDestinationTradeCity;
}
}
namespace GameCore::Unit {
inline Player::CityID Trade::GetLastOriginTradeCity() const {
    return m_kOriginTradeCity;
}
}
