#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/War.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/WarTypes.hpp"
#include "Serialization/Hash.inl"
#include "au/Serialization/GameCore/WarTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d50360
OStream& operator<<(OStream& stream, const GameCore::WarTypes& value) {
    stream << ValidateHash(static_cast<uint>(value), GameCore::Definitions::GetWarDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d503a0
IStream& operator>>(IStream& stream, GameCore::WarTypes& value) {
    uint hash;
    stream >> hash;
    value = static_cast<GameCore::WarTypes>(ValidateHash(hash, GameCore::Definitions::GetWarDefinitions()));
    return stream;
}

} // namespace Serialization
