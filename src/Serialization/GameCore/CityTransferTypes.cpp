#include "GameCore/CityTransferTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/CityTransferTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fd50
OStream& operator<<(OStream& stream, const GameCore::CityTransferTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d4fd80
IStream& operator>>(IStream& stream, GameCore::CityTransferTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::CityTransferTypes>(raw);
    return stream;
}

} // namespace Serialization
