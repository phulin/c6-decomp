#include <utility>
#include "GameCore/Definition/TechnologyMandatoryObsoleteTechCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2322310
const char * TechnologyMandatoryObsoleteTechCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.MandatoryObsoleteTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2322320
void TechnologyMandatoryObsoleteTechCollectionPropertyBuilder::AssignProperty(Technology * technology, UnitReferenceCollection && mandatoryObsoleteTechCollection) {
    technology->SetMandatoryObsoleteTechCollection(std::move(mandatoryObsoleteTechCollection));
}

} // namespace GameCore::Definition
