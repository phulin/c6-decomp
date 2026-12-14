#include "GameCore/Definition/TechnologyUnitCollectionPropertyBuilder.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2322750
const char* TechnologyUnitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Units as T1 "
           "inner join Technologies as T2 on T2.TechnologyType = T1.PrereqTech "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2322760
void TechnologyUnitCollectionPropertyBuilder::AssignProperty(
    Technology* row, UnitReferenceCollection&& value) {
    row->SetUnitCollection(std::move(value));
}

} // namespace GameCore::Definition
