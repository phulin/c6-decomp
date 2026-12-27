#include <utility>
#include "GameCore/Definition/GovernorSecretSocietyCollectionPropertyBuilder.hpp"
#include "GameCore/Definition/Governor.hpp"
#include "GameCore/Definition/SecretSociety.hpp"
#include "GameCore/Player/Governors.hpp"

namespace GameCore::Definition {

// Linux XP2 RVA 0x22952b0
const char * GovernorSecretSocietyCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from SecretSocieties as T1 "
           "inner join Governors as T2 on T2.GovernorType = T1.GovernorType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}

// Linux XP2 RVA 0x2295340
void GovernorSecretSocietyCollectionPropertyBuilder::AssignProperty(Governor * governor, SecretSocietyReferenceCollection && secretSocietyCollection) {
    governor->SetSecretSocietyCollection(std::move(secretSocietyCollection));
}

} // namespace GameCore::Definition
