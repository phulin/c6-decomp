#pragma once
#include "Civ6/Src/GameCore/XP2/Common/City_Power.h"
namespace GameCore::City {
inline GeneratedPowerSource::GeneratedPowerSource(GameCore::FixedPoint xAmount, GameCore::ResourceTypes eSource, GameCore::FixedPoint xSourceConsumed, GameCore::Player::CityID kToCity, GameCore::PlotCoord kLocation)
    : m_xAmount(xAmount), m_eSource(eSource), m_xSourceConsumed(xSourceConsumed), m_kToCity(kToCity), m_kLocation(kLocation) {}
}
namespace GameCore::City {
inline GeneratedPowerSource::GeneratedPowerSource()
    : GeneratedPowerSource(FixedPoint(0), ResourceTypes::NO_RESOURCE, FixedPoint(0), Player::CityID(), PlotCoord()) {}
}
#include "CivTech/Libs/AutoVariable/FAutoVariableString.h"
namespace GameCore::City {
inline AutoVariableString GeneratedPowerSource::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_xAmount=%d, m_eSource=%d, m_xSourceConsumed=%d, m_kToCity.GetPlayer()=%d, m_kToCity.GetID()=%d, m_kLocation=%d,%d",
        m_xAmount.AsFloat(), m_eSource, m_xSourceConsumed.AsFloat(), m_kToCity.GetPlayer(),
        m_kToCity.GetID(), m_kLocation.x, m_kLocation.y);
    return text;
}
}
