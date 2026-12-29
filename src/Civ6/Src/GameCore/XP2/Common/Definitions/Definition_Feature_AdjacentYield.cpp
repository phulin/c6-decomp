#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_AdjacentYield.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "au/GameCore/Definition/Feature_AdjacentYield.cpp.h"
#include "au/GameCore/Definition/Feature_AdjacentYieldCollectionBuilder.cpp.h"
#include "au/GameCore/Definition/Feature_AdjacentYieldYieldReferencePropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Feature_AdjacentYieldYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_AdjacentYieldYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2293930
    static const char * GetPropertySql();
    // XP2 declaration 0x2293960
    static void AssignProperty(GameCore::Definition::Feature_AdjacentYield * feature_AdjacentYield, const GameCore::Definition::Yield * yieldReference);
};

inline const char * Feature_AdjacentYieldYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Feature_AdjacentYields as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Feature_AdjacentYieldYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_AdjacentYield * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x21f9260
GameCore::Definition::Feature_AdjacentYield * Feature_AdjacentYieldCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2234970
    auto* row = new Feature_AdjacentYield();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21f9340
void ResolveReferences_Feature_AdjacentYieldYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Feature_AdjacentYieldCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Feature_AdjacentYieldYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
