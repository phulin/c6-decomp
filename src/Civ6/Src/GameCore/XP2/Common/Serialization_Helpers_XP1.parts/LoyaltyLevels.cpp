#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LoyaltyLevel.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/LoyaltyLevels.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf6eb0
OStream& operator<<(OStream& stream, const GameCore::LoyaltyLevels& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetLoyaltyLevelDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf6ee0
IStream& operator>>(IStream& stream, GameCore::LoyaltyLevels& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::LoyaltyLevels>(HashToIndex(hash, GameCore::Definitions::GetLoyaltyLevelDefinitions()));
    return stream;
}

} // namespace Serialization
