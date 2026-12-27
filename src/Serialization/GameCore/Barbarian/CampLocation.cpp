#include "GameCore/Barbarian/CampLocation.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Barbarian/CampLocation.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x282d290
OStream& operator<<(OStream& stream, const GameCore::Barbarian::CampLocation& value) {
    const int version = 1;
    stream << version;
    stream << value.GetPlotIndex();
    return stream;
}

// Linux XP2 RVA 0x282d2d0
IStream& operator>>(IStream& stream, GameCore::Barbarian::CampLocation& value) {
    int version;
    stream >> version;
    int index;
    stream >> index;
    value.SetPlotIndex(index);
    return stream;
}

} // namespace Serialization
