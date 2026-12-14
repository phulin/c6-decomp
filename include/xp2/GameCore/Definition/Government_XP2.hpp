#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Government_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fb2e0
    void SetGovernmentType(const char * governmentType);
    // XP2 declaration 0x22367f0
    Government_XP2();
    // XP2 declaration 0x2236830
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2236840
    void SetFavor(int32_t favor);
    // XP2 declaration 0x227c6f0
    // XP2 declaration 0x227c720
    virtual ~Government_XP2();
    // XP2 declaration 0x22d1fe0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c370
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c3a0
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GovernmentTypeHash;  // 0x18
    int32_t m_Favor;  // 0x1c
    String::Basic m_GovernmentType;  // 0x20
};

} // namespace xp2::GameCore::Definition
