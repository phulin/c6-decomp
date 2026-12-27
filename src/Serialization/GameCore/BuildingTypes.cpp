#include "GameCore/BuildingTypes.hpp"
#include "GameCore/Definition/Building.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/BuildingTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4ed30
OStream& operator<<(OStream& stream, const GameCore::BuildingTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetBuildingDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4ed60
IStream& operator>>(IStream& stream, GameCore::BuildingTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::BuildingTypes>(HashToIndex(hash, GameCore::Definitions::GetBuildingDefinitions()));
    return stream;
}

} // namespace Serialization
