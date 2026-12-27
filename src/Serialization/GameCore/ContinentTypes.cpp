#include "GameCore/ContinentTypes.hpp"
#include "GameCore/Definition/Continent.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/ContinentTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4efd0
OStream& operator<<(OStream& stream, const GameCore::ContinentTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetContinentDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f000
IStream& operator>>(IStream& stream, GameCore::ContinentTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::ContinentTypes>(HashToIndex(hash, GameCore::Definitions::GetContinentDefinitions()));
    return stream;
}

} // namespace Serialization
