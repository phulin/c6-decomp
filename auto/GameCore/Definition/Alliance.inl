#pragma once
#include "GameCore/Definition/Alliance.hpp"
#include "GameCore/Definition/Alliance.inl"
#include "Database/IDatabaseQuery1.hpp"
inline int32 GameCore::Definition::Alliance::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::Alliance::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Alliance::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const char * Alliance::GetAllianceType() const { return m_AllianceType.IsValid() ? m_AllianceType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline void Alliance::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Alliance::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Alliance::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * Alliance::GetTypeName() const { return m_AllianceType ? m_AllianceType.Get().c_str() : nullptr; }
}
namespace GameCore::Definition {
inline const char * Alliance::GetName() const {
    return m_Name.c_str();
}
}
namespace GameCore::Definition {
inline Alliance::~Alliance() = default;
}
namespace GameCore::Definition {
inline void Alliance::SetActionCollection(DiplomaticActionReferenceCollection && actionCollection) {
    m_ActionCollection = std::move(actionCollection);
}
}
