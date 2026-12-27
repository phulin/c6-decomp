#include "GameCore/Map/Feature/FeatureYields.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Map/Feature/FeatureYields.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2dd1b80
IStream& operator>>(IStream& stream, GameCore::Map::Feature::FeatureYields& value) {
    int version;
    stream >> version;
    stream >> value.m_iPlotIndex;
    stream >> value.m_aExtraYields;
    return stream;
}

} // namespace Serialization
