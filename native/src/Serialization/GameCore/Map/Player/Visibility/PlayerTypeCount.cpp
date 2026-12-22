#include "GameCore/Map/Player/Visibility/PlayerTypeCount.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 6;

// Linux XP2 RVA 0x2bba610
OStream& operator<<(OStream& stream, const GameCore::Map::Player::Visibility::PlayerTypeCount& value) {
    stream << CurrentVersion;
    EnumToStream(stream, value.ePlayer);
    stream << value.uCount;
    return stream;
}

} // namespace Serialization
