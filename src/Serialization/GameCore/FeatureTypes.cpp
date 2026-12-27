#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/FeatureTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/FeatureTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f120
OStream& operator<<(OStream& stream, const GameCore::FeatureTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetFeatureDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f150
IStream& operator>>(IStream& stream, GameCore::FeatureTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::FeatureTypes>(HashToIndex(hash, GameCore::Definitions::GetFeatureDefinitions()));
    return stream;
}

} // namespace Serialization
