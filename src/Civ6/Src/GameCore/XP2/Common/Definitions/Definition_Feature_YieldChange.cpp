#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_YieldChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Feature_YieldChange.cpp.h"
#include "au/GameCore/Definition/Feature_YieldChangeCollectionBuilder.cpp.h"
#include "au/GameCore/Definition/Feature_YieldChangeYieldReferencePropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Feature_YieldChangeYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Feature_YieldChangeYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2293a00
    static const char * GetPropertySql();
    // XP2 declaration 0x2293a30
    static void AssignProperty(GameCore::Definition::Feature_YieldChange * feature_YieldChange, const GameCore::Definition::Yield * yieldReference);
};

inline const char * Feature_YieldChangeYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Feature_YieldChanges as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Feature_YieldChangeYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Feature_YieldChange * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x21f9880
GameCore::Definition::Feature_YieldChange * Feature_YieldChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2234ed0
    auto* row = new Feature_YieldChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21f9960
void ResolveReferences_Feature_YieldChangeYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Feature_YieldChangeCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Feature_YieldChangeYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
