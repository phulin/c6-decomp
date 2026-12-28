#include "GameCore/Player/Eras.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Player/Eras.cpp.h"

namespace Serialization {

static const int CurrentVersion_Player_Eras = 2;

// Linux XP2 RVA 0x2aee400
OStream& operator<<(OStream& stream, const GameCore::Player::Eras& value) {
    stream << CurrentVersion_Player_Eras;
    stream << value.m_eEra;
    stream << value.m_eGameEra;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2aee450
IStream& operator>>(IStream& stream, GameCore::Player::Eras& value) {
    int version;
    stream >> version;
    stream >> value.m_eEra;
    ReadVersioned(stream, value.m_eGameEra, version, 2, static_cast<GameCore::EraTypes>(-1));
    return stream;
}

} // namespace Serialization
