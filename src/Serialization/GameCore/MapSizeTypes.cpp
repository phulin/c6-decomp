#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Map.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/MapSizeTypes.hpp"
#include "Serialization/Array.inl"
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
