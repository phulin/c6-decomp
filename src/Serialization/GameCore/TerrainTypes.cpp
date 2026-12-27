#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Terrain.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/TerrainTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/TerrainTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f040
OStream& operator<<(OStream& stream, const GameCore::TerrainTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetTerrainDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f070
IStream& operator>>(IStream& stream, GameCore::TerrainTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::TerrainTypes>(HashToIndex(hash, GameCore::Definitions::GetTerrainDefinitions()));
    return stream;
}

} // namespace Serialization
