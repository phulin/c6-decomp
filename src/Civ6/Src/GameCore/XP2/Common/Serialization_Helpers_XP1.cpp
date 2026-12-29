#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/EmergencyTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf6c40
OStream& operator<<(OStream& stream, const GameCore::EmergencyTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetEmergencyAllianceDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf6c70
IStream& operator>>(IStream& stream, GameCore::EmergencyTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::EmergencyTypes>(HashToIndex(hash, GameCore::Definitions::GetEmergencyAllianceDefinitions()));
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/GovernorTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf6cb0
OStream& operator<<(OStream& stream, const GameCore::GovernorTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetGovernorDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf6ce0
IStream& operator>>(IStream& stream, GameCore::GovernorTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::GovernorTypes>(HashToIndex(hash, GameCore::Definitions::GetGovernorDefinitions()));
    return stream;
}

} // namespace Serialization
