#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RandomAgenda.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderCivilizations.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/LeaderTraits.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AgendaPreferredLeader.parts/AgendaPreferredLeader.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Leader.parts/Leader.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class AgendaPreferredLeaderLeaderReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AgendaPreferredLeaderLeaderReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282ce0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282d70
    static void AssignProperty(GameCore::Definition::AgendaPreferredLeader * agendaPreferredLeader, const GameCore::Definition::Leader * leaderReference);
};

inline const char * AgendaPreferredLeaderLeaderReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Leaders as T1 "
           "inner join AgendaPreferredLeaders as T2 on T2.LeaderType = T1.LeaderType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void AgendaPreferredLeaderLeaderReferencePropertyBuilder::AssignProperty(GameCore::Definition::AgendaPreferredLeader * row, const GameCore::Definition::Leader * value) {
    row->SetLeaderReference(value);
}

class AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282da0
    static const char * GetPropertySql();
    // XP2 declaration 0x2282db0
    static void AssignProperty(GameCore::Definition::AgendaPreferredLeader * agendaPreferredLeader, const GameCore::Definition::RandomAgenda * randomAgendaReference);
};

inline const char * AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from RandomAgendas as T1 "
           "inner join AgendaPreferredLeaders as T2 on T2.AgendaType = T1.AgendaType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::AssignProperty(GameCore::Definition::AgendaPreferredLeader * row, const GameCore::Definition::RandomAgenda * value) {
    row->SetRandomAgendaReference(value);
}

// Linux XP2 RVA 0x21e8220
GameCore::Definition::AgendaPreferredLeader * AgendaPreferredLeaderCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2220d20
    auto* row = new AgendaPreferredLeader();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAgendaType(query->GetText(1));
    row->SetLeaderType(query->GetText(2));
    row->SetPercentageChance(query->GetInt(3));
    return row;
}

// Linux XP2 RVA 0x21e8300
void ResolveReferences_AgendaPreferredLeaderLeaderReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaPreferredLeaderCollection & rows, const GameCore::Definition::LeaderCollection & targets) {
    AgendaPreferredLeaderLeaderReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e8310
void ResolveReferences_AgendaPreferredLeaderRandomAgendaReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::AgendaPreferredLeaderCollection & rows, const GameCore::Definition::RandomAgendaCollection & targets) {
    AgendaPreferredLeaderRandomAgendaReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21e81e0
void AgendaPreferredLeader::SetAgendaType(const char * agendaType) {
    if (agendaType) {
        m_AgendaType = agendaType;
    } else {
        m_AgendaType.Empty();
    }
}

// Linux XP2 RVA 0x21e8200
void AgendaPreferredLeader::SetLeaderType(const char * leaderType) {
    if (leaderType) {
        m_LeaderType = leaderType;
    } else {
        m_LeaderType.Empty();
    }
}

// Linux XP2 RVA 0x21e82e0
const char * AgendaPreferredLeaderCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from AgendaPreferredLeaders";
}

// Linux XP2 RVA 0x21e82f0
const char * AgendaPreferredLeaderCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AgendaType, LeaderType, PercentageChance FROM AgendaPreferredLeaders ORDER BY rowid";
}

} // namespace GameCore::Definition
