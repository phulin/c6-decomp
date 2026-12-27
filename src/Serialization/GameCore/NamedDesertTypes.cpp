#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/NamedDesert.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/NamedDesertTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/NamedDesertTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf7370
OStream& operator<<(OStream& stream, const GameCore::NamedDesertTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetNamedDesertDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf73a0
IStream& operator>>(IStream& stream, GameCore::NamedDesertTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::NamedDesertTypes>(HashToIndex(hash, GameCore::Definitions::GetNamedDesertDefinitions()));
    return stream;
}

} // namespace Serialization
