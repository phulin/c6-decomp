#include "GameCore/CityOperationTypes.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

// Linux XP2 RVA 0x2d50050
OStream& operator<<(OStream& stream, const GameCore::CityOperationTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d50080
IStream& operator>>(IStream& stream, GameCore::CityOperationTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::CityOperationTypes>(raw);
    return stream;
}

} // namespace Serialization
