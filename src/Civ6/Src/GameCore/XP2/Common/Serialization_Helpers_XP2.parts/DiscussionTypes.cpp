#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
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
