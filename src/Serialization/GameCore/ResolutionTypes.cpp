#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Resolution.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/ResolutionTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/ResolutionTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf75a0
OStream& operator<<(OStream& stream, const GameCore::ResolutionTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetResolutionDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf75d0
IStream& operator>>(IStream& stream, GameCore::ResolutionTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::ResolutionTypes>(HashToIndex(hash, GameCore::Definitions::GetResolutionDefinitions()));
    return stream;
}

} // namespace Serialization
