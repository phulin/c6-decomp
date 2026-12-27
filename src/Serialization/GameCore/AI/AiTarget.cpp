#include "GameCore/AI/AiTarget.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/AiTarget.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x21a7720
OStream& operator<<(OStream& stream, const GameCore::AI::AiTarget& value) {
    const int version = 3;
    stream << version;
    EnumToStream(stream, value.TargetType);
    stream << value.Location;
    stream << value.TargetId;
    stream << value.TargetRange;
    stream << value.TargetPriority;
    stream << value.RefreshLocation;
    stream << value.RefreshPriority;
    stream << value.IsCurrentlyVisible;
    return stream;
}

// Linux XP2 RVA 0x21a77b0
IStream& operator>>(IStream& stream, GameCore::AI::AiTarget& value) {
    int version;
    stream >> version;
    EnumFromStream(stream, value.TargetType);
    stream >> value.Location;
    stream >> value.TargetId;
    ReadVersioned(stream, value.TargetRange, version, 2, 0);
    stream >> value.TargetPriority;
    ReadVersioned(stream, value.RefreshLocation, version, 2, false);
    ReadVersioned(stream, value.RefreshPriority, version, 2, false);
    ReadVersioned(stream, value.IsCurrentlyVisible, version, 3, true);
    return stream;
}

} // namespace Serialization
