#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Map.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/MapSizeTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4ef60
OStream& operator<<(OStream& stream, const GameCore::MapSizeTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetMapDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4ef90
IStream& operator>>(IStream& stream, GameCore::MapSizeTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::MapSizeTypes>(HashToIndex(hash, GameCore::Definitions::GetMapDefinitions()));
    return stream;
}

} // namespace Serialization
