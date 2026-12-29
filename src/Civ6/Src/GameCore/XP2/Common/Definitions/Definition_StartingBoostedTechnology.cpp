#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_StartingBoostedTechnology.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Era.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class StartingBoostedTechnologyEraReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedTechnologyEraReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321150
    static const char * GetPropertySql();
    // XP2 declaration 0x2321160
    static void AssignProperty(GameCore::Definition::StartingBoostedTechnology * startingBoostedTechnology, const GameCore::Definition::Era * eraReference);
};

inline const char * StartingBoostedTechnologyEraReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Eras as T1 "
           "inner join StartingBoostedTechnologies as T2 on T2.Era = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartingBoostedTechnologyEraReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedTechnology * row, const GameCore::Definition::Era * value) {
    row->SetEraReference(value);
}

class StartingBoostedTechnologyTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::StartingBoostedTechnologyTechnologyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2321180
    static const char * GetPropertySql();
    // XP2 declaration 0x2321190
    static void AssignProperty(GameCore::Definition::StartingBoostedTechnology * startingBoostedTechnology, const GameCore::Definition::Technology * technologyReference);
};

inline const char * StartingBoostedTechnologyTechnologyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join StartingBoostedTechnologies as T2 on T2.Technology = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void StartingBoostedTechnologyTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartingBoostedTechnology * row, const GameCore::Definition::Technology * value) {
    row->SetTechnologyReference(value);
}

// Linux XP2 RVA 0x2218680
GameCore::Definition::StartingBoostedTechnology * StartingBoostedTechnologyCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x226f350
    auto* row = new StartingBoostedTechnology();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetEra(query->GetText(1));
    row->SetTechnology(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2211b60
void ResolveReferences_StartingBoostedTechnologyEraReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBoostedTechnologyCollection & rows, const GameCore::Definition::EraCollection & targets) {
    StartingBoostedTechnologyEraReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211b70
void ResolveReferences_StartingBoostedTechnologyTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::StartingBoostedTechnologyCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    StartingBoostedTechnologyTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

namespace GameCore::Definition {

// Linux XP2 RVA 0x2218640
void StartingBoostedTechnology::SetEra(const char * era) {
    if (era) {
        m_Era = era;
    } else {
        m_Era.Empty();
    }
}

// Linux XP2 RVA 0x2218660
void StartingBoostedTechnology::SetTechnology(const char * technology) {
    if (technology) {
        m_Technology = technology;
    } else {
        m_Technology.Empty();
    }
}

// Linux XP2 RVA 0x2218720
const char * StartingBoostedTechnologyCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from StartingBoostedTechnologies";
}

// Linux XP2 RVA 0x2218730
const char * StartingBoostedTechnologyCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Era, Technology FROM StartingBoostedTechnologies ORDER BY rowid";
}

} // namespace GameCore::Definition
