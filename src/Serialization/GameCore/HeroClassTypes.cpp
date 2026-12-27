#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/HeroClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/HeroClassTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/HeroClassTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4fa40
OStream& operator<<(OStream& stream, const GameCore::HeroClassTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetHeroClassDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4fa70
IStream& operator>>(IStream& stream, GameCore::HeroClassTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::HeroClassTypes>(HashToIndex(hash, GameCore::Definitions::GetHeroClassDefinitions()));
    return stream;
}

} // namespace Serialization
