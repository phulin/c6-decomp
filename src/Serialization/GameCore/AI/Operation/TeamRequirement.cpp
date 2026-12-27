#include "GameCore/AI/Operation/TeamRequirement.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/Operation/TeamRequirement.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x215bca0
IStream& operator>>(IStream& stream, GameCore::AI::Operation::TeamRequirement& value) {
    unsigned int version;
    stream >> version;
    stream >> value.UnitTagHash;
    ReadVersioned(stream, value.UnitRequirementHash, version, 2, -1);
    stream >> value.MinUnits;
    stream >> value.MaxUnits;
    stream >> value.MinPercentage;
    stream >> value.MaxPercentage;
    stream >> value.ReconsiderUntilReady;
    return stream;
}

} // namespace Serialization
