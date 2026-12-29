#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "Civ6/Src/GameCore/Shared/Optional.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class UnitAiType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_AiTypeHash;
    GameCore::Optional<int> m_TypeValue;
    ::String::Basic m_AiType;
    GameCore::Optional<bool> m_Priority;
public:
    // XP2 declaration 0x22755f0
    UnitAiType() = default;
    // XP2 declaration 0x2281580
    // XP2 declaration 0x22815b0
    UnitAiType(const GameCore::Definition::UnitAiType &);
    UnitAiType(GameCore::Definition::UnitAiType &&);
    GameCore::Definition::UnitAiType & operator=(const GameCore::Definition::UnitAiType &);
    GameCore::Definition::UnitAiType & operator=(GameCore::Definition::UnitAiType &&);
    // XP2 declaration 0x2324d90
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2275650
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x214f220
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2312b80
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x21a6270
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ef50
    const char * GetTypeName() const;
    const char * GetAiType() const;
    // XP2 declaration 0x2159a40
    uint32 GetAiTypeHash() const;
    // XP2 declaration 0x221c640
    void SetAiType(const char * aiType);
    // XP2 declaration 0x21c1410
    GameCore::Optional<bool> IsPriority() const;
    // XP2 declaration 0x2275660
    void SetIsPriority(const GameCore::Optional<bool> & priority);
    GameCore::Optional<int> GetTypeValue() const;
    // XP2 declaration 0x2275670
    void SetTypeValue(const GameCore::Optional<int> & typeValue);
    // XP2 declaration 0x231ef20
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class UnitAiType; }

namespace GameCore::Definition {

class UnitAiTypeCollectionBuilder {
public:
    // XP2 declaration 0x221c680
    static GameCore::Definition::UnitAiType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221c7d0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221c7e0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::UnitAiType::GetTypeHash() const {
    return m_AiTypeHash;
}
inline void GameCore::Definition::UnitAiType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::UnitAiType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline int32 GameCore::Definition::UnitAiType::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}

namespace GameCore::Definition {
inline void UnitAiType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline GameCore::Optional<bool> UnitAiType::IsPriority() const {
    return m_Priority;
}
}
namespace GameCore::Definition {
inline void UnitAiType::SetIsPriority(const GameCore::Optional<bool> & priority) {
    m_Priority = priority;
}
}
namespace GameCore::Definition {
inline void UnitAiType::SetTypeValue(const GameCore::Optional<int> & typeValue) {
    m_TypeValue = typeValue;
}
}

// Linux XP2 RVA 0x214f220
inline uint32 GameCore::Definition::UnitAiType::GetCollectionIndex() const {
    return m_CollectionIndex;
}

// Linux XP2 RVA 0x2159a40
inline uint32 GameCore::Definition::UnitAiType::GetAiTypeHash() const {
    return m_AiTypeHash;
}

namespace GameCore::Definition {

// Linux XP2 RVA 0x231ef50
inline const char * UnitAiType::GetTypeName() const {
    return m_AiType.c_str();
}

} // namespace GameCore::Definition
