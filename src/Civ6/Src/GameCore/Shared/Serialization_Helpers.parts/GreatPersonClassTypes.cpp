#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/GreatPersonClassTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f340
OStream& operator<<(OStream& stream, const GameCore::GreatPersonClassTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetGreatPersonClassDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f370
IStream& operator>>(IStream& stream, GameCore::GreatPersonClassTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::GreatPersonClassTypes>(HashToIndex(hash, GameCore::Definitions::GetGreatPersonClassDefinitions()));
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonIndividual.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/GreatPersonIndividualTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f3b0
OStream& operator<<(OStream& stream, const GameCore::GreatPersonIndividualTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetGreatPersonIndividualDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f3e0
IStream& operator>>(IStream& stream, GameCore::GreatPersonIndividualTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::GreatPersonIndividualTypes>(HashToIndex(hash, GameCore::Definitions::GetGreatPersonIndividualDefinitions()));
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatWork.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/GreatWorkTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2d4f420
OStream& operator<<(OStream& stream, const GameCore::GreatWorkTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetGreatWorkDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2d4f450
IStream& operator>>(IStream& stream, GameCore::GreatWorkTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::GreatWorkTypes>(HashToIndex(hash, GameCore::Definitions::GetGreatWorkDefinitions()));
    return stream;
}

} // namespace Serialization
