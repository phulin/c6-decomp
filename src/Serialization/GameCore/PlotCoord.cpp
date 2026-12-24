#include "GameCore/PlotCoord.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

// Linux XP2 RVA 0x2c9af20
OStream& operator<<(OStream& stream, const GameCore::PlotCoord& value) {
    stream << value.x;
    stream << value.y;
    return stream;
}

// Linux XP2 RVA 0x2c9af50
IStream& operator>>(IStream& stream, GameCore::PlotCoord& value) {
    stream >> value.x;
    stream >> value.y;
    return stream;
}

} // namespace Serialization
