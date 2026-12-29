#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.parts/District_GreatPersonPointValue.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_GreatPersonClass.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class District_GreatPersonPointDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_GreatPersonPointDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fbb0
    static const char * GetPropertySql();
    // XP2 declaration 0x228fbe0
    static void AssignProperty(GameCore::Definition::District_GreatPersonPoint * district_GreatPersonPoint, const GameCore::Definition::District * districtReference);
};

inline const char * District_GreatPersonPointDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join District_GreatPersonPoints as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void District_GreatPersonPointDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_GreatPersonPoint * row, const GameCore::Definition::District * value) {
    row->SetDistrictReference(value);
}

class District_GreatPersonPointGreatPersonClassReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_GreatPersonPointGreatPersonClassReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fc00
    static const char * GetPropertySql();
    // XP2 declaration 0x228fc10
    static void AssignProperty(GameCore::Definition::District_GreatPersonPoint * district_GreatPersonPoint, const GameCore::Definition::GreatPersonClass * greatPersonClassReference);
};

inline const char * District_GreatPersonPointGreatPersonClassReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from GreatPersonClasses as T1 "
           "inner join District_GreatPersonPoints as T2 on T2.GreatPersonClassType = T1.GreatPersonClassType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void District_GreatPersonPointGreatPersonClassReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_GreatPersonPoint * row, const GameCore::Definition::GreatPersonClass * value) {
    row->SetGreatPersonClassReference(value);
}

// Linux XP2 RVA 0x21f5970
GameCore::Definition::District_GreatPersonPoint * District_GreatPersonPointCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2230910
    auto* row = new District_GreatPersonPoint();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetGreatPersonClassType(query->GetText(2));
    row->SetPointsPerTurn(query->GetInt(3));
    return row;
}

// Linux XP2 RVA 0x21f5a50
void ResolveReferences_District_GreatPersonPointDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_GreatPersonPointCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    District_GreatPersonPointDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5a60
void ResolveReferences_District_GreatPersonPointGreatPersonClassReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_GreatPersonPointCollection & rows, const GameCore::Definition::GreatPersonClassCollection & targets) {
    District_GreatPersonPointGreatPersonClassReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_GreatPersonPoint.parts/District_GreatPersonPoint.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f5930
void District_GreatPersonPoint::SetDistrictType(const char * districtType) {
    if (districtType) {
        m_DistrictType = districtType;
    } else {
        m_DistrictType.Empty();
    }
}

// Linux XP2 RVA 0x21f5950
void District_GreatPersonPoint::SetGreatPersonClassType(const char * greatPersonClassType) {
    if (greatPersonClassType) {
        m_GreatPersonClassType = greatPersonClassType;
    } else {
        m_GreatPersonClassType.Empty();
    }
}

// Linux XP2 RVA 0x21f5a30
const char * District_GreatPersonPointCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from District_GreatPersonPoints";
}

// Linux XP2 RVA 0x21f5a40
const char * District_GreatPersonPointCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, DistrictType, GreatPersonClassType, PointsPerTurn FROM District_GreatPersonPoints "
           "ORDER BY rowid";
}

} // namespace GameCore::Definition
