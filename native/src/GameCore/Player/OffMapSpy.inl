#pragma once

#include "GameCore/Player/OffMapSpy.hpp"
#include "Types/Vector.inl"

namespace GameCore::Player {

// Linux XP2 RVA 0x2af4a50
inline OffMapSpy::OffMapSpy()
    : m_eUnitTypeHash(0), m_iNameIndex(-1), m_iLevel(1), m_iExperiencePoints(0),
      m_iReturnTurn(0), m_aiController(UINT32_MAX),
      m_kReturnLocation(PlotCoord::INVALID_COORD, PlotCoord::INVALID_COORD),
      m_eReturnCityOwner(PlayerTypes::NO_PLAYER) {}

} // namespace GameCore::Player
