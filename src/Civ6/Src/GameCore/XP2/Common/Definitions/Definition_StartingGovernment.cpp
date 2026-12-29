#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingGovernment.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Government.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class StartingGovernmentEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingGovernmentEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23212d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23212e0
    static void AssignProperty(GameCore::Definition::StartingGovernment * startingGovernment, const GameCore::Definition::Era * eraReference);
};

inline const char * StartingGovernmentEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join StartingGovernments as T2 on T2.Era = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartingGovernmentEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingGovernment * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}

class StartingGovernmentGovernmentReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingGovernmentGovernmentReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321300
    static const char * GetPropertySql();
    // XP2 declaration 0x2321310
    static void AssignProperty(GameCore::Definition::StartingGovernment * startingGovernment, const GameCore::Definition::Government * governmentReference);
};

inline const char * StartingGovernmentGovernmentReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governments as T1 "
           "inner join StartingGovernments as T2 on T2.Government = T1.GovernmentType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartingGovernmentGovernmentReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingGovernment * row, const GameCore::Definition::Government * value) {
    row->SetGovernmentReference(value);
}

// Linux XP2 RVA 0x2218ae0
GameCore::Definition::StartingGovernment * StartingGovernmentCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226fce0
    auto* row = new StartingGovernment();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsChange(query->GetBool(1));
    row->SetEra(query->GetText(2));
    row->SetGovernment(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x2211be0
void ResolveReferences_StartingGovernmentEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingGovernmentCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartingGovernmentEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211bf0
void ResolveReferences_StartingGovernmentGovernmentReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingGovernmentCollection & rows, const GameCore::Definition::GovernmentCollection & targets) {
    StartingGovernmentGovernmentReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218aa0
void StartingGovernment::SetEra(const char * era) {
    if (era) {
        m_Era = era;
    } else {
        m_Era.Empty();
    }
}

// Linux XP2 RVA 0x2218ac0
void StartingGovernment::SetGovernment(const char * government) {
    if (government) {
        m_Government = government;
    } else {
        m_Government.Empty();
    }
}

// Linux XP2 RVA 0x2218ba0
const char * StartingGovernmentCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartingGovernments";
}

// Linux XP2 RVA 0x2218bb0
const char * StartingGovernmentCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Change, Era, Government FROM StartingGovernments ORDER BY rowid";
}

} // namespace GameCore::Definition
