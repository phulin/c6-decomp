#include "GameCore/Map/Landmass/Container.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Landmass/Container.cpp.h"

namespace Serialization {

static const int CurrentVersion_Map_Landmass_Container = 1;

// Linux XP2 RVA 0x2ceeb30
OStream& operator<<(OStream& stream, const GameCore::Map::Landmass::Container& value) {
    stream << CurrentVersion_Map_Landmass_Container;
    stream << value.m_kLandmasses;
    return stream;
}

// Linux XP2 RVA 0x2ceeb60
IStream& operator>>(IStream& stream, GameCore::Map::Landmass::Container& value) {
    int version;
    stream >> version;
    stream >> value.m_kLandmasses;
    return stream;
}

} // namespace Serialization
