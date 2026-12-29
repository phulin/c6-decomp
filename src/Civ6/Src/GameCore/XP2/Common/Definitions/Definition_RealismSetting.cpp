#include "CivTech/Libs/String/Common/String_Basic.parts/BasicT.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.h"
#include "Reconstruction/src/Database/IDatabaseQuery1.hpp"
#include "Reconstruction/inc/GameCore/Utilities/Functions.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.parts/RealismSetting.auto.inl"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_RealismSetting.parts/RealismSettingCollectionBuilder.auto.inl"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2209f50
GameCore::Definition::RealismSetting * RealismSettingCollectionBuilder::BuildDefinition(::Database::IDatabaseQuery1 * query) {
    // Linux XP2 RVA 0x2246270
    auto* row = new RealismSetting();
    row->SetDatabaseRowId(query->GetInt(0));
    row->SetClimateChangePoints(query->GetInt(1));
    row->SetIsExtraRange(query->GetBool(2));
    row->SetName(query->GetText(3));
    row->SetPercentVolcanoesActive(query->GetInt(4));
    row->SetRealismSettingType(query->GetText(5));
    return row;
}

} // namespace GameCore::Definition
