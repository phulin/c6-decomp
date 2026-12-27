#include "GameCore/AI/Operation/TeamRequirement.hpp"
#include "GameCore/InvalidID.hpp"
#include "GameCore/AI/Operation/TeamDefinition.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/Operation/TeamDefinition.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x215bd40
OStream& operator<<(OStream& stream, const GameCore::AI::Operation::TeamDefinition& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.MinUnits;
    stream << value.MaxUnits;
    stream << value.StrengthAdvantage;
    stream << value.OngoingStrengthAdvantage;
    stream << value.SafeRallyPoint;
    stream << value.ConditionHash;
    stream << value.Requirements;
    return stream;
}

// Linux XP2 RVA 0x215bdc0
IStream& operator>>(IStream& stream, GameCore::AI::Operation::TeamDefinition& value) {
    unsigned int version;
    stream >> version;
    stream >> value.MinUnits;
    stream >> value.MaxUnits;
    stream >> value.StrengthAdvantage;
    stream >> value.OngoingStrengthAdvantage;
    stream >> value.SafeRallyPoint;
    ReadVersioned(stream, value.ConditionHash, version, 2, GameCore::INVALID_ID);
    stream >> value.Requirements;
    return stream;
}

} // namespace Serialization
