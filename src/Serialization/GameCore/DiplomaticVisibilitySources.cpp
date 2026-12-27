#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/DiplomaticVisibilitySource.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/DiplomaticVisibilitySources.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/DiplomaticVisibilitySources.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f8f0
OStream& operator<<(OStream& stream, const GameCore::DiplomaticVisibilitySources& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f920
IStream& operator>>(IStream& stream, GameCore::DiplomaticVisibilitySources& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::DiplomaticVisibilitySources>(HashToIndex(hash, GameCore::Definitions::GetDiplomaticVisibilitySourceDefinitions()));
    return stream;
}

} // namespace Serialization
