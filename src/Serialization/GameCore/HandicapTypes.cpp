#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Difficulty.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/HandicapTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/HandicapTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f570
OStream& operator<<(OStream& stream, const GameCore::HandicapTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetDifficultyDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f5a0
IStream& operator>>(IStream& stream, GameCore::HandicapTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::HandicapTypes>(HashToIndex(hash, GameCore::Definitions::GetDifficultyDefinitions()));
    return stream;
}

} // namespace Serialization
