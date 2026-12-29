#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.parts/Feature_XP2.inl"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "au/GameCore/Definition/Feature_XP2.cpp.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Feature_XP2.h"
#include "au/GameCore/Definition/Feature_XP2CollectionBuilder.cpp.h"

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
