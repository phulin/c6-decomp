#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/GreatWork.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/GreatWorkTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/GreatWorkTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f420
OStream& operator<<(OStream& stream, const GameCore::GreatWorkTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetGreatWorkDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f450
IStream& operator>>(IStream& stream, GameCore::GreatWorkTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::GreatWorkTypes>(HashToIndex(hash, GameCore::Definitions::GetGreatWorkDefinitions()));
    return stream;
}

} // namespace Serialization
