#include <utility>
#include "GameCore/Definition/CivilizationTraitCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/Trait.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x228af80
const char * CivilizationTraitCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Traits as T1 "
           "inner join CivilizationTraits as T2 on T2.TraitType = T1.TraitType "
           "inner join Civilizations as T3 on T3.CivilizationType = T2.CivilizationType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x228af90
void CivilizationTraitCollectionPropertyBuilder::AssignProperty(Civilization * civilization, TraitReferenceCollection && traitCollection) {
    civilization->SetTraitCollection(std::move(traitCollection));
}

} // namespace GameCore::Definition
