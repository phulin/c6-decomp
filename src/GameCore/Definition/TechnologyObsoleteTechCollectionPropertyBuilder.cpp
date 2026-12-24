#include <utility>
#include "GameCore/Definition/TechnologyObsoleteTechCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2322340
const char * TechnologyObsoleteTechCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.ObsoleteTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2322350
void TechnologyObsoleteTechCollectionPropertyBuilder::AssignProperty(Technology * technology, UnitReferenceCollection && obsoleteTechCollection) {
    technology->SetObsoleteTechCollection(std::move(obsoleteTechCollection));
}

} // namespace GameCore::Definition
