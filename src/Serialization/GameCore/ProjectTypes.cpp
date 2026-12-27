#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/ProjectTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/ProjectTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f500
OStream& operator<<(OStream& stream, const GameCore::ProjectTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetProjectDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f530
IStream& operator>>(IStream& stream, GameCore::ProjectTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::ProjectTypes>(HashToIndex(hash, GameCore::Definitions::GetProjectDefinitions()));
    return stream;
}

} // namespace Serialization
