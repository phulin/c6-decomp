#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_TechnologyRandomCost.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "au/GameCore/Definition/TechnologyRandomCostCollectionBuilder.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Technology.h"
#include "au/GameCore/Definition/TechnologyRandomCostTechnologyReferencePropertyBuilder.cpp.h"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class TechnologyRandomCostTechnologyReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::TechnologyRandomCostTechnologyReferencePropertyBuilder> {
public:
    // XP2 declaration 0x23227e0
    static const char * GetPropertySql();
    // XP2 declaration 0x2322800
    static void AssignProperty(GameCore::Definition::TechnologyRandomCost * technologyRandomCost, const GameCore::Definition::Technology * technologyReference);
};

inline const char * TechnologyRandomCostTechnologyReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join TechnologyRandomCosts as T2 on T2.TechnologyType = T1.TechnologyType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void TechnologyRandomCostTechnologyReferencePropertyBuilder::AssignProperty(GameCore::Definition::TechnologyRandomCost * row, const GameCore::Definition::Technology * value) {
    row->SetTechnologyReference(value);
}

// Linux XP2 RVA 0x2219a00
GameCore::Definition::TechnologyRandomCost * TechnologyRandomCostCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2271d10
    auto* row = new TechnologyRandomCost();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCost(query->GetInt(1));
    row->SetTechnologyType(query->GetText(2));
    return row;
}

// Linux XP2 RVA 0x2211d60
void ResolveReferences_TechnologyRandomCostTechnologyReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::TechnologyRandomCostCollection & rows, const GameCore::Definition::TechnologyCollection & targets) {
    TechnologyRandomCostTechnologyReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
