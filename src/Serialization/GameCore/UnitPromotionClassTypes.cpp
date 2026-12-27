#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/UnitPromotionClass.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/UnitPromotionClassTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/UnitPromotionClassTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d502f0
OStream& operator<<(OStream& stream, const GameCore::UnitPromotionClassTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetUnitPromotionClassDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d50320
IStream& operator>>(IStream& stream, GameCore::UnitPromotionClassTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::UnitPromotionClassTypes>(HashToIndex(hash, GameCore::Definitions::GetUnitPromotionClassDefinitions()));
    return stream;
}

} // namespace Serialization
