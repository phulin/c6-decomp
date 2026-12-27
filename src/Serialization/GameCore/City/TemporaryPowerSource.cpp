#include "GameCore/City/TemporaryPowerSource.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/City/TemporaryPowerSource.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x28be0c0
IStream& operator>>(IStream& stream, GameCore::City::TemporaryPowerSource& value) {
    int version;
    stream >> version;
    stream >> value.m_xAmount;
    stream >> value.m_eSource;
    ReadVersioned(stream, value.m_kFromCity, version, 7, value.m_kFromCity);
    return stream;
}

} // namespace Serialization
