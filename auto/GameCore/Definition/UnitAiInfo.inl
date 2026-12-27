#pragma once
#include "GameCore/Definition/UnitAiInfo.hpp"
#include "GameCore/Definition/UnitAiType.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::UnitAiInfo::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitAiInfo::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::UnitAiInfo::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline const GameCore::Definition::UnitAiType * UnitAiInfo::GetUnitAiTypeReference() const { return m_UnitAiTypeReference; }
}
namespace GameCore::Definition {
inline void UnitAiInfo::SetUnitType(const char * unitType) {
    if (unitType) {
        m_UnitType = unitType;
    } else {
        m_UnitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void UnitAiInfo::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline void UnitAiInfo::SetUnitAiTypeReference(const GameCore::Definition::UnitAiType * unitAiTypeReference) { m_UnitAiTypeReference = unitAiTypeReference; }
}
namespace GameCore::Definition {
inline const char * UnitAiInfo::GetUnitType() const {
    return m_UnitType.c_str();
}
}
namespace GameCore::Definition {
inline UnitAiInfo::~UnitAiInfo() = default;
}
