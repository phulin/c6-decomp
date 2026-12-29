#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/OrderTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d500b0
OStream& operator<<(OStream& stream, const GameCore::OrderTypes& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2d500e0
IStream& operator>>(IStream& stream, GameCore::OrderTypes& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::OrderTypes>(raw);
    return stream;
}

} // namespace Serialization
