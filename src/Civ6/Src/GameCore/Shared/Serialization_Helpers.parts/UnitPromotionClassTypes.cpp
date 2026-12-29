#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitPromotionClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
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
