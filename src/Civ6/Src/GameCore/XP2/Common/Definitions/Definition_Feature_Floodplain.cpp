#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Floodplain.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Floodplain.parts/Feature_Floodplain.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_Floodplain.parts/Feature_FloodplainCollectionBuilder.auto.inl"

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

} // namespace GameCore::Definition
