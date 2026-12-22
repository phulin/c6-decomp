#include "FAutoVariableAccess.inl"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Stats.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 4;

// Linux XP2 RVA 0x2a1b4b0
OStream& operator<<(OStream& stream, const GameCore::Game::Stats& value) {
    stream << CurrentVersion;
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

} // namespace Serialization
