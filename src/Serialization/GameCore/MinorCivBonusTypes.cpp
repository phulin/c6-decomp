#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/MinorCivBonus.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/MinorCivBonusTypes.hpp"
#include "Serialization/Array.inl"
#include "au/Serialization/GameCore/MinorCivBonusTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf77d0
OStream& operator<<(OStream& stream, const GameCore::MinorCivBonusTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetMinorCivBonusDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf7800
IStream& operator>>(IStream& stream, GameCore::MinorCivBonusTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::MinorCivBonusTypes>(HashToIndex(hash, GameCore::Definitions::GetMinorCivBonusDefinitions()));
    return stream;
}

} // namespace Serialization
