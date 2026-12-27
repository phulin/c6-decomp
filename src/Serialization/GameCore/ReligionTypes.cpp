#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Religion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/ReligionTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/ReligionTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f730
OStream& operator<<(OStream& stream, const GameCore::ReligionTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetReligionDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f760
IStream& operator>>(IStream& stream, GameCore::ReligionTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::ReligionTypes>(HashToIndex(hash, GameCore::Definitions::GetReligionDefinitions()));
    return stream;
}

} // namespace Serialization
