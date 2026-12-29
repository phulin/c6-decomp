#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda_XP2.parts/RandomAgenda_XP2.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class RandomAgenda_XP2AgendaReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgenda_XP2AgendaReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229c730
    static const char * GetPropertySql();
    // XP2 declaration 0x229c770
    static void AssignProperty(GameCore::Definition::RandomAgenda_XP2 * randomAgenda_XP2, const GameCore::Definition::Agenda * agendaReference);
};

inline const char * RandomAgenda_XP2AgendaReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join RandomAgendas_XP2 as T2 on T2.AgendaType = T1.AgendaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void RandomAgenda_XP2AgendaReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgenda_XP2 * row, const GameCore::Definition::Agenda * value) {
    row->SetAgendaReference(value);
}

class RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::RandomAgenda> > {
public:
    // XP2 declaration 0x229c790
    static const char * GetPropertySql();
    // XP2 declaration 0x229c7a0
    static void AssignProperty(GameCore::Definition::RandomAgenda_XP2 * randomAgenda_XP2, GameCore::Definition::RandomAgendaReferenceCollection && randomAgendaCollection);
};

inline const char * RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomAgendas as T1 "
           "inner join Agendas as T2 on T2.AgendaType = T1.AgendaType "
           "inner join RandomAgendas_XP2 as T3 on T3.AgendaType = T2.AgendaType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder::AssignProperty(RandomAgenda_XP2 * randomAgenda_XP2, RandomAgendaReferenceCollection && randomAgendaCollection) {
    randomAgenda_XP2->SetRandomAgendaCollection(std::move(randomAgendaCollection));
}

// Linux XP2 RVA 0x231d8f0
const char * RandomAgenda_XP2::GetTypeName() const {
    return m_AgendaType.c_str();
}

// Linux XP2 RVA 0x2208410
GameCore::Definition::RandomAgenda_XP2 * RandomAgenda_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2244e40
    auto* row = new RandomAgenda_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaTag(query->GetText(1));
    row->SetAgendaType(query->GetText(2));
    row->SetIsRequiresReligion(query->GetBool(3));
    return row;
}

// Linux XP2 RVA 0x2208500
void ResolveReferences_RandomAgenda_XP2AgendaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgenda_XP2Collection & rows, const GameCore::Definition::AgendaCollection & targets) {
    RandomAgenda_XP2AgendaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2208510
void ResolveReferences_RandomAgenda_XP2RandomAgendaCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgenda_XP2Collection & rows, const GameCore::Definition::RandomAgendaCollection & targets) {
    RandomAgenda_XP2RandomAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22083b0
void RandomAgenda_XP2::SetAgendaTag(const char * agendaTag) {
    if (agendaTag) {
        m_AgendaTag = agendaTag;
    } else {
        m_AgendaTag.Empty();
    }
}

// Linux XP2 RVA 0x22083d0
void RandomAgenda_XP2::SetAgendaType(const char * agendaType) {
    if (agendaType) {
        m_AgendaType = agendaType;
        m_AgendaTypeHash = GameCore::Utilities::MakeHash(agendaType);
    } else {
        m_AgendaType.Empty();
        m_AgendaTypeHash = 0;
    }
}

// Linux XP2 RVA 0x22084e0
const char * RandomAgenda_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from RandomAgendas_XP2";
}

// Linux XP2 RVA 0x22084f0
const char * RandomAgenda_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaTag, AgendaType, RequiresReligion FROM RandomAgendas_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
