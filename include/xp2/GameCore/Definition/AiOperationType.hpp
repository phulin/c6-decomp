#pragma once

#include "xp2/types.hpp"
#include "xp2/GameCore/Definition/IProperties.hpp"

namespace xp2::GameCore::Definition {

class AiOperationType : public GameCore::Definition::IProperties {
public:
    // XP2 declaration 0x206ddd0
    int32_t GetValue() const;
    // XP2 declaration 0x21143b0
    int32_t GetDatabaseRowId() const;
    // XP2 declaration 0x21e8bf0
    void SetOperationType(const char * operationType);
    // XP2 declaration 0x22217b0
    AiOperationType();
    // XP2 declaration 0x22217f0
    void SetDatabaseRowId(int32_t rowId);
    // XP2 declaration 0x2221800
    void SetValue(int32_t value);
    // XP2 declaration 0x22784c0
    // XP2 declaration 0x22784f0
    virtual ~AiOperationType();
    // XP2 declaration 0x22a9280
    void SetCollectionIndex(uint32_t index);
    // XP2 declaration 0x231aaf0
    void ResolveProperties(Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x231ab20
    const char * GetTypeName() const;
private:
    int32_t m_DatabaseRowId;  // 0x10
    uint32_t m_CollectionIndex;  // 0x14
    uint32_t m_OperationTypeHash;  // 0x18
    int32_t m_Value;  // 0x1c
    String::Basic m_OperationType;  // 0x20
};

} // namespace xp2::GameCore::Definition
