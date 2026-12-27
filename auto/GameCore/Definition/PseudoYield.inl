#pragma once
#include "GameCore/Definition/PseudoYield.hpp"
#include "GameCore/Definition/PseudoYield.inl"
#include "Database/IDatabaseQuery1.hpp"
inline uint32 GameCore::Definition::PseudoYield::GetTypeHash() const {
    return m_PseudoYieldTypeHash;
}
inline float GameCore::Definition::PseudoYield::GetDefaultValue() const {
    return m_DefaultValue;
}
inline int32 GameCore::Definition::PseudoYield::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::PseudoYield::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::PseudoYield::SetDefaultValue(float defaultValue) {
    this->m_DefaultValue = defaultValue;
}
inline void GameCore::Definition::PseudoYield::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void PseudoYield::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * PseudoYield::GetTypeName() const {
    return m_PseudoYieldType.c_str();
}
}
namespace GameCore::Definition {
inline PseudoYield::~PseudoYield() = default;
}
