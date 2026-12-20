#include "GameCore/Definition/BoostBoostReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Boost.hpp"
#include "GameCore/Definition/BoostName.hpp"
#include "GameCore/Player/Techs.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22842c0
const char * BoostBoostReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from BoostNames as T1 "
           "inner join Boosts as T2 on T2.BoostClass = T1.BoostType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2284320
void BoostBoostReferencePropertyBuilder::AssignProperty(GameCore::Definition::Boost * row, const GameCore::Definition::BoostName * value) {
    row->SetBoostReference(value);
}

} // namespace GameCore::Definition
