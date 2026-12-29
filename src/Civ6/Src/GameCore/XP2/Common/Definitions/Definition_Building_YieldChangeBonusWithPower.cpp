#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChangeBonusWithPower.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Yield.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChangeBonusWithPower.parts/Building_YieldChangeBonusWithPower.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building_YieldChangeBonusWithPower.parts/Building_YieldChangeBonusWithPowerCollectionBuilder.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287c20
    static const char * GetPropertySql();
    // XP2 declaration 0x2287c60
    static void AssignProperty(GameCore::Definition::Building_YieldChangeBonusWithPower * building_YieldChangeBonusWithPower, const GameCore::Definition::Yield * yieldReference);
};

inline const char * Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Yields as T1 "
           "inner join Building_YieldChangesBonusWithPower as T2 on T2.YieldType = T1.YieldType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder::AssignProperty(GameCore::Definition::Building_YieldChangeBonusWithPower * row, const GameCore::Definition::Yield * value) {
    row->SetYieldReference(value);
}

// Linux XP2 RVA 0x21ee800
GameCore::Definition::Building_YieldChangeBonusWithPower * Building_YieldChangeBonusWithPowerCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2227e20
    auto* row = new Building_YieldChangeBonusWithPower();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetYieldChange(query->GetInt(2));
    row->SetYieldType(query->GetText(3));
    return row;
}

// Linux XP2 RVA 0x21ee8e0
void ResolveReferences_Building_YieldChangeBonusWithPowerYieldReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::Building_YieldChangeBonusWithPowerCollection & rows, const GameCore::Definition::YieldCollection & targets) {
    Building_YieldChangeBonusWithPowerYieldReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

} // namespace GameCore::Definition
