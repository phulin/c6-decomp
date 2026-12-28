#include "GameCore/Map/Area/Container.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Area/Container.cpp.h"

namespace Serialization {

static const int CurrentVersion_Map_Area_Container = 1;

// Linux XP2 RVA 0x2cec530
OStream& operator<<(OStream& stream, const GameCore::Map::Area::Container& value) {
    stream << CurrentVersion_Map_Area_Container;
    stream << value.m_kAreas;
    return stream;
}

// Linux XP2 RVA 0x2cec560
IStream& operator>>(IStream& stream, GameCore::Map::Area::Container& value) {
    int version;
    stream >> version;
    stream >> value.m_kAreas;
    return stream;
}

} // namespace Serialization
