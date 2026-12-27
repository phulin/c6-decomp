#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/GovernorTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/GovernorTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf6cb0
OStream& operator<<(OStream& stream, const GameCore::GovernorTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetGovernorDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf6ce0
IStream& operator>>(IStream& stream, GameCore::GovernorTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::GovernorTypes>(HashToIndex(hash, GameCore::Definitions::GetGovernorDefinitions()));
    return stream;
}

} // namespace Serialization
