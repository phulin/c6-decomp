#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District_CitizenYieldChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_District.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/District_CitizenYieldChange.cpp.h"
#include "au/GameCore/Definition/District_CitizenYieldChangeCollectionBuilder.cpp.h"
#include "au/GameCore/Definition/District_CitizenYieldChangeDistrictReferencePropertyBuilder.cpp.h"
#include "au/GameCore/Definition/District_CitizenYieldChangeYieldReferencePropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class District_CitizenYieldChangeDistrictReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_CitizenYieldChangeDistrictReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fb30
    static const char * GetPropertySql();
    // XP2 declaration 0x228fb60
    static void AssignProperty(GameCore::Definition::District_CitizenYieldChange * district_CitizenYieldChange, const GameCore::Definition::District * districtReference);
};

inline const char * District_CitizenYieldChangeDistrictReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Districts as T1 "
           "inner join District_CitizenYieldChanges as T2 on T2.DistrictType = T1.DistrictType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void District_CitizenYieldChangeDistrictReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_CitizenYieldChange * row, const GameCore::Definition::District * value) {
    row->SetDistrictReference(value);
}

class District_CitizenYieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::District_CitizenYieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x228fb80
    static const char * GetPropertySql();
    // XP2 declaration 0x228fb90
    static void AssignProperty(GameCore::Definition::District_CitizenYieldChange * district_CitizenYieldChange, const GameCore::Definition::Yield * yieldReference);
};

inline const char * District_CitizenYieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join District_CitizenYieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void District_CitizenYieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::District_CitizenYieldChange * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x21f5830
GameCore::Definition::District_CitizenYieldChange * District_CitizenYieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2230690
    auto* row = new District_CitizenYieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetDistrictType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21f5910
void ResolveReferences_District_CitizenYieldChangeDistrictReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_CitizenYieldChangeCollection & rows, const GameCore::Definition::DistrictCollection & targets) {
    District_CitizenYieldChangeDistrictReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21f5920
void ResolveReferences_District_CitizenYieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::District_CitizenYieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    District_CitizenYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
