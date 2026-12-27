#pragma once
#include "GameCore/Definition/UnitCaptureCollectionBuilder.hpp"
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
