#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Civic_XP2 : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2279cd0
    // XP2 declaration 0x2279d00
    virtual ~Civic_XP2();
    // XP2 declaration 0x22b66d0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231b2d0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231b300
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_CivicTypeHash;  // 0x18
    String::Basic m_CivicType;  // 0x20
    bool m_HiddenUntilPrereqComplete;  // 0x28
    bool m_RandomPrereqs;  // 0x28
};

} // namespace xp2::GameCore::Definition
