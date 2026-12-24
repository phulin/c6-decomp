#include "GameCore/Definition/TechnologyPrereqTechCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Definition/TechnologyPrereq.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x23223a0
const char * TechnologyPrereqTechCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from TechnologyPrereqs as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.Technology "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2322430
void TechnologyPrereqTechCollectionPropertyBuilder::AssignProperty(GameCore::Definition::Technology * technology, GameCore::Definition::TechnologyPrereqReferenceCollection && prereqTechCollection) {
    technology->SetPrereqTechCollection(std::move(prereqTechCollection));
}

} // namespace GameCore::Definition
