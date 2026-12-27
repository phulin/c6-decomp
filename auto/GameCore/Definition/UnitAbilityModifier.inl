#pragma once
#include "GameCore/Definition/UnitAbilityModifier.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::UnitAbilityModifier::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitAbilityModifier::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::UnitAbilityModifier::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline const char * UnitAbilityModifier::GetModifierId() const {
    return m_ModifierId.c_str();
}
}
namespace GameCore::Definition {
inline void UnitAbilityModifier::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}
}
namespace GameCore::Definition {
inline void UnitAbilityModifier::SetUnitAbilityType(const char * unitAbilityType) {
    if (unitAbilityType) {
        m_UnitAbilityType = unitAbilityType;
    } else {
        m_UnitAbilityType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void UnitAbilityModifier::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline UnitAbilityModifier::~UnitAbilityModifier() = default;
}
