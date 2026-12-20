#include "GameCore/Definition/StartBiasResourceCivilizationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/StartBiasResource.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2320fd0
const char * StartBiasResourceCivilizationReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join StartBiasResources as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2320fe0
void StartBiasResourceCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasResource * row, const GameCore::Definition::Civilization * value) {
    row->SetCivilizationReference(value);
}

} // namespace GameCore::Definition
