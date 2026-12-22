#include "GameCore/Unit/Trade.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 2;

// Linux XP2 RVA 0x2c48500
OStream& operator<<(OStream& stream, const GameCore::Unit::Trade& value) {
    stream << CurrentVersion;
    stream << value.m_kOriginTradeCity;
    stream << value.m_kDestinationTradeCity;
    stream << value.m_vDomainPlunderImmunities;
    return stream;
}

} // namespace Serialization
