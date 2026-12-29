#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AppealHousingChange.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AppealHousingChange.parts/AppealHousingChange.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_AppealHousingChange.parts/AppealHousingChangeCollectionBuilder.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x21e9310
GameCore::Definition::AppealHousingChange * AppealHousingChangeCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2221b30
    auto* row = new AppealHousingChange();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetAppealChange(query->GetInt(1));
    row->SetDescription(query->GetText(2));
    row->SetDistrictType(query->GetText(3));
    row->SetMinimumValue(query->GetInt(4));
    return row;
}

} // namespace GameCore::Definition
