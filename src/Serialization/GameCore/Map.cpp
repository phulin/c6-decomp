#include "GameCore/Map/Feature/ExtraYield.hpp"
#include "GameCore/Map/Instance.hpp"
#include "GameCore/Map/Plot/Instance.hpp"
#include "GameCore/Map/PlotVector.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Map.cpp.h"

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

// Linux XP2 RVA 0x2dd1b00
IStream& operator>>(IStream& stream, GameCore::Map::Feature::ExtraYield& value) {
    int version;
    stream >> version;
    stream >> value.m_eYield;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2bc8800
IStream& operator>>(IStream& stream, GameCore::Map::Plot::Instance& value) {
    value.Read(stream, 6);
    return stream;
}

// Linux XP2 RVA 0x2a47240
OStream& operator<<(OStream& stream, const GameCore::Map::PlotVector& plots) {
    stream << GameCore::Map::Plot::Instance::GetSerializationVersion();
    stream << plots.size();
    for (auto it = plots.begin(); it != plots.end(); ++it)
        it->Write(stream);
    return stream;
}

// Linux XP2 RVA 0x2a472c0
IStream& operator>>(IStream& stream, GameCore::Map::PlotVector& plots) {
    int version;
    unsigned int count;
    stream >> version;
    stream >> count;
    plots.resize(count);
    for (unsigned int i = 0; i < count; ++i)
        plots[i].Read(stream, version);
    return stream;
}

} // namespace Serialization
