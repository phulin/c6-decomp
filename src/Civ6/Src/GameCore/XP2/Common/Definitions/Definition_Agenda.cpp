#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include "Civ6/Src/GameCore/Shared/Optional.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/src/GameCore/Definition/AgendaAccess.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.parts/Agenda.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.parts/RandomAgenda.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.parts/Trait.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class AgendaFirstExclusionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaFirstExclusionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> > {
public:
    // XP2 declaration 0x2282270
    static const char * GetPropertySql();
    // XP2 declaration 0x22822d0
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && firstExclusions);
};

inline const char * AgendaFirstExclusionsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join ExclusiveAgendas as T2 on T2.AgendaTwo = T1.AgendaType "
           "inner join Agendas as T3 on T3.AgendaType = T2.AgendaOne "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void AgendaFirstExclusionsPropertyBuilder::AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && firstExclusions) {
    agenda->SetFirstExclusions(std::move(firstExclusions));
}

class AgendaRandomAgendaCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaRandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda> > {
public:
    // XP2 declaration 0x22825b0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282640
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection);
};

inline const char * AgendaRandomAgendaCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomAgendas as T1 "
           "inner join Agendas as T2 on T2.AgendaType = T1.AgendaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

inline void AgendaRandomAgendaCollectionPropertyBuilder::AssignProperty(Agenda * agenda, RandomAgendaReferenceCollection && randomAgendaCollection) {
    agenda->SetRandomAgendaCollection(std::move(randomAgendaCollection));
}

class AgendaSecondExclusionsPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaSecondExclusionsPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> > {
public:
    // XP2 declaration 0x2282930
    static const char * GetPropertySql();
    // XP2 declaration 0x2282940
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::AgendaReferenceCollection && secondExclusions);
};

inline const char * AgendaSecondExclusionsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join ExclusiveAgendas as T2 on T2.AgendaOne = T1.AgendaType "
           "inner join Agendas as T3 on T3.AgendaType = T2.AgendaTwo "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void AgendaSecondExclusionsPropertyBuilder::AssignProperty(Agenda * agenda, AgendaReferenceCollection && secondExclusions) {
    agenda->SetSecondExclusions(std::move(secondExclusions));
}

class AgendaTraitCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaTraitCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Trait> > {
public:
    // XP2 declaration 0x2282960
    static const char * GetPropertySql();
    // XP2 declaration 0x22829f0
    static void AssignProperty(GameCore::Definition::Agenda * agenda, GameCore::Definition::TraitReferenceCollection && traitCollection);
};

inline const char * AgendaTraitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join AgendaTraits as T2 on T2.TraitType = T1.TraitType "
           "inner join Agendas as T3 on T3.AgendaType = T2.AgendaType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void AgendaTraitCollectionPropertyBuilder::AssignProperty(Agenda * agenda, TraitReferenceCollection && traitCollection) {
    agenda->SetTraitCollection(std::move(traitCollection));
}

// Linux XP2 RVA 0x21e8000
void Agenda::SetOperationList(const char * operationList) {
    if (operationList) m_OperationList = operationList;
    else m_OperationList.Clear();
}

// Linux XP2 RVA 0x2278180
// Linux XP2 RVA 0x22781f0

// Linux XP2 RVA 0x2915650
const TraitReferenceCollection & Agenda::GetTraitCollection() const {
    return m_TraitCollection;
}

// Linux XP2 RVA 0x21e8060
GameCore::Definition::Agenda * AgendaCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2220790
    auto* row = new Agenda();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaType(query->GetText(1));
    row->SetDescription(query->GetText(2));
    row->SetName(query->GetText(3));
    if (query->ColumnType(4) == Database::ColumnTypes::COLTYPE_NULL) {
        row->SetOperationList(nullptr);
    } else {
        row->SetOperationList(query->GetText(4));
    }
    return row;
}

// Linux XP2 RVA 0x21e81a0
void ResolveReferences_AgendaFirstExclusions(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    AgendaFirstExclusionsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e81b0
void ResolveReferences_AgendaRandomAgendaCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaCollection & rows, const GameCore::Definition::RandomAgendaCollection & targets) {
    AgendaRandomAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e81c0
void ResolveReferences_AgendaSecondExclusions(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    AgendaSecondExclusionsPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e81d0
void ResolveReferences_AgendaTraitCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    AgendaTraitCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e7f80
void Agenda::SetAgendaType(const char * agendaType) {
    if (agendaType) {
        m_AgendaType = agendaType;
        m_AgendaTypeHash = GameCore::Utilities::MakeHash(agendaType);
    } else {
        m_AgendaType.Empty();
        m_AgendaTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21e7fc0
void Agenda::SetDescription(const char * description) {
    if (description) {
        m_Description = description;
    } else {
        m_Description.Empty();
    }
}

// Linux XP2 RVA 0x21e7fe0
void Agenda::SetName(const char * name) {
    if (name) {
        m_Name = name;
    } else {
        m_Name.Empty();
    }
}

// Linux XP2 RVA 0x21e8180
const char * AgendaCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Agendas";
}

// Linux XP2 RVA 0x21e8190
const char * AgendaCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaType, Description, Name, OperationList FROM Agendas ORDER BY rowid";
}

} // namespace GameCore::Definition
