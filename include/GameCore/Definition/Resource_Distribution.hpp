#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {

class Resource_Distribution : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x226c900
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x22fe4f0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x226c910
    void SetAverage(std::int32_t average) { m_Average = average; }
    // Linux XP2 RVA 0x226c920
    void SetContinents(std::int32_t continents) { m_Continents = continents; }
    // Linux XP2 RVA 0x226c930
    void SetPercentAdjusted(std::int32_t percentAdjusted) { m_PercentAdjusted = percentAdjusted; }
    // Linux XP2 RVA 0x226c940
    void SetPlentiful(std::int32_t plentiful) { m_Plentiful = plentiful; }
    // Linux XP2 RVA 0x226c950
    void SetScarce(std::int32_t scarce) { m_Scarce = scarce; }

    Resource_Distribution();
    virtual ~Resource_Distribution();
    // XP2 declaration 0x231de90
    void ResolveProperties(Database::IDatabaseQuery1 * db);

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::int32_t m_Average;  // 0x18
    std::int32_t m_Continents;  // 0x1c
    std::int32_t m_PercentAdjusted;  // 0x20
    std::int32_t m_Plentiful;  // 0x24
    std::int32_t m_Scarce;  // 0x28
};

} // namespace GameCore::Definition
