#include "FAutoVariableCopy.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Stats.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Stats.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Stats = 4;

// Linux XP2 RVA 0x2a1b4b0
OStream& operator<<(OStream& stream, const GameCore::Game::Stats& value) {
    stream << CurrentVersion_Game_Stats;
    WriteIndexHashArray(stream, &value.m_aiNumUnitsConstructed.get().front(),
                        GameCore::Definitions::GetUnitDefinitions());
    stream << value.m_wondersBuilt;
    stream << value.m_TotalAlliancesFormed;
    stream << value.m_TotalEmergencyAlliancesFormed;
    stream << value.m_TotalFreeCities;
    stream << value.m_SmallestEmergencyAllianceSize;
    stream << value.m_LargestEmergencyAllianceSize;
    stream << value.m_AverageEmergencyAllianceSize;
    stream << value.m_NumUnitsKilled;
    return stream;
}

// Linux XP2 RVA 0x2a1b570
IStream& operator>>(IStream& stream, GameCore::Game::Stats& value) {
    int version;
    stream >> version;
    value.Reset();
    ReadIndexHashArray(stream, &value.m_aiNumUnitsConstructed.edit().front(),
                       GameCore::Definitions::GetUnitDefinitions());
    ReadVersioned(stream, value.m_wondersBuilt, version, 2, value.m_wondersBuilt);
    ReadVersioned(stream, value.m_TotalAlliancesFormed, version, 3, 0);
    ReadVersioned(stream, value.m_TotalEmergencyAlliancesFormed, version, 3, 0);
    ReadVersioned(stream, value.m_TotalFreeCities, version, 3, 0);
    ReadVersioned(stream, value.m_SmallestEmergencyAllianceSize, version, 3, 0);
    ReadVersioned(stream, value.m_LargestEmergencyAllianceSize, version, 3, 0);
    ReadVersioned(stream, value.m_AverageEmergencyAllianceSize, version, 3, 0.0f);
    ReadVersioned(stream, value.m_NumUnitsKilled, version, 4, 0);
    return stream;
}

} // namespace Serialization
