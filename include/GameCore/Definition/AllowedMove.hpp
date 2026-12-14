#pragma once

#include "xp2/types.hpp"
#include "GameCore/Definition/i_properties.hpp"

#include <string>

namespace GameCore::Definition {

class AllowedMove : public GameCore::Definition::IProperties {
public:
    // Linux XP2 RVA 0x2113cf0
    [[nodiscard]] std::int32_t GetDatabaseRowId() const { return m_DatabaseRowId; }
    // Linux XP2 RVA 0x2221af0
    void SetDatabaseRowId(std::int32_t rowId) { m_DatabaseRowId = rowId; }
    // Linux XP2 RVA 0x2113ce0
    [[nodiscard]] std::uint32_t GetCollectionIndex() const { return m_CollectionIndex; }
    // Linux XP2 RVA 0x22aadb0
    void SetCollectionIndex(std::uint32_t index) { m_CollectionIndex = index; }
    // Linux XP2 RVA 0x215ab70
    [[nodiscard]] std::uint32_t GetTypeHash() const { return m_AllowedMoveTypeHash; }
    // Linux XP2 RVA 0x2221b00
    void SetIsIsHomeland(bool isHomeland) { m_IsHomeland = isHomeland; }
    // Linux XP2 RVA 0x2221b10
    void SetIsIsTactical(bool isTactical) { m_IsTactical = isTactical; }
    // Linux XP2 RVA 0x2221b20
    void SetValue(std::int32_t value) { m_Value = value; }

    // XP2 declaration 0x21e9190
    void SetAllowedMoveType(const char * allowedMoveType);
    AllowedMove();
    virtual ~AllowedMove();
    // XP2 declaration 0x231ac50
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ac80
    const char * GetTypeName() const;

private:
    // Offsets refer to Linux XP2. The simulator uses standard library value types.
    std::int32_t m_DatabaseRowId;  // 0x10
    std::uint32_t m_CollectionIndex;  // 0x14
    std::uint32_t m_AllowedMoveTypeHash;  // 0x18
    std::int32_t m_Value;  // 0x1c
    std::string m_AllowedMoveType;  // 0x20
    bool m_IsHomeland;  // 0x28
    bool m_IsTactical;  // 0x28
};

} // namespace GameCore::Definition
