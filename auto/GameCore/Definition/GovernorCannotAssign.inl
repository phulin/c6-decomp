#pragma once
#include "GameCore/Definition/GovernorCannotAssign.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GovernorCannotAssign::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernorCannotAssign::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void GovernorCannotAssign::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline GovernorCannotAssign::~GovernorCannotAssign() = default;
}
namespace GameCore::Definition {
inline uint32 GovernorCannotAssign::GetTypeHash() const {
    return m_GovernorTypeHash;
}
}
namespace GameCore::Definition {
inline bool GovernorCannotAssign::IsCannotAssign() const {
    return m_CannotAssign;
}
}
namespace GameCore::Definition {
inline void GovernorCannotAssign::SetIsCannotAssign(bool cannotAssign) {
    m_CannotAssign = cannotAssign;
}
}
namespace GameCore::Definition {
inline uint32 GovernorCannotAssign::GetGovernorTypeHash() const {
    return m_GovernorTypeHash;
}
}
