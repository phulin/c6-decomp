#include "CivTech/Libs/AutoVariable/FAutoVariable.parts/FAutoVariableAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/Targets.h"
#include "CivTech/Libs/Serialization/Common/Serialization_IOStreams.parts/Enum.inl"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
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

#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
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
