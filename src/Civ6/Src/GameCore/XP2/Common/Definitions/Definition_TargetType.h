#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class TargetType final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TargetTypeHash;
    ::String::Basic m_TargetType;
public:
    // XP2 declaration 0x2270970
    TargetType() = default;
    // XP2 declaration 0x2280a10
    // XP2 declaration 0x2280a40
    TargetType(const GameCore::Definition::TargetType &);
    TargetType(GameCore::Definition::TargetType &&);
    GameCore::Definition::TargetType & operator=(const GameCore::Definition::TargetType &);
    GameCore::Definition::TargetType & operator=(GameCore::Definition::TargetType &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x22709b0
    void SetDatabaseRowId(int32 rowId);
    // XP2 declaration 0x2169a20
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x2309660
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x2169c40
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231e830
    const char * GetTypeName() const;
    // XP2 declaration 0x213d7a0
    const char * GetTargetType() const;
    uint32 GetTargetTypeHash() const;
    // XP2 declaration 0x22193e0
    void SetTargetType(const char * targetType);
    // XP2 declaration 0x231e800
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class TargetType; }

namespace GameCore::Definition {

class TargetTypeCollectionBuilder {
public:
    // XP2 declaration 0x2219420
    static GameCore::Definition::TargetType * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x22194a0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22194b0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline uint32 GameCore::Definition::TargetType::GetCollectionIndex() const {
    return m_CollectionIndex;
}
inline uint32 GameCore::Definition::TargetType::GetTypeHash() const {
    return m_TargetTypeHash;
}
inline void GameCore::Definition::TargetType::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::TargetType::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline const char * TargetType::GetTargetType() const {
    return m_TargetType.c_str();
}
}

namespace GameCore::Definition {
inline void TargetType::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
inline const char * TargetType::GetTypeName() const {
    return m_TargetType.c_str();
}
}
