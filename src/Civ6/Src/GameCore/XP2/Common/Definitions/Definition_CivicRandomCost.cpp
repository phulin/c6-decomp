#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Civic.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicRandomCost.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class CivicRandomCostCivicReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::CivicRandomCostCivicReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2289670
    static const char * GetPropertySql();
    // XP2 declaration 0x22896b0
    static void AssignProperty(GameCore::Definition::CivicRandomCost * civicRandomCost, const GameCore::Definition::Civic * civicReference);
};

inline const char * CivicRandomCostCivicReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civics as T1 "
           "inner join CivicRandomCosts as T2 on T2.CivicType = T1.CivicType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void CivicRandomCostCivicReferencePropertyBuilder::AssignProperty(GameCore::Definition::CivicRandomCost * row, const GameCore::Definition::Civic * value) {
    row->SetCivicReference(value);
}

// Linux XP2 RVA 0x21ef740
GameCore::Definition::CivicRandomCost * CivicRandomCostCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2229780
    auto* row = new CivicRandomCost();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetCivicType(query->GetText(1));
    row->SetCost(query->GetInt(2));
    return row;
}

// Linux XP2 RVA 0x21ef800
void ResolveReferences_CivicRandomCostCivicReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::CivicRandomCostCollection & rows, const GameCore::Definition::CivicCollection & targets) {
    CivicRandomCostCivicReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_CivicRandomCost.parts/CivicRandomCost.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21ef720
void CivicRandomCost::SetCivicType(const char * value) {
    if (value) {
        m_CivicType = value;
    } else {
        m_CivicType.Empty();
    }
}

// Linux XP2 RVA 0x21ef7e0
const char * CivicRandomCostCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from CivicRandomCosts";
}

// Linux XP2 RVA 0x21ef7f0
const char * CivicRandomCostCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, CivicType, Cost FROM CivicRandomCosts ORDER BY rowid";
}

} // namespace GameCore::Definition
