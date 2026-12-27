#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Quest.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/QuestTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/QuestTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f490
OStream& operator<<(OStream& stream, const GameCore::QuestTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetQuestDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f4c0
IStream& operator>>(IStream& stream, GameCore::QuestTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::QuestTypes>(HashToIndex(hash, GameCore::Definitions::GetQuestDefinitions()));
    return stream;
}

} // namespace Serialization
