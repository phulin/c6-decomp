#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class BarbarianTribe_ExtraUnit : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21ea630
    void SetTribeType(const char * tribeType);
    // XP2 declaration 0x21ea670
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2222910
    BarbarianTribe_ExtraUnit();
    // XP2 declaration 0x2222970
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2222980
    void SetNumber(int32_t number);
    // XP2 declaration 0x22789c0
    // XP2 declaration 0x22789f0
    virtual ~BarbarianTribe_ExtraUnit();
    // XP2 declaration 0x22ac900
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ad60
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_TribeTypeHash;  // 0x18
    uint32_t m_UnitTypeHash;  // 0x1c
    int32_t m_Number;  // 0x20
    String::Basic m_TribeType;  // 0x28
    String::Basic m_UnitType;  // 0x30
};

} // namespace xp2::GameCore::Definition
