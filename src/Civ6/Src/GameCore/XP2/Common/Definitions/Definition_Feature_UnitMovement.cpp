#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_UnitMovement.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c000
const char * Feature_UnitMovement::GetTypeName() const {
    return m_FeatureType.c_str();
}

// Linux XP2 RVA 0x21f95b0
GameCore::Definition::Feature_UnitMovement * Feature_UnitMovementCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2234dc0
    auto* row = new Feature_UnitMovement();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsAllowDestination(query->GetBool(1));
    row->SetIsAllowPassthrough(query->GetBool(2));
    row->SetFeatureType(query->GetText(3));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_UnitMovement.parts/Feature_UnitMovement.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9570
void Feature_UnitMovement::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f9670
const char * Feature_UnitMovementCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Feature_UnitMovements";
}

// Linux XP2 RVA 0x21f9680
const char * Feature_UnitMovementCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, AllowDestination, AllowPassthrough, FeatureType FROM Feature_UnitMovements ORDER BY "
           "rowid";
}

} // namespace GameCore::Definition
