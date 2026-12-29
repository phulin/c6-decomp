#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/UnitAbilityTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f2d0
OStream& operator<<(OStream& stream, const GameCore::UnitAbilityTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetUnitAbilityDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f300
IStream& operator>>(IStream& stream, GameCore::UnitAbilityTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::UnitAbilityTypes>(HashToIndex(hash, GameCore::Definitions::GetUnitAbilityDefinitions()));
    return stream;
}

} // namespace Serialization
