#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class AllowedMove : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x2113ce0
    uint32_t GetCollectionIndex() const;
    // XP2 declaration 0x2113cf0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x215ab70
    uint32_t GetTypeHash() const;
    // XP2 declaration 0x21e9190
    void SetAllowedMoveType(const char * allowedMoveType);
    // XP2 declaration 0x2221ab0
    AllowedMove();
    // XP2 declaration 0x2221af0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2221b00
    void SetIsIsHomeland(bool isHomeland);
    // XP2 declaration 0x2221b10
    void SetIsIsTactical(bool isTactical);
    // XP2 declaration 0x2221b20
    void SetValue(int32_t value);
    // XP2 declaration 0x2278650
    // XP2 declaration 0x2278680
    virtual ~AllowedMove();
    // XP2 declaration 0x22aadb0
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231ac50
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ac80
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_AllowedMoveTypeHash;  // 0x18
    int32_t m_Value;  // 0x1c
    String::Basic m_AllowedMoveType;  // 0x20
    bool m_IsHomeland;  // 0x28
    bool m_IsTactical;  // 0x28
};

} // namespace xp2::GameCore::Definition
