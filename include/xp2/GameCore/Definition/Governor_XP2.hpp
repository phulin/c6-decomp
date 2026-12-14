#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Governor_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x21fc100
    void SetGovernorType(const char * governorType);
    // XP2 declaration 0x2237640
    Governor_XP2();
    // XP2 declaration 0x2237680
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2237690
    void SetIsAssignToMajor(bool assignToMajor);
    // XP2 declaration 0x227cb30
    // XP2 declaration 0x227cb60
    virtual ~Governor_XP2();
    // XP2 declaration 0x22d4880
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231c500
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231c530
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_GovernorTypeHash;  // 0x18
    String::Basic m_GovernorType;  // 0x20
    bool m_AssignToMajor;  // 0x28
};

} // namespace xp2::GameCore::Definition
