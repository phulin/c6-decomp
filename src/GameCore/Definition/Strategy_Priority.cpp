#include "GameCore/Definition/Strategy_Priority.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21dd5d0
const char* Strategy_Priority::GetListType() const {
    return m_ListType.c_str();
}

// Linux XP2 RVA 0x2219060
void Strategy_Priority::SetListType(const char* listType) {
    m_ListType = listType ? listType : "";
}

// Linux XP2 RVA 0x2219080
void Strategy_Priority::SetStrategyType(const char* strategyType) {
    m_StrategyType = strategyType ? strategyType : "";
}

// Linux XP2 RVA 0x2270660
Strategy_Priority::Strategy_Priority() = default;

// Linux XP2 RVA 0x2280960
// Linux XP2 RVA 0x2280990
Strategy_Priority::~Strategy_Priority() = default;

// Linux XP2 RVA 0x231e770
void Strategy_Priority::ResolveProperties(Database::IDatabaseQuery1*) {}

} // namespace GameCore::Definition


namespace GameCore::Definition {

    // Linux XP2 RVA 0x2321750
    [[nodiscard]] std::int32_t Strategy_Priority::GetDatabaseRowId() const { return m_DatabaseRowId; }

    // Linux XP2 RVA 0x22706c0
    void Strategy_Priority::SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }

    // Linux XP2 RVA 0x2308d40
    void Strategy_Priority::SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

}
