#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitAbility.parts/UnitAbility.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.parts/Optional.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::UnitAbility::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitAbility::SetIsInactive(bool inactive) {
    this->m_Inactive = inactive;
}
inline void GameCore::Definition::UnitAbility::SetIsPermanent(bool permanent) {
    this->m_Permanent = permanent;
}
inline void GameCore::Definition::UnitAbility::SetIsShowFloatTextWhenEarned(bool showFloatTextWhenEarned) {
    this->m_ShowFloatTextWhenEarned = showFloatTextWhenEarned;
}
inline void GameCore::Definition::UnitAbility::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::UnitAbility::GetTypeHash() const {
    return m_UnitAbilityTypeHash;
}
inline int32 GameCore::Definition::UnitAbility::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline bool GameCore::Definition::UnitAbility::IsInactive() const {
    return m_Inactive;
}
namespace GameCore::Definition {
inline const char * UnitAbility::GetTypeName() const { return m_UnitAbilityType.c_str(); }
}
namespace GameCore::Definition {
inline void UnitAbility::SetUnitAbilityType(const char * unitAbilityType) {
    if (unitAbilityType) {
        m_UnitAbilityType = unitAbilityType;
        m_UnitAbilityTypeHash = GameCore::Utilities::MakeHash(unitAbilityType);
    } else {
        m_UnitAbilityType.Empty();
        m_UnitAbilityTypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void UnitAbility::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * UnitAbility::GetUnitAbilityType() const { return m_UnitAbilityType.c_str(); }
}
namespace GameCore::Definition {
inline const char * UnitAbility::GetName() const {
    return m_Name.IsValid() ? m_Name.Get().c_str() : nullptr;
}
}
namespace GameCore::Definition {
}
namespace GameCore::Definition {
inline void UnitAbility::SetUnitAbilityModifierCollection(UnitAbilityModifierReferenceCollection && unitAbilityModifierCollection) {
    m_UnitAbilityModifierCollection = std::move(unitAbilityModifierCollection);
}
}
