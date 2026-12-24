#include "GameCore/Definition/RandomEventNaturalWonderReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Feature.hpp"
#include "GameCore/Definition/RandomEvent.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229cef0
const char * RandomEventNaturalWonderReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Features as T1 "
           "inner join RandomEvents as T2 on T2.NaturalWonder = T1.FeatureType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x229cf00
void RandomEventNaturalWonderReferencePropertyBuilder::AssignProperty(GameCore::Definition::RandomEvent * row, const GameCore::Definition::Feature * value) {
    row->SetNaturalWonderReference(value);
}

} // namespace GameCore::Definition
