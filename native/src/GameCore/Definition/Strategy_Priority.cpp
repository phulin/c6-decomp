#include "String/BasicT.inl"
#include "GameCore/Definition/Strategy_Priority.hpp"
#include "Database/IDatabaseQuery1.hpp"

// Linux XP2 RVA 0x22706c0
void GameCore::Definition::Strategy_Priority::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}

// Linux XP2 RVA 0x2308d40
void GameCore::Definition::Strategy_Priority::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

// Linux XP2 RVA 0x2321750
int32 GameCore::Definition::Strategy_Priority::GetDatabaseRowId() const {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x21dd5d0
const char * Strategy_Priority::GetListType() const {
    return m_ListType.c_str();
}

// Linux XP2 RVA 0x2219060
void Strategy_Priority::SetListType(const char * listType) {
    if (listType) {
        m_ListType = listType;
    } else {
        m_ListType.Empty();
    }
}

// Linux XP2 RVA 0x2219080
void Strategy_Priority::SetStrategyType(const char * strategyType) {
    if (strategyType) {
        m_StrategyType = strategyType;
    } else {
        m_StrategyType.Empty();
    }
}

// Linux XP2 RVA 0x231e770
void Strategy_Priority::ResolveProperties(::Database::IDatabaseQuery1 *) {}

// Linux XP2 RVA 0x2270660
Strategy_Priority::Strategy_Priority() = default;

// Linux XP2 RVA 0x2280960
// Linux XP2 RVA 0x2280990
Strategy_Priority::~Strategy_Priority() = default;

} // namespace GameCore::Definition
