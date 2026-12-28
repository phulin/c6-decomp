#include "GameCore/Map/Landmass/Instance.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Map/Landmass.cpp.h"

namespace Serialization {

static const int CurrentVersion_Map_Landmass = 1;

// Linux XP2 RVA 0x2d025c0
OStream& operator<<(OStream& stream, const GameCore::Map::Landmass::Instance& value) {
    stream << CurrentVersion_Map_Landmass;
    stream << value.m_iID;
    stream << value.m_iNumPlots;
    stream << value.m_bWater;
    stream << value.m_kCentroidDelta;
    return stream;
}

// Linux XP2 RVA 0x2d02620
IStream& operator>>(IStream& stream, GameCore::Map::Landmass::Instance& value) {
    int version;
    stream >> version;
    stream >> value.m_iID;
    stream >> value.m_iNumPlots;
    stream >> value.m_bWater;
    stream >> value.m_kCentroidDelta;
    return stream;
}

} // namespace Serialization
