#pragma once

#include "Libraries.hpp"

namespace Database { class IDatabaseQuery1; }
namespace GameCore::Definition { class Agenda; }

#include "GameCore/Definition/IProperties.hpp"
#include "String/Basic.hpp"
#include "String/BasicT.hpp"
#include "int32.hpp"
#include "uint32.hpp"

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
    virtual ~ExclusiveAgenda();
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
