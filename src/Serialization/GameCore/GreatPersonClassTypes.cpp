#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GreatPersonClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/GreatPersonClassTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/GreatPersonClassTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f340
OStream& operator<<(OStream& stream, const GameCore::GreatPersonClassTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetGreatPersonClassDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f370
IStream& operator>>(IStream& stream, GameCore::GreatPersonClassTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::GreatPersonClassTypes>(HashToIndex(hash, GameCore::Definitions::GetGreatPersonClassDefinitions()));
    return stream;
}

} // namespace Serialization
