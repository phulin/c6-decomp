#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TerrainClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/TerrainClassTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f0b0
OStream& operator<<(OStream& stream, const GameCore::TerrainClassTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetTerrainClassDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f0e0
IStream& operator>>(IStream& stream, GameCore::TerrainClassTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::TerrainClassTypes>(HashToIndex(hash, GameCore::Definitions::GetTerrainClassDefinitions()));
    return stream;
}

} // namespace Serialization
