#include <utility>
#include "GameCore/Definition/UnitAiInfoCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Unit.hpp"
#include "GameCore/Definition/UnitAiInfo.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2323860
const char * UnitAiInfoCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from UnitAiInfos as T1 "
           "inner join Units as T2 on T2.UnitType = T1.UnitType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x23238f0
void UnitAiInfoCollectionPropertyBuilder::AssignProperty(Unit * unit, UnitAiInfoReferenceCollection && aiInfoCollection) {
    unit->SetAiInfoCollection(std::move(aiInfoCollection));
}

} // namespace GameCore::Definition
