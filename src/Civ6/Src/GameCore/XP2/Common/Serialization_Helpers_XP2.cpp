#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CoastalLowland.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/CoastalLowlandTypes.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedDesert.h"
#include "au/Serialization/GameCore/NamedDesertTypes.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Discussion.h"
#include "au/Serialization/GameCore/DiscussionTypes.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit_RockbandResult_XP2.h"
#include "au/Serialization/GameCore/RockBandResultTypes.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DeforestationLevel.h"
#include "au/Serialization/GameCore/DeforestationTypes.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_DeforestationEffect.h"
#include "au/Serialization/GameCore/DeforestationEffectTypes.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MinorCivBonus.h"
#include "au/Serialization/GameCore/MinorCivBonusTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf7300
OStream& operator<<(OStream& stream, const GameCore::CoastalLowlandTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetCoastalLowlandDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf7330
IStream& operator>>(IStream& stream, GameCore::CoastalLowlandTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::CoastalLowlandTypes>(HashToIndex(hash, GameCore::Definitions::GetCoastalLowlandDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2bf7370
OStream& operator<<(OStream& stream, const GameCore::NamedDesertTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetNamedDesertDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf73a0
IStream& operator>>(IStream& stream, GameCore::NamedDesertTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::NamedDesertTypes>(HashToIndex(hash, GameCore::Definitions::GetNamedDesertDefinitions()));
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedMountain.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/NamedMountainTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf73e0
OStream& operator<<(OStream& stream, const GameCore::NamedMountainTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetNamedMountainDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf7410
IStream& operator>>(IStream& stream, GameCore::NamedMountainTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::NamedMountainTypes>(HashToIndex(hash, GameCore::Definitions::GetNamedMountainDefinitions()));
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedRiver.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/NamedRiverTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf7450
OStream& operator<<(OStream& stream, const GameCore::NamedRiverTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetNamedRiverDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf7480
IStream& operator>>(IStream& stream, GameCore::NamedRiverTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::NamedRiverTypes>(HashToIndex(hash, GameCore::Definitions::GetNamedRiverDefinitions()));
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_NamedVolcano.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/NamedVolcanoTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf74c0
OStream& operator<<(OStream& stream, const GameCore::NamedVolcanoTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetNamedVolcanoDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf74f0
IStream& operator>>(IStream& stream, GameCore::NamedVolcanoTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::NamedVolcanoTypes>(HashToIndex(hash, GameCore::Definitions::GetNamedVolcanoDefinitions()));
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomEvent.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/RandomEventTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf7530
OStream& operator<<(OStream& stream, const GameCore::RandomEventTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetRandomEventDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf7560
IStream& operator>>(IStream& stream, GameCore::RandomEventTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::RandomEventTypes>(HashToIndex(hash, GameCore::Definitions::GetRandomEventDefinitions()));
    return stream;
}

} // namespace Serialization

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Resolution.h"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "au/Serialization/GameCore/ResolutionTypes.cpp.h"

namespace Serialization {

// Linux XP2 RVA 0x2bf75a0
OStream& operator<<(OStream& stream, const GameCore::ResolutionTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetResolutionDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf75d0
IStream& operator>>(IStream& stream, GameCore::ResolutionTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::ResolutionTypes>(HashToIndex(hash, GameCore::Definitions::GetResolutionDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2bf7610
OStream& operator<<(OStream& stream, const GameCore::DiscussionTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetDiscussionDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf7640
IStream& operator>>(IStream& stream, GameCore::DiscussionTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::DiscussionTypes>(HashToIndex(hash, GameCore::Definitions::GetDiscussionDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2bf7680
OStream& operator<<(OStream& stream, const GameCore::RockBandResultTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetUnit_RockbandResult_XP2Definitions());
    return stream;
}

// Linux XP2 RVA 0x2bf76b0
IStream& operator>>(IStream& stream, GameCore::RockBandResultTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::RockBandResultTypes>(HashToIndex(hash, GameCore::Definitions::GetUnit_RockbandResult_XP2Definitions()));
    return stream;
}

// Linux XP2 RVA 0x2bf76f0
OStream& operator<<(OStream& stream, const GameCore::DeforestationTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetDeforestationLevelDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf7720
IStream& operator>>(IStream& stream, GameCore::DeforestationTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::DeforestationTypes>(HashToIndex(hash, GameCore::Definitions::GetDeforestationLevelDefinitions()));
    return stream;
}

// Linux XP2 RVA 0x2bf7760
OStream& operator<<(OStream& stream, const GameCore::DeforestationEffectTypes& value) {
    WriteIndexToHash(stream, static_cast<unsigned int>(value), GameCore::Definitions::GetDeforestationEffectDefinitions());
    return stream;
}

// Linux XP2 RVA 0x2bf7790
IStream& operator>>(IStream& stream, GameCore::DeforestationEffectTypes& value) {
    unsigned int hash;
    stream >> hash;
    value = static_cast<GameCore::DeforestationEffectTypes>(HashToIndex(hash, GameCore::Definitions::GetDeforestationEffectDefinitions()));
    return stream;
}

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
