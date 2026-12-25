#include "Types/Vector.inl"
#include "GameCore/Player/CapturedSpy.hpp"
#include "AutoVariableString.hpp"

namespace GameCore::Player {

// Linux XP2 RVA 0x2af4c80
CapturedSpy::CapturedSpy()
    : m_eOwningPlayer(PlayerTypes(-1)), m_eUnitTypeHash(0), m_iNameIndex(-1), m_iLevel(1),
      m_ePromotion(UnitPromotionTypes(-1)) {}

// Linux XP2 RVA 0x2af5290
AutoVariableString CapturedSpy::toString() const {
    AutoVariableString text;
    text.reserve(0x100);
    text.sprintf("m_eOwningPlayer=%i, m_eUnitTypeHash=%i m_iNameIndex=%i, m_iLevel=%i",
        m_eOwningPlayer, m_eUnitTypeHash, m_iNameIndex, m_iLevel);
    for (const auto & promotion : m_ePromotions) text.append_sprintf(", promotion=%i", promotion);
    return text;
}

} // namespace GameCore::Player

// Linux XP2 RVA 0x2af3cf0
AutoVariableString & operator<<(AutoVariableString & saveTo, const GameCore::Player::CapturedSpy & readFrom) {
    saveTo += readFrom.toString();
    return saveTo;
}
