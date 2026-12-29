#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class LeaderTrait final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_LeaderType;
    ::String::Basic m_TraitType;
public:
    // XP2 declaration 0x223e040
    LeaderTrait() = default;
    // XP2 declaration 0x227dc30
    // XP2 declaration 0x227dc60
    LeaderTrait(const GameCore::Definition::LeaderTrait &);
    LeaderTrait(GameCore::Definition::LeaderTrait &&);
    GameCore::Definition::LeaderTrait & operator=(const GameCore::Definition::LeaderTrait &);
    GameCore::Definition::LeaderTrait & operator=(GameCore::Definition::LeaderTrait &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x223e0a0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22e32a0
    void SetCollectionIndex(uint32 index);
    const char * GetLeaderType() const;
    // XP2 declaration 0x22016b0
    void SetLeaderType(const char * leaderType);
    const char * GetTraitType() const;
    // XP2 declaration 0x22016d0
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x231cd50
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class LeaderTrait; }

namespace GameCore::Definition {

class LeaderTraitCollectionBuilder {
public:
    // XP2 declaration 0x22016f0
    static GameCore::Definition::LeaderTrait * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x2201790
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x22017a0
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::LeaderTrait::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::LeaderTrait::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void LeaderTrait::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
    } else {
        m_LeaderType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void LeaderTrait::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void LeaderTrait::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * LeaderTraitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from LeaderTraits";
}
}
namespace GameCore::Definition {
inline const char * LeaderTraitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, LeaderType, TraitType FROM LeaderTraits ORDER BY rowid";
}
}
