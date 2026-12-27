#pragma once
#include "GameCore/Map/Feature/Ice.hpp"
namespace GameCore::Map::Feature {
inline Ice::Ice()
    : m_iPlotIndex(-1), m_eIceLossEvent(static_cast<decltype(m_eIceLossEvent)>(-1)) {}
}
