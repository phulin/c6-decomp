#include "Civ6/Src/GameCore/XP2/Common/AI/CivKnowledge.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/DistrictDefenses.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x1ffcd90
OStream& operator<<(OStream& stream, const GameCore::AI::DistrictDefenses& value) {
    const unsigned int version = 2;
    stream << version;
    stream << value.DistrictId;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.District),
                     GameCore::Definitions::GetDistrictDefinitions());
    stream << value.Location;
    stream << value.GarrisonDefense;
    stream << value.OuterDefense;
    stream << value.AttackStrength;
    return stream;
}

// Linux XP2 RVA 0x1ffce10
IStream& operator>>(IStream& stream, GameCore::AI::DistrictDefenses& value) {
    unsigned int version;
    stream >> version;
    stream >> value.DistrictId;
    value.District = static_cast<GameCore::DistrictTypes>(
        ReadHashToIndex(stream, GameCore::Definitions::GetDistrictDefinitions()));
    ReadVersioned(stream, value.Location, version, 2, GameCore::PlotCoord{});
    stream >> value.GarrisonDefense;
    stream >> value.OuterDefense;
    stream >> value.AttackStrength;
    return stream;
}

} // namespace Serialization
