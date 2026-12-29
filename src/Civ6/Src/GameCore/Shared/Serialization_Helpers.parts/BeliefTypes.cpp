#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Belief.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/BeliefTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f7a0
OStream& operator<<(OStream& stream, const GameCore::BeliefTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetBeliefDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f7d0
IStream& operator>>(IStream& stream, GameCore::BeliefTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::BeliefTypes>(HashToIndex(hash, GameCore::Definitions::GetBeliefDefinitions()));
    return stream;
}

} // namespace Serialization
