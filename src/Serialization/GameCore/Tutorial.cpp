#include "GameCore/Tutorial/Instance.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/Tutorial.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2c11de0
OStream& operator<<(OStream& stream, const GameCore::Tutorial::Instance& value) {
    stream << value.m_bIsCombatWarned;
    return stream;
}

// Linux XP2 RVA 0x2c11df0
IStream& operator>>(IStream& stream, GameCore::Tutorial::Instance& value) {
    stream >> value.m_bIsCombatWarned;
    return stream;
}

} // namespace Serialization
