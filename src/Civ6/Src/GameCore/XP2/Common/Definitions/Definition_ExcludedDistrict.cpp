#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_ExcludedDistrict.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Trait.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class ExcludedDistrictTraitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::ExcludedDistrictTraitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2292850
    static const char * GetPropertySql();
    // XP2 declaration 0x2292880
    static void AssignProperty(GameCore::Definition::ExcludedDistrict * excludedDistrict, const GameCore::Definition::Trait * traitReference);
};

inline const char * ExcludedDistrictTraitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join ExcludedDistricts as T2 on T2.TraitType = T1.TraitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void ExcludedDistrictTraitReferencePropertyBuilder::AssignProperty(GameCore::Definition::ExcludedDistrict * row, const GameCore::Definition::Trait * value) {
    row->SetTraitReference(value);
}

// Linux XP2 RVA 0x21f8440
GameCore::Definition::ExcludedDistrict * ExcludedDistrictCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2233120
    auto* row = new ExcludedDistrict();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetTraitType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x21f8500
void ResolveReferences_ExcludedDistrictTraitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::ExcludedDistrictCollection & rows, const GameCore::Definition::TraitCollection & targets) {
    ExcludedDistrictTraitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f8400
void ExcludedDistrict::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}

// Linux XP2 RVA 0x21f8420
void ExcludedDistrict::SetTraitType(const char * traitType) {
    if (traitType) {
        m_TraitType = traitType;
    } else {
        m_TraitType.Empty();
    }
}

// Linux XP2 RVA 0x21f84e0
const char * ExcludedDistrictCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from ExcludedDistricts";
}

// Linux XP2 RVA 0x21f84f0
const char * ExcludedDistrictCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, TraitType FROM ExcludedDistricts ORDER BY rowid";
}

} // namespace GameCore::Definition
