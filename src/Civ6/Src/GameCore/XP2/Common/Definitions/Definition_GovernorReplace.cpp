#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorReplace.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GovernorReplace.parts/GovernorReplace.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class GovernorReplaceBaseGovernorReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorReplaceBaseGovernorReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295ab0
    static const char * GetPropertySql();
    // XP2 declaration 0x2295af0
    static void AssignProperty(GameCore::Definition::GovernorReplace * governorReplace, const GameCore::Definition::Governor * baseGovernorReference);
};

inline const char * GovernorReplaceBaseGovernorReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governors as T1 "
           "inner join GovernorReplaces as T2 on T2.ReplacesGovernorType = T1.GovernorType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GovernorReplaceBaseGovernorReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorReplace * row, const GameCore::Definition::Governor * value) {
    row->SetBaseGovernorReference(value);
}

class GovernorReplaceReplacementGovernorReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::GovernorReplaceReplacementGovernorReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2295b10
    static const char * GetPropertySql();
    // XP2 declaration 0x2295b20
    static void AssignProperty(GameCore::Definition::GovernorReplace * governorReplace, const GameCore::Definition::Governor * replacementGovernorReference);
};

inline const char * GovernorReplaceReplacementGovernorReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governors as T1 "
           "inner join GovernorReplaces as T2 on T2.UniqueGovernorType = T1.GovernorType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void GovernorReplaceReplacementGovernorReferencePropertyBuilder::AssignProperty(GameCore::Definition::GovernorReplace * row, const GameCore::Definition::Governor * value) {
    row->SetReplacementGovernorReference(value);
}

// Linux XP2 RVA 0x21fc020
GameCore::Definition::GovernorReplace * GovernorReplaceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22373d0
    auto* row = new GovernorReplace();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetReplacesGovernorType(query->GetText(1));
    row->SetUniqueGovernorType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21fc0e0
void ResolveReferences_GovernorReplaceBaseGovernorReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorReplaceCollection & rows, const GameCore::Definition::GovernorCollection & targets) {
    GovernorReplaceBaseGovernorReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fc0f0
void ResolveReferences_GovernorReplaceReplacementGovernorReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::GovernorReplaceCollection & rows, const GameCore::Definition::GovernorCollection & targets) {
    GovernorReplaceReplacementGovernorReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21fbfe0
void GovernorReplace::SetReplacesGovernorType(const char * replacesGovernorType) {
    if (replacesGovernorType) {
        m_ReplacesGovernorType = replacesGovernorType;
    } else {
        m_ReplacesGovernorType.Empty();
    }
}

// Linux XP2 RVA 0x21fc000
void GovernorReplace::SetUniqueGovernorType(const char * uniqueGovernorType) {
    if (uniqueGovernorType) {
        m_UniqueGovernorType = uniqueGovernorType;
    } else {
        m_UniqueGovernorType.Empty();
    }
}

// Linux XP2 RVA 0x21fc0c0
const char * GovernorReplaceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from GovernorReplaces";
}

// Linux XP2 RVA 0x21fc0d0
const char * GovernorReplaceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, ReplacesGovernorType, UniqueGovernorType FROM GovernorReplaces ORDER BY rowid";
}

} // namespace GameCore::Definition
