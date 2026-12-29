#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Adjacent_AppealYieldChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Adjacent_AppealYieldChange.cpp.h"
#include "au/GameCore/Definition/Adjacent_AppealYieldChangeCollectionBuilder.cpp.h"
#include "au/GameCore/Definition/Adjacent_AppealYieldChangeYieldReferencePropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Adjacent_AppealYieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Adjacent_AppealYieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2282210
    static const char * GetPropertySql();
    // XP2 declaration 0x2282250
    static void AssignProperty(GameCore::Definition::Adjacent_AppealYieldChange * adjacent_AppealYieldChange, const GameCore::Definition::Yield * yieldReference);
};

inline const char * Adjacent_AppealYieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Adjacent_AppealYieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Adjacent_AppealYieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Adjacent_AppealYieldChange * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x21e7df0
GameCore::Definition::Adjacent_AppealYieldChange * Adjacent_AppealYieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x22205b0
    auto* row = new Adjacent_AppealYieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetDescription(query->GetText(2));
    row->SetDistrictType(query->GetText(3));
    row->SetMaximumValue(query->GetInt(4));
    row->SetMinimumValue(query->GetInt(5));
    row->SetIsUnimproved(query->GetBool(6));
    row->SetYieldChange(query->GetInt(7));
    row->SetYieldType(query->GetText(8));
    return row;
}

// Linux XP2 RVA 0x21e7f70
void ResolveReferences_Adjacent_AppealYieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Adjacent_AppealYieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Adjacent_AppealYieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
