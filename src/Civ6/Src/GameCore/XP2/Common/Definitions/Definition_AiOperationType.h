#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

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

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AiOperationType; }

namespace GameCore::Definition {

class AiOperationTypeCollectionBuilder {
public:
    // XP2 declaration 0x21e8c30
    static GameCore::Definition::AiOperationType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e8cd0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8ce0
    static const char * GetBuilderSql();
};

// Linux XP2 RVA 0x206ddd0
inline int32 AiOperationType::GetValue() const {
    return m_Value;
}

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::AiOperationType::GetTypeHash() const {
    return m_OperationTypeHash;
}
inline uint32 GameCore::Definition::AiOperationType::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline void GameCore::Definition::AiOperationType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AiOperationType::SetValue(int32 value) {
    this->m_Value = value;
}
inline void GameCore::Definition::AiOperationType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}

namespace GameCore::Definition {
inline void AiOperationType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}

// Linux XP2 RVA 0x21143b0
inline int32 GameCore::Definition::AiOperationType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231ab20
inline const char * AiOperationType::GetTypeName() const {
    return m_OperationType.c_str();
}

} // namespace GameCore::Definition
