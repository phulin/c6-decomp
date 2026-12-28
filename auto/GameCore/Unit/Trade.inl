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
#include "AutoVariableString.hpp"
namespace GameCore::Unit {
inline AutoVariableString Trade::toString() const {
    AutoVariableString text;
    text.reserve(0x200);
    text.sprintf("m_kOriginTradeCity.GetOwner(): %i, m_kOriginTradeCity.GetID(): %i, m_kDestinationTradeCity.GetOwner(): %i, m_kDestinationTradeCity.GetID(): %i",
        m_kOriginTradeCity.GetOwner(), m_kOriginTradeCity.GetID(),
        m_kDestinationTradeCity.GetOwner(), m_kDestinationTradeCity.GetID());
    return text;
}
}
