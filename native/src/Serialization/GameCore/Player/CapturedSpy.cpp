#include "GameCore/Player/CapturedSpy.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 17;

// Linux XP2 RVA 0x2aefe20
OStream& operator<<(OStream& stream, const GameCore::Player::CapturedSpy& value) {
    stream << CurrentVersion;
    stream << value.m_eOwningPlayer;
    stream << value.m_eUnitTypeHash;
    stream << value.m_iNameIndex;
    stream << value.m_iLevel;
    stream << value.m_ePromotion;
    stream << value.m_ePromotions;
    return stream;
}

} // namespace Serialization
