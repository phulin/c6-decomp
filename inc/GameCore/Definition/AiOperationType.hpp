#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

namespace GameCore::Definition {

class AiOperationType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_OperationTypeHash;
    int32 m_Value;
    ::String::Basic m_OperationType;
public:
    // XP2 declaration 0x22217b0
    AiOperationType() = default;
    // XP2 declaration 0x22784c0
    // XP2 declaration 0x22784f0
    virtual ~AiOperationType();
    AiOperationType(const GameCore::Definition::AiOperationType &);
    AiOperationType(GameCore::Definition::AiOperationType &&);
    GameCore::Definition::AiOperationType & operator=(const GameCore::Definition::AiOperationType &);
    GameCore::Definition::AiOperationType & operator=(GameCore::Definition::AiOperationType &&);
    // XP2 declaration 0x21143b0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x22217f0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x21143a0
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a9280
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x20801f0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ab20
    const char * GetTypeName() const;
    const char * GetOperationType() const;
    uint32 GetOperationTypeHash() const;
    // XP2 declaration 0x21e8bf0
    void SetOperationType(const char * operationType);
    // XP2 declaration 0x206ddd0
    int32 GetValue() const;
    // XP2 declaration 0x2221800
    void SetValue(int32 value);
    // XP2 declaration 0x231aaf0
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition
