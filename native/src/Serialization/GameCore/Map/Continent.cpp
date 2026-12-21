#include "GameCore/Map/Continent/Instance.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 1;

// Linux XP2 RVA 0x2d01750
OStream& operator<<(OStream& stream, const GameCore::Map::Continent::Instance& value) {
    stream << CurrentVersion;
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

} // namespace Serialization
