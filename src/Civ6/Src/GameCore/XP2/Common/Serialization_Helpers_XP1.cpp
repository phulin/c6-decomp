#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/AllianceTypes.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "au/Serialization/GameCore/EmergencyTypes.cpp.h"
#include "au/Serialization/GameCore/IdentityConversionOutcome.cpp.h"
#include "au/Serialization/GameCore/MomentTypes.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "au/Serialization/GameCore/CommemorationTypes.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LoyaltyLevel.h"
#include "au/Serialization/GameCore/LoyaltyLevels.cpp.h"
#include "au/Serialization/GameCore/MomentDataTypes.cpp.h"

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

// Linux XP2 RVA 0x2bf6d20
OStream& operator<<(OStream& stream, const GameCore::IdentityConversionOutcome& value) {
    const int raw = static_cast<int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2bf6d50
IStream& operator>>(IStream& stream, GameCore::IdentityConversionOutcome& value) {
    int raw;
    stream >> raw;
    value = static_cast<GameCore::IdentityConversionOutcome>(raw);
    return stream;
}

// Linux XP2 RVA 0x2bf6d80
OStream& operator<<(OStream& stream, const GameCore::MomentTypes& value) {
    const unsigned int raw = static_cast<unsigned int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2bf6db0
IStream& operator>>(IStream& stream, GameCore::MomentTypes& value) {
    unsigned int raw;
    stream >> raw;
    value = static_cast<GameCore::MomentTypes>(raw);
    return stream;
}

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

// Linux XP2 RVA 0x2bf6eb0
OStream& operator<<(OStream& stream, const GameCore::LoyaltyLevels& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetLoyaltyLevelDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf6ee0
IStream& operator>>(IStream& stream, GameCore::LoyaltyLevels& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::LoyaltyLevels>(HashToIndex(hash, GameCore::Definitions::GetLoyaltyLevelDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2bf6de0
OStream& operator<<(OStream& stream, const GameCore::MomentDataTypes& value) {
    const unsigned int raw = static_cast<unsigned int>(value);
    stream << raw;
    return stream;
}

// Linux XP2 RVA 0x2bf6e10
IStream& operator>>(IStream& stream, GameCore::MomentDataTypes& value) {
    unsigned int raw;
    stream >> raw;
    value = static_cast<GameCore::MomentDataTypes>(raw);
    return stream;
}

} // namespace Serialization
