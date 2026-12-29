#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotion.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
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
