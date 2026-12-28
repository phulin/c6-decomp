#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/District.hpp"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/Game/Gossip/UnitImprovementBuildingData.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/Game/Gossip/UnitImprovementBuildingData.cpp.h"

namespace Serialization {

static const int CurrentVersion_Game_Gossip_UnitImprovementBuildingData = 6;

// Linux XP2 RVA 0x29b6a80
OStream& operator<<(OStream& stream, const GameCore::Game::Gossip::UnitImprovementBuildingData& value) {
    stream << CurrentVersion_Game_Gossip_UnitImprovementBuildingData;
    stream << value.eUnit;
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eImprovement), GameCore::Definitions::GetImprovementDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eBuilding), GameCore::Definitions::GetBuildingDefinitions());
    WriteIndexToHash(stream, static_cast<unsigned int>(value.eDistrict), GameCore::Definitions::GetDistrictDefinitions());
    return stream;
}

// Linux XP2 RVA 0x29b6af0
IStream& operator>>(IStream& stream, GameCore::Game::Gossip::UnitImprovementBuildingData& value) {
    int version;
    stream >> version;
    stream >> value.eUnit;
    value.eImprovement = static_cast<GameCore::ImprovementTypes>(ReadHashToIndexVersioned(
        stream, GameCore::Definitions::GetImprovementDefinitions(), version, 6, -1));
    value.eBuilding = static_cast<GameCore::BuildingTypes>(ReadHashToIndexVersioned(
        stream, GameCore::Definitions::GetBuildingDefinitions(), version, 6, -1));
    value.eDistrict = static_cast<GameCore::DistrictTypes>(ReadHashToIndexVersioned(
        stream, GameCore::Definitions::GetDistrictDefinitions(), version, 6, -1));
    if (version < 6) {
        stream >> value.eImprovement;
        stream >> value.eBuilding;
    }
    return stream;
}

} // namespace Serialization
