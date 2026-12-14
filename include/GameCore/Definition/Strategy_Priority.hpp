#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class Strategy_Priority : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2321750
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x22706c0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2308d40
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }

    // XP2 declaration 0x21dd5d0
    const char * GetListType() const;
    // XP2 declaration 0x2219060
    void SetListType(const char * listType);
    // XP2 declaration 0x2219080
    void SetStrategyType(const char * strategyType);
    Strategy_Priority();
    virtual ~Strategy_Priority();
    // XP2 declaration 0x231e770
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::string m_ListType;  // 0x18
    std::string m_StrategyType;  // 0x20
};

} // namespace GameCore::Definition
