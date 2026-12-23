#include "GameCore/AI/MilitaryDefense.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

// Linux XP2 RVA 0x2145270
OStream& operator<<(OStream& stream, const GameCore::AI::MilitaryDefense::Assignment& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.AssignedUnit;
    stream << value.Location;
    return stream;
}

// Linux XP2 RVA 0x21452b0
IStream& operator>>(IStream& stream, GameCore::AI::MilitaryDefense::Assignment& value) {
    unsigned int version;
    stream >> version;
    stream >> value.AssignedUnit;
    stream >> value.Location;
    return stream;
}

} // namespace Serialization
