#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class Unit_RebellionTag : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221e590
    void SetForbiddenTag(const char * forbiddenTag);
    // XP2 declaration 0x221e5f0
    void SetTag(const char * tag);
    // XP2 declaration 0x2277290
    Unit_RebellionTag();
    // XP2 declaration 0x22772f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2277300
    void SetNumCreated(int32_t numCreated);
    // XP2 declaration 0x2277310
    void SetRebellionLevel(int32_t rebellionLevel);
    // XP2 declaration 0x2281b30
    // XP2 declaration 0x2281b60
    virtual ~Unit_RebellionTag();
    // XP2 declaration 0x23109f0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ed80
    void ResolveProperties(Database::IDatabaseQuery1 * db);
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    int32_t m_NumCreated;  // 0x18
    int32_t m_RebellionLevel;  // 0x1c
    String::Basic m_Tag;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_ForbiddenTag;  // 0x28
};

} // namespace xp2::GameCore::Definition
