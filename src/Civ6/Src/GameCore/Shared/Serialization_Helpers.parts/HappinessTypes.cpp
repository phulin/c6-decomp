#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Happiness.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/HappinessTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f810
OStream& operator<<(OStream& stream, const GameCore::HappinessTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetHappinessDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f840
IStream& operator>>(IStream& stream, GameCore::HappinessTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::HappinessTypes>(HashToIndex(hash, GameCore::Definitions::GetHappinessDefinitions()));
    return stream;
}

} // namespace Serialization
