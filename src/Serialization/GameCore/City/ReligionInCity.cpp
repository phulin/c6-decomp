#include "GameCore/City/ReligionInCity.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/City/ReligionInCity.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x28c2870
IStream& operator>>(IStream& stream, GameCore::City::ReligionInCity& value) {
    int version;
    stream >> version;
    stream >> value.m_eReligion;
    stream >> value.m_iFollowers;
    stream >> value.m_xPressure;
    ReadVersioned(stream, value.m_bInitiationBonusPaid, version, 4, false);
    return stream;
}

} // namespace Serialization
