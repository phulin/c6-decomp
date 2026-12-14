#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class War : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x221f5b0
    void SetDescription(const char * description);
    // XP2 declaration 0x221f610
    void SetName(const char * name);
    // XP2 declaration 0x221f670
    void SetWarType(const char * warType);
    // XP2 declaration 0x22779e0
    War();
    // XP2 declaration 0x2277a60
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2281df0
    // XP2 declaration 0x2281e30
    virtual ~War();
    // XP2 declaration 0x2319130
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231f3e0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231f410
    const char * GetTypeName() const;
    // XP2 declaration 0x295d020
    uint32_t GetCollectionIndex() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_WarTypeHash;  // 0x18
    String::Basic m_WarType;  // 0x20
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Description;  // 0x28
    xp2::Type<"GameCore::Optional<String::BasicT<String::BasicStringAlloc, ASCII> >"> m_Name;  // 0x38
};

} // namespace xp2::GameCore::Definition
