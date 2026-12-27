#pragma once
#include "GameCore/Player/CityWithSources.hpp"
namespace GameCore::Player {
inline CityWithSources::CityWithSources()
    : m_ePlayer(PlayerTypes(-1)), m_uiID(0), m_iExpireTurn(0) {}
}
