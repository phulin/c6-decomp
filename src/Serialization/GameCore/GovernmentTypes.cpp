#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Government.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/GovernmentTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/GovernmentTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f190
OStream& operator<<(OStream& stream, const GameCore::GovernmentTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetGovernmentDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f1c0
IStream& operator>>(IStream& stream, GameCore::GovernmentTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::GovernmentTypes>(HashToIndex(hash, GameCore::Definitions::GetGovernmentDefinitions()));
    return stream;
}

} // namespace Serialization
