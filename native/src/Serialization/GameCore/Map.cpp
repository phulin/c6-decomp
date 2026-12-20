#include "GameCore/Map/Continent/Instance.hpp"
#include "GameCore/Map/Feature/ExtraYield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Landmass/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

// Linux XP2 RVA 0x2a46dd0
OStream& operator<<(OStream& stream, const GameCore::Map::Instance& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2a46ff0
IStream& operator>>(IStream& stream, GameCore::Map::Instance& value) {
    value.Read(stream);
    return stream;
}

// Linux XP2 RVA 0x2bc84b0
OStream& operator<<(OStream& stream, const GameCore::Map::Plot::Instance& value) {
    value.Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2d01750
OStream& operator<<(OStream& stream, const GameCore::Map::Continent::Instance& value) {
    const int version = 1;
    stream << version;
    stream << value.m_iID;
    stream << value.m_eContinentType;
    stream << value.m_iNumPlots;
    stream << value.m_uiFertility;
    return stream;
}

// Linux XP2 RVA 0x2d017b0
IStream& operator>>(IStream& stream, GameCore::Map::Continent::Instance& value) {
    int version;
    stream >> version;
    stream >> value.m_iID;
    stream >> value.m_eContinentType;
    stream >> value.m_iNumPlots;
    stream >> value.m_uiFertility;
    return stream;
}

// Linux XP2 RVA 0x2d025c0
OStream& operator<<(OStream& stream, const GameCore::Map::Landmass::Instance& value) {
    const int version = 1;
    stream << version;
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

// Linux XP2 RVA 0x2dd1b00
IStream& operator>>(IStream& stream, GameCore::Map::Feature::ExtraYield& value) {
    int version;
    stream >> version;
    stream >> value.m_eYield;
    stream >> value.m_iAmount;
    return stream;
}

} // namespace Serialization
