#include "GameCore/Unit/EspionageBonus.hpp"
#include "GameCore/Unit/EspionageTimeReduction.hpp"
#include "Serialization/Array.inl"

namespace Serialization {

static const int CurrentVersion = 7;

// Linux XP2 RVA 0x2c15aa0
OStream& operator<<(OStream& stream, const GameCore::Unit::EspionageBonus& value) {
    stream << CurrentVersion;
    stream << value.m_eOperationType;
    stream << value.m_bOffensive;
    stream << value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2c15af0
IStream& operator>>(IStream& stream, GameCore::Unit::EspionageBonus& value) {
    int version;
    stream >> version;
    stream >> value.m_eOperationType;
    stream >> value.m_bOffensive;
    stream >> value.m_iAmount;
    return stream;
}

// Linux XP2 RVA 0x2c15b40
OStream& operator<<(OStream& stream, const GameCore::Unit::EspionageTimeReduction& value) {
    stream << CurrentVersion;
    stream << value.m_eOperationType;
    stream << value.m_iReductionPercent;
    return stream;
}

// Linux XP2 RVA 0x2c15b80
IStream& operator>>(IStream& stream, GameCore::Unit::EspionageTimeReduction& value) {
    int version;
    stream >> version;
    stream >> value.m_eOperationType;
    stream >> value.m_iReductionPercent;
    return stream;
}

} // namespace Serialization
