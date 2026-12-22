#include "GameCore/Player/HeroClaimData.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

// Linux XP2 RVA 0x269b5a0
IStream& operator>>(IStream& stream, GameCore::Player::HeroClaimData& value) {
    int version;
    stream >> version;
    stream >> value.m_eHeroClass;
    stream >> value.m_eClaimEra;
    stream >> value.m_iClaimTurn;
    ReadVersioned(stream, value.m_eLastAppearanceEra, version, 6, value.m_eLastAppearanceEra);
    return stream;
}

} // namespace Serialization
