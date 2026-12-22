#include "GameCore/Player/GreatPersonEarnedBoost.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

// Linux XP2 RVA 0x2b10c40
IStream& operator>>(IStream& stream, GameCore::Player::GreatPersonEarnedBoost& value) {
    int version;
    stream >> version;
    stream >> value.m_eGreatPersonClass;
    stream >> value.m_bTechBoost;
    ReadVersioned(stream, value.m_bOtherPlayers, version, 11, true);
    return stream;
}

} // namespace Serialization
