#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
namespace GameCore::City {
inline TemporaryPowerSource::TemporaryPowerSource(GameCore::FixedPoint xAmount, GameCore::ResourceTypes eSource, GameCore::Player::CityID kFromCity)
    : m_xAmount(xAmount), m_eSource(eSource), m_kFromCity(kFromCity) {}
}
namespace GameCore::City {
inline TemporaryPowerSource::TemporaryPowerSource()
    : TemporaryPowerSource(FixedPoint(0), ResourceTypes::NO_RESOURCE, Player::CityID()) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::City {
inline AutoVariableString TemporaryPowerSource::toString() const {
    AutoVariableString text;
    text.reserve(0x80);
    text.sprintf("m_xAmount=%d, m_eSource=%d, m_kFromCity.GetPlayer()=%d, m_kFromCity.GetID()=%d",
        m_xAmount.AsFloat(), m_eSource, m_kFromCity.GetPlayer(), m_kFromCity.GetID());
    return text;
}
}
