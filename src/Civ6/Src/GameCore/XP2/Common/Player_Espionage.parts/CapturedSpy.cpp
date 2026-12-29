#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Espionage.h"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/CapturedSpy.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_CapturedSpy = 17;

// Linux XP2 RVA 0x2aefe20
OStream& operator<<(OStream& stream, const GameCore::Player::CapturedSpy& value) {
    stream << CurrentVersion_Player_CapturedSpy;
    stream << value.m_eOwningPlayer;
    stream << value.m_eUnitTypeHash;
    stream << value.m_iNameIndex;
    stream << value.m_iLevel;
    stream << value.m_ePromotion;
    stream << value.m_ePromotions;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2aefe90
IStream& operator>>(IStream& stream, GameCore::Player::CapturedSpy& value) {
    int version;
    stream >> version;
    stream >> value.m_eOwningPlayer;
    ReadVersioned(stream, value.m_eUnitTypeHash, version, 7, 0);
    stream >> value.m_iNameIndex;
    ReadVersioned(stream, value.m_iLevel, version, 7, 1);
    ReadVersioned(stream, value.m_ePromotion, version, 7, static_cast<GameCore::UnitPromotionTypes>(-1));
    ReadVersioned(stream, value.m_ePromotions, version, 8, value.m_ePromotions);
    return stream;
}

} // namespace Serialization
