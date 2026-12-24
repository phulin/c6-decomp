#include <utility>
#include "GameCore/Definition/TechnologyProjectCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Project.hpp"
#include "GameCore/Definition/Technology.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2322720
const char * TechnologyProjectCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Projects as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2322730
void TechnologyProjectCollectionPropertyBuilder::AssignProperty(Technology * technology, ProjectReferenceCollection && projectCollection) {
    technology->SetProjectCollection(std::move(projectCollection));
}

} // namespace GameCore::Definition
