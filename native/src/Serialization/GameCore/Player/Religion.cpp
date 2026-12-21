#include "GameCore/Player/BeliefYield.hpp"
#include "GameCore/Player/ReligionBuildingYieldModifier.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 20;

// Linux XP2 RVA 0x2b5d020
OStream& operator<<(OStream& stream, const GameCore::Player::BeliefYield& value) {
    stream << CurrentVersion;
    stream << value.m_eBeliefYield;
    stream << value.m_eYield;
    stream << value.m_iAmount;
    stream << value.m_iPerXItems;
    stream << value.m_eDistrict;
    return stream;
}

// Linux XP2 RVA 0x2b5d100
OStream& operator<<(OStream& stream, const GameCore::Player::ReligionBuildingYieldModifier& value) {
    stream << CurrentVersion;
    stream << value.m_eYield;
    stream << value.m_iMultiplier;
    stream << value.m_bFounderOnly;
    return stream;
}

// Linux XP2 RVA 0x2b5d150
IStream& operator>>(IStream& stream, GameCore::Player::ReligionBuildingYieldModifier& value) {
    int version;
    stream >> version;
    stream >> value.m_eYield;
    stream >> value.m_iMultiplier;
    stream >> value.m_bFounderOnly;
    return stream;
}

} // namespace Serialization
