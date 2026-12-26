#pragma once

#include "GameCore/Player/ComponentID.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x1fd1080
inline uint ComponentID::GetID() const { return m_nID; }

} // namespace GameCore::Player
