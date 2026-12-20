#include "GameCore/Barbarian/UniqueUnitClaimData.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

// Linux XP2 RVA 0x2636d80
OStream& operator<<(OStream& stream, const GameCore::Barbarian::UniqueUnitClaimData& value) {
    const int version = 3;
    stream << version;
    stream << value.m_eUnitType;
    stream << value.m_iTribeIndex;
    stream << value.m_iTurnClaimed;
    return stream;
}

// Linux XP2 RVA 0x2636dd0
IStream& operator>>(IStream& stream, GameCore::Barbarian::UniqueUnitClaimData& value) {
    int version;
    stream >> version;
    stream >> value.m_eUnitType;
    stream >> value.m_iTribeIndex;
    stream >> value.m_iTurnClaimed;
    return stream;
}

} // namespace Serialization
