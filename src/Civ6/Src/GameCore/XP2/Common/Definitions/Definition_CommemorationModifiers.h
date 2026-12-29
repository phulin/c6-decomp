#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class CommemorationModifiers final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CommemorationType;
    ::String::Basic m_ModifierId;
public:
    // XP2 declaration 0x222a920
    CommemorationModifiers() = default;
    // XP2 declaration 0x227a1b0
    // XP2 declaration 0x227a1e0
    CommemorationModifiers(const GameCore::Definition::CommemorationModifiers &);
    CommemorationModifiers(GameCore::Definition::CommemorationModifiers &&);
    GameCore::Definition::CommemorationModifiers & operator=(const GameCore::Definition::CommemorationModifiers &);
    GameCore::Definition::CommemorationModifiers & operator=(GameCore::Definition::CommemorationModifiers &&);
    // XP2 declaration 0x228b420
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222a980
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22b9650
    void SetCollectionIndex(uint32 index);
    const char * GetCommemorationType() const;
    // XP2 declaration 0x21f0490
    void SetCommemorationType(const char * commemorationType);
    const char * GetModifierId() const;
    // XP2 declaration 0x21f04b0
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x231b4c0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class CommemorationModifiers; }

namespace GameCore::Definition {

class CommemorationModifiersCollectionBuilder {
public:
    // XP2 declaration 0x21f04d0
    static GameCore::Definition::CommemorationModifiers * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0570
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0580
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::CommemorationModifiers::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::CommemorationModifiers::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::CommemorationModifiers::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void CommemorationModifiers::SetCommemorationType(const char * commemorationType) {
    if (commemorationType) {
        m_CommemorationType = commemorationType;
    } else {
        m_CommemorationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CommemorationModifiers::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}
}
namespace GameCore::Definition {
inline void CommemorationModifiers::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * CommemorationModifiersCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CommemorationModifiers";
}
}
namespace GameCore::Definition {
inline const char * CommemorationModifiersCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CommemorationType, ModifierId FROM CommemorationModifiers ORDER BY rowid";
}
}
