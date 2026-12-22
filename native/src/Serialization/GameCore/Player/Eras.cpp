#include "GameCore/Player/Eras.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x2aee400
OStream& operator<<(OStream& stream, const GameCore::Player::Eras& value) {
    stream << CurrentVersion;
    stream << value.m_eEra;
    stream << value.m_eGameEra;
    return stream;
}

} // namespace Serialization
