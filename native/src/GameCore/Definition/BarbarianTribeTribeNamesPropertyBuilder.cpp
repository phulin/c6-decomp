#include <utility>
#include "GameCore/Definition/BarbarianTribeTribeNamesPropertyBuilder.hpp"
#include "GameCore/Definition/BarbarianTribe.hpp"
#include "GameCore/Definition/BarbarianTribeName.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22837a0
const char * BarbarianTribeTribeNamesPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BarbarianTribeNames as T1 "
           "inner join BarbarianTribes as T2 on T2.TribeType = T1.TribeType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2283830
void BarbarianTribeTribeNamesPropertyBuilder::AssignProperty(BarbarianTribe * barbarianTribe, BarbarianTribeNameReferenceCollection && tribeNames) {
    barbarianTribe->SetTribeNames(std::move(tribeNames));
}

} // namespace GameCore::Definition
