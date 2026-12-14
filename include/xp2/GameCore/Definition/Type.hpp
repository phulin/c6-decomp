#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Type : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221ae00
    void SetKind(const char * kind);
    // XP2 declaration 0x221ae20
    void SetType(const char * type);
    // XP2 declaration 0x22732b0
    Type();
    // XP2 declaration 0x2273310
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2273320
    void SetHash(int32_t hash);
    // XP2 declaration 0x2281140
    // XP2 declaration 0x2281170
    virtual ~Type();
    // XP2 declaration 0x230eeb0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x230f3e0
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x231ec40
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ec70
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_TypeHash;  // 0x18
    int32_t m_Hash;  // 0x1c
    String::Basic m_Kind;  // 0x20
    String::Basic m_Type;  // 0x28
};

} // namespace xp2::GameCore::Definition
