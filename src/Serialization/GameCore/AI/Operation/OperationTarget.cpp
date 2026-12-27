#include "GameCore/AI/Operation/OperationTarget.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/Operation/OperationTarget.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x215c180
OStream& operator<<(OStream& stream, const GameCore::AI::Operation::OperationTarget& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.Enemy;
    EnumToStream(stream, value.TargetType);
    stream << value.Location;
    stream << value.Rally;
    stream << value.TargetId;
    return stream;
}

// Linux XP2 RVA 0x215c1f0
IStream& operator>>(IStream& stream, GameCore::AI::Operation::OperationTarget& value) {
    unsigned int version;
    stream >> version;
    stream >> value.Enemy;
    EnumFromStream(stream, value.TargetType);
    stream >> value.Location;
    stream >> value.Rally;
    stream >> value.TargetId;
    return stream;
}

} // namespace Serialization
