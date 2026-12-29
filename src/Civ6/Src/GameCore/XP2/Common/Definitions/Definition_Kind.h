#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class Kind final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    int32 m_Hash;
    ::String::Basic m_Kind;
public:
    // XP2 declaration 0x223d900
    Kind() = default;
    // XP2 declaration 0x227dac0
    // XP2 declaration 0x227daf0
    Kind(const GameCore::Definition::Kind &);
    Kind(GameCore::Definition::Kind &&);
    GameCore::Definition::Kind & operator=(const GameCore::Definition::Kind &);
    GameCore::Definition::Kind & operator=(GameCore::Definition::Kind &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223d940
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e1f50
    void SetCollectionIndex(uint32 index);
    int32 GetHash() const;
    // XP2 declaration 0x223d950
    void SetHash(int32 hash);
    const char * GetKind() const;
    // XP2 declaration 0x2201270
    void SetKind(const char * kind);
    // XP2 declaration 0x231cc80
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Kind; }

namespace GameCore::Definition {

class KindCollectionBuilder {
public:
    // XP2 declaration 0x2201290
    static GameCore::Definition::Kind * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201330
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x2201340
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::Kind::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::Kind::SetHash(int32 hash) {
    this->m_Hash = hash;
}
inline void GameCore::Definition::Kind::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void Kind::SetKind(const char * kind) {
    if (kind) {
        m_Kind = kind;
    } else {
        m_Kind.Empty();
    }
}
}
namespace GameCore::Definition {
inline void Kind::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * KindCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Kinds";
}
}
namespace GameCore::Definition {
inline const char * KindCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Hash, Kind FROM Kinds ORDER BY rowid";
}
}
