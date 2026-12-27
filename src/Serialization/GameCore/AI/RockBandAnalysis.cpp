#include "GameCore/AI/RockBandAnalysis.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/RockBandAnalysis.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2028be0
IStream& operator>>(IStream& stream, GameCore::AI::RockBandAnalysis& value) {
    unsigned int version;
    stream >> version;
    stream >> value.m_player;
    stream >> value.m_baseValue;
    stream >> value.m_location;
    value.m_district = static_cast<GameCore::DistrictTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetDistrictDefinitions()));
    value.m_improvement = static_cast<GameCore::ImprovementTypes>(ReadHashToIndex(stream, GameCore::Definitions::GetImprovementDefinitions()));
    stream >> value.m_nationalPark;
    return stream;
}

// Linux XP2 RVA 0x2028b50
OStream& operator<<(OStream& stream, const GameCore::AI::RockBandAnalysis& value) {
    const unsigned int version = 1;
    stream << version;
    stream << value.m_player;
    stream << value.m_baseValue;
    stream << value.m_location;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_district),
                     GameCore::Definitions::GetDistrictDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.m_improvement),
                     GameCore::Definitions::GetImprovementDefinitions());
    stream << value.m_nationalPark;
    return stream;
}

} // namespace Serialization
