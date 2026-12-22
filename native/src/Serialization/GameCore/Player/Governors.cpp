#include "GameCore/Player/Governors.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 6;

// Linux XP2 RVA 0x2b09260
OStream& operator<<(OStream& stream, const GameCore::Player::Governors& value) {
    stream << CurrentVersion;
    stream << value.m_iGovernorPoints;
    stream << value.m_aPlayerGovernors;
    stream << value.m_iNeutralizedIndefinitely;
    stream << value.m_bTitleConsidered;
    stream << value.m_eFavoredGovernor;
    stream << value.m_iDiplomaticFavor;
    return stream;
}

} // namespace Serialization
