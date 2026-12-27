#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Discussion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/DiscussionTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/DiscussionTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf7610
OStream& operator<<(OStream& stream, const GameCore::DiscussionTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetDiscussionDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf7640
IStream& operator>>(IStream& stream, GameCore::DiscussionTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::DiscussionTypes>(HashToIndex(hash, GameCore::Definitions::GetDiscussionDefinitions()));
    return stream;
}

} // namespace Serialization
