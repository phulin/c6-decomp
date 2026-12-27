#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/LoyaltyLevel.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/LoyaltyLevels.hpp"
#include "Serialization/Array.inl"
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
