#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Policy.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/PolicyTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/PolicyTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f200
OStream& operator<<(OStream& stream, const GameCore::PolicyTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetPolicyDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f230
IStream& operator>>(IStream& stream, GameCore::PolicyTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::PolicyTypes>(HashToIndex(hash, GameCore::Definitions::GetPolicyDefinitions()));
    return stream;
}

} // namespace Serialization
