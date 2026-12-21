#include "GameCore/Player/BasePromotion.hpp"
#include "GameCore/Player/ProposedPromotion.hpp"
#include "GameCore/Player/RandomPromotionSelection.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 22;

// Linux XP2 RVA 0x2ba18e0
OStream& operator<<(OStream& stream, const GameCore::Player::RandomPromotionSelection& value) {
    stream << CurrentVersion;
    stream << value.m_ePromotion;
    stream << value.m_iTimesSelected;
    return stream;
}

// Linux XP2 RVA 0x2ba1920
IStream& operator>>(IStream& stream, GameCore::Player::RandomPromotionSelection& value) {
    int version;
    stream >> version;
    stream >> value.m_ePromotion;
    stream >> value.m_iTimesSelected;
    return stream;
}

// Linux XP2 RVA 0x2ba1960
OStream& operator<<(OStream& stream, const GameCore::Player::ProposedPromotion& value) {
    stream << CurrentVersion;
    stream << value.m_ePromotion;
    stream << value.m_iUnitID;
    return stream;
}

// Linux XP2 RVA 0x2ba19a0
IStream& operator>>(IStream& stream, GameCore::Player::ProposedPromotion& value) {
    int version;
    stream >> version;
    stream >> value.m_ePromotion;
    stream >> value.m_iUnitID;
    return stream;
}

// Linux XP2 RVA 0x2ba19e0
OStream& operator<<(OStream& stream, const GameCore::Player::BasePromotion& value) {
    stream << CurrentVersion;
    stream << value.m_eUnit;
    stream << value.m_ePromotion;
    stream << value.m_iCount;
    return stream;
}

// Linux XP2 RVA 0x2ba1a30
IStream& operator>>(IStream& stream, GameCore::Player::BasePromotion& value) {
    int version;
    stream >> version;
    stream >> value.m_eUnit;
    stream >> value.m_ePromotion;
    stream >> value.m_iCount;
    return stream;
}

} // namespace Serialization
