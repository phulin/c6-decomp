#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedGreatPersonClass.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class ExcludedGreatPersonClassTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExcludedGreatPersonClassTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x22928a0
    static const char * GetPropertySql();
    // XP2 declaration 0x22928e0
    static void AssignProperty(GameCore::Definition::ExcludedGreatPersonClass * excludedGreatPersonClass, const GameCore::Definition::Trait * traitReference);
};

inline const char * ExcludedGreatPersonClassTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join ExcludedGreatPersonClasses as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ExcludedGreatPersonClassTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExcludedGreatPersonClass * row, const GameCore::Definition::Trait * value) {
    row->SetTraitReference(value);
}

// Linux XP2 RVA 0x21f8550
GameCore::Definition::ExcludedGreatPersonClass * ExcludedGreatPersonClassCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2233290
    auto* row = new ExcludedGreatPersonClass();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetGreatPersonClassType(query->GetText(1));
    row->SetTraitType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f8610
void ResolveReferences_ExcludedGreatPersonClassTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ExcludedGreatPersonClassCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    ExcludedGreatPersonClassTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f8510
void ExcludedGreatPersonClass::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
    } else {
        m_GreatPersonClassType.Empty();
    }
}

// Linux XP2 RVA 0x21f8530
void ExcludedGreatPersonClass::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}

// Linux XP2 RVA 0x21f85f0
const char * ExcludedGreatPersonClassCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ExcludedGreatPersonClasses";
}

// Linux XP2 RVA 0x21f8600
const char * ExcludedGreatPersonClassCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, GreatPersonClassType, TraitType FROM ExcludedGreatPersonClasses ORDER BY rowid";
}

} // namespace GameCore::Definition
