#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GreatPersonIndividual.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/GreatPersonIndividualTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/GreatPersonIndividualTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f3b0
OStream& operator<<(OStream& stream, const GameCore::GreatPersonIndividualTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetGreatPersonIndividualDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f3e0
IStream& operator>>(IStream& stream, GameCore::GreatPersonIndividualTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::GreatPersonIndividualTypes>(HashToIndex(hash, GameCore::Definitions::GetGreatPersonIndividualDefinitions()));
    return stream;
}

} // namespace Serialization
