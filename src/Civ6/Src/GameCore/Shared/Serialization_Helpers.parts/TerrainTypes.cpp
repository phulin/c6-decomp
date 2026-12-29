#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Terrain.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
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
