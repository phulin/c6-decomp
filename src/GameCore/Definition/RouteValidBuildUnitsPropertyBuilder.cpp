#include "GameCore/Definition/RouteValidBuildUnitsPropertyBuilder.hpp"
#include "c6/builder/builder_operations.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2320620
const char* RouteValidBuildUnitsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Route_ValidBuildUnits as T1 "
           "inner join Routes as T2 on T2.RouteType = T1.RouteType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x23206b0
void RouteValidBuildUnitsPropertyBuilder::AssignProperty(
    Route* row, Route_ValidBuildUnitReferenceCollection&& value) {
    row->SetValidBuildUnits(std::move(value));
}

} // namespace GameCore::Definition
