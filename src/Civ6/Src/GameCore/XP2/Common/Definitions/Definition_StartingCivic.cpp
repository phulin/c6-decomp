#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class StartingCivicCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingCivicCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321270
    static const char * GetPropertySql();
    // XP2 declaration 0x2321280
    static void AssignProperty(GameCore::Definition::StartingCivic * startingCivic, const GameCore::Definition::Civic * civicReference);
};

inline const char * StartingCivicCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join StartingCivics as T2 on T2.Civic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartingCivicCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingCivic * row, const GameCore::Definition::Civic * value) {
    row->SetCivicReference(value);
}

class StartingCivicEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingCivicEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23212a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23212b0
    static void AssignProperty(GameCore::Definition::StartingCivic * startingCivic, const GameCore::Definition::Era * eraReference);
};

inline const char * StartingCivicEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join StartingCivics as T2 on T2.Era = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartingCivicEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingCivic * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}

// Linux XP2 RVA 0x22189e0
GameCore::Definition::StartingCivic * StartingCivicCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226fa70
    auto* row = new StartingCivic();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivic(query->GetText(1));
    row->SetEra(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2211bc0
void ResolveReferences_StartingCivicCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingCivicCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    StartingCivicCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211bd0
void ResolveReferences_StartingCivicEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingCivicCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartingCivicEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingCivic.parts/StartingCivic.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22189a0
void StartingCivic::SetCivic(const char * civic) {
    if (civic) {
        m_Civic = civic;
    } else {
        m_Civic.Empty();
    }
}

// Linux XP2 RVA 0x22189c0
void StartingCivic::SetEra(const char * era) {
    if (era) {
        m_Era = era;
    } else {
        m_Era.Empty();
    }
}

// Linux XP2 RVA 0x2218a80
const char * StartingCivicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartingCivics";
}

// Linux XP2 RVA 0x2218a90
const char * StartingCivicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Civic, Era FROM StartingCivics ORDER BY rowid";
}

} // namespace GameCore::Definition
