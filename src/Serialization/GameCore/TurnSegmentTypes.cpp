#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/TurnSegment.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/TurnSegmentTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/TurnSegmentTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f9d0
OStream& operator<<(OStream& stream, const GameCore::TurnSegmentTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetTurnSegmentDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4fa00
IStream& operator>>(IStream& stream, GameCore::TurnSegmentTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::TurnSegmentTypes>(HashToIndex(hash, GameCore::Definitions::GetTurnSegmentDefinitions()));
    return stream;
}

} // namespace Serialization
