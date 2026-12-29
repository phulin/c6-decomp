#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.parts/Feature_XP2.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.h"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231c060
const char * Feature_XP2::GetTypeName() const {
    return m_FeatureType.c_str();
}

// Linux XP2 RVA 0x21f96d0
GameCore::Definition::Feature_XP2 * Feature_XP2CollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2234e30
    auto* row = new Feature_XP2();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetIsEruptable(query->GetBool(1));
    row->SetFeatureType(query->GetText(2));
    row->SetIsValidDistrictPlacement(query->GetBool(3));
    row->SetIsValidForReplacement(query->GetBool(4));
    row->SetIsValidWonderPlacement(query->GetBool(5));
    row->SetIsVolcano(query->GetBool(6));
    return row;
}

} // namespace GameCore::Definition

#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.parts/Feature_XP2.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21f9690
void Feature_XP2::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f97e0
const char * Feature_XP2CollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Features_XP2";
}

// Linux XP2 RVA 0x21f97f0
const char * Feature_XP2CollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, Eruptable, FeatureType, ValidDistrictPlacement, ValidForReplacement, "
           "ValidWonderPlacement, Volcano FROM Features_XP2 ORDER BY rowid";
}

} // namespace GameCore::Definition
