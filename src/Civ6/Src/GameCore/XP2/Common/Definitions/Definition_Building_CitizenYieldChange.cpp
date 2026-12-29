#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_CitizenYieldChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/Building_CitizenYieldChangeCollectionBuilder.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "au/GameCore/Definition/Building_CitizenYieldChangeYieldReferencePropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Building_CitizenYieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_CitizenYieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287580
    static const char * GetPropertySql();
    // XP2 declaration 0x22875b0
    static void AssignProperty(GameCore::Definition::Building_CitizenYieldChange * building_CitizenYieldChange, const GameCore::Definition::Yield * yieldReference);
};

inline const char * Building_CitizenYieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Building_CitizenYieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Building_CitizenYieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_CitizenYieldChange * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x21edc00
GameCore::Definition::Building_CitizenYieldChange * Building_CitizenYieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2226f30
    auto* row = new Building_CitizenYieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21edce0
void ResolveReferences_Building_CitizenYieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_CitizenYieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Building_CitizenYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
