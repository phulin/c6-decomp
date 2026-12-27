#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Happiness.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/HappinessTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/HappinessTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f810
OStream& operator<<(OStream& stream, const GameCore::HappinessTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetHappinessDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f840
IStream& operator>>(IStream& stream, GameCore::HappinessTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::HappinessTypes>(HashToIndex(hash, GameCore::Definitions::GetHappinessDefinitions()));
    return stream;
}

} // namespace Serialization
