#include <utility>
#include "GameCore/Definition/NamedLakeLakeCivilizationsPropertyBuilder.hpp"
#include "GameCore/Definition/Civilization.hpp"
#include "GameCore/Definition/NamedLake.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x229a000
const char * NamedLakeLakeCivilizationsPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Civilizations as T1 "
           "inner join NamedLakeCivilizations as T2 on T2.CivilizationType = T1.CivilizationType "
           "inner join NamedLakes as T3 on T3.NamedLakeType = T2.NamedLakeType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x229a040
void NamedLakeLakeCivilizationsPropertyBuilder::AssignProperty(NamedLake * namedLake, CivilizationReferenceCollection && lakeCivilizations) {
    namedLake->SetLakeCivilizations(std::move(lakeCivilizations));
}

} // namespace GameCore::Definition
