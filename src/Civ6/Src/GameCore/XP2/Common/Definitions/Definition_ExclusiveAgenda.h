#pragma once

#include "Reconstruction/inc/Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Agenda; }

#include "Civ6/Src/GameCore/Shared/Base/Definition_IProperties.h"
#include "CivTech/Libs/String/Common/String_Basic.h"

#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/int32.hpp"
#include "CivTech/Libs/Platform/Windows/Platform_BaseTypes.parts/uint32.hpp"

namespace GameCore::Definition {

class ExclusiveAgenda final : public GameCore::Definition::IProperties {
    int32 m_DatabaseRowId;
    uint32 m_CollectionIndex;
    ::String::Basic m_AgendaOne;
    ::String::Basic m_AgendaTwo;
    const GameCore::Definition::Agenda * m_AgendaOneReference;
    const GameCore::Definition::Agenda * m_AgendaTwoReference;
public:
    // XP2 declaration 0x2233400
    ExclusiveAgenda() = default;
    // XP2 declaration 0x227bbf0
    // XP2 declaration 0x227bc20
    ExclusiveAgenda(const GameCore::Definition::ExclusiveAgenda &);
    ExclusiveAgenda(GameCore::Definition::ExclusiveAgenda &&);
    GameCore::Definition::ExclusiveAgenda & operator=(const GameCore::Definition::ExclusiveAgenda &);
    GameCore::Definition::ExclusiveAgenda & operator=(GameCore::Definition::ExclusiveAgenda &&);
    // XP2 declaration 0x2292930
    int32 GetDatabaseRowId() const noexcept;
    // XP2 declaration 0x2233460
    void SetDatabaseRowId(int32 rowId);
    uint32 GetCollectionIndex() const;
    // XP2 declaration 0x22ca5e0
    void SetCollectionIndex(uint32 index);
    const char * GetAgendaOne() const;
    // XP2 declaration 0x21f8620
    void SetAgendaOne(const char * agendaOne);
    const char * GetAgendaTwo() const;
    // XP2 declaration 0x21f8640
    void SetAgendaTwo(const char * agendaTwo);
    const GameCore::Definition::Agenda * GetAgendaOneReference() const;
    // XP2 declaration 0x2292950
    void SetAgendaOneReference(const GameCore::Definition::Agenda * agendaOneReference);
    const GameCore::Definition::Agenda * GetAgendaTwoReference() const;
    // XP2 declaration 0x2292980
    void SetAgendaTwoReference(const GameCore::Definition::Agenda * agendaTwoReference);
    // XP2 declaration 0x231bec0
    void ResolveProperties(::Database::IDatabaseQuery1 * db) noexcept;
};

} // namespace GameCore::Definition

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class ExclusiveAgenda; }

namespace GameCore::Definition {

class ExclusiveAgendaCollectionBuilder {
public:
    // XP2 declaration 0x21f8660
    static GameCore::Definition::ExclusiveAgenda * BuildDefinition(::Database::IDatabaseQuery1 * pQuery);
    // XP2 declaration 0x21f8700
    static const char * GetBuilderCountSql();
    // XP2 declaration 0x21f8710
    static const char * GetBuilderSql();
};

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
inline void GameCore::Definition::ExclusiveAgenda::SetDatabaseRowId(int32 rowId) {
    this->m_DatabaseRowId = rowId;
}
inline int32 GameCore::Definition::ExclusiveAgenda::GetDatabaseRowId() const noexcept {
    return m_DatabaseRowId;
}
inline void GameCore::Definition::ExclusiveAgenda::SetCollectionIndex(uint32 index) {
    this->m_CollectionIndex = index;
}
namespace GameCore::Definition {
inline void ExclusiveAgenda::SetAgendaOne(const char * agendaOne) {
    if (agendaOne) {
        m_AgendaOne = agendaOne;
    } else {
        m_AgendaOne.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ExclusiveAgenda::SetAgendaTwo(const char * agendaTwo) {
    if (agendaTwo) {
        m_AgendaTwo = agendaTwo;
    } else {
        m_AgendaTwo.Empty();
    }
}
}
namespace GameCore::Definition {
inline void ExclusiveAgenda::SetAgendaOneReference(const GameCore::Definition::Agenda * agendaOneReference) { m_AgendaOneReference = agendaOneReference; }
}
namespace GameCore::Definition {
inline void ExclusiveAgenda::SetAgendaTwoReference(const GameCore::Definition::Agenda * agendaTwoReference) { m_AgendaTwoReference = agendaTwoReference; }
}
namespace GameCore::Definition {
inline void ExclusiveAgenda::ResolveProperties(::Database::IDatabaseQuery1 *) noexcept {}
}
namespace GameCore::Definition {
}

namespace GameCore::Definition {
inline const char * ExclusiveAgendaCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ExclusiveAgendas";
}
}
namespace GameCore::Definition {
inline const char * ExclusiveAgendaCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaOne, AgendaTwo FROM ExclusiveAgendas ORDER BY rowid";
}
}
