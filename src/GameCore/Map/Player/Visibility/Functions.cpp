#include "GameCore/Map/Player/Visibility/Functions.hpp"
#include "au/GameCore/Map/Player/Visibility/Functions.cpp.h"

namespace GameCore::Map::Player::Visibility {

// Linux XP2 RVA 0x2bba950
::Serialization::OStream& operator<<(::Serialization::OStream& stream, const Instance::Layer& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2bba9c0
::Serialization::IStream& operator>>(::Serialization::IStream& stream, Instance::Layer& value) {
    value.Read(stream);
    return stream;
}

} // namespace GameCore::Map::Player::Visibility
