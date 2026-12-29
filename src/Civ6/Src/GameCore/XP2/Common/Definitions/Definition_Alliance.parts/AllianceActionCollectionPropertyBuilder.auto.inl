#pragma once
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.parts/AllianceActionCollectionPropertyBuilder.hpp"
#include "Civ6/Src/GameCore/XP2/Common/Definitions/Definition_Alliance.h"
namespace GameCore::Definition {
inline const char * AllianceActionCollectionPropertyBuilder::GetPropertySql() {
    return "SELECT T1.rowid from DiplomaticActions as T1 "
           "inner join DiplomaticActions_XP1 as T2 on T2.DiplomaticActionType = T1.DiplomaticActionType "
           "inner join Alliances as T3 on T3.AllianceType = T2.AllianceType "
           "where T3.rowid = ? ORDER BY T1.rowid ASC";
}
}
namespace GameCore::Definition {
inline void AllianceActionCollectionPropertyBuilder::AssignProperty(Alliance * alliance, DiplomaticActionReferenceCollection && actionCollection) {
    alliance->SetActionCollection(std::move(actionCollection));
}
}
