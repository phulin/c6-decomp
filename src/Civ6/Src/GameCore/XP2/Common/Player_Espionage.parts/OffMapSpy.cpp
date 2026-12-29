#include "Reconstruction/src/GameCore/InvalidID.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/OffMapSpy.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_OffMapSpy = 17;

// Linux XP2 RVA 0x2aeff70
OStream& operator<<(OStream& stream, const GameCore::Player::OffMapSpy& value) {
    stream << CurrentVersion_Player_OffMapSpy;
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

// Linux XP2 RVA 0x2af0010
IStream& operator>>(IStream& stream, GameCore::Player::OffMapSpy& value) {
    int version;
    stream >> version;
    stream >> value.m_eUnitTypeHash;
    stream >> value.m_iNameIndex;
    stream >> value.m_iLevel;
    ReadVersioned(stream, value.m_iExperiencePoints, version, 12, 0);
    if (version <= 12) {
        GameCore::UnitPromotionTypes discarded;
        stream >> discarded;
    }
    stream >> value.m_iReturnTurn;
    stream >> value.m_kReturnLocation;
    ReadVersioned(stream, value.m_eReturnCityOwner, version, 13, static_cast<GameCore::PlayerTypes>(-1));
    ReadVersioned(stream, value.m_aiController, version, 5, GameCore::INVALID_ID);
    ReadVersioned(stream, value.m_ePromotions, version, 8, value.m_ePromotions);
    ReadVersioned(stream, value.m_iOldUnitID, version, 14, GameCore::INVALID_ID);
    return stream;
}

} // namespace Serialization
