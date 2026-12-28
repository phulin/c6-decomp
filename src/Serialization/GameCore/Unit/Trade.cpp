#include "GameCore/Unit/Trade.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Unit/Trade.cpp.h"

namespace Serialization {

static const int CurrentVersion_Unit_Trade = 2;

// Linux XP2 RVA 0x2c48500
OStream& operator<<(OStream& stream, const GameCore::Unit::Trade& value) {
    stream << CurrentVersion_Unit_Trade;
    stream << value.m_kOriginTradeCity;
    stream << value.m_kDestinationTradeCity;
    stream << value.m_vDomainPlunderImmunities;
    return stream;
}

// Linux XP2 RVA 0x2c48550
IStream& operator>>(IStream& stream, GameCore::Unit::Trade& value) {
    int version;
    stream >> version;
    stream >> value.m_kOriginTradeCity;
    stream >> value.m_kDestinationTradeCity;
    if (version >= 2) stream >> value.m_vDomainPlunderImmunities;
    return stream;
}

} // namespace Serialization
