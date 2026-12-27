#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/UnitPromotion.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/UnitPromotionTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/UnitPromotionTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4ecc0
OStream& operator<<(OStream& stream, const GameCore::UnitPromotionTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetUnitPromotionDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4ecf0
IStream& operator>>(IStream& stream, GameCore::UnitPromotionTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::UnitPromotionTypes>(HashToIndex(hash, GameCore::Definitions::GetUnitPromotionDefinitions()));
    return stream;
}

} // namespace Serialization
