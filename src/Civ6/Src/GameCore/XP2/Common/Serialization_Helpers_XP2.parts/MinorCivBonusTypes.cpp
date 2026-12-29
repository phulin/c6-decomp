#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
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
