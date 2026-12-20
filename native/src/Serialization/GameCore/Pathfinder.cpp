#include "GameCore/Pathfinder/ResultNode.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

// Linux XP2 RVA 0x2a53b90
OStream& operator<<(OStream& stream, const GameCore::Pathfinder::ResultNode& value) {
    const int version = 1;
    stream << version;
    stream << value.m_xData1;
    stream << value.m_iData2;
    stream << value.m_iFlags;
    stream << value.m_iX;
    stream << value.m_iY;
    return stream;
}

// Linux XP2 RVA 0x2a53bf0
IStream& operator>>(IStream& stream, GameCore::Pathfinder::ResultNode& value) {
    int version;
    stream >> version;
    stream >> value.m_xData1;
    stream >> value.m_iData2;
    stream >> value.m_iFlags;
    stream >> value.m_iX;
    stream >> value.m_iY;
    return stream;
}

} // namespace Serialization
