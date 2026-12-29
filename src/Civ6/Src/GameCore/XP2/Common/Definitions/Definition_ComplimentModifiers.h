#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class ComplimentModifiers final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_CommemorationType;
    ::String::Basic m_ModifierId;
public:
    // XP2 declaration 0x222af10
    ComplimentModifiers() = default;
    // XP2 declaration 0x227a320
    // XP2 declaration 0x227a350
    ComplimentModifiers(const GameCore::Definition::ComplimentModifiers &);
    ComplimentModifiers(GameCore::Definition::ComplimentModifiers &&);
    GameCore::Definition::ComplimentModifiers & operator=(const GameCore::Definition::ComplimentModifiers &);
    GameCore::Definition::ComplimentModifiers & operator=(GameCore::Definition::ComplimentModifiers &&);
    // XP2 declaration 0x228b7a0
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x222af70
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ba170
    void SetCollectionIndex(uint32 index);
    const char * GetCommemorationType() const;
    // XP2 declaration 0x21f0a90
    void SetCommemorationType(const char * commemorationType);
    const char * GetModifierId() const;
    // XP2 declaration 0x21f0ab0
    void SetModifierId(const char * modifierId);
    // XP2 declaration 0x231b530
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ComplimentModifiers; }

namespace GameCore::Definition {

class ComplimentModifiersCollectionBuilder {
public:
    // XP2 declaration 0x21f0ad0
    static GameCore::Definition::ComplimentModifiers * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f0b70
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f0b80
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::ComplimentModifiers::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::ComplimentModifiers::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::ComplimentModifiers::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void ComplimentModifiers::SetCommemorationType(const char * commemorationType) {
    if (commemorationType) {
        m_CommemorationType = commemorationType;
    } else {
        m_CommemorationType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ComplimentModifiers::SetModifierId(const char * modifierId) {
    if (modifierId) {
        m_ModifierId = modifierId;
    } else {
        m_ModifierId.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ComplimentModifiers::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * ComplimentModifiersCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ComplimentModifiers";
}
}
namespace GameCore::Definition {
inline const char * ComplimentModifiersCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CommemorationType, ModifierId FROM ComplimentModifiers ORDER BY rowid";
}
}
