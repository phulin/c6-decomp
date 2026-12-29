#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Floodplain.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Floodplain.parts/Feature_Floodplain.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x231bf90
const char * Feature_Floodplain::GetTypeName() const {
    return m_FeatureType.c_str();
}

// Linux XP2 RVA 0x21f9390
GameCore::Definition::Feature_Floodplain * Feature_FloodplainCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2234af0
    auto* row = new Feature_Floodplain();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetFeatureType(query->GetText(1));
    return row;
}

// Linux XP2 RVA 0x21f9350
void Feature_Floodplain::SetFeatureType(const char * featureType) {
    if (featureType) {
        m_FeatureType = featureType;
        m_FeatureTypeHash = GameCore::Utilities::MakeHash(featureType);
    } else {
        m_FeatureType.Empty();
        m_FeatureTypeHash = 0;
    }
}

// Linux XP2 RVA 0x21f9410
const char * Feature_FloodplainCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from Feature_Floodplains";
}

// Linux XP2 RVA 0x21f9420
const char * Feature_FloodplainCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, FeatureType FROM Feature_Floodplains ORDER BY rowid";
}

} // namespace GameCore::Definition
