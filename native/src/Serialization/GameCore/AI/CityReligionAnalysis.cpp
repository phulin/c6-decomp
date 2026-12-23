#include "GameCore/AI/CityReligionAnalysis.hpp"
#include "Serialization/FieldStreams.inl"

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

} // namespace Serialization
