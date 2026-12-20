#include <utility>
#include "GameCore/Definition/EraStartingCivicCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/StartingCivic.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2291a20
const char * EraStartingCivicCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartingCivics as T1 "
           "inner join Eras as T2 on T2.EraType = T1.Era "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2291a30
void EraStartingCivicCollectionPropertyBuilder::AssignProperty(Era * era, StartingCivicReferenceCollection && startingCivicCollection) {
    era->SetStartingCivicCollection(std::move(startingCivicCollection));
}

} // namespace GameCore::Definition
