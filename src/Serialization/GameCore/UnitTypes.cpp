#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/UnitTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/UnitTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4ec50
OStream& operator<<(OStream& stream, const GameCore::UnitTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetUnitDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4ec80
IStream& operator>>(IStream& stream, GameCore::UnitTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::UnitTypes>(HashToIndex(hash, GameCore::Definitions::GetUnitDefinitions()));
    return stream;
}

} // namespace Serialization
