#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Improvement.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/ImprovementTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/ImprovementTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4ee10
OStream& operator<<(OStream& stream, const GameCore::ImprovementTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetImprovementDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4ee40
IStream& operator>>(IStream& stream, GameCore::ImprovementTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::ImprovementTypes>(HashToIndex(hash, GameCore::Definitions::GetImprovementDefinitions()));
    return stream;
}

} // namespace Serialization
