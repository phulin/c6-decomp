#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.parts/DefinitionReferenceCollection.inl"
#include <utility>
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Agenda.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/RandomAgenda.cpp.h"
#include "au/GameCore/Definition/RandomAgendaAgendaReferencePropertyBuilder.cpp.h"
#include "au/GameCore/Definition/RandomAgendaCollectionBuilder.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "au/GameCore/Definition/RandomAgendaLeaderCollectionPropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Prototypes.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class RandomAgendaAgendaReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::RandomAgendaAgendaReferencePropertyBuilder> {
public:
    // XP2 declaration 0x229bea0
    static const char * GetPropertySql();
    // XP2 declaration 0x229bed0
    static void AssignProperty(GameCore::Definition::RandomAgenda * randomAgenda, const GameCore::Definition::Agenda * agendaReference);
};

inline const char * RandomAgendaAgendaReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Agendas as T1 "
           "inner join RandomAgendas as T2 on T2.AgendaType = T1.AgendaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void RandomAgendaAgendaReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomAgenda * row, const GameCore::Definition::Agenda * value) {
    row->SetAgendaReference(value);
}

class RandomAgendaLeaderCollectionPropertyBuilder : public GameCore::Definition::CollectionPropertyBuilder<GameCore::Definition::RandomAgendaLeaderCollectionPropertyBuilder, GameCore::Definition::DefinitionReferenceCollection<GameCore::Definition::Leader> > {
public:
    // XP2 declaration 0x229bef0
    static const char * GetPropertySql();
    // XP2 declaration 0x229bf30
    static void AssignProperty(GameCore::Definition::RandomAgenda * randomAgenda, GameCore::Definition::LeaderReferenceCollection && leaderCollection);
};

inline const char * RandomAgendaLeaderCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Leaders as T1 "
           "inner join AgendaPreferredLeaders as T2 on T2.LeaderType = T1.LeaderType "
           "inner join RandomAgendas as T3 on T3.AgendaType = T2.AgendaType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

inline void RandomAgendaLeaderCollectionPropertyBuilder::AssignProperty(RandomAgenda * randomAgenda, LeaderReferenceCollection && leaderCollection) {
    randomAgenda->SetLeaderCollection(std::move(leaderCollection));
}

// Linux XP2 RVA 0x231d8b0
const char * RandomAgenda::GetTypeName() const {
    return m_AgendaType.c_str();
}

// Linux XP2 RVA 0x2207dc0
GameCore::Definition::RandomAgenda * RandomAgendaCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2244340
    auto* row = new RandomAgenda();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaType(query->GetText(1));
    row->SetGameLimit(query->GetInt(2));
    return row;
}

// Linux XP2 RVA 0x2207e90
void ResolveReferences_RandomAgendaAgendaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaCollection & rows, const GameCore::Definition::AgendaCollection & targets) {
    RandomAgendaAgendaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2207ea0
void ResolveReferences_RandomAgendaLeaderCollection(::Database::IDatabaseConnection1 * db, GameCore::Definition::RandomAgendaCollection & rows, const GameCore::Definition::LeaderCollection & targets) {
    RandomAgendaLeaderCollectionPropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
