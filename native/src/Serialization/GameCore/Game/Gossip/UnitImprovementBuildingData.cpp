#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Gossip/UnitImprovementBuildingData.hpp"
#include "Serialization/FieldStreams.inl"

namespace Serialization {

static const int CurrentVersion = 6;

// Linux XP2 RVA 0x29b6a80
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::UnitImprovementBuildingData& value) {
    stream << CurrentVersion;
    stream << value.eUnit;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eImprovement), GameCore::Definitions::GetImprovementDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eBuilding), GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eDistrict), GameCore::Definitions::GetDistrictDefinitions());
    return stream;
}

} // namespace Serialization
