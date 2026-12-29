#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaTag.parts/AgendaTag.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class AgendaTagRandomAgendaCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::AgendaTagRandomAgendaCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Agenda> > {
public:
    // XP2 declaration 0x2282dd0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282e10
    static void AssignProperty(GameCore::Definition::AgendaTag * agendaTag, GameCore::Definition::AgendaReferenceCollection && randomAgendaCollection);
};

inline const char * AgendaTagRandomAgendaCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join RandomAgendas_XP2 as T2 on T2.AgendaType = T1.AgendaType "
           "inner join AgendaTags as T3 on T3.AgendaTagType = T2.AgendaTag "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void AgendaTagRandomAgendaCollectionPropertyBuilder::AssignProperty(AgendaTag * agendaTag, AgendaReferenceCollection && randomAgendaCollection) {
    agendaTag->SetRandomAgendaCollection(std::move(randomAgendaCollection));
}

// Linux XP2 RVA 0x231aa10
const char * AgendaTag::GetTypeName() const {
    return m_AgendaTagType.c_str();
}

// Linux XP2 RVA 0x21e8360
GameCore::Definition::AgendaTag * AgendaTagCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2220fa0
    auto* row = new AgendaTag();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaTagType(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x21e8400
void ResolveReferences_AgendaTagRandomAgendaCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaTagCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    AgendaTagRandomAgendaCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8320
void AgendaTag::SetAgendaTagType(const char * agendaTagType) {
    if (agendaTagType) {
        m_AgendaTagType = agendaTagType;
        m_AgendaTagTypeHash = GameCore::Utilities::MakeHash(agendaTagType);
    } else {
        m_AgendaTagType.Empty();
        m_AgendaTagTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21e83e0
const char * AgendaTagCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AgendaTags";
}

// Linux XP2 RVA 0x21e83f0
const char * AgendaTagCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaTagType FROM AgendaTags ORDER BY rowid";
}

} // namespace GameCore::Definition
