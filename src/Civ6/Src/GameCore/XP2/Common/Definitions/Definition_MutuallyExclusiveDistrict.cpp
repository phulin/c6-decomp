#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveDistrict.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class MutuallyExclusiveDistrictDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveDistrictDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299e70
    static const char * GetPropertySql();
    // XP2 declaration 0x2299ea0
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveDistrict * mutuallyExclusiveDistrict, const GameCore::Definition::District * districtReference);
};

inline const char * MutuallyExclusiveDistrictDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join MutuallyExclusiveDistricts as T2 on T2.District = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void MutuallyExclusiveDistrictDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::MutuallyExclusiveDistrict * row, const GameCore::Definition::District * value) {
    row->SetDistrictReference(value);
}

class MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2299ec0
    static const char * GetPropertySql();
    // XP2 declaration 0x2299ed0
    static void AssignProperty(GameCore::Definition::MutuallyExclusiveDistrict * mutuallyExclusiveDistrict, const GameCore::Definition::District * mutuallyExclusiveDistrictReference);
};

inline const char * MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join MutuallyExclusiveDistricts as T2 on T2.MutuallyExclusiveDistrict = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::MutuallyExclusiveDistrict * row, const GameCore::Definition::District * value) {
    row->SetMutuallyExclusiveDistrictReference(value);
}

// Linux XP2 RVA 0x2203660
GameCore::Definition::MutuallyExclusiveDistrict * MutuallyExclusiveDistrictCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223f760
    auto* row = new MutuallyExclusiveDistrict();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrict(query->GetText(1));
    row->SetMutuallyExclusiveDistrict(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2203720
void ResolveReferences_MutuallyExclusiveDistrictDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveDistrictCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    MutuallyExclusiveDistrictDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x2203730
void ResolveReferences_MutuallyExclusiveDistrictMutuallyExclusiveDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::MutuallyExclusiveDistrictCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    MutuallyExclusiveDistrictMutuallyExclusiveDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_MutuallyExclusiveDistrict.parts/MutuallyExclusiveDistrict.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2203620
void MutuallyExclusiveDistrict::SetDistrict(const char * district) {
    if (district) {
        m_District = district;
    } else {
        m_District.Empty();
    }
}

// Linux XP2 RVA 0x2203640
void MutuallyExclusiveDistrict::SetMutuallyExclusiveDistrict(const char * mutuallyExclusiveDistrict) {
    if (mutuallyExclusiveDistrict) {
        m_MutuallyExclusiveDistrict = mutuallyExclusiveDistrict;
    } else {
        m_MutuallyExclusiveDistrict.Empty();
    }
}

// Linux XP2 RVA 0x2203700
const char * MutuallyExclusiveDistrictCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from MutuallyExclusiveDistricts";
}

// Linux XP2 RVA 0x2203710
const char * MutuallyExclusiveDistrictCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, District, MutuallyExclusiveDistrict FROM MutuallyExclusiveDistricts ORDER BY rowid";
}

} // namespace GameCore::Definition
