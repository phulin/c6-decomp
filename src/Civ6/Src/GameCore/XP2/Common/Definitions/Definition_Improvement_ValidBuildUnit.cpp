#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.parts/Improvement_ValidBuildUnit.inl"
#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Improvement_ValidBuildUnit.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Unit.h"
#include "au/GameCore/Definition/Improvement_ValidBuildUnit.cpp.h"
#include "au/GameCore/Definition/Improvement_ValidBuildUnitCollectionBuilder.cpp.h"
#include "au/GameCore/Definition/Improvement_ValidBuildUnitUnitReferencePropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Improvement_ValidBuildUnitUnitReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Improvement_ValidBuildUnitUnitReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2298d40
    static const char * GetPropertySql();
    // XP2 declaration 0x2298d70
    static void AssignProperty(GameCore::Definition::Improvement_ValidBuildUnit * improvement_ValidBuildUnit, const GameCore::Definition::Unit * unitReference);
};

inline const char * Improvement_ValidBuildUnitUnitReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Improvement_ValidBuildUnits as T2 on T2.UnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Improvement_ValidBuildUnitUnitReferencePropertyBuilder::AssignProperty(GameCore::Definition::Improvement_ValidBuildUnit * row, const GameCore::Definition::Unit * value) {
    row->SetUnitReference(value);
}

// Linux XP2 RVA 0x22007c0
GameCore::Definition::Improvement_ValidBuildUnit * Improvement_ValidBuildUnitCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x223c950
    auto* row = new Improvement_ValidBuildUnit();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsConsumesCharge(query->GetBool(1));
    row->SetImprovementType(query->GetText(2));
    row->SetUnitType(query->GetText(3));
    row->SetIsValidRepairOnly(query->GetBool(4));
    return row;
}

// Linux XP2 RVA 0x22008c0
void ResolveReferences_Improvement_ValidBuildUnitUnitReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Improvement_ValidBuildUnitCollection & rows, const GameCore::Definition::UnitCollection & targets) {
    Improvement_ValidBuildUnitUnitReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
