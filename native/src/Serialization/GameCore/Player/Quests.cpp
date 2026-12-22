#include "GameCore/Context/Globals.hpp"
#include "Serialization/Enum.inl"
#include "GameCore/Player/Quests.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

// Linux XP2 RVA 0x2b5cbe0
IStream& operator>>(IStream& stream, GameCore::Player::Quests& value) {
    int version;
    stream >> version;
    GameCore::PlayerTypes player = GameCore::PlayerTypes::NO_PLAYER;
    EnumFromStream(stream, player);
    value.Initialize(&GameCore::Context::Globals::GetPlayer(player));
    return stream;
}

} // namespace Serialization
