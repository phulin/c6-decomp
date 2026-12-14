#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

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
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_Average;  // 0x18
    int32_t m_Continents;  // 0x1c
    int32_t m_PercentAdjusted;  // 0x20
    int32_t m_Plentiful;  // 0x24
    int32_t m_Scarce;  // 0x28
};

} // namespace xp2::GameCore::Definition
