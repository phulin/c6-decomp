#pragma once
#include "GameCore/Player/CapturedSpy.hpp"
namespace GameCore::Player {
inline CapturedSpy::CapturedSpy()
    : m_eOwningPlayer(PlayerTypes(-1)), m_eUnitTypeHash(0), m_iNameIndex(-1), m_iLevel(1),
      m_ePromotion(UnitPromotionTypes(-1)) {}
}
