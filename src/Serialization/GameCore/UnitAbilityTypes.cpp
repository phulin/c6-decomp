#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/UnitAbility.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/UnitAbilityTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/UnitAbilityTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f2d0
OStream& operator<<(OStream& stream, const GameCore::UnitAbilityTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetUnitAbilityDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f300
IStream& operator>>(IStream& stream, GameCore::UnitAbilityTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::UnitAbilityTypes>(HashToIndex(hash, GameCore::Definitions::GetUnitAbilityDefinitions()));
    return stream;
}

} // namespace Serialization
