#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

namespace GameCore::Definition {

class Resource_Distribution : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x226c8e0
    Resource_Distribution();
    // XP2 declaration 0x226c900
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x226c910
    void SetAverage(int32_t average);
    // XP2 declaration 0x226c920
    void SetContinents(int32_t continents);
    // XP2 declaration 0x226c930
    void SetPercentAdjusted(int32_t percentAdjusted);
    // XP2 declaration 0x226c940
    void SetPlentiful(int32_t plentiful);
    // XP2 declaration 0x226c950
    void SetScarce(int32_t scarce);
    // XP2 declaration 0x227fe20
    virtual ~Resource_Distribution();
    // XP2 declaration 0x22fe4f0
    void SetCollectionIndex(uint32_t index);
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
