#pragma once
#include "Reconstruction/inc/GameCore/Map/Player/Visibility/Functions.hpp"
namespace GameCore::Map::Player::Visibility {
inline ::Serialization::OStream& operator<<(::Serialization::OStream& stream, const Instance::Layer& value) {
    value.Write(stream);
    return stream;
}
}
namespace GameCore::Map::Player::Visibility {
inline ::Serialization::IStream& operator>>(::Serialization::IStream& stream, Instance::Layer& value) {
    value.Read(stream);
    return stream;
}
}
