#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class TechnologyPrereqPrereqTechReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyPrereqPrereqTechReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2322780
    static const char * GetPropertySql();
    // XP2 declaration 0x2322790
    static void AssignProperty(GameCore::Definition::TechnologyPrereq * technologyPrereq, const GameCore::Definition::Technology * prereqTechReference);
};

inline const char * TechnologyPrereqPrereqTechReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join TechnologyPrereqs as T2 on T2.PrereqTech = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void TechnologyPrereqPrereqTechReferencePropertyBuilder::AssignProperty(GameCore::Definition::TechnologyPrereq * row, const GameCore::Definition::Technology * value) {
    row->SetPrereqTechReference(value);
}

class TechnologyPrereqTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyPrereqTechnologyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23227b0
    static const char * GetPropertySql();
    // XP2 declaration 0x23227c0
    static void AssignProperty(GameCore::Definition::TechnologyPrereq * technologyPrereq, const GameCore::Definition::Technology * technologyReference);
};

inline const char * TechnologyPrereqTechnologyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join TechnologyPrereqs as T2 on T2.Technology = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void TechnologyPrereqTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::TechnologyPrereq * row, const GameCore::Definition::Technology * value) {
    row->SetTechnologyReference(value);
}

// Linux XP2 RVA 0x2219920
GameCore::Definition::TechnologyPrereq * TechnologyPrereqCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2271aa0
    auto* row = new TechnologyPrereq();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetPrereqTech(query->GetText(1));
    row->SetTechnology(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2211d40
void ResolveReferences_TechnologyPrereqPrereqTechReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyPrereqCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    TechnologyPrereqPrereqTechReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2211d50
void ResolveReferences_TechnologyPrereqTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyPrereqCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    TechnologyPrereqTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyPrereq.parts/TechnologyPrereq.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22198e0
void TechnologyPrereq::SetPrereqTech(const char * value) {
    if (value) {
        m_PrereqTech = value;
    } else {
        m_PrereqTech.Empty();
    }
}

// Linux XP2 RVA 0x2219900
void TechnologyPrereq::SetTechnology(const char * value) {
    if (value) {
        m_Technology = value;
    } else {
        m_Technology.Empty();
    }
}

// Linux XP2 RVA 0x22199c0
const char * TechnologyPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from TechnologyPrereqs";
}

// Linux XP2 RVA 0x22199d0
const char * TechnologyPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, PrereqTech, Technology FROM TechnologyPrereqs ORDER BY rowid";
}

} // namespace GameCore::Definition
