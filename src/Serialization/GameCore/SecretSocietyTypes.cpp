#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/SecretSocietyTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/SecretSocietyTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf6f20
OStream& operator<<(OStream& stream, const GameCore::SecretSocietyTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetSecretSocietyDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf6f50
IStream& operator>>(IStream& stream, GameCore::SecretSocietyTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::SecretSocietyTypes>(HashToIndex(hash, GameCore::Definitions::GetSecretSocietyDefinitions()));
    return stream;
}

} // namespace Serialization
