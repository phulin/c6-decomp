#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_UnitCapture.h"
namespace GameCore::Definition {
inline const char * UnitCaptureCollectionBuilder::GetBuilderCountSql() {
    return "SELECT count(*) from UnitCaptures";
}
}
namespace GameCore::Definition {
inline const char * UnitCaptureCollectionBuilder::GetBuilderSql() {
    return "SELECT rowid, BecomesUnitType, CapturedUnitType FROM UnitCaptures ORDER BY rowid";
}
}
