#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Building.h"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_BuildingCondition.parts/BuildingCondition.auto.inl"
#include "Reconstruction/inc/Libraries.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Infrastructure.h"
#include "Reconstruction/inc/GameCore/Definition/Functions.hpp"
#include "Reconstruction/src/Database/IDatabaseConnection1.hpp"

namespace GameCore::Definition {

class BuildingConditionBuildingReferencePropertyBuilder : public GameCore::Definition::ScalerPropertyBuilder<GameCore::Definition::BuildingConditionBuildingReferencePropertyBuilder> {
public:
    // XP2 declaration 0x2287410
    static const char * GetPropertySql();
    // XP2 declaration 0x2287450
    static void AssignProperty(GameCore::Definition::BuildingCondition * buildingCondition, const GameCore::Definition::Building * buildingReference);
};

inline const char * BuildingConditionBuildingReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Buildings as T1 "
           "inner join BuildingConditions as T2 on T2.BuildingType = T1.BuildingType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

inline void BuildingConditionBuildingReferencePropertyBuilder::AssignProperty(GameCore::Definition::BuildingCondition * row, const GameCore::Definition::Building * value) {
    row->SetBuildingReference(value);
}

// Linux XP2 RVA 0x231b150
const char * BuildingCondition::GetTypeName() const {
    return m_BuildingType.c_str();
}

GameCore::Definition::BuildingCondition * BuildingConditionCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2226870
    auto* row = new BuildingCondition();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetBuildingType(query->GetText(1));
    row->SetIsUnlocksFromEffect(query->GetBool(2));
    return row;
}

// Linux XP2 RVA 0x21ed7f0
void ResolveReferences_BuildingConditionBuildingReference(::Database::IDatabaseConnection1 * db, GameCore::Definition::BuildingConditionCollection & rows, const GameCore::Definition::BuildingCollection & targets) {
    BuildingConditionBuildingReferencePropertyBuilder::ResolveReferences(db, rows, targets);
}

// Linux XP2 RVA 0x21ed6f0
void BuildingCondition::SetBuildingType(const char * buildingType) {
    if (buildingType) {
        m_BuildingType = buildingType;
        m_BuildingTypeHash = GameCore::Utilities::MakeHash(buildingType);
    } else {
        m_BuildingType.Empty();
        m_BuildingTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21ed7d0
const char * BuildingConditionCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from BuildingConditions";
}

// Linux XP2 RVA 0x21ed7e0
const char * BuildingConditionCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BuildingType, UnlocksFromEffect FROM BuildingConditions ORDER BY rowid";
}

} // namespace GameCore::Definition
