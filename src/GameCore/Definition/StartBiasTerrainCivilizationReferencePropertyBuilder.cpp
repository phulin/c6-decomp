#include "GameCore/Definition/StartBiasTerrainCivilizationReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/StartBiasTerrain.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2321060
const char * StartBiasTerrainCivilizationReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join StartBiasTerrains as T2 on T2.CivilizationType = T1.CivilizationType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2321070
void StartBiasTerrainCivilizationReferencePropertyBuilder::AssignProperty(GameCore::Definition::StartBiasTerrain * row, const GameCore::Definition::Civilization * value) {
    row->SetCivilizationReference(value);
}

} // namespace GameCore::Definition
