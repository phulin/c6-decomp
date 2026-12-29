#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExclusiveAgenda.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class ExclusiveAgendaAgendaOneReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExclusiveAgendaAgendaOneReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2292900
    static const char * GetPropertySql();
    // XP2 declaration 0x2292940
    static void AssignProperty(GameCore::Definition::ExclusiveAgenda * exclusiveAgenda, const GameCore::Definition::Agenda * agendaOneReference);
};

inline const char * ExclusiveAgendaAgendaOneReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join ExclusiveAgendas as T2 on T2.AgendaOne = T1.AgendaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ExclusiveAgendaAgendaOneReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExclusiveAgenda * row, const GameCore::Definition::Agenda * value) {
    row->SetAgendaOneReference(value);
}

class ExclusiveAgendaAgendaTwoReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExclusiveAgendaAgendaTwoReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2292960
    static const char * GetPropertySql();
    // XP2 declaration 0x2292970
    static void AssignProperty(GameCore::Definition::ExclusiveAgenda * exclusiveAgenda, const GameCore::Definition::Agenda * agendaTwoReference);
};

inline const char * ExclusiveAgendaAgendaTwoReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join ExclusiveAgendas as T2 on T2.AgendaTwo = T1.AgendaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ExclusiveAgendaAgendaTwoReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExclusiveAgenda * row, const GameCore::Definition::Agenda * value) {
    row->SetAgendaTwoReference(value);
}

// Linux XP2 RVA 0x21f8660
GameCore::Definition::ExclusiveAgenda * ExclusiveAgendaCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2233400
    auto* row = new ExclusiveAgenda();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaOne(query->GetText(1));
    row->SetAgendaTwo(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f8720
void ResolveReferences_ExclusiveAgendaAgendaOneReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ExclusiveAgendaCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    ExclusiveAgendaAgendaOneReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f8730
void ResolveReferences_ExclusiveAgendaAgendaTwoReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ExclusiveAgendaCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    ExclusiveAgendaAgendaTwoReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f8620
void ExclusiveAgenda::SetAgendaOne(const char * agendaOne) {
    if (agendaOne) {
        m_AgendaOne = agendaOne;
    } else {
        m_AgendaOne.Empty();
    }
}

// Linux XP2 RVA 0x21f8640
void ExclusiveAgenda::SetAgendaTwo(const char * agendaTwo) {
    if (agendaTwo) {
        m_AgendaTwo = agendaTwo;
    } else {
        m_AgendaTwo.Empty();
    }
}

// Linux XP2 RVA 0x21f8700
const char * ExclusiveAgendaCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ExclusiveAgendas";
}

// Linux XP2 RVA 0x21f8710
const char * ExclusiveAgendaCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaOne, AgendaTwo FROM ExclusiveAgendas ORDER BY rowid";
}

} // namespace GameCore::Definition
