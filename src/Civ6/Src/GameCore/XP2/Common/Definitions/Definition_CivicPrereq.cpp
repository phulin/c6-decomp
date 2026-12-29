#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class CivicPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22895f0
    static const char * GetPropertySql();
    // XP2 declaration 0x2289620
    static void AssignProperty(GameCore::Definition::CivicPrereq * civicPrereq, const GameCore::Definition::Civic * civicReference);
};

inline const char * CivicPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join CivicPrereqs as T2 on T2.Civic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void CivicPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::CivicPrereq * row, const GameCore::Definition::Civic * value) {
    row->SetCivicReference(value);
}

class CivicPrereqPrereqCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicPrereqPrereqCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2289640
    static const char * GetPropertySql();
    // XP2 declaration 0x2289650
    static void AssignProperty(GameCore::Definition::CivicPrereq * civicPrereq, const GameCore::Definition::Civic * prereqCivicReference);
};

inline const char * CivicPrereqPrereqCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join CivicPrereqs as T2 on T2.PrereqCivic = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void CivicPrereqPrereqCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::CivicPrereq * row, const GameCore::Definition::Civic * value) {
    row->SetPrereqCivicReference(value);
}

// Linux XP2 RVA 0x21ef640
GameCore::Definition::CivicPrereq * CivicPrereqCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2229510
    auto* row = new CivicPrereq();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivic(query->GetText(1));
    row->SetPrereqCivic(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21ef700
void ResolveReferences_CivicPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicPrereqCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    CivicPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ef710
void ResolveReferences_CivicPrereqPrereqCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicPrereqCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    CivicPrereqPrereqCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicPrereq.parts/CivicPrereq.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef600
void CivicPrereq::SetCivic(const char * value) {
    if (value) {
        m_Civic = value;
    } else {
        m_Civic.Empty();
    }
}

// Linux XP2 RVA 0x21ef620
void CivicPrereq::SetPrereqCivic(const char * value) {
    if (value) {
        m_PrereqCivic = value;
    } else {
        m_PrereqCivic.Empty();
    }
}

// Linux XP2 RVA 0x21ef6e0
const char * CivicPrereqCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivicPrereqs";
}

// Linux XP2 RVA 0x21ef6f0
const char * CivicPrereqCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Civic, PrereqCivic FROM CivicPrereqs ORDER BY rowid";
}

} // namespace GameCore::Definition
