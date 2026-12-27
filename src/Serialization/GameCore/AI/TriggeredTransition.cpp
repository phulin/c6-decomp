#include "GameCore/AI/TriggeredTransition.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/TriggeredTransition.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2094ba0
OStream& operator<<(OStream& stream, const GameCore::AI::TriggeredTransition& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.m_nextStateName;
    stream << value.m_nextStateIndex;
    EnumToStream(stream, value.m_trigger);
    return stream;
}

// Linux XP2 RVA 0x2094bf0
IStream& operator>>(IStream& stream, GameCore::AI::TriggeredTransition& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_nextStateName;
    stream >> value.m_nextStateIndex;
    EnumFromStream(stream, value.m_trigger);
    return stream;
}

} // namespace Serialization
