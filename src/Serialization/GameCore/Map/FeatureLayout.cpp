#include "GameCore/Map/FeatureLayout.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

// Linux XP2 RVA 0x2a42740
OStream& operator<<(OStream& stream, const GameCore::Map::FeatureLayout& value) {
    stream << value.m_uiLowestPlot;
    stream << value.m_kPlots;
    return stream;
}

// Linux XP2 RVA 0x2a42770
IStream& operator>>(IStream& stream, GameCore::Map::FeatureLayout& value) {
    stream >> value.m_uiLowestPlot;
    stream >> value.m_kPlots;
    return stream;
}

} // namespace Serialization
