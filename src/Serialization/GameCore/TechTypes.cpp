#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/TechTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/TechTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4eef0
OStream& operator<<(OStream& stream, const GameCore::TechTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetTechnologyDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4ef20
IStream& operator>>(IStream& stream, GameCore::TechTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::TechTypes>(HashToIndex(hash, GameCore::Definitions::GetTechnologyDefinitions()));
    return stream;
}

} // namespace Serialization
