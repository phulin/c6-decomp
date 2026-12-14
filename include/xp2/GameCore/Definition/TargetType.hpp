#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class TargetType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x213d7a0
    const char * GetTargetType() const;
    // XP2 declaration 0x22193e0
    void SetTargetType(const char * targetType);
    // XP2 declaration 0x2270970
    TargetType();
    // XP2 declaration 0x22709b0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2280a10
    // XP2 declaration 0x2280a40
    virtual ~TargetType();
    // XP2 declaration 0x2309660
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231e800
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231e830
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_TargetTypeHash;  // 0x18
    String::Basic m_TargetType;  // 0x20
};

} // namespace xp2::GameCore::Definition
