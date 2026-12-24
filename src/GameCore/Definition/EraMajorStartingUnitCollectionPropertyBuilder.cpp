#include <utility>
#include "GameCore/Definition/EraMajorStartingUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/MajorStartingUnit.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22912f0
const char * EraMajorStartingUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from MajorStartingUnits as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2291380
void EraMajorStartingUnitCollectionPropertyBuilder::AssignProperty(Era * era, MajorStartingUnitReferenceCollection && majorStartingUnitCollection) {
    era->SetMajorStartingUnitCollection(std::move(majorStartingUnitCollection));
}

} // namespace GameCore::Definition
