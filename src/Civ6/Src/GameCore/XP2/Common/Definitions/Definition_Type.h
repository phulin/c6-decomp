#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Type final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    uint32 m_TypeHash;
    int32 m_Hash;
    ::String::Basic m_Kind;
    ::String::Basic m_Type;
public:
    // XP2 declaration 0x22732b0
    Type() = default;
    // XP2 declaration 0x2281140
    // XP2 declaration 0x2281170
    Type(const GameCore::Definition::Type &);
    Type(GameCore::Definition::Type &&);
    GameCore::Definition::Type & operator=(const GameCore::Definition::Type &);
    GameCore::Definition::Type & operator=(GameCore::Definition::Type &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2273310
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x230eeb0
    void SetCollectionIndex(uint32 index);
    // XP2 declaration 0x230f3e0
    uint32 GetTypeHash() const;
    // XP2 declaration 0x231ec70
    const char * GetTypeName() const;
    int32 GetHash() const;
    // XP2 declaration 0x2273320
    void SetHash(int32 hash);
    const char * GetKind() const;
    // XP2 declaration 0x221ae00
    void SetKind(const char * kind);
    const char * GetType() const;
    // XP2 declaration 0x221ae20
    void SetType(const char * type);
    // XP2 declaration 0x231ec40
    void ResolveProperties(::Database::IDatabaseQuery1 * pQuery);
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Type; }

namespace GameCore::Definition {

class TypeCollectionBuilder {
public:
    // XP2 declaration 0x221ae60
    static GameCore::Definition::Type * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x221af20
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x221af30
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
inline void GameCore::Definition::Type::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Type::SetHash(int32 hash) {
    this->m_Hash = hash;
}
inline void GameCore::Definition::Type::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
inline uint32 GameCore::Definition::Type::GetTypeHash() const {
    return m_TypeHash;
}
namespace GameCore::Definition {
inline void Type::SetKind(const char * kind) {
    if (kind) {
        m_Kind = kind;
    } else {
        m_Kind.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Type::SetType(const char * type) {
    if (type) {
        m_Type = type;
        m_TypeHash = GameCore::Utilities::MakeHash(type);
    } else {
        m_Type.Empty();
        m_TypeHash = 0;
    }
}
}
namespace GameCore::Definition {
inline void Type::ResolveProperties(::Database::IDatabaseQuery1 * query) {
    _ResolveProperties(query, GetTypeName());
}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * TypeCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Types";
}
}
namespace GameCore::Definition {
inline const char * TypeCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Hash, Kind, Type FROM Types ORDER BY rowid";
}
}
