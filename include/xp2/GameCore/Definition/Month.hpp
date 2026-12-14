#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Month : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x22033e0
    void SetDescription(const char * description);
    // XP2 declaration 0x2203400
    void SetMonthType(const char * monthType);
    // XP2 declaration 0x223f480
    Month();
    // XP2 declaration 0x223f4e0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227e130
    // XP2 declaration 0x227e160
    virtual ~Month();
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
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_MonthTypeHash;  // 0x18
    String::Basic m_Description;  // 0x20
    String::Basic m_MonthType;  // 0x28
};

} // namespace xp2::GameCore::Definition
