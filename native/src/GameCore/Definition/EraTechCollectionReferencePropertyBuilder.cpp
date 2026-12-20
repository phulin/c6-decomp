#include <utility>
#include "GameCore/Definition/EraTechCollectionReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/Technology.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22924d0
const char * EraTechCollectionReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Technologies as T1 "
           "inner join Eras as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2292510
void EraTechCollectionReferencePropertyBuilder::AssignProperty(Era * era, TechnologyReferenceCollection && techCollectionReference) {
    era->SetTechCollectionReference(std::move(techCollectionReference));
}

} // namespace GameCore::Definition
