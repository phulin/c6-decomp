#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/NamedMountain.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/NamedMountainTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/NamedMountainTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf73e0
OStream& operator<<(OStream& stream, const GameCore::NamedMountainTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetNamedMountainDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf7410
IStream& operator>>(IStream& stream, GameCore::NamedMountainTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::NamedMountainTypes>(HashToIndex(hash, GameCore::Definitions::GetNamedMountainDefinitions()));
    return stream;
}

} // namespace Serialization
