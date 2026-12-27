#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DeforestationLevel.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/DeforestationTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/DeforestationTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf76f0
OStream& operator<<(OStream& stream, const GameCore::DeforestationTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetDeforestationLevelDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf7720
IStream& operator>>(IStream& stream, GameCore::DeforestationTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::DeforestationTypes>(HashToIndex(hash, GameCore::Definitions::GetDeforestationLevelDefinitions()));
    return stream;
}

} // namespace Serialization
