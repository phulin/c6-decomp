#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class GovernorModifiers final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_GovernorType;
    ::String::Basic m_ModifierId;
public:
    // XP2 declaration 0x2236c60
    GovernorModifiers() = default;
    // XP2 declaration 0x227c8a0
    // XP2 declaration 0x227c8d0
    GovernorModifiers(const GameCore::Definition::GovernorModifiers &);
    GovernorModifiers(GameCore::Definition::GovernorModifiers &&);
    GameCore::Definition::GovernorModifiers & operator=(const GameCore::Definition::GovernorModifiers &);
    GameCore::Definition::GovernorModifiers & operator=(GameCore::Definition::GovernorModifiers &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2236cc0
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22d58b0
    void SetCollectionIndex(uint32 index);
    const char * GetGovernorType() const;
    // XP2 declaration 0x21fb840
    void SetGovernorType(const char * governorType);
    const char * GetModifierId() const;
    // XP2 declaration 0x21fb860
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x231c5c0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class GovernorModifiers; }

namespace GameCore::Definition {

class GovernorModifiersCollectionBuilder {
public:
    // XP2 declaration 0x21fb880
    static GameCore::Definition::GovernorModifiers * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21fb920
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21fb930
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::GovernorModifiers::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::GovernorModifiers::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void GovernorModifiers::SetGovernorType(const char * governorType) {
    if (governorType) {
        m_GovernorType = governorType;
    } else {
        m_GovernorType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorModifiers::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}
}
namespace GameCore::Definition {
inline void GovernorModifiers::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * GovernorModifiersCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorModifiers";
}
}
namespace GameCore::Definition {
inline const char * GovernorModifiersCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GovernorType, ModifierId FROM GovernorModifiers ORDER BY rowid";
}
}
