#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/RandomEvent.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/RandomEventTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/RandomEventTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf7530
OStream& operator<<(OStream& stream, const GameCore::RandomEventTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetRandomEventDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf7560
IStream& operator>>(IStream& stream, GameCore::RandomEventTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::RandomEventTypes>(HashToIndex(hash, GameCore::Definitions::GetRandomEventDefinitions()));
    return stream;
}

} // namespace Serialization
