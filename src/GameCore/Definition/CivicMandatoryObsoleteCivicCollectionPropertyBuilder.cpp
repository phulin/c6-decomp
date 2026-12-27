#include <utility>
#include "GameCore/Definition/CivicMandatoryObsoleteCivicCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civic.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Culture.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2288b40
const char * CivicMandatoryObsoleteCivicCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Civics as T2 on T2.CivicType = T1.MandatoryObsoleteCivic "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2288b50
void CivicMandatoryObsoleteCivicCollectionPropertyBuilder::AssignProperty(Civic * civic, UnitReferenceCollection && mandatoryObsoleteCivicCollection) {
    civic->SetMandatoryObsoleteCivicCollection(std::move(mandatoryObsoleteCivicCollection));
}

} // namespace GameCore::Definition
