#include "Types/Vector.inl"
#include "GameCore/Player/CapturedSpy.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2af4c80
CapturedSpy::CapturedSpy()
    : m_eOwningPlayer(PlayerTypes(-1)), m_eUnitTypeHash(0), m_iNameIndex(-1), m_iLevel(1),
      m_ePromotion(UnitPromotionTypes(-1)) {}

} // namespace GameCore::Player
