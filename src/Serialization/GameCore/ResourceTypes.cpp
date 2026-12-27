#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resource.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/ResourceTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/ResourceTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4ee80
OStream& operator<<(OStream& stream, const GameCore::ResourceTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetResourceDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4eeb0
IStream& operator>>(IStream& stream, GameCore::ResourceTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::ResourceTypes>(HashToIndex(hash, GameCore::Definitions::GetResourceDefinitions()));
    return stream;
}

} // namespace Serialization
