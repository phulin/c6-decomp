#include "FixedPointT.inl"
#include "GameCore/AI/CityReligionAnalysis.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/CityReligionAnalysis.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x21718c0
OStream& operator<<(OStream& stream, const GameCore::AI::CityReligionAnalysis& value) {
    const int version = 4;
    stream << version;
    stream << value.CityId;
    stream << value.Location;
    stream << value.ReachableLocation;
    stream << value.ConversionScore;
    stream << value.CommittedConversionScore;
    stream << value.StrengthNeededForMajority;
    stream << value.AlreadyConverted;
    stream << value.AssignedUnits;
    return stream;
}

// Linux XP2 RVA 0x2171950
IStream& operator>>(IStream& stream, GameCore::AI::CityReligionAnalysis& value) {
    int version;
    stream >> version;
    stream >> value.CityId;
    stream >> value.Location;
    ReadVersioned(stream, value.ReachableLocation, version, 3, value.ReachableLocation);
    stream >> value.ConversionScore;
    ReadVersioned(stream, value.CommittedConversionScore, version, 4, GameCore::FixedPoint(0));
    stream >> value.StrengthNeededForMajority;
    ReadVersioned(stream, value.AlreadyConverted, version, 2, false);
    ReadVersioned(stream, value.AssignedUnits, version, 4, value.AssignedUnits);
    return stream;
}

} // namespace Serialization
