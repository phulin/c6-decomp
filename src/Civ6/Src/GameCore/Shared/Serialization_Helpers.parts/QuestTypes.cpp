#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Quest.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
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
