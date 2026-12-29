#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.parts/SecretSocietyGovernorReferencePropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Governor.h"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_SecretSociety.h"
namespace GameCore::Definition {
inline const char * SecretSocietyGovernorReferencePropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from Governors as T1 "
           "inner join SecretSocieties as T2 on T2.GovernorType = T1.GovernorType "
           "where T2.rowid = ? ORDER BY T1.rowid ASC LIMIT 1";
}
}
namespace GameCore::Definition {
inline void SecretSocietyGovernorReferencePropertyBuilder::AssignProperty(GameCore::Definition::SecretSociety * row, const GameCore::Definition::Governor * value) {
    row->SetGovernorReference(value);
}
}
