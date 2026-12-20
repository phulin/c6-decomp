#include "GameCore/Definition/SecretSocietyGovernorReferencePropertyBuilder.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/SecretSociety.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x2320f40
const char * SecretSocietyGovernorReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governors as T1 "
           "inner join SecretSocieties as T2 on T2.GovernorType = T1.GovernorType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}

// Linux XP2 RVA 0x2320f50
void SecretSocietyGovernorReferencePropertyBuilder::AssignProperty(GameCore::Definition::SecretSociety * row, const GameCore::Definition::Governor * value) {
    row->SetGovernorReference(value);
}

} // namespace GameCore::Definition
