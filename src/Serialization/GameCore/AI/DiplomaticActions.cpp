#include "GameCore/AI/DiplomaticActions.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DiplomaticAction.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/FieldStreams.inl"
#include "au/Serialization/GameCore/AI/DiplomaticActions.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f6c0
OStream& operator<<(OStream& stream, const GameCore::AI::DiplomaticActions& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetDiplomaticActionDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f6f0
IStream& operator>>(IStream& stream, GameCore::AI::DiplomaticActions& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::AI::DiplomaticActions>(HashToIndex(hash, GameCore::Definitions::GetDiplomaticActionDefinitions()));
    return stream;
}

} // namespace Serialization
