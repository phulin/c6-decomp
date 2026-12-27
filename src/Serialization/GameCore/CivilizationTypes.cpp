#include "GameCore/CivilizationTypes.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definitions/Functions.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/CivilizationTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f960
OStream& operator<<(OStream& stream, const GameCore::CivilizationTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetCivilizationDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f990
IStream& operator>>(IStream& stream, GameCore::CivilizationTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::CivilizationTypes>(HashToIndex(hash, GameCore::Definitions::GetCivilizationDefinitions()));
    return stream;
}

} // namespace Serialization
