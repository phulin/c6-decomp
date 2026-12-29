#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class AgendaTrait final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_AgendaType;
    ::String::Basic m_TraitType;
public:
    // XP2 declaration 0x2221130
    AgendaTrait() = default;
    // XP2 declaration 0x2278340
    // XP2 declaration 0x2278370
    AgendaTrait(const GameCore::Definition::AgendaTrait &);
    AgendaTrait(GameCore::Definition::AgendaTrait &&);
    GameCore::Definition::AgendaTrait & operator=(const GameCore::Definition::AgendaTrait &);
    GameCore::Definition::AgendaTrait & operator=(GameCore::Definition::AgendaTrait &&);
    int32 GetDatabaseRowId() const;
    // XP2 declaration 0x2221190
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22a8150
    void SetCollectionIndex(uint32 index);
    const char * GetAgendaType() const;
    // XP2 declaration 0x21e8410
    void SetAgendaType(const char * agendaType);
    const char * GetTraitType() const;
    // XP2 declaration 0x21e8430
    void SetTraitType(const char * traitType);
    // XP2 declaration 0x231aa40
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class AgendaTrait; }

namespace GameCore::Definition {

class AgendaTraitCollectionBuilder {
public:
    // XP2 declaration 0x21e8450
    static GameCore::Definition::AgendaTrait * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21e84f0
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21e8500
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::AgendaTrait::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline void GameCore::Definition::AgendaTrait::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void AgendaTrait::SetAgendaType(const char * agendaType) {
    if (agendaType) {
        m_AgendaType = agendaType;
    } else {
        m_AgendaType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void AgendaTrait::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}
}
namespace GameCore::Definition {
inline void AgendaTrait::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * AgendaTraitCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AgendaTraits";
}
}
namespace GameCore::Definition {
inline const char * AgendaTraitCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaType, TraitType FROM AgendaTraits ORDER BY rowid";
}
}
