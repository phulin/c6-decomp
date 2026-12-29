#include "Civ6/Src/GameCore/XP2/Common/Player_Visibility_Types.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Player/Visibility/PlayerTypeCount.cpp.h"

namespace Serialization {

static const int CurrentVersion_Map_Player_Visibility_PlayerTypeCount = 6;

// Linux XP2 RVA 0x2bba610
OStream& operator<<(OStream& stream, const GameCore::Map::Player::Visibility::PlayerTypeCount& value) {
    stream << CurrentVersion_Map_Player_Visibility_PlayerTypeCount;
    EnumToStream(stream, value.ePlayer);
    stream << value.uCount;
    return stream;
}

} // namespace Serialization

namespace Serialization {

// Linux XP2 RVA 0x2bba650
IStream& operator>>(IStream& stream, GameCore::Map::Player::Visibility::PlayerTypeCount& value) {
    int version;
    stream >> version;
    EnumFromStream(stream, value.ePlayer);
    ReadVersioned(stream, value.uCount, version, 5, 0);
    return stream;
}

} // namespace Serialization
