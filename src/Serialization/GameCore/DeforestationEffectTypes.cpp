#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DeforestationEffect.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/DeforestationEffectTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/DeforestationEffectTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf7760
OStream& operator<<(OStream& stream, const GameCore::DeforestationEffectTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetDeforestationEffectDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf7790
IStream& operator>>(IStream& stream, GameCore::DeforestationEffectTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::DeforestationEffectTypes>(HashToIndex(hash, GameCore::Definitions::GetDeforestationEffectDefinitions()));
    return stream;
}

} // namespace Serialization
