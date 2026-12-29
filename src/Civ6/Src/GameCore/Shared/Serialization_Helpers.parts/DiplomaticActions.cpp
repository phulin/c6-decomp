#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DiplomaticAction.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Shared/Serialization_Helpers.parts/FieldStreams.inl"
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
