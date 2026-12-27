#pragma once
#include "GameCore/Game/ParkData.hpp"
namespace GameCore::Game {
inline ParkData::ParkData() : m_eFounder(static_cast<PlayerTypes>(-1)), m_iTurnFounded(-1) {}
}
namespace GameCore::Game {
inline String::Basic ParkData::GetName() const { return m_szName; }
}
