#include "GameCore/Definition/DefinitionCollectionWithTypeIndex.inl"
#include "GameCore/Definition/EmergencyAlliance.hpp"
#include "GameCore/Definitions/Functions.hpp"
#include "GameCore/EmergencyTypes.hpp"
#include "Serialization/Array.inl"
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
