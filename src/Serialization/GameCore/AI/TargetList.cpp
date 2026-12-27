#include "GameCore/AI/TargetList.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/TargetList.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x21a7950
OStream& operator<<(OStream& stream, const GameCore::AI::TargetList& value) {
    const int version = 1;
    stream << version;
    stream << value.m_targets;
    return stream;
}

// Linux XP2 RVA 0x21a7990
IStream& operator>>(IStream& stream, GameCore::AI::TargetList& value) {
    int version;
    stream >> version;
    stream >> value.m_targets;
    return stream;
}

} // namespace Serialization
