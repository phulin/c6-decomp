#include "GameCore/Player/OffMapSpy.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 17;

// Linux XP2 RVA 0x2aeff70
OStream& operator<<(OStream& stream, const GameCore::Player::OffMapSpy& value) {
    stream << CurrentVersion;
    stream << value.m_eUnitTypeHash;
    stream << value.m_iNameIndex;
    stream << value.m_iLevel;
    stream << value.m_iExperiencePoints;
    stream << value.m_iReturnTurn;
    stream << value.m_kReturnLocation;
    stream << value.m_eReturnCityOwner;
    stream << value.m_aiController;
    stream << value.m_ePromotions;
    stream << value.m_iOldUnitID;
    return stream;
}

} // namespace Serialization
