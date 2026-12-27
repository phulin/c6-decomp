#include "GameCore/PromiseTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/PromiseTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d50170
OStream& operator<<(OStream& stream, const GameCore::PromiseTypes& value) {
    const unsigned int raw = static_cast<unsigned int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d501a0
IStream& operator>>(IStream& stream, GameCore::PromiseTypes& value) {
    unsigned int raw;
    stream >> raw;
    value = static_cast<GameCore::PromiseTypes>(raw);
    return stream;
}

} // namespace Serialization
