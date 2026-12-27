#include "GameCore/Unit/HealthModifiers.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Unit/HealthModifiers.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2c24230
IStream& operator>>(IStream& stream, GameCore::Unit::HealthModifiers& value) {
    int version;
    stream >> version;
    stream >> value.m_iExtraEnemyHeal;
    stream >> value.m_iExtraNeutralHeal;
    stream >> value.m_iExtraFriendlyHeal;
    ReadVersioned(stream, value.m_bCanHealAfterAction, version, 2, false);
    return stream;
}

} // namespace Serialization
