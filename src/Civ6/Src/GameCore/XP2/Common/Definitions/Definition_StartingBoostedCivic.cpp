#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedCivic.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class StartingBoostedCivicCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedCivicCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23210f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2321100
    static void AssignProperty(GameCore::Definition::StartingBoostedCivic * startingBoostedCivic, const GameCore::Definition::Civic * civicReference);
};

inline const char * StartingBoostedCivicCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join StartingBoostedCivics as T2 on T2.Civic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartingBoostedCivicCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedCivic * row, const GameCore::Definition::Civic * value) {
    row->SetCivicReference(value);
}

class StartingBoostedCivicEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedCivicEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321120
    static const char * GetPropertySql();
    // XP2 declaration 0x2321130
    static void AssignProperty(GameCore::Definition::StartingBoostedCivic * startingBoostedCivic, const GameCore::Definition::Era * eraReference);
};

inline const char * StartingBoostedCivicEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join StartingBoostedCivics as T2 on T2.Era = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartingBoostedCivicEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedCivic * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}

// Linux XP2 RVA 0x2218580
GameCore::Definition::StartingBoostedCivic * StartingBoostedCivicCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226f0e0
    auto* row = new StartingBoostedCivic();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivic(query->GetText(1));
    row->SetEra(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2211b40
void ResolveReferences_StartingBoostedCivicCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBoostedCivicCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    StartingBoostedCivicCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211b50
void ResolveReferences_StartingBoostedCivicEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBoostedCivicCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartingBoostedCivicEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218540
void StartingBoostedCivic::SetCivic(const char * civic) {
    if (civic) {
        m_Civic = civic;
    } else {
        m_Civic.Empty();
    }
}

// Linux XP2 RVA 0x2218560
void StartingBoostedCivic::SetEra(const char * era) {
    if (era) {
        m_Era = era;
    } else {
        m_Era.Empty();
    }
}

// Linux XP2 RVA 0x2218620
const char * StartingBoostedCivicCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartingBoostedCivics";
}

// Linux XP2 RVA 0x2218630
const char * StartingBoostedCivicCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Civic, Era FROM StartingBoostedCivics ORDER BY rowid";
}

} // namespace GameCore::Definition
