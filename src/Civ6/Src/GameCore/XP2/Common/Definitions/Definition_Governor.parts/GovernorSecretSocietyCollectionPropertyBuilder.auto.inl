#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.parts/GovernorSecretSocietyCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
namespace GameCore::Definition {
inline const char * GovernorSecretSocietyCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from SecretSocieties as T1 "
           "inner join Governors as T2 on T2.GovernorType = T1.GovernorType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void GovernorSecretSocietyCollectionPropertyBuilder::AssignProperty(Governor * governor, SecretSocietyReferenceCollection && secretSocietyCollection) {
    governor->SetSecretSocietyCollection(std::move(secretSocietyCollection));
}
}
