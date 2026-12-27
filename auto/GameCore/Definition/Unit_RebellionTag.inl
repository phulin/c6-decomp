#pragma once
#include "GameCore/Definition/Unit_RebellionTag.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Unit_RebellionTag::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Unit_RebellionTag::SetNumCreated(int32 numCreated) {
    this->m_NumCreated = numCreated;
}
inline void GameCore::Definition::Unit_RebellionTag::SetRebellionLevel(int32 rebellionLevel) {
    this->m_RebellionLevel = rebellionLevel;
}
inline void GameCore::Definition::Unit_RebellionTag::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Unit_RebellionTag::GetRebellionLevel() const {
    return m_RebellionLevel;
}
inline int32 GameCore::Definition::Unit_RebellionTag::GetNumCreated() const {
    return m_NumCreated;
}
namespace GameCore::Definition {
inline void Unit_RebellionTag::SetTag(const char * tag) {
    if (tag) {
        m_Tag = tag;
    } else {
        m_Tag.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Unit_RebellionTag::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline const char * Unit_RebellionTag::GetTag() const { return m_Tag.c_str(); }
}
namespace GameCore::Definition {
inline const char * Unit_RebellionTag::GetForbiddenTag() const { return m_ForbiddenTag.IsValid() ? m_ForbiddenTag.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline Unit_RebellionTag::~Unit_RebellionTag() = default;
}
