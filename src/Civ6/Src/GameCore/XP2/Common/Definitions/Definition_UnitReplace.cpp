#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class UnitReplaceBaseUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitReplaceBaseUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23256a0
    static const char * GetPropertySql();
    // XP2 declaration 0x23256b0
    static void AssignProperty(GameCore::Definition::UnitReplace * unitReplace, const GameCore::Definition::Unit * baseUnitReference);
};

inline const char * UnitReplaceBaseUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join UnitReplaces as T2 on T2.ReplacesUnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitReplaceBaseUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitReplace * row, const GameCore::Definition::Unit * value) {
    row->SetBaseUnitReference(value);
}

class UnitReplaceReplacementUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::UnitReplaceReplacementUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23256d0
    static const char * GetPropertySql();
    // XP2 declaration 0x23256e0
    static void AssignProperty(GameCore::Definition::UnitReplace * unitReplace, const GameCore::Definition::Unit * replacementUnitReference);
};

inline const char * UnitReplaceReplacementUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join UnitReplaces as T2 on T2.CivUniqueUnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void UnitReplaceReplacementUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::UnitReplace * row, const GameCore::Definition::Unit * value) {
    row->SetReplacementUnitReference(value);
}

// Linux XP2 RVA 0x231f1d0
const char * UnitReplace::GetTypeName() const {
    return m_CivUniqueUnitType.c_str();
}

// Linux XP2 RVA 0x221ded0
GameCore::Definition::UnitReplace * UnitReplaceCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2276a30
    auto* row = new UnitReplace();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivUniqueUnitType(query->GetText(1));
    row->SetReplacesUnitType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2212090
void ResolveReferences_UnitReplaceBaseUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitReplaceCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitReplaceBaseUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x22120a0
void ResolveReferences_UnitReplaceReplacementUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::UnitReplaceCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    UnitReplaceReplacementUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitReplace.parts/UnitReplace.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x221de70
void UnitReplace::SetCivUniqueUnitType(const char * civUniqueUnitType) {
    if (civUniqueUnitType) {
        m_CivUniqueUnitType = civUniqueUnitType;
        m_CivUniqueUnitTypeHash = GameCore::Utilities::MakeHash(civUniqueUnitType);
    } else {
        m_CivUniqueUnitType.Empty();
        m_CivUniqueUnitTypeHash = 0;
    }
}

// Linux XP2 RVA 0x221deb0
void UnitReplace::SetReplacesUnitType(const char * replacesUnitType) {
    if (replacesUnitType) {
        m_ReplacesUnitType = replacesUnitType;
    } else {
        m_ReplacesUnitType.Empty();
    }
}

// Linux XP2 RVA 0x221df70
const char * UnitReplaceCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitReplaces";
}

// Linux XP2 RVA 0x221df80
const char * UnitReplaceCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivUniqueUnitType, ReplacesUnitType FROM UnitReplaces ORDER BY rowid";
}

} // namespace GameCore::Definition
