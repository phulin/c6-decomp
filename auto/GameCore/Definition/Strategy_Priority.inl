#pragma once
#include "GameCore/Definition/Strategy_Priority.hpp"
#include "Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Strategy_Priority::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Strategy_Priority::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::Strategy_Priority::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
namespace GameCore::Definition {
inline const char * Strategy_Priority::GetListType() const {
    return m_ListType.c_str();
}
}
namespace GameCore::Definition {
inline void Strategy_Priority::SetListType(const char * listType) {
    if (listType) {
        m_ListType = listType;
    } else {
        m_ListType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Strategy_Priority::SetStrategyType(const char * strategyType) {
    if (strategyType) {
        m_StrategyType = strategyType;
    } else {
        m_StrategyType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Strategy_Priority::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
inline Strategy_Priority::~Strategy_Priority() = default;
}
