#include "GameCore/Unit/HealthReligionModifiers.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Unit/HealthReligionModifiers.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2c24300
IStream& operator>>(IStream& stream, GameCore::Unit::HealthReligionModifiers& value) {
    int version;
    stream >> version;
    stream >> value.m_iExtraEnemyHealReligion;
    stream >> value.m_iExtraNeutralHealReligion;
    stream >> value.m_iExtraFriendlyHealReligion;
    ReadVersioned(stream, value.m_bCanHealAfterActionReligion, version, 1, false);
    return stream;
}

} // namespace Serialization
