#include "GameCore/AI/UnitInfo.hpp"
#include "Serialization/Enum.inl"
#include "Serialization/FieldStreams.inl"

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

} // namespace Serialization
