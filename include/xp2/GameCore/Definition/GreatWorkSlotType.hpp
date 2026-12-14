#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class GreatWorkSlotType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fdc40
    void SetGreatWorkSlotType(const char * greatWorkSlotType);
    // XP2 declaration 0x2239280
    GreatWorkSlotType();
    // XP2 declaration 0x22392c0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227cf40
    // XP2 declaration 0x227cf70
    virtual ~GreatWorkSlotType();
    // XP2 declaration 0x22969d0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22db1e0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c8e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c910
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GreatWorkSlotTypeHash;  // 0x18
    String::Basic m_GreatWorkSlotType;  // 0x20
};

} // namespace xp2::GameCore::Definition
