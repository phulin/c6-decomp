#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class CommemorationModifiers : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21f0490
    void SetCommemorationType(const char * commemorationType);
    // XP2 declaration 0x21f04b0
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x222a920
    CommemorationModifiers();
    // XP2 declaration 0x222a980
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x227a1b0
    // XP2 declaration 0x227a1e0
    virtual ~CommemorationModifiers();
    // XP2 declaration 0x228b420
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x22b9650
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b4c0
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    String::Basic m_CommemorationType;  // 0x18
    String::Basic m_ModifierId;  // 0x20
};

} // namespace xp2::GameCore::Definition
