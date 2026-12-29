#include "Civ6/Src/GameCore/Interfaces/GameCoreTypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollectionWithTypeIndex.inl"
#include "Reconstruction/inc/GameCore/Definitions/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/Array.inl"
#include "Civ6/Src/GameCore/Shared/Base/Game_EconomicManager.h"
#include "CivTech/Libs/Math/Common/Math_FixedPointT.parts/FixedPointT.inl"
#include "Civ6/Src/GameCore/XP2/Common/AI/BehaviorTree/BehaviorTreeUtility.parts/BehaviorTreePriority.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.parts/UnitAiInfoCollection.inl"
#include "Civ6/Src/GameCore/XP2/Common/GameCore_IndexTypes.parts/IndexList.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Memory.inl"
#include "CivTech/Libs/Platform/Common/Platform_Allocators.parts/StaticHeapAllocator.inl"
#include "Reconstruction/src/String/Base.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/String/Buffer.inl"
#include "Reconstruction/src/String/TempT.inl"
#include "CivTech/Libs/Types/Types_Array.parts/StaticArray.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorAt.inl"
#include "CivTech/Libs/Types/Types_Vector.parts/VectorCapacity.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/Alliance.auto.inl"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/DataVariant/Data_Variant.parts/TypedVariantKeyedContainer.hpp"
#include "CivTech/Libs/DataVariant/Data_TypedVariantVectorMap.h"
#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.parts/PropertyManagerAccessor.hpp"
#include "Reconstruction/src/Platform/Memory.hpp"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/auto/GameCore/Definitions/Functions.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/OldPromiseData_Do_Not_Use.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Player_Diplomacy.parts/PromiseData.auto.inl"
#include "Reconstruction/auto/GameCore/Utilities/Functions.inl"
#include "Reconstruction/auto/Serialization/Functions.inl"
#include "Reconstruction/auto/Serialization/IStream.inl"
#include "Reconstruction/auto/Serialization/OStream.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAllianceText.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_EmergencyAlliance.parts/EmergencyAlliance.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationType.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CommemorationType.parts/CommemorationType.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LoyaltyLevel.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_LoyaltyLevel.parts/LoyaltyLevel.auto.inl"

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

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/Shared/GameAttribute.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Buildings.h"
#include "Civ6/Src/GameCore/XP2/Common/City_CulturalIdentity.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Religion.h"
#include "Civ6/Src/GameCore/XP2/Common/City_Growth.h"
#include "Civ6/Src/GameCore/XP2/Common/Game_Diplomacy.h"
#include "Civ6/Src/GameCore/XP2/Common/Governor_Instance.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_Requirement.h"
#include "Civ6/Src/GameCore/Core/Common/GameEffects/GameEffects_Interfaces_RequirementSet.h"
#include "CivTech/Libs/Localization/include/Localization.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/Governor.auto.inl"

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
