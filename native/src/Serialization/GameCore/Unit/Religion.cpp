#include "GameCore/Unit/InitiationYieldPopulation.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int InitiationYieldPopulation_CurrentVersion = 1;

// Linux XP2 RVA 0x2c43db0
OStream& operator<<(OStream& stream, const GameCore::Unit::InitiationYieldPopulation& value) {
    stream << InitiationYieldPopulation_CurrentVersion;
    stream << value.m_eYieldType;
    stream << value.m_iPopulationAmount;
    return stream;
}

// Linux XP2 RVA 0x2c43df0
IStream& operator>>(IStream& stream, GameCore::Unit::InitiationYieldPopulation& value) {
    int version;
    stream >> version;
    stream >> value.m_eYieldType;
    stream >> value.m_iPopulationAmount;
    return stream;
}

} // namespace Serialization
