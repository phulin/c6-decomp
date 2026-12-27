#include "GameCore/CommemorationTypes.hpp"
#include "GameCore/Definition/CommemorationType.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/CommemorationTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf6e40
OStream& operator<<(OStream& stream, const GameCore::CommemorationTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetCommemorationTypeDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf6e70
IStream& operator>>(IStream& stream, GameCore::CommemorationTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::CommemorationTypes>(HashToIndex(hash, GameCore::Definitions::GetCommemorationTypeDefinitions()));
    return stream;
}

} // namespace Serialization
