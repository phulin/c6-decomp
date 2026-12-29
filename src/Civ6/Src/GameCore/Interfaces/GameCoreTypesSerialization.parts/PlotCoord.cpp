#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/PlotCoord.cpp.h"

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
