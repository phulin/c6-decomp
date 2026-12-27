#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/EraTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/EraTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4eda0
OStream& operator<<(OStream& stream, const GameCore::EraTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetEraDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4edd0
IStream& operator>>(IStream& stream, GameCore::EraTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::EraTypes>(HashToIndex(hash, GameCore::Definitions::GetEraDefinitions()));
    return stream;
}

} // namespace Serialization
