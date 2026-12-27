#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/NamedVolcano.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/NamedVolcanoTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/NamedVolcanoTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf74c0
OStream& operator<<(OStream& stream, const GameCore::NamedVolcanoTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetNamedVolcanoDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf74f0
IStream& operator>>(IStream& stream, GameCore::NamedVolcanoTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::NamedVolcanoTypes>(HashToIndex(hash, GameCore::Definitions::GetNamedVolcanoDefinitions()));
    return stream;
}

} // namespace Serialization
