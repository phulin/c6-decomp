#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/NamedRiver.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/NamedRiverTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/NamedRiverTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf7450
OStream& operator<<(OStream& stream, const GameCore::NamedRiverTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetNamedRiverDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf7480
IStream& operator>>(IStream& stream, GameCore::NamedRiverTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::NamedRiverTypes>(HashToIndex(hash, GameCore::Definitions::GetNamedRiverDefinitions()));
    return stream;
}

} // namespace Serialization
