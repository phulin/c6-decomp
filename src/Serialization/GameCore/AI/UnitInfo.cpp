#include "GameCore/AI/UnitInfo.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/UnitInfo.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x1ffcc40
OStream& operator<<(OStream& stream, const GameCore::AI::UnitInfo& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.UnitId;
    stream << value.KnownDamage;
    EnumToStream(stream, value.MilitaryFormation);
    stream << value.Location;
    stream << value.AreaId;
    stream << value.RegionId;
    stream << value.TurnsSinceObservation;
    return stream;
}

// Linux XP2 RVA 0x1ffccc0
IStream& operator>>(IStream& stream, GameCore::AI::UnitInfo& value) {
    unsigned int first;
    stream >> first;
    unsigned int version = first;
    if (version >= 1 && version <= 2) {
        stream >> value.UnitId;
    } else {
        value.UnitId = version;
        version = 0;
    }
    ReadVersioned(stream, value.KnownDamage, version, 1, 0);
    ReadVersioned(stream, value.MilitaryFormation, version, 2, GameCore::MilitaryFormationTypes(0));
    stream >> value.Location;
    stream >> value.AreaId;
    stream >> value.RegionId;
    stream >> value.TurnsSinceObservation;
    return stream;
}

} // namespace Serialization
