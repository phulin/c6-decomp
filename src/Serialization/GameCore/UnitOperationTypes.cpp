#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/UnitOperation.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/UnitOperationTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/UnitOperationTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f880
OStream& operator<<(OStream& stream, const GameCore::UnitOperationTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetUnitOperationDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f8b0
IStream& operator>>(IStream& stream, GameCore::UnitOperationTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::UnitOperationTypes>(HashToIndex(hash, GameCore::Definitions::GetUnitOperationDefinitions()));
    return stream;
}

} // namespace Serialization
