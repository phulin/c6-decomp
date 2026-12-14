#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Kind : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2201270
    void SetKind(const char * kind);
    // XP2 declaration 0x223d900
    Kind();
    // XP2 declaration 0x223d940
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x223d950
    void SetHash(int32_t hash);
    // XP2 declaration 0x227dac0
    // XP2 declaration 0x227daf0
    virtual ~Kind();
    // XP2 declaration 0x22e1f50
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231cc80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_Hash;  // 0x18
    String::Basic m_Kind;  // 0x20
};

} // namespace xp2::GameCore::Definition
