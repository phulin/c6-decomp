#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/CommemorationTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf6e40
OStream& operator<<(OStream& stream, const GameCore::CommemorationTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetCommemorationTypeDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf6e70
IStream& operator>>(IStream& stream, GameCore::CommemorationTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::CommemorationTypes>(HashToIndex(hash, GameCore::Definitions::GetCommemorationTypeDefinitions()));
    return stream;
}

} // namespace Serialization
