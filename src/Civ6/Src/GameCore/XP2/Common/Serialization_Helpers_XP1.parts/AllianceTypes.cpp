#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/AllianceTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf6bd0
OStream& operator<<(OStream& stream, const GameCore::AllianceTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetAllianceDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf6c00
IStream& operator>>(IStream& stream, GameCore::AllianceTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::AllianceTypes>(HashToIndex(hash, GameCore::Definitions::GetAllianceDefinitions()));
    return stream;
}

} // namespace Serialization
