#include "Civ6/Src/GameCore/XP2/Common/Unit_Instance.parts/HealthModifiers.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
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
