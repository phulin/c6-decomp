#include <utility>
#include "GameCore/Definition/EraStartingEraCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Era.hpp"
#include "GameCore/Definition/StartEra.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2291a50
const char * EraStartingEraCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from StartEras as T1 "
           "inner join Eras as T2 on T2.EraType = T1.EraType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2291ae0
void EraStartingEraCollectionPropertyBuilder::AssignProperty(Era * era, StartEraReferenceCollection && startingEraCollection) {
    era->SetStartingEraCollection(std::move(startingEraCollection));
}

} // namespace GameCore::Definition
