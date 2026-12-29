#include "Civ6/Src/GameCore/XP2/Common/Unit_Hero.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/Unit/Hero.cpp.h"

namespace Serialization {

static const int CurrentVersion_Unit_Hero = 5;

// Linux XP2 RVA 0x2c1bb20
OStream& operator<<(OStream& stream, const GameCore::Unit::Hero& value) {
    stream << CurrentVersion_Unit_Hero;
    stream << value.m_eClass;
    stream << value.m_kOriginCityID;
    return stream;
}

// Linux XP2 RVA 0x2c1bb60
IStream& operator>>(IStream& stream, GameCore::Unit::Hero& value) {
    int version;
    stream >> version;
    stream >> value.m_eClass;
    int obsolete;
    if (version < 4) stream >> obsolete;
    if (version < 5) stream >> obsolete;
    if (version < 2) stream >> obsolete;
    if (version >= 3) stream >> value.m_kOriginCityID;
    return stream;
}

} // namespace Serialization
