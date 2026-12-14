#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Unit_MODE : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221e490
    void SetUnitType(const char * unitType);
    // XP2 declaration 0x2277230
    Unit_MODE();
    // XP2 declaration 0x2277270
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2277280
    void SetActionCharges(int32_t actionCharges);
    // XP2 declaration 0x2281ae0
    // XP2 declaration 0x2281b10
    virtual ~Unit_MODE();
    // XP2 declaration 0x23101f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ed20
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ed50
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_UnitTypeHash;  // 0x18
    int32_t m_ActionCharges;  // 0x1c
    String::Basic m_UnitType;  // 0x20
};

} // namespace xp2::GameCore::Definition
