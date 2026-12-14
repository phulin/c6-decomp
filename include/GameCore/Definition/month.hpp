#pragma once

#include "xp2/types.hpp"

#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {
class Month : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22033e0
    void SetDescription(const char * description);
    // XP2 declaration 0x2203400
    void SetMonthType(const char * monthType);
    // XP2 declaration 0x223f480
    static void Construct();
    // XP2 declaration 0x223f4e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e130
    // XP2 declaration 0x227e160
    void Destruct();
    // XP2 declaration 0x22e8020
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x22e8550
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231d090
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231d0c0
    const char * GetTypeName() const;
    // XP2 declaration 0x29651a0
    const char * GetDescription() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_MonthTypeHash;  // 0x18
    std::string m_Description;  // 0x20
    std::string m_MonthType;  // 0x28
};
}
